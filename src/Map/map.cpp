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

void Map::displayMaps(bool isDebug, int choosedLevel, sf::RenderWindow& win, const sf::Font font,
                      sf::Color color, sf::Color ol, float osize, sf::Color sColor,
                      sf::Color sBColor, float sBColorS) {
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
            text.setFillColor(sColor);
            text.setOutlineColor(sBColor);
            text.setOutlineThickness(sBColorS);
            text.setStyle(sf::Text::Regular);
        } else {
            text.setString("  " + levelName);
            text.setFillColor(color);
            text.setOutlineColor(ol);
            text.setOutlineThickness(osize);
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
