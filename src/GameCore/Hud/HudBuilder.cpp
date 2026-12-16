#include "HudBuilder.hpp"

HudStats buildHudStats(const Player& player, Weapon* equipped) {
    HudStats s;
    s.hp = player.hp;
    s.maxHp = player.maxHp;
    s.stamina = player.stamina;
    s.maxStamina = player.maxStamina;
    if (equipped) {
        s.hasWeapon = true;
        s.weaponName = equipped->getName();
        s.ammo = equipped->getAmmo();
        s.maxAmmo = equipped->getMaxAmmo();
        s.mag = equipped->getMag();
        s.maxMag = equipped->getMaxMag();
    }
    return s;
}
