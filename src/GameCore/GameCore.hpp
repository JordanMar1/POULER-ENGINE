#pragma once

#include "../Window/Window.hpp"
#include "../Menu/Menu.hpp"
#include "../Map/map.hpp"
#include "../Weapons/Weapon.hpp"
#include "../Binds/Binds.hpp"
#include "../Player/Player.hpp"
#include <memory>
#include <vector>

enum class GameState { Menu, Options, LevelChoice, WeaponChoice, Playing, Exit };

class GameCore {
  public:
    GameCore(const GameData& gamedata, bool isDebug);
    ~GameCore();
    void run(bool isDebug);

  private:
    void checkMenuEvents(bool isDebug);
    void checkOptionsEvents(bool isDebug);
    void checkLevelChoiceEvents(bool isDebug);
    void checkWeaponChoiceEvents(bool isDebug);
    void runMenu(bool isDebug);
    void runOptions(bool isDebug);
    void runLevelChoice(bool isDebug);
    void runWeaponChoice(bool isDebug);
    void runGame(bool isDebug);
    void drawRaycast();
    void drawWeapons();
    void toggleWeapon();
    bool isToggledWeapon(int i);
    void drawPlayButton();
    GameState _state = GameState::Menu;
    Binds _binds;
    std::unique_ptr<Window> _window;
    std::unique_ptr<Menu> _menu;
    std::unique_ptr<Map> _map;
    std::unique_ptr<Player> _player;
    std::vector<Weapon> _weapons;
    int _choosedLevel = 0;
    int _actualWeapon = 0;
    std::vector<int> _selectedWeapons;
    static constexpr float FOV = 1.0472f;
    static constexpr int RAY_COUNT = 320;
    static constexpr float MAX_DEPTH = 20.0f;
};
