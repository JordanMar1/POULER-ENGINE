#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

class ViewManager {
  public:
    static void applyMenuView(sf::RenderWindow& win);
    static void applyPixelView(sf::RenderWindow& win);
};
