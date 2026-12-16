#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <string>
#include "../steamworks/steam.hpp"

class Menu;

class CutscenePlayer {
  public:
    static void play(const std::string& path, sf::RenderWindow& win, Menu* menu, Steam st);
};
