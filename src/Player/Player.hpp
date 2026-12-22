#pragma once

#include <vector>
#include <string>

class Player {
  public:
    Player(std::vector<std::string> content, bool isDebug);
    ~Player();
    int hp = 100;
    int maxHp = 100;
    double height = 1;
    double crouchHeight = -1.3;
    double speed = 12.0;
    double sprintSpeed = 16.0;
    double crouchSpeed = 10.0;
    double staminaCooldown = 30.0;
    double stamina = 100.0;
    double maxStamina = 100.0;
    double posX = 1.0;
    double posY = 1.0;
    double angle = 0.0;
    float crouchTime = 0.15f;
    double staminaConsumption = 25.0; // mets ton ancienne valeur
    double staminaRecovery = 15.0;    // pareil
    bool exhausted = false;
    double getPosX() const {
        return posX;
    }
    double getPosY() const {
        return posY;
    }
    double getAngle() const {
        return angle;
    }
    int maxWeapons = 2;
};
