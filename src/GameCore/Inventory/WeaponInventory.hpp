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
    void selectSlot(int slot);
    bool isSwitching() const;
    void resetAll();
    void setVolume(int vol);
    void drawEquipped(sf::RenderWindow& win);

  private:
    enum class SwitchPhase { None, Lowering, Raising };

    static constexpr float LowerDuration = 0.15f;
    static constexpr float RaiseDuration = 0.20f;
    float updateSwitch();
    void startSwitch(int target);
    std::vector<std::unique_ptr<Weapon>> _weapons;
    std::vector<int> _selected;
    int _equippedSlot = 0;
    int _pendingSlot = 0;
    SwitchPhase _phase = SwitchPhase::None;
    sf::Clock _switchClock;
};
