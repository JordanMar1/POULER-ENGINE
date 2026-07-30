#pragma once
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <string>
#include <optional>

class Weapon {
    public:
        Weapon(std::vector<std::string> block, bool isDebug);
        ~Weapon() = default;
        void drawSelect(sf::RenderWindow &win, int x, int y, sf::Color tint, bool isActual);
        int getIconWidth() const;
        int getIconHeight() const;
    private:
        std::string name;
        float x;
        float y;
        float scaleX;
        float scaleY;
        int dmg;
        int ammo;
        int maxAmmo;
        int mag;
        int maxMag;
        float firerate;
        float fireDistance;
        std::vector<int> spriteX;
        std::vector<int> spriteY;
        std::vector<std::pair<int,int>> shootAnim;
        std::vector<std::pair<int,int>> reloadAnim;
        std::vector<std::pair<int,int>> checkAnim;
        float shootTime;
        std::optional<sf::SoundBuffer> shootBuffer;
        std::optional<sf::SoundBuffer> reloadBuffer;
        std::optional<sf::Sound> shootSound;
        std::optional<sf::Sound> reloadSound;
        float reloadTime;
        float checkTime;
        sf::Texture wpText;
        sf::Texture iconText;
        int iconWidth = 350;
        int iconHeight = 100;
};
