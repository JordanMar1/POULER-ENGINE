#include "../GameCore.hpp"

void GameCore::applyMenuView() {
    _window->getWindow().setView(sf::View(sf::FloatRect({0.f, 0.f}, {1920.f, 1080.f})));
}

void GameCore::applyPixelView() {
    auto& win = _window->getWindow();
    win.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(win.getSize()))));
}
