#pragma once

#include "../Camera.hpp"
#include "../Common.hpp"
#include <cstdint>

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
    bool fitsUnderLintel(int x, int y, float height) const;

    const Wall* fillerType() const {
        return _fillType;
    }

    void use(const Camera& cam, float reach = USE_REACH);
    void shoot(float damage, float enemyDist, const Camera& cam, float camHeight, float projScale);
    bool castToSolid(const Camera& cam, float maxDist, int& tx, int& ty, float& dist) const;
    bool findTargetDoor(const Camera& cam, float maxDist, int& tx, int& ty) const;

    void setVolume(int vol);

  private:
    static int tileKey(int x, int y) {
        return (y << 16) | x;
    }

    enum class CellKind : std::uint8_t { Outside, Empty, PlainSolid, Wall };
    struct CellCache {
        WallInstance* inst = nullptr;
        CellKind kind = CellKind::Outside;
    };

    const CellCache* cellAt(int x, int y) const {
        if (static_cast<unsigned>(x) >= static_cast<unsigned>(_gw) ||
            static_cast<unsigned>(y) >= static_cast<unsigned>(_gh))
            return nullptr;
        return &_grid[static_cast<size_t>(y) * static_cast<size_t>(_gw) + static_cast<size_t>(x)];
    }
    WallInstance* instAt(int x, int y) const {
        const CellCache* c = cellAt(x, y);
        return c ? c->inst : nullptr;
    }

    std::vector<std::unique_ptr<Wall>> _types;
    std::unordered_map<int, WallInstance> _inst;
    std::vector<CellCache> _grid;
    int _gw = 0, _gh = 0;
    Wall* _fillType = nullptr;
    const std::vector<std::string>* _map = nullptr;
    int _volume = 100;
};

inline bool WallManager::isSolidAt(int x, int y) const {
    const CellCache* c = cellAt(x, y);
    if (!c)
        return true;
    switch (c->kind) {
    case CellKind::Outside:
    case CellKind::PlainSolid:
        return true;
    case CellKind::Empty:
        return false;
    default:
        break;
    }
    const WallState s = c->inst->state;
    return s != WallState::Open && s != WallState::Destroyed;
}
