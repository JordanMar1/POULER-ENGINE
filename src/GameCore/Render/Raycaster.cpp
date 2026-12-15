#include "Raycaster.hpp"
#include "../RenderConfig.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <string>

using namespace rc;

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
    const float playerAngle = cam.angle;
    const float camHeight = fp.camHeight;
    const float projScale = fp.projScale;
    const float startAngle = fp.startAngle;
    const float rayAngleStep = fp.rayAngleStep;

    const float HORIZON = static_cast<float>(winSize.y) / 2.f;
    const int mapH = static_cast<int>(map.size());
    const float stairSize = lvlRef._stairSize;
    for (int i = startCol; i < endCol; i++) {
        float rayAngle = startAngle + i * rayAngleStep;
        float cosCorrection = std::cos(rayAngle - playerAngle);
        if (std::fabs(cosCorrection) < 0.0001f)
            cosCorrection = 0.0001f;
        float rayDirX = std::cos(rayAngle);
        float rayDirY = std::sin(rayAngle);
        float screenX = static_cast<float>(i * colWidth);
        const float horizon =
            HORIZON + cam.pitch + (screenX + colWidth * 0.5f - winSize.x * 0.5f) * cam.rollSlope;
        float topDrawn = static_cast<float>(winSize.y);
        float minY = 0.f;
        float distance = 0.f;
        bool stopped = false;
        while (!stopped && distance < MAX_DEPTH) {
            const float prevDistance = distance;
            distance += std::min(0.25f, 0.03f + distance * 0.01f);
            float sampleX = playerX + rayDirX * distance;
            float sampleY = playerY + rayDirY * distance;
            int mapX = static_cast<int>(sampleX);
            int mapY = static_cast<int>(sampleY);
            float correctedDist = std::max(0.05f, distance * cosCorrection);
            float invDist = projScale / (correctedDist * 100.f);
            bool isWall = (sampleX < 0.f || sampleY < 0.f || mapY >= mapH || mapX < 0 ||
                           mapX >= static_cast<int>(map[mapY].size()) ||
                           walls.isSolidAt(mapX, mapY));
            float worldH = isWall ? 99.f : world.tileHeight(mapX, mapY) * stairSize;
            float y = horizon - (worldH - camHeight) * invDist;
            bool lintel = false;
            float lintelLimit = 0.f;
            if (!isWall) {
                const int pmx = static_cast<int>(std::floor(playerX + rayDirX * prevDistance));
                const int pmy = static_cast<int>(std::floor(playerY + rayDirY * prevDistance));
                if (pmx != mapX || pmy != mapY)
                    lintel = walls.openDoorLintel(mapX, mapY, lintelLimit);
            }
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
                        static_cast<int>(255 - std::min(255.f, distance / MAX_DEPTH * 255.f));
                    const sf::Color col(shade, shade, shade);
                    WallFrame f, ov;
                    float ovZ = 0.f;
                    const Wall* wt = walls.frameAt(mapX, mapY, f, ov, ovZ);
                    if (!wt || !f.tex) {
                        out.push_back({screenX, wallTopY, wallBaseY - wallTopY, col});
                    } else {
                        float hitU = 0.f;
                        const int prevMapX =
                            static_cast<int>(std::floor(playerX + rayDirX * prevDistance));
                        if (prevMapX != mapX && std::fabs(rayDirX) > 1e-6f) {
                            float bx = rayDirX > 0.f ? static_cast<float>(mapX) : mapX + 1.f;
                            float hy = playerY + rayDirY * ((bx - playerX) / rayDirX);
                            hitU = hy - std::floor(hy);
                            if (rayDirX > 0.f)
                                hitU = 1.f - hitU;
                        } else if (std::fabs(rayDirY) > 1e-6f) {
                            float by = rayDirY > 0.f ? static_cast<float>(mapY) : mapY + 1.f;
                            float hx = playerX + rayDirX * ((by - playerY) / rayDirY);
                            hitU = hx - std::floor(hx);
                            if (rayDirY < 0.f)
                                hitU = 1.f - hitU;
                        }
                        const float tileUnits =
                            100.f * static_cast<float>(RAY_COUNT * colWidth) / (FOV * projScale);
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
                            const Wall* fw = walls.findType('W');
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
                    stopped = true;
                else
                    minY = std::max(minY, horizon - (lintelLimit - camHeight) * invDist);
            }
            if (!isWall) {
                y = std::max(y, minY);
            }
            if (!isWall && y < topDrawn) {
                if (y < 0.f)
                    y = 0.f;
                const float hd = camHeight - worldH;
                if (_floorActive && hd > 0.f) {
                    const int DIV = static_cast<int>(FLOOR_DIV);
                    int pxStart = std::max(0, (i * colWidth) / DIV - 1);
                    int pxEnd =
                        std::min(static_cast<int>(_floorLw) - 1, ((i + 1) * colWidth) / DIV + 1);
                    int pyStart = std::max(0, static_cast<int>(y) / DIV - 1);
                    int pyEnd = std::min(static_cast<int>(_floorLh) - 1,
                                         static_cast<int>(topDrawn) / DIV + 1);
                    for (int px = pxStart; px <= pxEnd; px++) {
                        float sx = px * DIV + DIV * 0.5f;
                        if (static_cast<int>(sx / colWidth) != i)
                            continue;
                        for (int py = pyStart; py <= pyEnd; py++) {
                            float sy = py * DIV + DIV * 0.5f;
                            if (sy < y || sy >= topDrawn)
                                continue;
                            float dy = sy - horizon;
                            if (dy < 1.f)
                                continue;
                            float dist = (hd * projScale / (100.f * dy)) / cosCorrection;
                            if (dist >= MAX_DEPTH)
                                continue;
                            std::uint8_t* o =
                                &_floorPixels[(static_cast<size_t>(py) * _floorLw + px) * 4];
                            if (dist < prevDistance) {
                                int g = static_cast<int>(
                                    200 - std::min(150.f, distance / MAX_DEPTH * 150.f));
                                o[0] = o[1] = o[2] = static_cast<std::uint8_t>(g);
                                o[3] = 255;
                                continue;
                            }
                            float wx = playerX + rayDirX * dist;
                            float wy = playerY + rayDirY * dist;
                            int fx = static_cast<int>(std::floor(wx));
                            int fy = static_cast<int>(std::floor(wy));
                            if (fy < 0 || fy >= mapH || fx < 0 ||
                                fx >= static_cast<int>(map[fy].size()))
                                continue;
                            std::uint8_t r = 90, g = 90, b = 90;
                            const TexEntry* e = lvlRef.findFloor(fy);
                            if (e && e->img && e->img->getPixelsPtr()) {
                                sf::Vector2u ts = e->img->getSize();
                                unsigned tx =
                                    std::min(ts.x - 1, static_cast<unsigned>((wx - fx) * ts.x));
                                unsigned ty =
                                    std::min(ts.y - 1, static_cast<unsigned>((wy - fy) * ts.y));
                                const std::uint8_t* p =
                                    e->img->getPixelsPtr() + (ty * ts.x + tx) * 4;
                                r = p[0];
                                g = p[1];
                                b = p[2];
                            }
                            float shade = 1.f - std::min(1.f, dist / MAX_DEPTH) * 0.75f;
                            o[0] = static_cast<std::uint8_t>(r * shade);
                            o[1] = static_cast<std::uint8_t>(g * shade);
                            o[2] = static_cast<std::uint8_t>(b * shade);
                            o[3] = 255;
                        }
                    }
                    topDrawn = y;
                    continue;
                }
                int shade = static_cast<int>(200 - std::min(150.f, distance / MAX_DEPTH * 150.f));
                out.push_back({screenX, y, topDrawn - y, sf::Color(shade, shade, shade)});
                topDrawn = y;
            }
        }
    }
}

void Raycaster::render(sf::RenderWindow& window, mapContent& currentLevel, const Camera& cam,
                       const LevelWorld& world, const WallManager& walls) {
    const std::vector<std::string>& map = currentLevel._mapArray;
    if (map.empty())
        return;
    sf::Vector2u winSize = window.getSize();
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    float camHeight = world.eyeHeight(cam.posX, cam.posY);
    int numRays = std::max(1, static_cast<int>(winSize.x) / RAY_COL_WIDTH);
    float rayAngleStep = FOV / static_cast<float>(numRays);
    float startAngle = cam.angle - FOV / 2.f;
    _floorActive = currentLevel.hasFloor();
    drawSky(window, winSize, currentLevel, cam, startAngle);
    if (_floorActive)
        prepareFloor(winSize);
    _depth.assign(numRays, MAX_DEPTH);
    _lintels.assign(numRays, ColumnLintels{});
    FrameParams fp;
    fp.level = &currentLevel;
    fp.cam = &cam;
    fp.world = &world;
    fp.walls = &walls;
    fp.winSize = winSize;
    fp.camHeight = camHeight;
    fp.projScale = PROJ_SCALE;
    fp.startAngle = startAngle;
    fp.rayAngleStep = rayAngleStep;

    unsigned int nThreads = std::max(1u, std::thread::hardware_concurrency());
    nThreads = std::min(nThreads, static_cast<unsigned int>(numRays));
    if (_buffers.size() != nThreads)
        _buffers.resize(nThreads);
    std::vector<std::thread> threads;
    threads.reserve(nThreads);
    int chunkSize = (numRays + nThreads - 1) / nThreads;
    for (unsigned int t = 0; t < nThreads; t++) {
        _buffers[t].clear();
        int startCol = static_cast<int>(t) * chunkSize;
        int endCol = std::min(numRays, startCol + chunkSize);
        if (startCol >= endCol)
            continue;
        threads.emplace_back(&Raycaster::computeColumnRange, this, std::cref(fp), startCol, endCol,
                             std::ref(_buffers[t]));
    }
    for (auto& th : threads)
        th.join();
    if (_floorActive)
        presentFloor(window, winSize);
    sf::VertexArray quads(sf::PrimitiveType::Triangles);
    std::vector<std::pair<const sf::Texture*, sf::VertexArray>> textured, overlays;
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
                emit(quads, s);
                continue;
            }
            auto& list = s.overlay ? overlays : textured;
            auto it = std::find_if(list.begin(), list.end(),
                                   [&](const auto& p) { return p.first == s.tex; });
            if (it == list.end()) {
                list.emplace_back(s.tex, sf::VertexArray(sf::PrimitiveType::Triangles));
                it = list.end() - 1;
            }
            emit(it->second, s);
        }
    }
    window.draw(quads);
    for (auto* list : {&textured, &overlays}) {
        for (auto& [tex, va] : *list) {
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
