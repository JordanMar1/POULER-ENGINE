#pragma once

#include "../Window/Window.hpp"
#include "../Menu/Menu.hpp"
#include <memory>
class GameCore {
    public:
        GameCore(GameData gamedata, bool isDebug);
        ~GameCore();
        const Window &getWindow() const;
        Window& getWindow();
    private:
        std::unique_ptr<Window> _window;
        std::unique_ptr<Menu> _menu;
};
