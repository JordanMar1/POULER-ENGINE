#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"

enum class WallState { Closed, Opening, Open, Closing, Hit, Breaking, Destroyed };

struct WallInstance {
    Wall* type = nullptr;
    int hp = 0;
    WallState state = WallState::Closed;
    float timer = 0.f;
    float hitZ = 0.f;
};

class WallManager {
  public:
    static constexpr float USE_REACH = 1.5f;
    void loadType(const std::vector<std::string>& content, bool isDebug);
    Wall* findType(char c) const;
    Wall* findDefaultType() const;
    void spawn(const std::vector<std::string>& mapArray);
    void update(float dt);
    bool isSolidAt(int x, int y) const;
    const Wall* frameAt(int x, int y, WallFrame& base, WallFrame& overlay, float& overlayZ) const;
    bool openDoorLintel(int x, int y, float& limit) const;

    void use(const Camera& cam, float reach = USE_REACH);
    void shoot(float damage, float enemyDist, const Camera& cam, float camHeight,
               float projScale);
    bool castToSolid(const Camera& cam, float maxDist, int& tx, int& ty, float& dist) const;
    bool findTargetDoor(const Camera& cam, float maxDist, int& tx, int& ty) const;

    void setVolume(int vol);

  private:
    static int tileKey(int x, int y) {
        return (y << 16) | x;
    }

    std::vector<std::unique_ptr<Wall>> _types;
    std::unordered_map<int, WallInstance> _inst;
    const std::vector<std::string>* _map = nullptr;
    int _volume = 100;
};
