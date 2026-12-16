#pragma once

#include "../Common.hpp"
#include "../Walls/WallManager.hpp"

// Requêtes sur la géométrie du niveau (hauteurs, collisions, ligne de vue)
class LevelWorld {
  public:
    explicit LevelWorld(const WallManager& walls) : _walls(walls) {
    }

    void setLevel(const mapContent& level);
    const mapContent& level() const;

    int tileHeight(int mapX, int mapY) const;
    bool canWalkTo(float x, float y, int playerHeight) const;
    bool canPassUnder(float x, float y, float eyeHeight) const;
    bool isWalkable(float x, float y) const;
    bool hasLineOfSight(float x0, float y0, float x1, float y1) const;
    float leanOffset(float px, float py, float angle, float want) const;
    float eyeHeight(float px, float py) const;

  private:
    const WallManager& _walls;
    const mapContent* _level = nullptr;
};
