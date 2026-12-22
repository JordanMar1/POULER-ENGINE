#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <utility>
#include <vector>

struct HeadThreshold {
    int x1, y1;
    int x2, y2;
};

class Head {
  public:
    int x = 0;
    int y = 0;
    float scale = 1.f;
    sf::Texture texture;
    bool loaded = false;
    std::vector<std::pair<int, HeadThreshold>> thresholds; // tri décroissant

    const HeadThreshold* getThreshold(int hpPercent) const;
    void draw(sf::RenderTarget& target, int hpPercent) const;
};

Head parseHeads(const std::vector<std::string>& row, bool debug);
