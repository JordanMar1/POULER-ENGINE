#pragma once

#include "Common.hpp"
#include "Controller/PlayerController.hpp"
#include "Enemies/EnemyManager.hpp"
#include "FPS/FpsCounter.hpp"
#include "GameContext.hpp"
#include "Inventory/WeaponInventory.hpp"
#include "Render/Raycaster.hpp"
#include "Screens/GameplayScreen.hpp"
#include "Screens/LevelChoiceScreen.hpp"
#include "Screens/MenuScreen.hpp"
#include "Screens/OptionsScreen.hpp"
#include "Screens/WeaponChoiceScreen.hpp"
#include "Walls/WallManager.hpp"
#include "World/LevelWorld.hpp"
#include "steamworks/steam.hpp"
#include "../Head/Head.hpp"

class GameCore {
  public:
    GameCore(const GameData& gamedata, bool isDebug);
    ~GameCore();
    void run(bool isDebug);

  private:
    void applySettings();
    void PlayEndCutsc(std::optional<bool> win);
    std::vector<Head> _heads;
    Binds _binds;
    Discord _discord;
    std::unique_ptr<Window> _window;
    std::unique_ptr<Menu> _menu;
    std::unique_ptr<Map> _map;
    InterfaceItems _hud;
    std::string _creditsPath;
    FpsCounter _fps;
    WeaponInventory _weapons;
    WallManager _walls;
    EnemyManager _enemies;
    LevelWorld _world;
    PlayerController _player;
    Raycaster _raycaster;
    std::unique_ptr<GameContext> _ctx;
    std::unique_ptr<MenuScreen> _menuScreen;
    std::unique_ptr<OptionsScreen> _optionsScreen;
    std::unique_ptr<LevelChoiceScreen> _levelScreen;
    std::unique_ptr<WeaponChoiceScreen> _weaponScreen;
    std::unique_ptr<GameplayScreen> _gameScreen;
    Steam _st;
};
