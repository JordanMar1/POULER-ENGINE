#include "ArenaDirector.hpp"
#include <algorithm>
#include <cmath>

void ArenaDirector::reset(const std::vector<std::string>& map, const ArenaConfig& cfg) {
    _cfg = cfg;
    _spawns.clear();
    for (std::size_t y = 0; y < map.size(); y++) {
        for (std::size_t x = 0; x < map[y].size(); x++) {
            if (map[y][x] == 'A')
                _spawns.push_back({x + 0.5f, y + 0.5f});
        }
    }
    _wave = 0;
    _toSpawn = 0;
    _timer = 3.f;
    _inBreak = true;
}

int ArenaDirector::maxAlive() const {
    const int fromMap = static_cast<int>(_spawns.size()) * _cfg.alivePerSpawn;
    return std::min(_cfg.maxAliveCap, fromMap + _wave - 1);
}

bool ArenaDirector::update(float dt, EnemyManager& enemies, float px, float py) {
    if (_spawns.empty() || enemies.typeCount() == 0) {
        return false;
    }
    enemies.removeDead();
    _timer -= dt;

    if (_inBreak) {
        if (_timer > 0.f)
            return false;
        _inBreak = false;
        _wave++;
        _toSpawn = _cfg.baseEnemies + _cfg.enemiesPerWave * (_wave - 1);
        _timer = 0.f;
        return true;
    }
    if (_toSpawn == 0) {
        if (enemies.aliveCount() == 0) {
            _inBreak = true;
            _timer = _cfg.breakTime;
        }
        return false;
    }
    if (_timer <= 0.f && static_cast<int>(enemies.aliveCount()) < maxAlive() &&
        trySpawn(enemies, px, py)) {
        _toSpawn--;
        _timer = _cfg.spawnDelay;
    }
    return false;
}

bool ArenaDirector::trySpawn(EnemyManager& enemies, float px, float py) {
    std::vector<Point> free;
    for (const Point& p : _spawns) {
        if (std::hypot(p.x - px, p.y - py) >= _cfg.minPlayerDist && !enemies.isOccupied(p.x, p.y))
            free.push_back(p);
    }
    if (free.empty())
        return false;
    std::uniform_int_distribution<std::size_t> point(0, free.size() - 1);
    std::uniform_int_distribution<std::size_t> type(0, enemies.typeCount() - 1);
    const Point& p = free[point(_rng)];
    enemies.spawnAt(type(_rng), p.x, p.y);
    return true;
}
