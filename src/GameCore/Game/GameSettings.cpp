#include "../GameCore.hpp"

HudStats GameCore::buildHudStats() {
    HudStats s;
    s.hp = _player->hp;
    s.maxHp = _player->maxHp;
    s.stamina = _player->stamina;
    s.maxStamina = _player->maxStamina;
    if (Weapon* w = getEquippedWeapon()) {
        s.hasWeapon = true;
        s.weaponName = w->getName();
        s.ammo = w->getAmmo();
        s.maxAmmo = w->getMaxAmmo();
        s.mag = w->getMag();
        s.maxMag = w->getMaxMag();
    }
    return s;
}
