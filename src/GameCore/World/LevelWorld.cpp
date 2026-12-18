#include "LevelWorld.hpp"

void LevelWorld::setLevel(const mapContent& level) {
    _level = &level;
}

const mapContent& LevelWorld::level() const {
    return *_level;
}

int LevelWorld::tileHeight(int mapX, int mapY) const {
    if (!_level)
        return 99;
    const auto& map = _level->_mapArray;
    const auto& heatmap = _level->_Heatmap;
    if (mapY < 0 || mapY >= static_cast<int>(map.size()) || mapX < 0 ||
        mapX >= static_cast<int>(map[mapY].size()))
        return 99;
    if (_walls.isSolidAt(mapX, mapY))
        return 99;
    if (mapY < static_cast<int>(heatmap.size()) && mapX < static_cast<int>(heatmap[mapY].size())) {
        return heatmap[mapY][mapX];
    }
    return 0;
}

bool LevelWorld::canWalkTo(float x, float y, int playerHeight, float bodyHeight) const {
    int targetHeight = tileHeight(static_cast<int>(x), static_cast<int>(y));
    if (targetHeight > playerHeight + _level->_maxStepUp)
        return false;
    const float eye = playerHeight * _level->_stairSize +
                      _level->_stairSize * _level->_maxStepUp + bodyHeight;
    return canPassUnder(x, y, eye);
}

bool LevelWorld::isWalkable(float x, float y) const {
    return !_walls.isSolidAt(static_cast<int>(x), static_cast<int>(y));
}

bool LevelWorld::hasLineOfSight(float x0, float y0, float x1, float y1) const {
    const auto& map = _level->_mapArray;
    float dx = x1 - x0, dy = y1 - y0;
    float len = std::sqrt(dx * dx + dy * dy);
    int steps = std::max(1, static_cast<int>(len / 0.05f));
    for (int i = 1; i < steps; i++) {
        int mx = static_cast<int>(x0 + dx * i / steps);
        int my = static_cast<int>(y0 + dy * i / steps);
        if (my < 0 || my >= static_cast<int>(map.size()) || mx < 0 ||
            mx >= static_cast<int>(map[my].size()) || _walls.isSolidAt(mx, my))
            return false;
    }
    return true;
}

bool LevelWorld::canPassUnder(float x, float y, float eyeHeight) const {
    constexpr float HEAD_MARGIN = 0.05f;
    float limit = 0.f;
    if (_walls.openDoorLintel(static_cast<int>(std::floor(x)), static_cast<int>(std::floor(y)),
                              limit))
        return eyeHeight < limit - HEAD_MARGIN;
    return true;
}

float LevelWorld::leanOffset(float px, float py, float angle, float want,
                             float bodyHeight) const {
    if (std::fabs(want) < 0.001f)
        return 0.f;
    const float sign = want < 0.f ? -1.f : 1.f;
    const float maxD = std::fabs(want);
    const float margin = 0.12f;
    const float step = 0.02f;
    const float rightX = -std::sin(angle);
    const float rightY = std::cos(angle);
    int pH = tileHeight(static_cast<int>(px), static_cast<int>(py));
    const float eye = eyeHeight(px, py, bodyHeight);
    float d = 0.f;
    while (d < maxD) {
        float next = std::min(maxD, d + step);
        float x = px + rightX * sign * (next + margin);
        float y = py + rightY * sign * (next + margin);
        if (!canWalkTo(x, y, pH, bodyHeight) || !canPassUnder(x, y, eye))
            break;
        d = next;
    }
    return sign * d;
}

float LevelWorld::eyeHeight(float px, float py, float bodyHeight) const {
    const float eyeOffset = _level->_stairSize * _level->_maxStepUp + bodyHeight;
    int h = tileHeight(static_cast<int>(px), static_cast<int>(py));
    return h * _level->_stairSize + eyeOffset;
}
