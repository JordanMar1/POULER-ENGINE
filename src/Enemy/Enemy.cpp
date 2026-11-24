#include "Enemy.hpp"
#include <SFML/Audio/Sound.hpp>
#include <algorithm>
#include <iostream>
#include <sstream>

static std::vector<int> parse_int_list(const std::string& s, char sep = '-') {
    std::vector<int> result;
    std::stringstream ss(s);
    std::string token;
    while (std::getline(ss, token, sep)) {
        if (!token.empty())
            result.push_back(std::stoi(token));
    }
    return result;
}

static std::vector<std::pair<int, int>> parse_anim_frames(const std::string& s) {
    std::vector<std::pair<int, int>> frames;
    std::stringstream ss(s);
    std::string token;
    while (std::getline(ss, token, '-')) {
        auto comma = token.find(',');
        if (comma == std::string::npos)
            continue;
        frames.push_back({std::stoi(token.substr(0, comma)), std::stoi(token.substr(comma + 1))});
    }
    return frames;
}

Enemy::Enemy(const std::vector<std::string>& content, bool isDebug) {
    for (size_t i = 0; i + 1 < content.size(); i++) {
        const std::string& key = content[i];
        const std::string& val = content[i + 1];
        try {
            if (key == "name")
                _name = val;
            else if (key == "ammo")
                _ammo = std::stoi(val);
            else if (key == "fire_distance")
                _dist = std::stof(val);
            else if (key == "hp")
                _hp = std::stoi(val);
            else if (key == "reshoot_time")
                _reshootTime = std::stof(val);
            else if (key == "reload_time")
                _reloadTime = std::stof(val);
            else if (key == "char")
                _char = val.empty() ? '\0' : val[0];
            else if (key == "dmg")
                _dmg = std::stoi(val);
            else if (key == "speed")
                _speed = std::stof(val);
            else if (key == "aggro_distance")
                _aggroDist = std::stof(val);
            else if (key == "min_distance")
                _minDist = std::stof(val);
            else if (key == "height")
                _height = std::stof(val);
            else if (key == "hitbox_radius")
                _radius = std::stof(val);
            else if (key == "accuracy")
                _accuracy = std::stoi(val);
            else if (key == "anim_time")
                _animTime = std::stof(val);
            else if (key == "SP_x")
                _sprite_x = parse_int_list(val);
            else if (key == "SP_y")
                _sprite_y = parse_int_list(val);
            else if (key == "SH_AM")
                _shoot_anim = parse_anim_frames(val);
            else if (key == "RD_AM")
                _reload_anim = parse_anim_frames(val);
            else if (key == "WLK_AM")
                _walk_anim = parse_anim_frames(val);
            else if (key == "SH_SD") {
                if (!val.empty()) {
                    _shootBf.emplace();
                    if (!_shootBf->loadFromFile(val)) {
                        _shootBf.reset();
                        if (isDebug)
                            std::cerr << "[Enemy] echec chargement son d'attaque : " << val
                                      << std::endl;
                    }
                }
            } else if (key == "HIT_SD") {
                if (!val.empty()) {
                    _hitBf.emplace();
                    if (!_hitBf->loadFromFile(val)) {
                        _hitBf.reset();
                        if (isDebug)
                            std::cerr << "[Enemy] echec chargement son de hit : " << val
                                      << std::endl;
                    }
                }
            } else if (key == "DEATH_SD") {
                if (!val.empty()) {
                    _deathBf.emplace();
                    if (!_deathBf->loadFromFile(val)) {
                        _deathBf.reset();
                        if (isDebug)
                            std::cerr << "[Enemy] echec chargement son de mort : " << val
                                      << std::endl;
                    }
                }
            } else if (key == "sprite") {
                _hasTexture = _texture.loadFromFile(val);
                if (!_hasTexture)
                    std::cerr << "Enemy: cannot load sprite " << val << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Enemy: invalid value for '" << key << "': " << val << std::endl;
        }
    }
    if (_hp <= 0)
        _hp = EnemyDefaults::HP;
    if (_ammo <= 0)
        _ammo = EnemyDefaults::AMMO;
    if (_dmg < 0)
        _dmg = EnemyDefaults::DMG;
    if (_dist <= 0.f)
        _dist = EnemyDefaults::FIRE_DISTANCE;
    if (_reshootTime < 0.f)
        _reshootTime = EnemyDefaults::RESHOOT_TIME;
    if (_reloadTime < 0.f)
        _reloadTime = EnemyDefaults::RELOAD_TIME;
    if (_speed < 0.f)
        _speed = EnemyDefaults::SPEED;
    if (_aggroDist <= 0.f)
        _aggroDist = EnemyDefaults::AGGRO_DISTANCE;
    if (_minDist < 0.f)
        _minDist = EnemyDefaults::MIN_DISTANCE;
    if (_height <= 0.f)
        _height = EnemyDefaults::HEIGHT;
    if (_radius <= 0.f)
        _radius = EnemyDefaults::HITBOX_RADIUS;
    if (_animTime <= 0.f)
        _animTime = EnemyDefaults::ANIM_TIME;
    _accuracy = std::clamp(_accuracy, 0, 100);

    if (isDebug)
        std::cout << "Enemy loaded: " << _name << " char='" << _char << "' hp=" << _hp
                  << " cols=" << _sprite_x.size() << " rows=" << _sprite_y.size() << std::endl;
}

sf::IntRect Enemy::rectAt(int col, int row) const {
    sf::Vector2u tex = _texture.getSize();
    if (_sprite_x.empty() || _sprite_y.empty())
        return sf::IntRect({0, 0}, {static_cast<int>(tex.x), static_cast<int>(tex.y)});
    int nc = static_cast<int>(_sprite_x.size()), nr = static_cast<int>(_sprite_y.size());
    col = std::clamp(col, 0, nc - 1);
    row = std::clamp(row, 0, nr - 1);
    int x = _sprite_x[col], y = _sprite_y[row];
    int w = (col + 1 < nc) ? _sprite_x[col + 1] - x
                           : (nc > 1 ? x - _sprite_x[col - 1] : static_cast<int>(tex.x) - x);
    int h = (row + 1 < nr) ? _sprite_y[row + 1] - y
                           : (nr > 1 ? y - _sprite_y[row - 1] : static_cast<int>(tex.y) - y);
    return sf::IntRect({x, y}, {w, h});
}

sf::IntRect Enemy::getFrame(const EnemyInstance& e) const {
    auto pick = [&](const std::vector<std::pair<int, int>>& anim, bool loop) {
        size_t idx = static_cast<size_t>(e.animTimer / _animTime);
        idx = loop ? idx % anim.size() : std::min(idx, anim.size() - 1);
        return rectAt(anim[idx].first, anim[idx].second);
    };
    if (e.state == EnemyState::Shoot && !_shoot_anim.empty())
        return pick(_shoot_anim, false);
    if (e.state == EnemyState::Reload && !_reload_anim.empty())
        return pick(_reload_anim, true);
    if (!_walk_anim.empty()) {
        if (e.state == EnemyState::Chase)
            return pick(_walk_anim, true);
        return rectAt(_walk_anim[0].first, _walk_anim[0].second);
    }
    return rectAt(0, 0);
}
