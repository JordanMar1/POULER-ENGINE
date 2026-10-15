#pragma once

#include <SFML/Audio/Music.hpp>
#include <vector>
#include <string>
#include <memory>

class mapContent {
  public:
    mapContent(std::vector<std::string>, bool isDebug);
    ~mapContent() = default;
    mapContent(const mapContent&) = delete;
    mapContent& operator=(const mapContent&) = delete;
    mapContent(mapContent&&) noexcept = default;
    mapContent& operator=(mapContent&&) noexcept = default;
    std::string _name;
    std::vector<std::string> _mapArray;
    std::vector<std::vector<int>> _Heatmap;
    float _stairSize = 5.0f;
    int _maxStepUp = 2;
    void playMusic();
    void stopMusic();

  private:
    std::unique_ptr<sf::Music> _music = std::make_unique<sf::Music>();
};
