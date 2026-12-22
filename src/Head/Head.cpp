#include "Head.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>

const HeadThreshold* Head::getThreshold(int hpPercent) const {
    for (const auto& [hp, t] : thresholds) {
        if (hpPercent >= hp)
            return &t;
    }
    return thresholds.empty() ? nullptr : &thresholds.back().second;
}

void Head::draw(sf::RenderTarget& target, int hpPercent) const {
    const HeadThreshold* t = getThreshold(hpPercent);
    if (!loaded || !t)
        return;
    sf::Sprite sprite(texture, sf::IntRect({t->x1, t->y1}, {t->x2 - t->x1, t->y2 - t->y1}));
    sprite.setPosition({static_cast<float>(x), static_cast<float>(y)});
    sprite.setScale({scale, scale});
    target.draw(sprite);
}

Head parseHeads(const std::vector<std::string>& row, bool debug) {
    Head h;
    for (std::size_t j = 1; j + 1 < row.size(); j++) {
        const std::string& key = row[j];
        const std::string& value = row[j + 1];
        if (key == "x") {
            h.x = std::atoi(value.c_str());
        } else if (key == "y") {
            h.y = std::atoi(value.c_str());
        } else if (key == "scale") {
            h.scale = std::strtof(value.c_str(), nullptr);
        } else if (key == "image") {
            h.loaded = h.texture.loadFromFile(value);
            if (!h.loaded)
                std::cerr << "Failed to load head texture: " << value << std::endl;
        } else {
            char* end = nullptr;
            const long hp = std::strtol(key.c_str(), &end, 10);
            HeadThreshold t{};
            if (end == key.c_str() || *end != '\0' ||
                std::sscanf(value.c_str(), "%d,%d,%d,%d", &t.x1, &t.y1, &t.x2, &t.y2) != 4)
                continue;
            h.thresholds.push_back({static_cast<int>(hp), t});
        }
        j++;
    }
    std::sort(h.thresholds.begin(), h.thresholds.end(),
              [](const auto& a, const auto& b) { return a.first > b.first; });
    if (debug)
        std::cout << "[head] x=" << h.x << " y=" << h.y << " scale=" << h.scale
                  << " thresholds=" << h.thresholds.size() << std::endl;
    return h;
}
