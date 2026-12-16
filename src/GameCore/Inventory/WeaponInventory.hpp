#pragma once

#include "../Common.hpp"

class WeaponInventory {
  public:
    void add(std::unique_ptr<Weapon> weapon);
    size_t size() const;
    Weapon& at(size_t i);
    void toggleSelected(int idx, size_t maxWeapons);
    bool isSelected(int idx) const;
    Weapon* equipped();
    void switchWeapon(int dir);
    void resetAll();
    void setVolume(int vol);
    void drawEquipped(sf::RenderWindow& win);

  private:
    std::vector<std::unique_ptr<Weapon>> _weapons;
    std::vector<int> _selected;
    int _equippedSlot = 0;
};
