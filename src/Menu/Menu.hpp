#pragma once

#include "MenuButton.hpp"
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>
#include <vector>

class Menu {
    public:
        Menu(std::vector<std::string>, bool isDebug);
        ~Menu();
        void pushButton(std::vector<std::string> content, bool isDebug);
        void playMusic();
        void stopMusic();
        void drawImage(sf::RenderWindow &win, int i);
        void drawButtons(sf::RenderWindow &win);
        void drawFps(sf::RenderWindow &win, bool isFps, int Fc);
        int checkButtonClick(sf::RenderWindow &win, sf::RectangleShape rect, int id, bool clicked);
        int checkButtons(sf::RenderWindow &win, bool clicked);
        const sf::Font getFont(int ind) const;
    private:
        sf::Image _bg;
        sf::Image _options;
        sf::Image _lvlSelect;
        sf::Image _wpSelect;
        std::optional<sf::Music> _music;
        sf::Font  _menuFont;
        sf::Font  _optFont = _menuFont;
        sf::Font  _lvlFont = _menuFont;
        sf::Font  _wpFont = _menuFont;
        std::vector<MenuButton> _buttons;
};
