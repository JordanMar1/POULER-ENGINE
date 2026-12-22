#pragma once

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <optional>
#include <vector>
#include <string>
#include <memory>

struct TexEntry {
    int from = 0;
    int to = 0;
    bool isDefault = false;
    std::string path;
    std::shared_ptr<sf::Image> img;
    std::shared_ptr<sf::Texture> tex;
};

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
    std::vector<TexEntry> _skyboxes;
    std::vector<TexEntry> _floors;
    std::optional<std::string> _begCutsc;
    std::optional<std::string> _endCutsc;
    std::optional<std::string> _deathCutsc;
    std::optional<bool> _arena;
    float _stairSize = 5.0f;
    int _maxStepUp = 2;
    void playMusic();
    void setMusicVol(int vol);
    void stopMusic();
    sf::Image makeSeamless(const sf::Image& src, float blendFrac = 0.2f);
    static const TexEntry* findTex(const std::vector<TexEntry>& v, int row);
    const TexEntry* findSkybox(int row) const {
        return findTex(_skyboxes, row);
    }
    const TexEntry* findFloor(int row) const {
        return findTex(_floors, row);
    }
    bool hasFloor() const {
        return !_floors.empty();
    }

  private:
    std::unique_ptr<sf::Music> _music = std::make_unique<sf::Music>();
};
