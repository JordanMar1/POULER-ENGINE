#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"
#include "../World/LevelWorld.hpp"
#include "../Render/Raycaster.hpp"

class EnemyManager {
  public:
    void loadType(const std::vector<std::string>& content, bool isDebug);
    void spawn(const std::vector<std::string>& mapArray);
    void update(float dt, Player& player, const LevelWorld& world, const WallManager& walls);
    float shoot(float damage, const Camera& cam, const LevelWorld& world, sf::Vector2u winSize);
    void draw(sf::RenderWindow& window, const Camera& cam, const Raycaster& raycaster,
              const LevelWorld& world);
    void setVolume(int vol);
    void spawnAt(std::size_t type, float x, float y, bool hunter = true);
    std::size_t typeCount() const {
        return _types.size();
    }
    std::size_t aliveCount() const;
    bool isOccupied(float x, float y) const;
    void removeDead();

  private:
    std::vector<std::unique_ptr<Enemy>> _types;
    std::vector<EnemyInstance> _enemies;
    int _volume = 100;
};
