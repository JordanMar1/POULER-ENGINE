/*
** Wall logic of GameCore: loading, per-tile state, doors, destruction, sounds
*/

#include "../GameCore.hpp"
#include <algorithm>
#include <cmath>

namespace {
constexpr float USE_REACH = 1.5f; // opening distance (future update)
constexpr float RAY_STEP = 0.02f;
} // namespace

void GameCore::loadWallType(const std::vector<std::string>& content, bool isDebug) {
    _wallTypes.push_back(std::make_unique<Wall>(content, isDebug));
}

Wall* GameCore::findWallType(char c) const {
    if (c == '\0')
        return nullptr;
    for (const auto& w : _wallTypes) {
        if (w->getChar() == c)
            return w.get();
    }
    return nullptr;
}

Wall* GameCore::findDefaultWallType() const {
    for (const auto& w : _wallTypes) {
        if (w->isDefault())
            return w.get();
    }
    return findWallType('W');
}

// check if the wall has to block the player or not
bool GameCore::isSolidAt(int x, int y) const {
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    if (y < 0 || y >= static_cast<int>(map.size()) || x < 0 || x >= static_cast<int>(map[y].size()))
        return true;
    const char c = map[y][x];
    if (!isWallChar(c) && !findWallType(c))
        return false;
    auto it = _wallInst.find(tileKey(x, y));
    if (it == _wallInst.end())
        return true;
    return it->second.state != WallState::Open && it->second.state != WallState::Destroyed;
}

// displays walls and hit texture
const Wall* GameCore::wallFrameAt(int x, int y, WallFrame& base, WallFrame& overlay,
                                  float& overlayZ) const {
    overlay = {};
    overlayZ = 0.f;
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    if (y < 0 || y >= static_cast<int>(map.size()) || x < 0 || x >= static_cast<int>(map[y].size()))
        return nullptr;
    const Wall* t = findWallType(map[y][x]);
    if (!t)
        return nullptr;
    base = t->baseFrame();
    auto it = _wallInst.find(tileKey(x, y));
    if (it == _wallInst.end())
        return t;
    const WallInstance& w = it->second;
    overlayZ = w.hitZ;
    auto prog = [&](float duration) { return std::clamp(w.timer / duration, 0.f, 1.f); };
    switch (w.state) {
    case WallState::Opening:
        base = t->openFrame(prog(t->getOpenDuration()));
        break;
    case WallState::Closing:
        base = t->openFrame(1.f - prog(t->getOpenDuration()));
        break;
    case WallState::Hit:
        overlay = t->hitFrame(prog(t->getHitDuration()));
        break;
    case WallState::Breaking:
        overlay = t->hitFrame(prog(t->getBreakDuration()));
        break;
    default:
        break;
    }
    return t;
}

void GameCore::spawnWalls() {
    _wallInst.clear();
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            Wall* t = findWallType(map[y][x]);
            if (!t)
                continue;
            WallInstance w;
            w.type = t;
            w.hp = t->getHp();
            _wallInst[tileKey(static_cast<int>(x), static_cast<int>(y))] = w;
        }
    }
    setWallsVolume(_enemyVolume);
}

void GameCore::setWallsVolume(int vol) {
    const float v = static_cast<float>(std::clamp(vol, 0, 100));
    for (auto& w : _wallTypes)
        w->setVolume(v);
}

void GameCore::updateWalls(float dt) {
    for (auto& [key, w] : _wallInst) {
        switch (w.state) {
        case WallState::Opening:
            w.timer += dt;
            if (w.timer >= w.type->getOpenDuration()) {
                w.state = WallState::Open;
                w.timer = 0.f;
            }
            break;
        case WallState::Hit:
            w.timer += dt;
            if (w.timer >= w.type->getHitDuration()) {
                w.state = WallState::Closed;
                w.timer = 0.f;
            }
            break;
        case WallState::Breaking:
            w.timer += dt;
            if (w.timer >= w.type->getBreakDuration()) {
                w.state = WallState::Destroyed;
                w.timer = 0.f;
            }
            break;
        case WallState::Closing:
            w.timer += dt;
            if (w.timer >= w.type->getOpenDuration()) {
                w.state = WallState::Closed;
                w.timer = 0.f;
            }
            break;
        default:
            break;
        }
    }
}

// finds the first solid wall in the camera's axe
bool GameCore::castToSolid(float maxDist, int& tx, int& ty, float& dist) const {
    const float a = _player->getAngle();
    const float dx = std::cos(a), dy = std::sin(a);
    for (float d = RAY_STEP; d <= maxDist; d += RAY_STEP) {
        const int x = static_cast<int>(std::floor(_camX + dx * d));
        const int y = static_cast<int>(std::floor(_camY + dy * d));
        if (isSolidAt(x, y)) {
            tx = x;
            ty = y;
            dist = d;
            return true;
        }
    }
    return false;
}

// find the nearest door to open it
bool GameCore::findTargetDoor(float maxDist, int& tx, int& ty) const {
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    const float a = _player->getAngle();
    const float dx = std::cos(a), dy = std::sin(a);
    for (float d = RAY_STEP; d <= maxDist; d += RAY_STEP) {
        const int x = static_cast<int>(std::floor(_camX + dx * d));
        const int y = static_cast<int>(std::floor(_camY + dy * d));
        if (y < 0 || y >= static_cast<int>(map.size()) || x < 0 ||
            x >= static_cast<int>(map[y].size()))
            return false;
        auto it = _wallInst.find(tileKey(x, y));
        if (it != _wallInst.end() && it->second.type && it->second.type->isDoor()) {
            tx = x;
            ty = y;
            return true;
        }
        if (isSolidAt(x, y))
            return false;
    }
    return false;
}

void GameCore::useWall() {
    int tx = 0, ty = 0;
    if (!findTargetDoor(USE_REACH, tx, ty))
        return;
    auto it = _wallInst.find(tileKey(tx, ty));
    if (it == _wallInst.end())
        return;
    WallInstance& w = it->second;
    if (w.state == WallState::Closed) {
        w.state = WallState::Opening;
        w.timer = 0.f;
        w.type->playOpen();
    } else if (w.state == WallState::Open) {
        w.state = WallState::Closing;
        w.timer = 0.f;
        w.type->playOpen();
    }
}

void GameCore::shootWalls(float damage, float enemyDist) {
    int tx = 0, ty = 0;
    float d = 0.f;
    if (!castToSolid(MAX_DEPTH, tx, ty, d))
        return;
    if (enemyDist >= 0.f && enemyDist <= d)
        return;
    auto it = _wallInst.find(tileKey(tx, ty));
    if (it == _wallInst.end())
        return;
    WallInstance& w = it->second;
    if (!w.type->isDestructible())
        return;
    if (w.state != WallState::Closed && w.state != WallState::Hit)
        return;
    w.hp -= static_cast<int>(damage);
    w.timer = 0.f;
    const float projScale = static_cast<float>(_window->getWindow().getSize().y) * 6.f;
    const float invDist = projScale / (std::max(0.05f, d) * 100.f);
    w.hitZ = computeCamHeight() + _pitch / invDist;
    if (w.hp <= 0) {
        w.state = WallState::Breaking;
        w.type->playBreak();
    } else {
        w.state = WallState::Hit;
        w.type->playHit();
    }
}
