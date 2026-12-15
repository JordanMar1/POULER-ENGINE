#include "WeaponInventory.hpp"

void WeaponInventory::add(std::unique_ptr<Weapon> weapon) {
    _weapons.push_back(std::move(weapon));
}

size_t WeaponInventory::size() const {
    return _weapons.size();
}

Weapon& WeaponInventory::at(size_t i) {
    return *_weapons[i];
}

void WeaponInventory::toggleSelected(int idx, size_t maxWeapons) {
    for (size_t i = 0; i < _selected.size(); i++) {
        if (_selected[i] == idx) {
            _selected.erase(_selected.begin() + i);
            return;
        }
    }
    if (_selected.size() == maxWeapons)
        return;
    _selected.push_back(idx);
}

bool WeaponInventory::isSelected(int idx) const {
    for (int s : _selected) {
        if (s == idx)
            return true;
    }
    return false;
}

Weapon* WeaponInventory::equipped() {
    if (_selected.empty())
        return nullptr;
    if (_equippedSlot >= static_cast<int>(_selected.size()))
        _equippedSlot = 0;
    return _weapons[_selected[_equippedSlot]].get();
}

void WeaponInventory::switchWeapon(int dir) {
    int n = static_cast<int>(_selected.size());
    if (n <= 1)
        return;
    Weapon* cur = equipped();
    if (cur && cur->getState() != WeaponState::Idle)
        return;
    _equippedSlot = ((_equippedSlot + dir) % n + n) % n;
}

void WeaponInventory::resetAll() {
    for (const auto& weapon : _weapons) {
        weapon->resetAmmo();
        weapon->resetMag();
    }
}

void WeaponInventory::setVolume(int vol) {
    for (const auto& weapon : _weapons)
        weapon->setVolume(vol);
}

void WeaponInventory::drawEquipped(sf::RenderWindow& win) {
    if (Weapon* w = equipped())
        w->draw(win);
}
