#pragma once
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <string>
#include <optional>

enum WeaponState { Idle, Shooting, Reloading, Checking };

class Weapon {
  public:
    Weapon(const std::vector<std::string>& block, bool isDebug);
    ~Weapon() = default;
    void drawSelect(sf::RenderWindow& win, int x, int y, sf::Color tint, bool isActual);
    int getIconWidth() const;
    int getIconHeight() const;
    const std::string& getName() const;
    void resetAmmo();
    void resetMag();
    void setVolume(int vol);
    int getAmmo() const;
    int getMaxAmmo() const;
    int getMag() const;
    int getMaxMag() const;
    void update(float dt);
    void draw(sf::RenderWindow& win);
    bool shoot();
    void reload();
    void check();
    float getDamage() const {
        return dmg;
    }
    WeaponState getState() const {
        return state;
    }

  private:
    WeaponState state = WeaponState::Idle;
    float stateTimer = 0.f;
    float cooldown = 0.f;
    sf::IntRect frameRect(std::pair<int, int> f) const;
    const std::vector<std::pair<int, int>>& currentAnim() const;
    float currentDuration() const;
    std::string name;
    float x;
    float y;
    float scaleX;
    float scaleY;
    float dmg;
    int ammo;
    int maxAmmo;
    int mag;
    int maxMag;
    float firerate;
    float fireDistance;
    std::vector<int> spriteX;
    std::vector<int> spriteY;
    std::vector<std::pair<int, int>> shootAnim;
    std::vector<std::pair<int, int>> reloadAnim;
    std::vector<std::pair<int, int>> checkAnim;
    float shootTime;
    std::optional<sf::SoundBuffer> shootBuffer;
    std::optional<sf::SoundBuffer> reloadBuffer;
    std::optional<sf::SoundBuffer> checkBuffer;
    std::optional<sf::SoundBuffer> noAmmoBuffer;
    std::optional<sf::Sound> shootSound;
    std::optional<sf::Sound> reloadSound;
    std::optional<sf::Sound> checkSound;
    std::optional<sf::Sound> noAmmoSound;
    float reloadTime;
    float checkTime;
    sf::Texture wpText;
    sf::Texture iconText;
    int iconWidth = 350;
    int iconHeight = 100;
};
