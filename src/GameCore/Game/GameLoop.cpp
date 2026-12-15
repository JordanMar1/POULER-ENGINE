#include "../GameCore.hpp"
#include <string>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/VertexArray.hpp>

void GameCore::drawSky(sf::RenderWindow& window, sf::Vector2u winSize, const mapContent& lvl,
                       float playerAngle, float startAngle) {
    const TexEntry* e = lvl.findSkybox(static_cast<int>(_player->getPosY()));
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
    spr.setPosition({0.f, -maxPitch + _pitch});
    window.draw(spr);
}

void GameCore::prepareFloor(sf::Vector2u winSize) {
    _floorLw = std::max(1u, winSize.x / FLOOR_DIV);
    _floorLh = std::max(1u, winSize.y / FLOOR_DIV);
    if (_floorTex.getSize() != sf::Vector2u(_floorLw, _floorLh)) {
        if (!_floorTex.resize({_floorLw, _floorLh}))
            return;
    }
    _floorPixels.assign(static_cast<size_t>(_floorLw) * _floorLh * 4, 0);
}

void GameCore::presentFloor(sf::RenderWindow& window, sf::Vector2u winSize) {
    _floorTex.update(_floorPixels.data());
    sf::Sprite spr(_floorTex);
    spr.setScale(
        {static_cast<float>(winSize.x) / _floorLw, static_cast<float>(winSize.y) / _floorLh});
    window.draw(spr);
}

void GameCore::tryTeleport() {
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    int tx = static_cast<int>(_player->posX);
    int ty = static_cast<int>(_player->posY);
    if (ty < 0 || ty >= static_cast<int>(map.size()) || tx < 0 ||
        tx >= static_cast<int>(map[ty].size()))
        return;
    char c = map[ty][tx];
    if (!isTeleportChar(c)) {
        _onTeleporter = false;
        return;
    }
    if (_onTeleporter)
        return;
    for (int y = 0; y < static_cast<int>(map.size()); y++) {
        for (int x = 0; x < static_cast<int>(map[y].size()); x++) {
            if ((x == tx && y == ty) || map[y][x] != c)
                continue;
            _player->posX = x + 0.5f;
            _player->posY = y + 0.5f;
            _onTeleporter = true;
            return;
        }
    }
}

int GameCore::getTileHeight(int mapX, int mapY) const {
    const auto& currentLevel = _map->getMap(_choosedLevel);
    const auto& map = currentLevel._mapArray;
    const auto& heatmap = currentLevel._Heatmap;
    if (mapY < 0 || mapY >= static_cast<int>(map.size()) || mapX < 0 ||
        mapX >= static_cast<int>(map[mapY].size()))
        return 99;
    if (isSolidAt(mapX, mapY))
        return 99;
    if (mapY < static_cast<int>(heatmap.size()) && mapX < static_cast<int>(heatmap[mapY].size())) {
        return heatmap[mapY][mapX];
    }
    return 0;
}

bool GameCore::canWalkTo(float x, float y, int playerHeight) const {
    int targetHeight = getTileHeight(static_cast<int>(x), static_cast<int>(y));
    return targetHeight <= playerHeight + _map->getMap(_choosedLevel)._maxStepUp;
}

void GameCore::computeColumnRange(int startCol, int endCol, int colWidth, float startAngle,
                                  float rayAngleStep, float playerX, float playerY,
                                  float playerAngle, float camHeight, float projScale,
                                  const std::vector<std::string>& map, sf::Vector2u winSize,
                                  std::vector<RaySlice>& out) {
    const float HORIZON = static_cast<float>(winSize.y) / 2.f;
    const int mapH = static_cast<int>(map.size());
    const mapContent& lvlRef = _map->getMap(_choosedLevel);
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
            HORIZON + _pitch + (screenX + colWidth * 0.5f - winSize.x * 0.5f) * _rollSlope;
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
                           mapX >= static_cast<int>(map[mapY].size()) || isSolidAt(mapX, mapY));
            float worldH = isWall ? 99.f : getTileHeight(mapX, mapY) * stairSize;
            float y = horizon - (worldH - camHeight) * invDist;
            bool lintel = false;
            float lintelLimit = 0.f;
            if (!isWall) {
                const int pmx = static_cast<int>(std::floor(playerX + rayDirX * prevDistance));
                const int pmy = static_cast<int>(std::floor(playerY + rayDirY * prevDistance));
                if (pmx != mapX || pmy != mapY) {
                    auto wi = _wallInst.find(tileKey(mapX, mapY));
                    if (wi != _wallInst.end() && wi->second.type && wi->second.type->isDoor() &&
                        wi->second.state == WallState::Open && wi->second.type->getHeight() > 0.f) {
                        lintel = true;
                        lintelLimit = wi->second.type->getHeight();
                    }
                }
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
                    int shade =
                        static_cast<int>(255 - std::min(255.f, distance / MAX_DEPTH * 255.f));
                    const sf::Color col(shade, shade, shade);
                    WallFrame f, ov;
                    float ovZ = 0.f;
                    const Wall* wt = wallFrameAt(mapX, mapY, f, ov, ovZ);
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
                            const Wall* fw = findWallType('W');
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

void GameCore::drawRaycast() {
    auto& currentLevel = _map->getMap(_choosedLevel);
    const std::vector<std::string>& map = currentLevel._mapArray;
    if (map.empty())
        return;
    sf::RenderWindow& window = _window->getWindow();
    sf::Vector2u winSize = window.getSize();
    float playerX = _player->getPosX();
    float playerY = _player->getPosY();
    float playerAngle = _player->getAngle();
    _camX = playerX - std::sin(playerAngle) * _leanOffset;
    _camY = playerY + std::cos(playerAngle) * _leanOffset;
    const float EYE_OFFSET = currentLevel._stairSize * currentLevel._maxStepUp + 1.f;
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    int playerTileHeight = getTileHeight(static_cast<int>(playerX), static_cast<int>(playerY));
    float camHeight = playerTileHeight * currentLevel._stairSize + EYE_OFFSET;
    int numRays = std::max(1, static_cast<int>(winSize.x) / RAY_COL_WIDTH);
    float rayAngleStep = FOV / static_cast<float>(numRays);
    float startAngle = playerAngle - FOV / 2.f;
    _floorActive = currentLevel.hasFloor();
    drawSky(window, winSize, currentLevel, playerAngle, startAngle);
    if (_floorActive)
        prepareFloor(winSize);
    _depth.assign(numRays, MAX_DEPTH);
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
        threads.emplace_back(&GameCore::computeColumnRange, this, startCol, endCol, RAY_COL_WIDTH,
                             startAngle, rayAngleStep, _camX, _camY, playerAngle, camHeight,
                             PROJ_SCALE, std::cref(map), winSize, std::ref(_buffers[t]));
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

float GameCore::computeLeanOffset(float px, float py, float angle, float want) const {
    if (std::fabs(want) < 0.001f)
        return 0.f;
    const float sign = want < 0.f ? -1.f : 1.f;
    const float maxD = std::fabs(want);
    const float margin = 0.12f;
    const float step = 0.02f;
    const float rightX = -std::sin(angle);
    const float rightY = std::cos(angle);
    int pH = getTileHeight(static_cast<int>(px), static_cast<int>(py));
    float d = 0.f;
    while (d < maxD) {
        float next = std::min(maxD, d + step);
        float x = px + rightX * sign * (next + margin);
        float y = py + rightY * sign * (next + margin);
        if (!canWalkTo(x, y, pH))
            break;
        d = next;
    }
    return sign * d;
}

bool GameCore::isWalkable(float x, float y) {
    return !isSolidAt(static_cast<int>(x), static_cast<int>(y));
}
void GameCore::switchWeapon(int dir) {
    int n = (int)_selectedWeapons.size();
    if (n <= 1)
        return;
    Weapon* cur = getEquippedWeapon();
    if (cur && cur->getState() != WeaponState::Idle)
        return;
    _equippedSlot = ((_equippedSlot + dir) % n + n) % n;
}

void GameCore::checkGameEvents(bool isDebug) {
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (event->is<sf::Event::Resized>())
            applyPixelView();
        if (event->is<sf::Event::FocusGained>())
            sf::Mouse::setPosition({(int)_window->getWindow().getSize().x / 2,
                                    (int)_window->getWindow().getSize().y / 2},
                                   _window->getWindow());
        Weapon* w = getEquippedWeapon();
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape)
                _state = GameState::LevelChoice;
            if (w) {
                if (key->code == _binds.getKey("checkAmmo")) {
                    w->check();
                    _hud.triggerCheck();
                }
                if (key->code == _binds.getKey("reload"))
                    w->reload();
            }
            if (key->code == _binds.getKey("nextWeapon"))
                switchWeapon(+1);
            if (key->code == _binds.getKey("prevWeapon"))
                switchWeapon(-1);
            if (key->code == _binds.getKey("use"))
                useWall();
        }

        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            if (wheel->wheel == _binds.getMouseWheel("fastWeapon")) {
                if (wheel->delta > 0.f)
                    switchWeapon(-1);
                else if (wheel->delta < 0.f)
                    switchWeapon(+1);
            }
        }
    }
}

sf::Vector2f GameCore::consumeMouseDelta() {
    sf::RenderWindow& win = _window->getWindow();
    if (!win.hasFocus())
        return {0.f, 0.f};

    sf::Vector2i center(static_cast<int>(win.getSize().x / 2),
                        static_cast<int>(win.getSize().y / 2));
    sf::Vector2i pos = sf::Mouse::getPosition(win);
    sf::Vector2f d(static_cast<float>(pos.x - center.x), static_cast<float>(pos.y - center.y));
    sf::Mouse::setPosition(center, win);
    return d;
}

void GameCore::updatePlayer(float dt) {
    const float walkSpeed = 3.f;
    const float sprintMult = 1.6f;
    const float rotSpeed = 2.5f;
    const float BASE_SENS = 0.0005f; // sensitivity in radiants
    sf::Vector2f d = consumeMouseDelta();
    auto down = [&](const char* id) { return sf::Keyboard::isKeyPressed(_binds.getKey(id)); };
    float moveSpeed = walkSpeed * (down("sprint") ? sprintMult : 1.f);
    float angle = _player->getAngle();
    float posX = _player->getPosX();
    float posY = _player->getPosY();
    int playerHeight = getTileHeight(static_cast<int>(posX), static_cast<int>(posY));
    angle += d.x * static_cast<float>(_binds.getHSens()) * BASE_SENS;
    const float pxPerRad = static_cast<float>(_window->getWindow().getSize().x) / FOV;
    _pitch -= d.y * static_cast<float>(_binds.getVSens()) * BASE_SENS * pxPerRad;
    const float maxPitch = _window->getWindow().getSize().y * 0.4f;
    _pitch = std::clamp(_pitch, -maxPitch, maxPitch);
    float dirX = std::cos(angle);
    float dirY = std::sin(angle);
    float newX = posX;
    float newY = posY;

    if (down("forward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        newX += dirX * moveSpeed * dt;
        newY += dirY * moveSpeed * dt;
    }
    if (down("backward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        newX -= dirX * moveSpeed * dt;
        newY -= dirY * moveSpeed * dt;
    }
    if (down("left")) {
        newX += dirY * moveSpeed * dt;
        newY -= dirX * moveSpeed * dt;
    }
    if (down("right")) {
        newX -= dirY * moveSpeed * dt;
        newY += dirX * moveSpeed * dt;
    }
    if (canWalkTo(newX, posY, playerHeight))
        posX = newX;
    if (canWalkTo(posX, newY, playerHeight))
        posY = newY;
    _player->angle = angle;
    _player->posX = posX;
    _player->posY = posY;
    const float leanSpeed = 8.f;
    const float maxLeanDist = 0.35f;
    const float maxRollRad = 0.14f;
    float leanTarget = 0.f;
    if (down("leanLeft"))
        leanTarget -= 1.f;
    if (down("leanRight"))
        leanTarget += 1.f;
    _lean += (leanTarget - _lean) * std::min(1.f, leanSpeed * dt);
    _leanOffset = computeLeanOffset(posX, posY, angle, _lean * maxLeanDist);
    _rollSlope = -(_leanOffset / maxLeanDist) * std::tan(maxRollRad);
    tryTeleport();
}

Weapon* GameCore::getEquippedWeapon() {
    if (_selectedWeapons.empty())
        return nullptr;
    if (_equippedSlot >= (int)_selectedWeapons.size())
        _equippedSlot = 0;
    return _weapons[_selectedWeapons[_equippedSlot]].get();
}

void GameCore::drawWeapon() {
    if (Weapon* w = getEquippedWeapon())
        w->draw(_window->getWindow());
}

void GameCore::setupPlayer() {
    int i = 0;
    int pos;

    _pitch = 0.f;
    _player->hp = _player->maxHp;
    _player->stamina = _player->maxStamina;
    for (const auto& weapon : _weapons) {
        weapon->resetAmmo();
        weapon->resetMag();
    }
    for (; i < _map->getMap(_choosedLevel)._mapArray.size(); i++) {
        pos = _map->getMap(_choosedLevel)._mapArray[i].find('S');
        if (pos != std::string::npos) {
            _player->posY = i;
            _player->posX = pos;
            return;
        }
    }
}

void GameCore::runGame(bool isDebug) {
    applyPixelView();
    _menu->stopMusic();
    _map->getMap(_choosedLevel).playMusic();
    _map->getMap(_choosedLevel).setMusicVol(_binds.getSettings().getMusicVolume());
    sf::Clock clock;
    spawnEnemies();
    spawnWalls();
    _lean = 0.f;
    _leanOffset = 0.f;
    _rollSlope = 0.f;
    _window->getWindow().setMouseCursorVisible(false);
    _window->getWindow().setMouseCursorGrabbed(true);
    sf::Mouse::setPosition(
        {(int)_window->getWindow().getSize().x / 2, (int)_window->getWindow().getSize().y / 2},
        _window->getWindow());
    setupPlayer();
    resetFps();
    while (_window->getWindow().isOpen() && _state == GameState::Playing) {
        float dt = clock.restart().asSeconds();
        updateFps();
        checkGameEvents(isDebug);
        updatePlayer(dt);
        updateEnemies(dt);
        updateWalls(dt);
        if (Weapon* w = getEquippedWeapon()) {
            int ammoBefore = w->getAmmo();
            if (sf::Keyboard::isKeyPressed(_binds.getKey("shoot")) ||
                sf::Mouse::isButtonPressed(_binds.getMouseButton("shootMouse")))
                w->shoot();
            if (w->getAmmo() < ammoBefore) {
                float enemyDist = shootEnemies(w->getDamage());
                shootWalls(w->getDamage(), enemyDist);
            }
            w->update(dt);
        }

        _window->getWindow().clear();
        drawRaycast();
        drawEnemies();
        drawWeapon();
        _hud.render(_window->getWindow(), buildHudStats(), dt);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(_smoothedFps));
        _window->getWindow().display();
        if (_player->hp <= 0) {
            _player->hp = _player->maxHp;
            _state = GameState::LevelChoice;
        }
    }
    _map->getMap(_choosedLevel).stopMusic();
    _window->getWindow().setMouseCursorVisible(true);
    _window->getWindow().setMouseCursorGrabbed(false);
}
