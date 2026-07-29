#include "GameCore.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <vector>
#include <iostream>

GameCore::GameCore(GameData gamedata, bool isDebug) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    _map = std::make_unique<Map>();
    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0)
            _window = std::make_unique<Window>(content[i], isDebug);
        if (content[i][0].compare("menu") == 0)
            _menu = std::make_unique<Menu>(content[i], isDebug);
        if (content[i][0].compare("menu_button") == 0)
            _menu->pushButton(content[i], isDebug);
        if (content[i][0].compare("weapon") == 0) {
            Weapon wp(content[i], isDebug);
            _weapons.push_back(wp);
        }
        if (content[i][0].compare("map") == 0)
            _map->pushMap(content[i], isDebug);
        if (content[i][0].compare("player") == 0)
            std::cout << "player to add" << std::endl;
        if (content[i][0].compare("enemy") == 0)
            std::cout << "enemies to add" << std::endl;
        if (content[i][0].compare("interface_item") == 0)
            std::cout << "iterface items to add" << std::endl;
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add" << std::endl;
    }
}

GameCore::~GameCore() {
}

void GameCore::checkMenuEvents(bool isDebug)
{
    bool clicked = false;
    while (const std::optional event = _window.get()->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>())
            _window.get()->getWindow().close();
        if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
        }
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left)
                clicked = true;
        }
    }
    int res = _menu.get()->checkButtons(_window.get()->getWindow(), clicked);
    switch (res) {
        case 3:
            _window.get()->getWindow().close(); break;
        case 2:
            std::cout << "Options to add"; break;
        case 1:
            std::cout << "Level Choice to add"; break;
        default:
            break;
    }
}

void GameCore::runMenu(bool isDebug) {
    _menu.get()->playMusic();
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;
    while (_window.get()->getWindow().isOpen()) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkMenuEvents(isDebug);
        _window.get()->getWindow().clear();
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawButtons(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _window.get()->getWindow().display();
    }
}
