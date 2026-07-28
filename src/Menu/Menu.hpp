#pragma once

#include "MenuButton.hpp"
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>
#include <vector>

class Menu {
    public:
        Menu(std::vector<std::string>, bool isDebug);
        ~Menu();
        void pushButton(std::vector<std::string> content, bool isDebug);
        void playMusic();
        void drawBackground(sf::RenderWindow &win);
        void drawButtons(sf::RenderWindow &win);
    private:
        sf::Image _image;
        std::optional<sf::Music> _music;
        sf::Font  _font;
        std::vector<MenuButton> _buttons;
};
