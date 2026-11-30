#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <string>
class MenuButton {
  public:
    sf::Vector2f _pos = {100.0f, 100.0f};
    sf::Vector2f _size = {200.0f, 100.0f};
    sf::Color _color = sf::Color::White;
    sf::Color _textColor = sf::Color::Black;
    std::string _text = "I HAVE NO TEXT SORRY";
    std::string _link = "I AM A LINK AND NOT ZELDA";
    int _textSize = 15;
    int id = 1;
    sf::Vector2f scale = {100.0f, 100.0f};
};
