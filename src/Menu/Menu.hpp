#pragma once

#include "MenuButton.hpp"
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Color.hpp>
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
    void playMusic(int ind);
    void setMusicVol(int vol);
    void stopMusic();
    void drawImage(sf::RenderWindow& win, int i);
    void drawButtons(sf::RenderWindow& win);
    void drawFps(sf::RenderWindow& win, bool isFps, int Fc);
    int checkButtonClick(sf::RenderWindow& win, sf::RectangleShape rect, int id, bool clicked);
    int checkButtons(sf::RenderWindow& win, bool clicked);
    const sf::Font getFont(int ind, bool arenaValue = false) const;
    const sf::Color getColor(int ind, bool arenaValue = false) const;
    const sf::Color getBColor(int ind, bool arenaValue = false) const;
    const float getBSize(int ind) const;
    std::string getButtonLink(sf::RenderWindow& win, bool clicked);

  private:
    bool loadFont(sf::Font& font, const std::vector<std::string>& content, const std::string& key,
                  bool isDebug);
    void loadFonts(const std::vector<std::string>& content, bool isDebug);
    void setupColors(std::vector<std::string>, bool isDebug);
    sf::Image _bg;
    sf::Image _options;
    sf::Image _lvlSelect;
    sf::Image _wpSelect;
    std::optional<sf::Music> _music;
    std::optional<sf::Music> _lvlMusic;
    std::optional<sf::Music> _optMusic;
    std::optional<sf::Music> _wpMusic;
    sf::Font _menuFont;
    sf::Font _optFont = _menuFont;
    sf::Font _lvlFont = _menuFont;
    sf::Font _arenaFont = _menuFont;
    sf::Font _wpFont = _menuFont;
    sf::Color _optionsColor = sf::Color::White;
    sf::Color _optionsBColor = sf::Color::Black;
    sf::Color _weaponsColor = sf::Color::White;
    sf::Color _weaponsBColor = sf::Color::Black;
    sf::Color _levelColor = sf::Color::White;
    sf::Color _levelBColor = sf::Color::Black;
    sf::Color _selectedLColor = sf::Color::Red;
    sf::Color _selectedLBColor = sf::Color::Black;
    sf::Color _arenaColor = sf::Color::White;
    sf::Color _arenaBColor = sf::Color::Black;
    sf::Color _selectedAColor = sf::Color::Green;
    sf::Color _selectedABColor = sf::Color::Black;
    sf::Color _selectedOColor = sf::Color::Yellow;
    sf::Color _selectedOBColor = sf::Color::Black;
    float _optionsBSize = 1.0f;
    float _weaponsBSize = 1.0f;
    float _levelBSize = 1.0f;
    float _selectedLBSize = 1.0f;
    float _selectedOBSize = 0.7f;
    std::vector<MenuButton> _buttons;
};
