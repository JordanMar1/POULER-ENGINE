#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Window.hpp>
#include "../GameData/GameData.hpp"

class Window {
    public:
        Window(GameData gameData, bool isDebug);
        ~Window();
        sf::RenderWindow& getWindow();
        const sf::RenderWindow& getWindow() const;
        void toggleFullscreen(bool isDebug);
    private:
        std::string windowName;
        sf::Image image;
        sf::RenderWindow window;
        bool fullscreen = true;
        sf::Clock fullscreenClock;
};
