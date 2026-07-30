#pragma once

#include "mapContent.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

class Map {
    public:
        Map();
        ~Map();
        void pushMap(std::vector<std::string> content, bool isDebug);
        mapContent& getMap(int id);
        void displayMaps(bool isDebug, int choosedLevel, sf::RenderWindow &win, sf::Font font, sf::Color color, sf::Color ol);
        int getNbLvl() const;
    private:
        std::vector<mapContent> mapContents;
};
