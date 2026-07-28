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
        if (content[i][0].compare("weapon") == 0)
            std::cout << "weapons to add" << std::endl;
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

void GameCore::runMenu(bool isDebug) {
    _menu.get()->playMusic();
    while (_window.get()->getWindow().isOpen()) {
        _window.get()->getWindow().clear();
        while (const std::optional event = _window.get()->getWindow().pollEvent()) {
            if (event->is<sf::Event::Closed>())
                _window.get()->getWindow().close();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F11))
                _window.get()->toggleFullscreen(isDebug);
        }
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawButtons(_window.get()->getWindow());
        _window.get()->getWindow().display();
    }
}
