#pragma once

#include "../Enemies/EnemyManager.hpp"
#include <random>
#include <string>
#include <vector>

struct ArenaConfig {
    int baseEnemies = 6;
    int enemiesPerWave = 3;
    int alivePerSpawn = 2;
    int maxAliveCap = 50;
    float spawnDelay = 1.5f;
    float breakTime = 5.f;
    float minPlayerDist = 4.f;
};

class ArenaDirector {
  public:
    void reset(const std::vector<std::string>& map, const ArenaConfig& cfg = {});
    bool update(float dt, EnemyManager& enemies, float px, float py);

    int wave() const {
        return _wave;
    }
    bool hasSpawns() const {
        return !_spawns.empty();
    }

  private:
    struct Point {
        float x, y;
    };
    int maxAlive() const;
    bool trySpawn(EnemyManager& enemies, float px, float py);

    ArenaConfig _cfg;
    std::vector<Point> _spawns;
    std::mt19937 _rng{std::random_device{}()};
    int _wave = 0;
    int _toSpawn = 0;
    float _timer = 0.f;
    bool _inBreak = true;
};
