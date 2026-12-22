#include "WallManager.hpp"
#include "../RenderConfig.hpp"
#include <algorithm>
#include <cmath>

using namespace rc;

namespace {
constexpr float RAY_STEP = 0.02f;
bool isWallChar(char c) {
    return c == 'W';
}
} // namespace

void WallManager::loadType(const std::vector<std::string>& content, bool isDebug) {
    _types.push_back(std::make_unique<Wall>(content, isDebug));
    _fillType = findType('W');
}

bool WallManager::fitsUnderLintel(int x, int y, float height) const {
    float limit = 0.f;
    if (!openDoorLintel(x, y, limit))
        return true;
    return height / 1.5 <= limit;
}

Wall* WallManager::findType(char c) const {
    if (c == '\0')
        return nullptr;
    for (const auto& w : _types) {
        if (w->getChar() == c)
            return w.get();
    }
    return nullptr;
}

Wall* WallManager::findDefaultType() const {
    for (const auto& w : _types) {
        if (w->isDefault())
            return w.get();
    }
    return _fillType ? _fillType : findType('W');
}

const Wall* WallManager::frameAt(int x, int y, WallFrame& base, WallFrame& overlay,
                                 float& overlayZ) const {
    overlay = {};
    overlayZ = 0.f;
    const WallInstance* wp = instAt(x, y);
    if (!wp || !wp->type)
        return nullptr;
    const WallInstance& w = *wp;
    const Wall* t = w.type;
    base = t->baseFrame();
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

bool WallManager::openDoorLintel(int x, int y, float& limit) const {
    const WallInstance* wp = instAt(x, y);
    if (!wp || !wp->type)
        return false;
    const WallInstance& w = *wp;
    const bool openDoor = w.type->isDoor() && w.state == WallState::Open;
    const bool destroyed = w.state == WallState::Destroyed;
    if (!openDoor && !destroyed)
        return false;
    if (w.type->getHeight() <= 0.f)
        return false;
    limit = w.type->getHeight();
    return true;
}

void WallManager::spawn(const std::vector<std::string>& mapArray) {
    _map = &mapArray;
    _inst.clear();
    _fillType = findType('W');

    _gh = static_cast<int>(mapArray.size());
    _gw = 0;
    for (const auto& row : mapArray)
        _gw = std::max(_gw, static_cast<int>(row.size()));
    _grid.assign(static_cast<size_t>(_gw) * static_cast<size_t>(_gh), CellCache{});

    for (size_t y = 0; y < mapArray.size(); y++) {
        for (size_t x = 0; x < mapArray[y].size(); x++) {
            CellCache& cell = _grid[y * static_cast<size_t>(_gw) + x];
            const char c = mapArray[y][x];
            Wall* t = findType(c);
            if (!t) {
                cell.kind = isWallChar(c) ? CellKind::PlainSolid : CellKind::Empty;
                continue;
            }
            WallInstance w;
            w.type = t;
            w.hp = t->getHp();
            WallInstance& ref = (_inst[tileKey(static_cast<int>(x), static_cast<int>(y))] = w);
            cell.inst = &ref;
            cell.kind = CellKind::Wall;
        }
    }
    setVolume(_volume);
}

void WallManager::setVolume(int vol) {
    _volume = std::clamp(vol, 0, 100);
    const float v = static_cast<float>(_volume);
    for (auto& w : _types)
        w->setVolume(v);
}

void WallManager::update(float dt) {
    for (auto& [key, w] : _inst) {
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

bool WallManager::castToSolid(const Camera& cam, float maxDist, int& tx, int& ty,
                              float& dist) const {
    const float dx = std::cos(cam.angle), dy = std::sin(cam.angle);
    for (float d = RAY_STEP; d <= maxDist; d += RAY_STEP) {
        const int x = static_cast<int>(std::floor(cam.x + dx * d));
        const int y = static_cast<int>(std::floor(cam.y + dy * d));
        if (isSolidAt(x, y)) {
            tx = x;
            ty = y;
            dist = d;
            return true;
        }
    }
    return false;
}

bool WallManager::findTargetDoor(const Camera& cam, float maxDist, int& tx, int& ty) const {
    if (!_map)
        return false;
    const auto& map = *_map;
    const float dx = std::cos(cam.angle), dy = std::sin(cam.angle);
    for (float d = RAY_STEP; d <= maxDist; d += RAY_STEP) {
        const int x = static_cast<int>(std::floor(cam.x + dx * d));
        const int y = static_cast<int>(std::floor(cam.y + dy * d));
        if (y < 0 || y >= static_cast<int>(map.size()) || x < 0 ||
            x >= static_cast<int>(map[y].size()))
            return false;
        const WallInstance* wi = instAt(x, y);
        if (wi && wi->type && wi->type->isDoor()) {
            tx = x;
            ty = y;
            return true;
        }
        if (isSolidAt(x, y))
            return false;
    }
    return false;
}

void WallManager::use(const Camera& cam, float reach) {
    int tx = 0, ty = 0;
    if (!findTargetDoor(cam, reach, tx, ty))
        return;
    WallInstance* wp = instAt(tx, ty);
    if (!wp)
        return;
    WallInstance& w = *wp;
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

void WallManager::shoot(float damage, float enemyDist, const Camera& cam, float camHeight,
                        float projScale) {
    int tx = 0, ty = 0;
    float d = 0.f;
    if (!castToSolid(cam, MAX_DEPTH, tx, ty, d))
        return;
    if (enemyDist >= 0.f && enemyDist <= d)
        return;
    WallInstance* wp = instAt(tx, ty);
    if (!wp)
        return;
    WallInstance& w = *wp;
    if (!w.type->isDestructible())
        return;
    if (w.state != WallState::Closed && w.state != WallState::Hit)
        return;
    w.hp -= static_cast<int>(damage);
    w.timer = 0.f;
    const float invDist = projScale / (std::max(0.05f, d) * 100.f);
    w.hitZ = camHeight + cam.pitch / invDist;
    if (w.hp <= 0) {
        w.state = WallState::Breaking;
        w.type->playBreak();
    } else {
        w.state = WallState::Hit;
        w.type->playHit();
    }
}
