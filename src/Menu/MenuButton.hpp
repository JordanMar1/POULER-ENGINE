#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <string>
class MenuButton {
    public:
        sf::Vector2f _pos;
        sf::Vector2f _size;
        sf::Color _color;
        sf::Color _textColor;
        std::string _text;
        int _textSize;
        int id;
        sf::Vector2f scale;
};
