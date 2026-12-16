#include "ViewManager.hpp"
#include <SFML/Graphics/View.hpp>

void ViewManager::applyMenuView(sf::RenderWindow& win) {
    win.setView(sf::View(sf::FloatRect({0.f, 0.f}, {1920.f, 1080.f})));
}

void ViewManager::applyPixelView(sf::RenderWindow& win) {
    win.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(win.getSize()))));
}
