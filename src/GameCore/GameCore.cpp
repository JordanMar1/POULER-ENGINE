#include "GameCore.hpp"
#include <vector>
#include <iostream>

GameCore::GameCore(GameData gamedata, bool isDebug) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0)
            _window = std::make_unique<Window>(content[i], isDebug);
        if (content[i][0].compare("menu") == 0)
            _menu = std::make_unique<Menu>(content[i], isDebug);
        if (content[i][0].compare("menu_button") == 0)
            _menu->pushButton(content[i], isDebug);
        if (content[i][0].compare("weapon") == 0)
            std::cout << "weapons to add";
        if (content[i][0].compare("map") == 0)
            std::cout << "map to add";
        if (content[i][0].compare("player") == 0)
            std::cout << "player to add";
        if (content[i][0].compare("enemy") == 0)
            std::cout << "enemies to add";
        if (content[i][0].compare("interface_item") == 0)
            std::cout << "iterface items to add";
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add";
    }
}

GameCore::~GameCore() {
}

const Window &GameCore::getWindow() const {
    return *_window;
}

Window& GameCore::getWindow() {
    return *_window;
}
