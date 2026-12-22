#pragma once

#include "mapContent.hpp"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <optional>
#include <string>

class Map {
  public:
    Map();
    ~Map();
    void pushMap(std::vector<std::string> content, bool isDebug);
    mapContent& getMap(int id);
    void displayMaps(bool isDebug, int choosedLevel, sf::RenderWindow& win, sf::Font font,
                     sf::Color color, sf::Color ol, float osize, sf::Color sColor,
                     sf::Color sBColor, float sBColorS, bool arena);
    int getNbLvl() const;

  private:
    std::vector<mapContent> mapContents;
};
