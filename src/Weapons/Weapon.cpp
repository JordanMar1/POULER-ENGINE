#include "Weapon.hpp"
#include "../Error/Error.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

std::string get_field(const std::vector<std::string>& block, const std::string& key) {
    for (size_t i = 0; i < block.size(); ++i) {
        if (block[i] == key) {
            if (i + 1 < block.size())
                return block[i + 1];
            return "";
        }
    }
    return "";
}

static std::vector<int> parse_int_list(const std::string& s, char sep = '-') {
    std::vector<int> result;
    if (s.empty())
        return result;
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
    if (s.empty())
        return frames;
    std::stringstream ss(s);
    std::string token;
    while (std::getline(ss, token, '-')) {
        auto comma = token.find(',');
        if (comma == std::string::npos)
            continue;
        int x = std::stoi(token.substr(0, comma));
        int y = std::stoi(token.substr(comma + 1));
        frames.push_back({x, y});
    }
    return frames;
}

Weapon::Weapon(const std::vector<std::string>& block, bool isDebug) {
    try {
        name = get_field(block, "name");
        std::string sprite_path = get_field(block, "sprite");
        std::string icon_path = get_field(block, "icon");
        if (!wpText.loadFromFile(sprite_path) || !iconText.loadFromFile(icon_path)) {
            if (isDebug)
                std::cout << "WARNING: Weapon texture not loaded";
        }
        std::string iHeight = get_field(block, "icon_height");
        iconHeight = iHeight.empty() ? 100 : std::stoi(iHeight);
        std::string iWidth = get_field(block, "icon_height");
        iconHeight = iWidth.empty() ? 350 : std::stoi(iWidth);
        std::string x_str = get_field(block, "x");
        x = x_str.empty() ? 800.f : std::stof(x_str);
        std::string y_str = get_field(block, "y");
        y = y_str.empty() ? 800.f : std::stof(y_str);
        std::string scale_x_str = get_field(block, "scale_x");
        scaleX = scale_x_str.empty() ? 3.5f : std::stof(scale_x_str);
        std::string scale_y_str = get_field(block, "scale_y");
        scaleY = scale_y_str.empty() ? 3.5f : std::stof(scale_y_str);
        std::string dmg_str = get_field(block, "dmg");
        dmg = dmg_str.empty() ? 0 : std::stoi(dmg_str);
        std::string ammo_str = get_field(block, "ammo");
        ammo = ammo_str.empty() ? 0 : std::stoi(ammo_str);
        maxAmmo = ammo;
        std::string mag_str = get_field(block, "mag");
        mag = mag_str.empty() ? 0 : std::stoi(mag_str);
        maxMag = mag;
        std::string fr_str = get_field(block, "firerate");
        firerate = fr_str.empty() ? 0.f : std::stof(fr_str);
        std::string fd_str = get_field(block, "fire_distance");
        fireDistance = fd_str.empty() ? 0.f : std::stof(fd_str);
        spriteX = parse_int_list(get_field(block, "SP_x"));
        spriteY = parse_int_list(get_field(block, "SP_y"));
        shootAnim = parse_anim_frames(get_field(block, "SH_AM"));
        checkAnim = parse_anim_frames(get_field(block, "CH_AM"));
        std::string check_time_str = get_field(block, "CH_TIME");
        checkTime = check_time_str.empty() ? 2.f : std::stof(check_time_str);
        std::string sh_sd_path = get_field(block, "SH_SD");
        if (!sh_sd_path.empty()) {
            shootBuffer.emplace();
            if (shootBuffer->loadFromFile(sh_sd_path))
                shootSound.emplace(*shootBuffer);
            else {
                shootBuffer.reset();
                if (isDebug)
                    std::cerr << "[Weapon] echec chargement son de tir: " << sh_sd_path
                              << std::endl;
            }
        }
        std::string st_str = get_field(block, "SH_TIME");
        shootTime = st_str.empty() ? 0.f : std::stof(st_str);
        reloadAnim = parse_anim_frames(get_field(block, "RD_AM"));
        std::string rd_sd_path = get_field(block, "RD_SD");
        if (!rd_sd_path.empty()) {
            reloadBuffer.emplace();
            if (reloadBuffer->loadFromFile(rd_sd_path))
                reloadSound.emplace(*reloadBuffer);
            else {
                reloadBuffer.reset();
                if (isDebug)
                    std::cerr << "[Weapon] echec chargement son de rechargement: " << rd_sd_path
                              << std::endl;
            }
        }
        std::string ch_sd_path = get_field(block, "CH_SD");
        if (!ch_sd_path.empty()) {
            checkBuffer.emplace();
            if (checkBuffer->loadFromFile(ch_sd_path))
                checkSound.emplace(*checkBuffer);
            else {
                checkBuffer.reset();
                if (isDebug)
                    std::cerr << "[Weapon] echec chargement son de check: " << ch_sd_path
                              << std::endl;
            }
        }
        std::string na_sd_path = get_field(block, "NA_SD");
        if (!na_sd_path.empty()) {
            noAmmoBuffer.emplace();
            if (noAmmoBuffer->loadFromFile(na_sd_path))
                noAmmoSound.emplace(*noAmmoBuffer);
            else {
                noAmmoBuffer.reset();
                if (isDebug)
                    std::cerr << "[Weapon] echec chargement son de munitions vides: " << ch_sd_path
                              << std::endl;
            }
        }
        std::string rt_str = get_field(block, "RD_TIME");
        reloadTime = rt_str.empty() ? 0.f : std::stof(rt_str);
    } catch (const std::exception& e) {
        if (isDebug)
            std::cerr << "[Weapon] erreur de parsing du bloc arme: " << e.what() << std::endl;
        throw Error::FileContentFailureException();
    }
    if (isDebug) {
        std::cout << "WEAPON FOUND: " << name << "\n"
                  << "    position     = (" << x << ", " << y << ")\n"
                  << "    scale        = (" << scaleX << ", " << scaleY << ")\n"
                  << "    dmg          = " << dmg << "\n"
                  << "    ammo         = " << ammo << " / " << maxAmmo << "\n"
                  << "    mag          = " << mag << " / " << maxMag << "\n"
                  << "    firerate     = " << firerate << "\n"
                  << "    fire_distance= " << fireDistance << "\n"
                  << "    shoot_time   = " << shootTime << "\n"
                  << "    reload_time  = " << reloadTime << "\n"
                  << "    check_time   = " << checkTime << "\n"
                  << "    shoot_sound  = " << (shootSound.has_value() ? "OK" : "absent") << "\n"
                  << "    reload_sound = " << (reloadSound.has_value() ? "OK" : "absent") << "\n"
                  << "    check_sound = " << (checkSound.has_value() ? "OK" : "absent") << std::endl
                  << std::endl;
    }
}

static std::string get_field(char** block, const std::string& key) {
    if (!block)
        return "";
    for (int i = 0; block[i]; i += 1) {
        if (std::string(block[i]) == key && block[i + 1])
            return std::string(block[i + 1]);
    }
    return "";
}

void Weapon::drawSelect(sf::RenderWindow& win, int x, int y,
                        sf::Color tint = sf::Color::Transparent, bool isActual = false) {
    try {
        sf::Sprite weapon(iconText);
        weapon.setPosition({(float)x, (float)y});
        sf::Vector2u texSize = iconText.getSize();
        if (isActual)
            weapon.setScale({iconWidth / (float)texSize.x, iconHeight / (float)texSize.y});
        else
            weapon.setScale(
                {(iconWidth * 1.1f) / (float)texSize.x, (iconHeight * 1.1f) / (float)texSize.y});
        weapon.setColor(tint);
        win.draw(weapon);
    } catch (const char* msg) {
        std::cout << "WARNING: WEAPON ICON NOT FOUND for weapon " << name;
    }
}

int Weapon::getIconHeight() const {
    return iconHeight;
}

int Weapon::getIconWidth() const {
    return iconWidth;
}

sf::IntRect Weapon::frameRect(std::pair<int, int> f) const {
    int col = f.first, row = f.second;
    if (col + 1 >= (int)spriteX.size() || row + 1 >= (int)spriteY.size())
        return sf::IntRect({0, 0}, {(int)wpText.getSize().x, (int)wpText.getSize().y});
    return sf::IntRect({spriteX[col], spriteY[row]},
                       {spriteX[col + 1] - spriteX[col], spriteY[row + 1] - spriteY[row]});
}

const std::vector<std::pair<int, int>>& Weapon::currentAnim() const {
    switch (state) {
    case WeaponState::Shooting:
        return shootAnim;
    case WeaponState::Reloading:
        return reloadAnim;
    case WeaponState::Checking:
        return checkAnim;
    default:
        return shootAnim;
    }
}

float Weapon::currentDuration() const {
    switch (state) {
    case WeaponState::Shooting:
        return shootTime;
    case WeaponState::Reloading:
        return reloadTime;
    case WeaponState::Checking:
        return checkTime;
    default:
        return 0.f;
    }
}

bool Weapon::shoot() {
    if (state != WeaponState::Idle || cooldown > 0.f)
        return false;
    if (ammo <= 0) {
        noAmmoSound->play();
        return false;
    }
    --ammo;
    state = WeaponState::Shooting;
    stateTimer = 0.f;
    cooldown = (firerate > 0.f) ? 1.f / firerate : 0.f;
    if (shootSound)
        shootSound->play();
    return true;
}

void Weapon::reload() {
    if (state != WeaponState::Idle || mag <= 0 || ammo == maxAmmo)
        return;
    state = WeaponState::Reloading;
    stateTimer = 0.f;
    if (reloadSound)
        reloadSound->play();
}

void Weapon::check() {
    if (state != WeaponState::Idle)
        return;
    state = WeaponState::Checking;
    stateTimer = 0.f;
    if (checkSound)
        checkSound->play();
}

void Weapon::update(float dt) {
    if (cooldown > 0.f)
        cooldown -= dt;
    if (state == WeaponState::Idle)
        return;

    stateTimer += dt;
    if (stateTimer >= currentDuration()) {
        if (state == WeaponState::Reloading) {
            --mag;
            ammo = maxAmmo;
        }
        state = WeaponState::Idle;
        stateTimer = 0.f;
    }
}

void Weapon::draw(sf::RenderWindow& win) {
    sf::Sprite sprite(wpText);

    const auto& anim = currentAnim();
    if (!anim.empty()) {
        size_t idx = 0; // Idle = frame 0
        float dur = currentDuration();
        if (state != WeaponState::Idle && dur > 0.f) {
            idx = (size_t)(stateTimer / dur * anim.size());
            if (idx >= anim.size())
                idx = anim.size() - 1;
        }
        sprite.setTextureRect(frameRect(anim[idx]));
    }

    sf::FloatRect b = sprite.getLocalBounds();
    sprite.setOrigin({b.size.x / 2.f, b.size.y});
    sprite.setScale({scaleX, scaleY});
    sprite.setPosition({x, y});
    win.draw(sprite);
}

const std::string& Weapon::getName() const {
    return name;
}

int Weapon::getAmmo() const {
    return ammo;
}

int Weapon::getMaxAmmo() const {
    return maxAmmo;
}

int Weapon::getMag() const {
    return mag;
}

int Weapon::getMaxMag() const {
    return maxMag;
}

void Weapon::resetAmmo() {
    ammo = maxAmmo;
}

void Weapon::resetMag() {
    mag = maxMag;
}

void Weapon::setVolume(int vol) {
    if (shootSound.has_value())
        shootSound->setVolume(vol);
    if (checkSound.has_value())
        checkSound->setVolume(vol);
    if (reloadSound.has_value())
        reloadSound->setVolume(vol);
    if (noAmmoSound.has_value())
        noAmmoSound->setVolume(vol);
}
