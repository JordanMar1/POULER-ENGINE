#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>

constexpr float BEAT_PERIOD = 1.0f;
constexpr float BEAT_PULSE1 = 0.10f;
constexpr float BEAT_PULSE2 = 0.30f;
constexpr float BEAT_MAX_SCALE = 1.25f;

struct HudStats {
    int hp = 0, maxHp = 0;
    float stamina = 0.f, maxStamina = 0.f;
    std::string weaponName;
    int ammo = 0, maxAmmo = 0, mag = 0, maxMag = 0;
    bool hasWeapon = false;
};

struct InterfaceItemDef {
    std::string info, image, font_path;
    float x = 0.f, y = 0.f;
    int r = 255, g = 255, b = 255;
    int mid_r = -1, mid_g = -1, mid_b = -1;
    int low_r = -1, low_g = -1, low_b = -1;
    bool beating = false;
    bool on_check = false;
};

class InterfaceItems {
  public:
    // content = gamedata.getGameArray()
    void load(const std::vector<std::vector<std::string>>& content, bool debug = true);
    void triggerCheck(float duration = 3.f); // pour les items "on_check"
    void render(sf::RenderWindow& window, const HudStats& stats, float dt);

  private:
    struct Item {
        InterfaceItemDef def;
        std::unique_ptr<sf::Texture> texture;
        std::optional<sf::Sprite> sprite;
        std::unique_ptr<sf::Font> font;
        float beat_timer = 0.f;
        float check_timer = 0.f;
    };

    void drawText(sf::RenderWindow&, const sf::Font&, const std::string&, unsigned size, sf::Color,
                  float x, float y);
    void renderText(sf::RenderWindow&, Item&, const std::string&, float ratio);
    void renderImage(sf::RenderWindow&, Item&, float ratio, float dt);
    void drawFallback(sf::RenderWindow&, const HudStats&);

    std::vector<Item> _items;
    std::optional<sf::Font> _fallbackFont;
    const sf::Font* fallback() const {
        return _fallbackFont ? &*_fallbackFont : nullptr;
    }
};
