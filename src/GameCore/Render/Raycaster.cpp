#include "Raycaster.hpp"
#include "../RenderConfig.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <algorithm>
#include <cmath>
#include <string>

using namespace rc;

Raycaster::~Raycaster() {
    {
        std::lock_guard<std::mutex> lk(_mtx);
        _quit = true;
    }
    _cvWork.notify_all();
    for (auto& t : _workers)
        t.join();
}

void Raycaster::ensurePool() {
    if (_poolReady)
        return;
    const unsigned n = std::max(1u, std::thread::hardware_concurrency());
    _buffers.resize(n);
    for (unsigned t = 0; t + 1 < n; t++)
        _workers.emplace_back(&Raycaster::workerLoop, this, static_cast<int>(t));
    _poolReady = true;
}

void Raycaster::workerLoop(int tid) {
    unsigned seen = 0;
    for (;;) {
        {
            std::unique_lock<std::mutex> lk(_mtx);
            _cvWork.wait(lk, [&] { return _quit || _generation != seen; });
            if (_quit)
                return;
            seen = _generation;
        }
        runChunks(tid);
        {
            std::lock_guard<std::mutex> lk(_mtx);
            if (--_pending == 0)
                _cvDone.notify_one();
        }
    }
}

void Raycaster::runChunks(int tid) {
    constexpr int BLOCK = 16;
    std::vector<RaySlice>& out = _buffers[tid];
    for (;;) {
        const int c = _next.fetch_add(BLOCK, std::memory_order_relaxed);
        if (c >= _numRays)
            break;
        computeColumnRange(_fp, c, std::min(_numRays, c + BLOCK), out);
    }
}

void Raycaster::runParallel(int numRays) {
    _numRays = numRays;
    _next.store(0, std::memory_order_relaxed);
    for (auto& b : _buffers)
        b.clear();
    if (!_workers.empty()) {
        {
            std::lock_guard<std::mutex> lk(_mtx);
            _pending = static_cast<unsigned>(_workers.size());
            ++_generation;
        }
        _cvWork.notify_all();
    }
    runChunks(static_cast<int>(_buffers.size()) - 1);
    if (!_workers.empty()) {
        std::unique_lock<std::mutex> lk(_mtx);
        _cvDone.wait(lk, [&] { return _pending == 0; });
    }
}

void Raycaster::rebuildTables(int numRays, float rayAngleStep) {
    if (_tabRays == numRays && _tabLw == _floorLw && _tabStep == rayAngleStep)
        return;
    _tabRays = numRays;
    _tabLw = _floorLw;
    _tabStep = rayAngleStep;

    _offCos.resize(numRays);
    _offSin.resize(numRays);
    for (int i = 0; i < numRays; i++) {
        const float a = -FOV / 2.f + static_cast<float>(i) * rayAngleStep;
        _offCos[i] = std::cos(a);
        _offSin[i] = std::sin(a);
    }

    _pxFirst.assign(numRays, 0);
    _pxLast.assign(numRays, -1);
    const float div = static_cast<float>(FLOOR_DIV);
    for (unsigned px = 0; px < _floorLw; px++) {
        const int c = static_cast<int>((static_cast<float>(px) * div + div * 0.5f) /
                                       static_cast<float>(RAY_COL_WIDTH));
        if (c < 0 || c >= numRays)
            continue;
        if (_pxLast[c] < 0)
            _pxFirst[c] = static_cast<int>(px);
        _pxLast[c] = static_cast<int>(px);
    }
}

void Raycaster::drawSky(sf::RenderWindow& window, sf::Vector2u winSize, const mapContent& lvl,
                        const Camera& cam, float startAngle) {
    const TexEntry* e = lvl.findSkybox(static_cast<int>(cam.posY));
    if (!e || !e->tex) {
        sf::RectangleShape sky{sf::Vector2f(winSize)};
        sky.setFillColor(sf::Color(40, 40, 60));
        window.draw(sky);
        return;
    }
    const float TWO_PI = 6.2831853f;
    sf::Vector2u ts = e->tex->getSize();
    float t = std::fmod(startAngle / TWO_PI, 1.f);
    if (t < 0.f)
        t += 1.f;
    int left = static_cast<int>(t * ts.x);
    int width = std::max(1, static_cast<int>(ts.x * FOV / TWO_PI));
    sf::Sprite spr(*e->tex);
    spr.setTextureRect(sf::IntRect({left, 0}, {width, static_cast<int>(ts.y)}));
    const float maxPitch = winSize.y * 0.4f;
    const float skyH = winSize.y + 2.f * maxPitch;

    spr.setScale({static_cast<float>(winSize.x) / width, skyH / static_cast<float>(ts.y)});
    spr.setPosition({0.f, -maxPitch + cam.pitch});
    window.draw(spr);
}

void Raycaster::prepareFloor(sf::Vector2u winSize) {
    _floorLw = std::max(1u, winSize.x / FLOOR_DIV);
    _floorLh = std::max(1u, winSize.y / FLOOR_DIV);
    if (_floorTex.getSize() != sf::Vector2u(_floorLw, _floorLh)) {
        if (!_floorTex.resize({_floorLw, _floorLh}))
            return;
    }
    _floorPixels.assign(static_cast<size_t>(_floorLw) * _floorLh * 4, 0);
}

void Raycaster::presentFloor(sf::RenderWindow& window, sf::Vector2u winSize) {
    _floorTex.update(_floorPixels.data());
    sf::Sprite spr(_floorTex);
    spr.setScale(
        {static_cast<float>(winSize.x) / _floorLw, static_cast<float>(winSize.y) / _floorLh});
    window.draw(spr);
}

void Raycaster::computeColumnRange(const FrameParams& fp, int startCol, int endCol,
                                   std::vector<RaySlice>& out) {
    const Camera& cam = *fp.cam;
    const mapContent& lvlRef = *fp.level;
    const LevelWorld& world = *fp.world;
    const WallManager& walls = *fp.walls;
    const std::vector<std::string>& map = lvlRef._mapArray;
    const sf::Vector2u winSize = fp.winSize;
    const int colWidth = RAY_COL_WIDTH;
    const float playerX = cam.x;
    const float playerY = cam.y;
    const float camHeight = fp.camHeight;
    const float projScale = fp.projScale;
    const float projDiv = projScale / 100.f;
    const float tileUnits =
        100.f * static_cast<float>(RAY_COUNT * colWidth) / (FOV * projScale);
    const float invMaxDepth = 1.f / MAX_DEPTH;

    const float HORIZON = static_cast<float>(winSize.y) / 2.f;
    const int mapH = static_cast<int>(map.size());
    const float stairSize = lvlRef._stairSize;
    const int DIV = static_cast<int>(FLOOR_DIV);
    const float divHalf = static_cast<float>(DIV) * 0.5f;

    for (int i = startCol; i < endCol; i++) {
        const float cosCorrection = _offCos[i];
        const float rayDirX = fp.camCos * _offCos[i] - fp.camSin * _offSin[i];
        const float rayDirY = fp.camSin * _offCos[i] + fp.camCos * _offSin[i];
        const float screenX = static_cast<float>(i * colWidth);
        const float horizon =
            HORIZON + cam.pitch + (screenX + colWidth * 0.5f - winSize.x * 0.5f) * cam.rollSlope;
        float topDrawn = static_cast<float>(winSize.y);
        float minY = 0.f;
        float distance = 0.f;

        int mapX = fp.startMapX;
        int mapY = fp.startMapY;
        const bool parX = std::fabs(rayDirX) < 1e-6f;
        const bool parY = std::fabs(rayDirY) < 1e-6f;
        const float dDx = parX ? 1e30f : std::fabs(1.f / rayDirX);
        const float dDy = parY ? 1e30f : std::fabs(1.f / rayDirY);
        const int stepX = rayDirX < 0.f ? -1 : 1;
        const int stepY = rayDirY < 0.f ? -1 : 1;
        float sideX =
            parX ? 1e30f
                 : (rayDirX < 0.f ? playerX - static_cast<float>(mapX)
                                  : static_cast<float>(mapX) + 1.f - playerX) *
                       dDx;
        float sideY =
            parY ? 1e30f
                 : (rayDirY < 0.f ? playerY - static_cast<float>(mapY)
                                  : static_cast<float>(mapY) + 1.f - playerY) *
                       dDy;
        float cellH = fp.startCellH;

        auto flatSpan = [&](float yTop, float shadeDist) {
            yTop = std::max(yTop, minY);
            if (yTop < 0.f)
                yTop = 0.f;
            if (yTop >= topDrawn)
                return;
            const int shade =
                static_cast<int>(200 - std::min(150.f, shadeDist * invMaxDepth * 150.f));
            out.push_back({screenX, yTop, topDrawn - yTop, sf::Color(shade, shade, shade)});
            topDrawn = yTop;
        };

        auto floorSpan = [&](float yTop, float hCell, float shadeDist) {
            const float hd = camHeight - hCell;
            if (!_floorActive || hd <= 0.f) {
                flatSpan(yTop, shadeDist);
                return;
            }
            yTop = std::max(yTop, minY);
            if (yTop < 0.f)
                yTop = 0.f;
            if (yTop >= topDrawn)
                return;
            const int px0 = _pxFirst[i];
            const int px1 = _pxLast[i];
            if (px1 >= px0) {
                int py0 = static_cast<int>(std::ceil((yTop - divHalf) / DIV));
                const int pyH = static_cast<int>(std::ceil((horizon + 1.f - divHalf) / DIV));
                int py1 = static_cast<int>(std::ceil((topDrawn - divHalf) / DIV)) - 1;
                py0 = std::max({py0, 0, pyH});
                py1 = std::min(py1, static_cast<int>(_floorLh) - 1);
                const float K = hd * projDiv / cosCorrection;
                int cachedFy = -1;
                const std::uint8_t* pix = nullptr;
                unsigned tw = 1, th = 1;
                for (int py = py0; py <= py1; py++) {
                    const float dy = static_cast<float>(py * DIV) + divHalf - horizon;
                    if (dy < 0.5f)
                        continue;
                    const float dist = K / dy;
                    if (dist >= MAX_DEPTH)
                        continue;
                    const float wx = playerX + rayDirX * dist;
                    const float wy = playerY + rayDirY * dist;
                    const int fx = static_cast<int>(std::floor(wx));
                    const int fy = static_cast<int>(std::floor(wy));
                    if (fy < 0 || fy >= mapH || fx < 0 || fx >= static_cast<int>(map[fy].size()))
                        continue;
                    if (fy != cachedFy) {
                        cachedFy = fy;
                        const TexEntry* e = lvlRef.findFloor(fy);
                        pix = nullptr;
                        if (e && e->img) {
                            pix = e->img->getPixelsPtr();
                            if (pix) {
                                const sf::Vector2u ts = e->img->getSize();
                                tw = ts.x;
                                th = ts.y;
                            }
                        }
                    }
                    int r = 90, g = 90, b = 90;
                    if (pix) {
                        const unsigned tx =
                            std::min(tw - 1, static_cast<unsigned>((wx - static_cast<float>(fx)) * tw));
                        const unsigned ty =
                            std::min(th - 1, static_cast<unsigned>((wy - static_cast<float>(fy)) * th));
                        const std::uint8_t* p = pix + (static_cast<size_t>(ty) * tw + tx) * 4;
                        r = p[0];
                        g = p[1];
                        b = p[2];
                    }
                    const int sh = static_cast<int>(
                        256.f * (1.f - std::min(1.f, dist * invMaxDepth) * 0.75f));
                    const std::uint8_t cr = static_cast<std::uint8_t>((r * sh) >> 8);
                    const std::uint8_t cg = static_cast<std::uint8_t>((g * sh) >> 8);
                    const std::uint8_t cb = static_cast<std::uint8_t>((b * sh) >> 8);
                    std::uint8_t* o =
                        &_floorPixels[(static_cast<size_t>(py) * _floorLw + px0) * 4];
                    for (int px = px0; px <= px1; px++, o += 4) {
                        o[0] = cr;
                        o[1] = cg;
                        o[2] = cb;
                        o[3] = 255;
                    }
                }
            }
            topDrawn = yTop;
        };

        for (;;) {
            const float nextDist = std::min(sideX, sideY);
            if (nextDist >= MAX_DEPTH) {
                const float cd = std::max(0.05f, MAX_DEPTH * cosCorrection);
                floorSpan(horizon - (cellH - camHeight) * projDiv / cd, cellH, MAX_DEPTH);
                break;
            }
            bool hitVertical;
            if (sideX < sideY) {
                mapX += stepX;
                sideX += dDx;
                hitVertical = true;
            } else {
                mapY += stepY;
                sideY += dDy;
                hitVertical = false;
            }
            distance = nextDist;
            const float correctedDist = std::max(0.05f, distance * cosCorrection);
            const float invDist = projDiv / correctedDist;

            floorSpan(horizon - (cellH - camHeight) * invDist, cellH, distance);

            const bool outside = mapX < 0 || mapY < 0 || mapY >= mapH ||
                                 mapX >= static_cast<int>(map[mapY].size());
            const bool isWall = outside || walls.isSolidAt(mapX, mapY);
            const float worldH = isWall ? 99.f : world.tileHeight(mapX, mapY) * stairSize;
            float y = horizon - (worldH - camHeight) * invDist;
            float lintelLimit = 0.f;
            const bool lintel = !isWall && walls.openDoorLintel(mapX, mapY, lintelLimit);

            if (isWall || lintel) {
                if (isWall)
                    _depth[i] = distance;
                const float yWallTop = isWall ? y : horizon - (99.f - camHeight) * invDist;
                float wallBaseY = horizon - ((lintel ? lintelLimit : 0.f) - camHeight) * invDist;
                if (wallBaseY > topDrawn)
                    wallBaseY = topDrawn;
                float wallTopY = std::max(minY, yWallTop);
                if (wallBaseY > wallTopY) {
                    if (lintel) {
                        ColumnLintels& cl = _lintels[i];
                        if (cl.n < 4) {
                            cl.dist[cl.n] = distance;
                            cl.bottomY[cl.n] = wallBaseY;
                            cl.n++;
                        }
                    }
                    int shade =
                        static_cast<int>(255 - std::min(255.f, distance * invMaxDepth * 255.f));
                    const sf::Color col(shade, shade, shade);
                    WallFrame f, ov;
                    float ovZ = 0.f;
                    const Wall* wt = walls.frameAt(mapX, mapY, f, ov, ovZ);
                    if (!wt || !f.tex) {
                        out.push_back({screenX, wallTopY, wallBaseY - wallTopY, col});
                    } else {
                        float hitU;
                        if (hitVertical) {
                            const float hy = playerY + rayDirY * distance;
                            hitU = hy - std::floor(hy);
                            if (rayDirX > 0.f)
                                hitU = 1.f - hitU;
                        } else {
                            const float hx = playerX + rayDirX * distance;
                            hitU = hx - std::floor(hx);
                            if (rayDirY < 0.f)
                                hitU = 1.f - hitU;
                        }
                        const float zLow =
                            std::max(0.f, camHeight + (horizon - wallBaseY) / invDist);
                        const float zHigh = camHeight + (horizon - wallTopY) / invDist;
                        auto emitRange = [&](const WallFrame& fr, bool overlay, float za, float zb,
                                             float zOrigin, float H) {
                            if (!fr.tex || fr.rect.size.x <= 0 || fr.rect.size.y <= 0 || zb <= za)
                                return;
                            const int rw = fr.rect.size.x, rh = fr.rect.size.y;
                            const float texU = static_cast<float>(
                                fr.rect.position.x +
                                std::clamp(static_cast<int>(hitU * rw), 0, rw - 1));
                            float z = za;
                            for (int guard = 0; z < zb - 0.001f && guard < 64; guard++) {
                                const float k = std::floor((z - zOrigin) / H);
                                float zNext = std::min(zb, zOrigin + (k + 1.f) * H);
                                if (zNext <= z)
                                    zNext = zb;
                                const float yBottom = horizon - (z - camHeight) * invDist;
                                const float yTop = horizon - (zNext - camHeight) * invDist;
                                RaySlice s;
                                s.x = screenX;
                                s.yTop = yTop;
                                s.height = yBottom - yTop;
                                s.color = col;
                                s.tex = fr.tex;
                                s.overlay = overlay;
                                s.u = texU;
                                s.v0 =
                                    fr.rect.position.y + (1.f - (zNext - zOrigin - k * H) / H) * rh;
                                s.v1 = fr.rect.position.y + (1.f - (z - zOrigin - k * H) / H) * rh;
                                out.push_back(s);
                                z = zNext;
                            }
                        };
                        auto repeatHeight = [&](const Wall* w, const WallFrame& fr) {
                            return w->getTexWorldHeight() > 0.f
                                       ? w->getTexWorldHeight()
                                       : tileUnits * static_cast<float>(fr.rect.size.y) /
                                             static_cast<float>(fr.rect.size.x);
                        };
                        const float limit = wt->getHeight() > 0.f ? wt->getHeight() : zHigh;
                        emitRange(f, false, zLow, std::min(zHigh, limit), 0.f, repeatHeight(wt, f));
                        if (zHigh > limit) {
                            const Wall* fw = walls.fillerType();
                            if (fw && fw != wt) {
                                const WallFrame ff = fw->baseFrame();
                                if (ff.tex)
                                    emitRange(ff, false, std::max(zLow, limit), zHigh, 0.f,
                                              repeatHeight(fw, ff));
                            }
                        }
                        if (ov.tex) {
                            const float Ho = tileUnits * static_cast<float>(ov.rect.size.y) /
                                             static_cast<float>(ov.rect.size.x);
                            const float zc = ovZ - Ho * 0.5f;
                            emitRange(ov, true, std::max(zLow, zc),
                                      std::min(std::min(zHigh, limit), zc + Ho), zc, Ho);
                        }
                    }
                }
                if (isWall)
                    break;
                minY = std::max(minY, horizon - (lintelLimit - camHeight) * invDist);
            }

            if (worldH > cellH)
                flatSpan(y, distance);
            cellH = worldH;
        }
    }
}

void Raycaster::render(sf::RenderWindow& window, mapContent& currentLevel, const Camera& cam,
                       const LevelWorld& world, const WallManager& walls) {
    const std::vector<std::string>& map = currentLevel._mapArray;
    if (map.empty())
        return;
    const sf::Vector2u winSize = window.getSize();
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    const float camHeight = world.eyeHeight(cam.posX, cam.posY) - cam.eyeDrop;
    const int numRays = std::max(1, static_cast<int>(winSize.x) / RAY_COL_WIDTH);
    const float rayAngleStep = FOV / static_cast<float>(numRays);
    const float startAngle = cam.angle - FOV / 2.f;
    _floorActive = currentLevel.hasFloor();
    drawSky(window, winSize, currentLevel, cam, startAngle);
    if (_floorActive)
        prepareFloor(winSize);
    rebuildTables(numRays, rayAngleStep);
    _depth.assign(numRays, MAX_DEPTH);
    _lintels.assign(numRays, ColumnLintels{});

    _fp.level = &currentLevel;
    _fp.cam = &cam;
    _fp.world = &world;
    _fp.walls = &walls;
    _fp.winSize = winSize;
    _fp.camHeight = camHeight;
    _fp.projScale = PROJ_SCALE;
    _fp.startAngle = startAngle;
    _fp.rayAngleStep = rayAngleStep;
    _fp.camCos = std::cos(cam.angle);
    _fp.camSin = std::sin(cam.angle);
    _fp.startMapX = static_cast<int>(std::floor(cam.x));
    _fp.startMapY = static_cast<int>(std::floor(cam.y));
    _fp.startCellH = 0.f;
    if (_fp.startMapY >= 0 && _fp.startMapY < static_cast<int>(map.size()) &&
        _fp.startMapX >= 0 && _fp.startMapX < static_cast<int>(map[_fp.startMapY].size()))
        _fp.startCellH =
            world.tileHeight(_fp.startMapX, _fp.startMapY) * currentLevel._stairSize;

    ensurePool();
    runParallel(numRays);

    if (_floorActive)
        presentFloor(window, winSize);

    _quads.clear();
    for (auto& p : _textured)
        p.second.clear();
    for (auto& p : _overlays)
        p.second.clear();

    const float w = static_cast<float>(RAY_COL_WIDTH);
    auto emit = [&](sf::VertexArray& va, const RaySlice& s) {
        const float x0 = s.x, x1 = s.x + w;
        const float y0 = s.yTop, y1 = s.yTop + s.height;
        const float u0 = s.u, u1 = s.u + 1.f;
        sf::Vertex a{{x0, y0}, s.color, {u0, s.v0}};
        sf::Vertex b{{x1, y0}, s.color, {u1, s.v0}};
        sf::Vertex c{{x1, y1}, s.color, {u1, s.v1}};
        sf::Vertex d{{x0, y1}, s.color, {u0, s.v1}};
        va.append(a);
        va.append(b);
        va.append(c);
        va.append(c);
        va.append(d);
        va.append(a);
    };
    for (const auto& buf : _buffers) {
        for (const auto& s : buf) {
            if (!s.tex) {
                emit(_quads, s);
                continue;
            }
            auto& list = s.overlay ? _overlays : _textured;
            auto it = std::find_if(list.begin(), list.end(),
                                   [&](const auto& p) { return p.first == s.tex; });
            if (it == list.end()) {
                list.emplace_back(s.tex, sf::VertexArray(sf::PrimitiveType::Triangles));
                it = list.end() - 1;
            }
            emit(it->second, s);
        }
    }
    if (_quads.getVertexCount() > 0)
        window.draw(_quads);
    for (auto* list : {&_textured, &_overlays}) {
        for (auto& [tex, va] : *list) {
            if (va.getVertexCount() == 0)
                continue;
            sf::RenderStates states;
            states.texture = tex;
            window.draw(va, states);
        }
    }
}

float Raycaster::lintelClipY(int col, float dist) const {
    float clip = -1e9f;
    if (col < 0 || col >= static_cast<int>(_lintels.size()))
        return clip;
    const ColumnLintels& l = _lintels[col];
    for (int k = 0; k < l.n; k++) {
        if (dist > l.dist[k])
            clip = std::max(clip, l.bottomY[k]);
    }
    return clip;
}
