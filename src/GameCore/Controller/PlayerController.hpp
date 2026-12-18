#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"
#include "../World/LevelWorld.hpp"

// manages player controls
class PlayerController {
  public:
    void load(const std::vector<std::string>& content, bool isDebug);
    void setup(const mapContent& level);
    void update(float dt, const LevelWorld& world, Binds& binds, sf::RenderWindow& win);

    Player& player() {
        return *_player;
    }
    const Player& player() const {
        return *_player;
    }
    const Camera& camera() const {
        return _cam;
    }

  private:
    sf::Vector2f consumeMouseDelta(sf::RenderWindow& win);
    void tryTeleport(const mapContent& level);
    void refreshCamera();

    std::unique_ptr<Player> _player;
    Camera _cam;
    float _lean = 0.f;
    float _crouchT = 0.f;
    bool _onTeleporter = false;
};
