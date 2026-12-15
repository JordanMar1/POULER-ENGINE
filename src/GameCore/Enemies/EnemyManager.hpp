#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"
#include "../World/LevelWorld.hpp"

// Ennemis : chargement, spawn, IA, hitscan du joueur, rendu billboard
class EnemyManager {
  public:
    void loadType(const std::vector<std::string>& content, bool isDebug);
    void spawn(const std::vector<std::string>& mapArray);
    void update(float dt, Player& player, const LevelWorld& world);
    // Retourne la distance de l'ennemi touché, ou -1 si aucun
    float shoot(float damage, const Camera& cam, const LevelWorld& world, sf::Vector2u winSize);
    void draw(sf::RenderWindow& window, const Camera& cam, const std::vector<float>& depth,
              const LevelWorld& world);
    void setVolume(int vol);

  private:
    std::vector<std::unique_ptr<Enemy>> _types;
    std::vector<EnemyInstance> _enemies;
    int _volume = 100;
};
