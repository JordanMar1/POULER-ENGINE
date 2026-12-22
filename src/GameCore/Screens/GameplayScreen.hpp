#pragma once

#include "../Controller/PlayerController.hpp"
#include "../ArenaDirector/ArenaDirector.hpp"
#include "../Enemies/EnemyManager.hpp"
#include "../Render/Raycaster.hpp"
#include "../Walls/WallManager.hpp"
#include "../World/LevelWorld.hpp"
#include "../../Head/Head.hpp"
#include "IScreen.hpp"

class GameplayScreen : public IScreen {
  public:
    GameplayScreen(GameContext& ctx, PlayerController& player, EnemyManager& enemies,
                   WallManager& walls, LevelWorld& world, Raycaster& raycaster, InterfaceItems& hud)
        : IScreen(ctx), _player(player), _enemies(enemies), _walls(walls), _world(world),
          _raycaster(raycaster), _hud(hud) {
    }
    void run(bool isDebug, Steam& st, bool isArena) override {
        play(isDebug, st, isArena);
    }
    void setHeads(const std::vector<Head>* heads) {
        _heads = heads;
    }

    std::optional<bool> play(bool isDebug, Steam& st, bool isArena);

  protected:
    void handleEvents(bool isDebug) override;

  private:
    void handleShooting(float dt);
    void render(mapContent& level, float dt);
    void handleWeaponKeys(sf::Keyboard::Key code);
    ArenaDirector _arena;
    sf::Font _arenaFont;
    bool _isArena = false;
    PlayerController& _player;
    EnemyManager& _enemies;
    WallManager& _walls;
    LevelWorld& _world;
    Raycaster& _raycaster;
    InterfaceItems& _hud;
    sf::Keyboard::Key _shootKey = sf::Keyboard::Key::Unknown;
    sf::Mouse::Button _shootMouse = sf::Mouse::Button::Left;
    const std::vector<Head>* _heads = nullptr;
};
