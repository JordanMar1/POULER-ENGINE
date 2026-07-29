#pragma once

#include "../Window/Window.hpp"
#include "../Menu/Menu.hpp"
#include "../Map/map.hpp"
#include "../Weapons/Weapon.hpp"
#include <memory>
#include <vector>

class GameCore {
    public:
        GameCore(GameData gamedata, bool isDebug);
        ~GameCore();
        void runMenu(bool isDebug);
        void checkMenuEvents(bool isDebug);
    private:
        std::unique_ptr<Window> _window;
        std::unique_ptr<Menu> _menu;
        std::unique_ptr<Map> _map;
        std::vector<Weapon> _weapons;
};
