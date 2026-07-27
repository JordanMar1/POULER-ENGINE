#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Window/Window.hpp>
#include "../GameData/GameData.hpp"

class Window {
    public:
        Window(GameData gameData, bool isDebug);
        ~Window();
        sf::Window& getWindow();
        const sf::Window& getWindow() const;
    private:
        std::string windowName;
        sf::Image image;
        sf::Window window;
};
