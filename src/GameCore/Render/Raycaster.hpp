#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"
#include "../Walls/WallManager.hpp"
#include "../World/LevelWorld.hpp"

struct RaySlice {
    float x = 0.f;
    float yTop = 0.f;
    float height = 0.f;
    sf::Color color = sf::Color::Black;
    const sf::Texture* tex = nullptr;
    float u = 0.f;
    float v0 = 0.f;
    float v1 = 0.f;
    bool overlay = false;
};

// Rendering class
class Raycaster {
  public:
    void render(sf::RenderWindow& window, mapContent& level, const Camera& cam,
                const LevelWorld& world, const WallManager& walls);
    const std::vector<float>& depth() const {
        return _depth;
    }
    float lintelClipY(int col, float dist) const;

  private:
    struct FrameParams {
        const mapContent* level = nullptr;
        const Camera* cam = nullptr;
        const LevelWorld* world = nullptr;
        const WallManager* walls = nullptr;
        sf::Vector2u winSize;
        float camHeight = 0.f;
        float projScale = 0.f;
        float startAngle = 0.f;
        float rayAngleStep = 0.f;
    };
    struct ColumnLintels {
        int n = 0;
        float dist[4] = {0.f, 0.f, 0.f, 0.f};
        float bottomY[4] = {0.f, 0.f, 0.f, 0.f};
    };

    void computeColumnRange(const FrameParams& fp, int startCol, int endCol,
                            std::vector<RaySlice>& out);
    void drawSky(sf::RenderWindow& window, sf::Vector2u winSize, const mapContent& lvl,
                 const Camera& cam, float startAngle);
    void prepareFloor(sf::Vector2u winSize);
    void presentFloor(sf::RenderWindow& window, sf::Vector2u winSize);

    std::vector<std::vector<RaySlice>> _buffers;
    std::vector<float> _depth;
    sf::Texture _floorTex;
    std::vector<std::uint8_t> _floorPixels;
    bool _floorActive = false;
    unsigned _floorLw = 1, _floorLh = 1;
    std::vector<ColumnLintels> _lintels;
};
