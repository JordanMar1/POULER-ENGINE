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
    _phase = SwitchPhase::None;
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
    int step = (dir > 0) - (dir < 0);
    startSwitch((_equippedSlot + step + n) % n);
}

void WeaponInventory::selectSlot(int slot) {
    if (slot < 0 || slot >= static_cast<int>(_selected.size()))
        return;
    startSwitch(slot);
}

void WeaponInventory::startSwitch(int target) {
    if (isSwitching())
        return;
    Weapon* cur = equipped();
    if (!cur || target == _equippedSlot || cur->getState() != WeaponState::Idle)
        return;
    _pendingSlot = target;
    _phase = SwitchPhase::Lowering;
    _switchClock.restart();
}

bool WeaponInventory::isSwitching() const {
    return _phase != SwitchPhase::None;
}

float WeaponInventory::updateSwitch() {
    if (_phase == SwitchPhase::Lowering) {
        float t = _switchClock.getElapsedTime().asSeconds() / LowerDuration;
        if (t < 1.f)
            return t * t;
        _equippedSlot = _pendingSlot;
        _phase = SwitchPhase::Raising;
        _switchClock.restart();
        return 1.f;
    }
    if (_phase == SwitchPhase::Raising) {
        float t = _switchClock.getElapsedTime().asSeconds() / RaiseDuration;
        if (t < 1.f)
            return (1.f - t) * (1.f - t);
        _phase = SwitchPhase::None;
    }
    return 0.f;
}

void WeaponInventory::resetAll() {
    _phase = SwitchPhase::None;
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
    float offset = updateSwitch();
    Weapon* w = equipped();
    if (!w)
        return;

    const sf::View previous = win.getView();
    sf::View shifted = previous;
    shifted.move(sf::Vector2f(0.f, -offset * previous.getSize().y * 0.5f));
    win.setView(shifted);
    w->draw(win);
    win.setView(previous);
}
