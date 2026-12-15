#pragma once

#include "../Window/Window.hpp"
#include "../Wall/Wall.hpp"
#include "../Menu/Menu.hpp"
#include "../Map/map.hpp"
#include "../Weapons/Weapon.hpp"
#include "../Binds/Binds.hpp"
#include "../Player/Player.hpp"
#include "../InterfaceItems/InterfaceItems.hpp"
#include "../Enemy/Enemy.hpp"
#include <memory>
#include <vector>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Sleep.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <thread>
#include <unordered_map>
#include <SFML/Graphics/Texture.hpp>

namespace {
constexpr int RAY_COL_WIDTH = 2;
}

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

enum class WallState { Closed, Opening, Open, Closing, Hit, Breaking, Destroyed };

struct WallInstance {
    Wall* type = nullptr;
    int hp = 0;
    WallState state = WallState::Closed;
    float timer = 0.f;
    float hitZ = 0.f;
};

struct Item {
    const EnemyInstance* e;
    float dist;
    float ang;
};

static bool isTeleportChar(char c) {
    return c >= '0' && c <= '9';
}
static bool isWallChar(char c) {
    return c == 'W';
}

enum class GameState { Menu, Options, LevelChoice, WeaponChoice, Playing, Credits, Exit };

class GameCore {
  public:
    GameCore(const GameData& gamedata, bool isDebug);
    ~GameCore();
    void run(bool isDebug);

  private:
    sf::Vector2f consumeMouseDelta();
    void tryTeleport();
    float computeCamHeight() const;
    void checkMenuEvents(bool isDebug);
    void checkOptionsEvents(bool isDebug);
    void checkLevelChoiceEvents(bool isDebug);
    void checkWeaponChoiceEvents(bool isDebug);
    void runMenu(bool isDebug);
    void runBinds(bool isDebug, float smoothedFps);
    void applySettings();
    void runOptions(bool isDebug);
    void runLevelChoice(bool isDebug);
    void runWeaponChoice(bool isDebug);
    void runGame(bool isDebug);
    void loadEnemyType(const std::vector<std::string>& content, bool isDebug);
    void spawnEnemies();
    void playVideo(std::string path);
    void updateEnemies(float dt);
    float shootEnemies(float damage);
    void loadWallType(const std::vector<std::string>& content, bool isDebug);
    Wall* findWallType(char c) const;
    Wall* findDefaultWallType() const;
    bool isSolidAt(int x, int y) const;
    const Wall* wallFrameAt(int x, int y, WallFrame& base, WallFrame& overlay,
                            float& overlayZ) const;
    void spawnWalls();
    void updateWalls(float dt);
    void useWall();
    void shootWalls(float damage, float enemyDist);
    bool castToSolid(float maxDist, int& tx, int& ty, float& dist) const;
    void setWallsVolume(int vol);
    static int tileKey(int x, int y) {
        return (y << 16) | x;
    }
    void drawEnemies();
    bool hasLineOfSight(float x0, float y0, float x1, float y1) const;
    void drawRaycast();
    void drawWeapon(); // In Game Weapon
    void checkWeaponSwitch(const sf::Event& event);
    void applyMenuView();
    void applyPixelView();
    int _equippedSlot = 0;
    Weapon* getEquippedWeapon();
    void switchWeapon(int dir);
    void drawWeapons(); // Weapon Selection
    void checkTeleport();
    void toggleWeapon();
    bool isToggledWeapon(int i);
    void drawPlayButton();
    void setupPlayer();
    void checkGameEvents(bool isDebug);
    bool isWalkable(float x, float y);
    void updatePlayer(float dt);
    int getTileHeight(int mapX, int mapY) const;
    float computeLeanOffset(float px, float py, float angle, float want) const;
    void computeColumnRange(int startCol, int endCol, int colWidth, float startAngle,
                            float rayAngleStep, float playerX, float playerY, float playerAngle,
                            float camHeight, float projScale, const std::vector<std::string>& map,
                            sf::Vector2u winSize, std::vector<RaySlice>& out);
    bool canWalkTo(float x, float y, int playerHeight) const;
    int getHeightAt(const std::vector<std::vector<int>>& heightmap, int mapX, int mapY);
    HudStats buildHudStats();
    GameState _state = GameState::Menu;
    Binds _binds;
    bool _onTeleporter;
    std::unique_ptr<Window> _window;
    std::unique_ptr<Menu> _menu;
    std::unique_ptr<Map> _map;
    std::unique_ptr<Player> _player;
    std::vector<std::unique_ptr<Weapon>> _weapons;
    InterfaceItems _hud;
    Discord _discord;
    int _choosedLevel = 0;
    int _actualWeapon = 0;
    float _lean = 0.f;
    float _leanOffset = 0.f;
    float _rollSlope = 0.f;
    float _camX = 0.f, _camY = 0.f;
    std::vector<int> _selectedWeapons;
    std::vector<std::vector<RaySlice>> _buffers;
    std::vector<std::unique_ptr<Enemy>> _enemyTypes;
    std::vector<EnemyInstance> _enemies;
    std::vector<float> _depth;
    std::string _creditsPath;
    static constexpr float FOV = 1.0472f;
    static constexpr int RAY_COUNT = 320;
    static constexpr float MAX_DEPTH = 50.0f;
    static constexpr unsigned FLOOR_DIV = 3;
    float _pitch = 0.f;
    sf::Texture _floorTex;
    std::vector<std::uint8_t> _floorPixels;
    bool _floorActive = false;
    void drawSky(sf::RenderWindow& window, sf::Vector2u winSize, const mapContent& lvl,
                 float playerAngle, float startAngle);
    unsigned _floorLw = 1, _floorLh = 1;
    void prepareFloor(sf::Vector2u winSize);
    void presentFloor(sf::RenderWindow& window, sf::Vector2u winSize);
    sf::Clock _fpsClock;
    float _smoothedFps = 0.f;
    bool _fpsFirstFrame = true;
    void updateFps();
    void resetFps();
    void setEnemiesVolume(int vol);
    int _enemyVolume = _binds.getSettings().getSfxVolume();
    float _musicVolume = _binds.getSettings().getMusicVolume();
    std::vector<std::unique_ptr<Wall>> _wallTypes;
    std::unordered_map<int, WallInstance> _wallInst;
    bool findTargetDoor(float maxDist, int& tx, int& ty) const;
};
#ifndef URL
#define URL
void openURL(const std::string& url);
#endif
