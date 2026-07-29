#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Window.hpp>
#include "../GameData/GameData.hpp"
#include "../Binds/Binds.hpp"

class Window {
    public:
        Window();
        Window(std::vector<std::string> content, bool isDebug, Binds binds);
        Window(GameData gameData, bool isDebug);
        ~Window();
        sf::RenderWindow& getWindow();
        const sf::RenderWindow& getWindow() const;
        const bool getFps() const;
        void toggleFullscreen(bool isDebug);
        void toggleFps(bool isDebug);
    private:
        std::string _windowName;
        sf::Image _icon;
        sf::RenderWindow _window;
        bool _fullscreen = true;
        bool _fps = false;
};
