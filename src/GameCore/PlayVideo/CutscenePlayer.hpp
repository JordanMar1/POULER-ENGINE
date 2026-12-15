#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

class Menu;

class CutscenePlayer {
  public:
    static void play(const std::string& path, sf::RenderWindow& win, Menu* menu);
};
