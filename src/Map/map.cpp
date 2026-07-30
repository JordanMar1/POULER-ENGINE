#include "map.hpp"
#include "mapContent.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Text.hpp>

Map::Map() {
}

Map::~Map() {
}

void Map::pushMap(std::vector<std::string> content, bool isDebug) {
    mapContents.emplace_back(content, isDebug);
}

mapContent& Map::getMap(int id) {
    return mapContents[id];
}

void Map::displayMaps(bool isDebug, int choosedLevel, sf::RenderWindow &win, const sf::Font font) {
    int nbMaps = static_cast<int>(mapContents.size());
    if (nbMaps == 0)
        return;
    unsigned int characterSize = 30;
    float startX = 100.f;
    float startY = 150.f;
    float spacing = 50.f;
    for (int i = 0; i < nbMaps; i++) {
        sf::Text text(font);
        text.setCharacterSize(characterSize);
        std::string levelName = mapContents[i]._name;
        if (i == choosedLevel) {
            text.setString("> " + levelName);
            text.setFillColor(sf::Color(240, 200, 50));
            text.setStyle(sf::Text::Bold);
        } else {
            text.setString("  " + levelName);
            text.setFillColor(sf::Color(150, 150, 150, 200));
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(1.0f);
            text.setStyle(sf::Text::Regular);
        }
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(sf::Vector2f(bounds.position.x, bounds.position.y));
        float posY = startY + (i * spacing);
        text.setPosition(sf::Vector2f(startX, posY));
        win.draw(text);
    }
}

int Map::getNbLvl() const {
    return mapContents.size();
}
