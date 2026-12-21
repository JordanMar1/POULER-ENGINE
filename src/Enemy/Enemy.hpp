#pragma once

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>
#include <utility>
#include <vector>

namespace EnemyDefaults {
constexpr int HP = 100;
constexpr int AMMO = 10;
constexpr int DMG = 10;
constexpr float FIRE_DISTANCE = 8.f;
constexpr float RESHOOT_TIME = 1.f;
constexpr float RELOAD_TIME = 2.f;
constexpr float SPEED = 1.6f;
constexpr float AGGRO_DISTANCE = 14.f;
constexpr float MIN_DISTANCE = 1.f;
constexpr float HEIGHT = 8.f;
constexpr float HITBOX_RADIUS = 0.35f;
constexpr int ACCURACY = 60;
constexpr float ANIM_TIME = 0.12f;
} // namespace EnemyDefaults

enum class EnemyState { Idle, Chase, Shoot, Reload, Dead };

struct EnemyInstance {
    const class Enemy* type = nullptr;
    float x = 0.f;
    float y = 0.f;
    int hp = 0;
    int ammo = 0;
    EnemyState state = EnemyState::Idle;
    float cooldown = 0.f;
    float stateTimer = 0.f;
    float animTimer = 0.f;
    float hitFlash = 0.f;
    std::optional<sf::Sound> _shootSd;
    std::optional<sf::Sound> _hitSd;
    std::optional<sf::Sound> _deathSd;
    bool hunter = false;
};

class Enemy {
  public:
    Enemy(const std::vector<std::string>& content, bool isDebug = false);
    ~Enemy() = default;

    const sf::SoundBuffer* getShootBuffer() const {
        return _shootBf ? &*_shootBf : nullptr;
    }
    const sf::SoundBuffer* getHitBuffer() const {
        return _hitBf ? &*_hitBf : nullptr;
    }
    const sf::SoundBuffer* getDeathBuffer() const {
        return _deathBf ? &*_deathBf : nullptr;
    }
    char getChar() const {
        return _char;
    }
    const std::string& getName() const {
        return _name;
    }
    int getAmmo() const {
        return _ammo;
    }
    float getReloadTime() const {
        return _reloadTime;
    }
    float getReshootTime() const {
        return _reshootTime;
    }
    float getDist() const {
        return _dist;
    }
    int getHp() const {
        return _hp;
    }
    int getDmg() const {
        return _dmg;
    }
    float getSpeed() const {
        return _speed;
    }
    float getAggroDist() const {
        return _aggroDist;
    }
    float getMinDist() const {
        return _minDist;
    }
    float getHeight() const {
        return _height;
    }
    float getRadius() const {
        return _radius;
    }
    int getAccuracy() const {
        return _accuracy;
    }
    float getAnimTime() const {
        return _animTime;
    }
    const sf::Texture& getTexture() const {
        return _texture;
    }
    bool hasTexture() const {
        return _hasTexture;
    }
    const std::vector<std::pair<int, int>>& getShootAnim() const {
        return _shoot_anim;
    }
    const std::vector<std::pair<int, int>>& getReloadAnim() const {
        return _reload_anim;
    }
    sf::IntRect getFrame(const EnemyInstance& e) const;

  private:
    sf::IntRect rectAt(int col, int row) const;

    char _char = '\0';
    std::string _name;
    int _ammo = EnemyDefaults::AMMO;
    float _reloadTime = EnemyDefaults::RELOAD_TIME;
    float _reshootTime = EnemyDefaults::RESHOOT_TIME;
    float _dist = EnemyDefaults::FIRE_DISTANCE;
    int _hp = EnemyDefaults::HP;
    int _dmg = EnemyDefaults::DMG;
    float _speed = EnemyDefaults::SPEED;
    float _aggroDist = EnemyDefaults::AGGRO_DISTANCE;
    float _minDist = EnemyDefaults::MIN_DISTANCE;
    float _height = EnemyDefaults::HEIGHT;
    float _radius = EnemyDefaults::HITBOX_RADIUS;
    int _accuracy = EnemyDefaults::ACCURACY;
    float _animTime = EnemyDefaults::ANIM_TIME;
    sf::Texture _texture;
    std::optional<sf::SoundBuffer> _shootBf;
    std::optional<sf::SoundBuffer> _hitBf;
    std::optional<sf::SoundBuffer> _deathBf;
    std::optional<sf::Sound> _shootSd;
    std::optional<sf::Sound> _hitSd;
    std::optional<sf::Sound> _deathSd;
    bool _hasTexture = false;
    std::vector<int> _sprite_x;
    std::vector<int> _sprite_y;
    std::vector<std::pair<int, int>> _walk_anim;
    std::vector<std::pair<int, int>> _shoot_anim;
    std::vector<std::pair<int, int>> _reload_anim;
};
