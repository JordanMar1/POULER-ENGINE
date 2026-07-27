#pragma once

#include "MenuButton.hpp"
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Image.hpp>
#include <string>
#include <vector>

class Menu {
    public:
        Menu(std::vector<std::string>, bool isDebug);
        ~Menu();
        void pushButton(std::vector<std::string> content, bool isDebug);
    private:
        sf::Image _image;
        sf::Music _music;
        sf::Font  _font;
        std::vector<MenuButton> _buttons;
};
