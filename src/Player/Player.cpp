#include "Player.hpp"
#include <iostream>

Player::Player(std::vector<std::string> content, bool isDebug) {
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("hp") == 0 && i + 1 < content.size())
            hp = atoi(content[i + 1].c_str());
        if (content[i].compare("max_hp") == 0 && i + 1 < content.size())
            maxHp = atoi(content[i + 1].c_str());
        if (content[i].compare("height") == 0 && i + 1 < content.size())
            height = atof(content[i + 1].c_str());
        if (content[i].compare("crouch_height") == 0 && i + 1 < content.size())
            crouchHeight = atof(content[i + 1].c_str());
        if (content[i].compare("stamina") == 0 && i + 1 < content.size())
            stamina = atof(content[i + 1].c_str());
        if (content[i].compare("speed") == 0 && i + 1 < content.size())
            speed = atof(content[i + 1].c_str());
        if (content[i].compare("crouch_speed") == 0 && i + 1 < content.size())
            crouchSpeed = atof(content[i + 1].c_str());
        if (content[i].compare("sprint_speed") == 0 && i + 1 < content.size())
            sprintSpeed = atof(content[i + 1].c_str());
        if (content[i].compare("stamina_cooldown") == 0 && i + 1 < content.size())
            staminaCooldown = atof(content[i + 1].c_str());
        if (content[i].compare("max_weapons") == 0 && i + 1 < content.size())
            maxWeapons = atoi(content[i + 1].c_str());
        if (content[i].compare("crouch_time") == 0 && i + 1 < content.size())
            crouchTime = atof(content[i + 1].c_str());
        if (content[i].compare("crouch_height") == 0 && i + 1 < content.size())
            crouchHeight = - atof(content[i + 1].c_str());
    }
    if (isDebug) {
        std::cout << "FOUND PLAYER INFO:" << std::endl;
        std::cout << "HP: " << hp << " Max HP: " << maxHp << std::endl;
        std::cout << "Height: " << height << " Crouch Height: " << crouchHeight << std::endl;
        std::cout << "Speed: " << speed << " Crouch Speed: " << crouchSpeed
                  << " Sprint Speed: " << sprintSpeed << std::endl;
        std::cout << "Stamina: " << stamina << " Stamina Cooldown: " << staminaCooldown
                  << std::endl;
        std::cout << "Max Weapons: " << maxWeapons << std::endl;
        std::cout << "Crouch Speed: " << crouchSpeed << std::endl;
    }
}

Player::~Player() {
}
