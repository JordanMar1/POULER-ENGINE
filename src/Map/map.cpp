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
                      sf::Color sBColor, float sBColorS, bool arena) {
    int nbMaps = static_cast<int>(mapContents.size());
    if (nbMaps == 0)
        return;
    unsigned int characterSize = 30;
    float startX = 100.f;
    float startY = 150.f;
    float spacing = 50.f;
    int row = 0;
    for (int i = 0; i < nbMaps; i++) {
        if (mapContents[i]._arena.value_or(arena) != arena)
            continue;
        sf::Text text(font);
        text.setCharacterSize(characterSize);
        const bool selected = (i == choosedLevel);
        text.setString((selected ? "> " : "  ") + mapContents[i]._name);
        text.setFillColor(selected ? sColor : color);
        text.setOutlineColor(selected ? sBColor : ol);
        text.setOutlineThickness(selected ? sBColorS : osize);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.position);
        text.setPosition(sf::Vector2f(startX, startY + row * spacing));
        win.draw(text);
        ++row;
    }
}

int Map::getNbLvl() const {
    return mapContents.size();
}
