#include "Menu.hpp"
#include "../Error/Error.hpp"
#include "MenuButton.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>

Menu::Menu(std::vector<std::string> content, bool isDebug) {
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("background") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_bg.loadFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load background image" << content[i + 1] << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("options") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "OPTIONS'S BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_options.loadFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load background image" << content[i + 1] << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("weapon_select") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "OPTIONS'S BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_wpSelect.loadFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load background image" << content[i + 1] << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("level_select") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "OPTIONS'S BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_lvlSelect.loadFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load background image" << content[i + 1] << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("music") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "MUSIC FOUND : " << content[i + 1] << std::endl;
            _music.emplace();
            if (!_music->openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load menu's music" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("weapon_select_music") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "WEAPON MUSIC FOUND : " << content[i + 1] << std::endl;
            _wpMusic.emplace();
            if (!_wpMusic->openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load menu's music" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("level_select_music") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "LEVEL MUSIC FOUND : " << content[i + 1] << std::endl;
            _lvlMusic.emplace();
            if (!_lvlMusic->openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load menu's music" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("options_music") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "OPTIONS MUSIC FOUND : " << content[i + 1] << std::endl;
            _optMusic.emplace();
            if (!_optMusic->openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load menu's music" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("menu_font") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "MENU FONT FOUND : " << content[i + 1] << std::endl;
            if (!_menuFont.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load Menu's font" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("options_font") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "OPTIONS FONT FOUND : " << content[i + 1] << std::endl;
            if (!_optFont.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load Menu's font" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("weapon_choice_font") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "WEAPON SELECT FONT FOUND : " << content[i + 1] << std::endl;
            if (!_wpFont.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load Menu's font" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("level_choice_font") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "LEVEL SELECT FONT FOUND : " << content[i + 1] << std::endl;
            if (!_lvlFont.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load Menu's font" << std::endl;
                throw Error::FileFailureException();
            }
        }
    }
    setupColors(content, isDebug);
}

Menu::~Menu() {
}

void Menu::pushButton(std::vector<std::string> content, bool isDebug) {
    MenuButton button;
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("link") == 0 && i + 1 < content.size())
            button._link = content[i + 1];
        if (content[i].compare("x") == 0 && i + 1 < content.size())
            button._pos.x = std::atoi(content[i + 1].c_str());
        if (content[i].compare("y") == 0 && i + 1 < content.size())
            button._pos.y = std::atoi(content[i + 1].c_str());
        if (content[i].compare("r") == 0 && i + 1 < content.size())
            button._color.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("g") == 0 && i + 1 < content.size())
            button._color.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("b") == 0 && i + 1 < content.size())
            button._color.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("width") == 0 && i + 1 < content.size())
            button._size.x = std::atoi(content[i + 1].c_str());
        if (content[i].compare("height") == 0 && i + 1 < content.size())
            button._size.y = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text") == 0 && i + 1 < content.size())
            button._text = content[i + 1];
        if (content[i].compare("text_r") == 0 && i + 1 < content.size())
            button._textColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_g") == 0 && i + 1 < content.size())
            button._textColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_b") == 0 && i + 1 < content.size())
            button._textColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("id") == 0 && i + 1 < content.size())
            button.id = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_s") == 0 && i + 1 < content.size())
            button._textSize = std::atoi(content[i + 1].c_str());
        if (content[i].compare("scale") == 0 && i + 1 < content.size())
            button.scale =
                sf::Vector2f(std::atof(content[i + 1].c_str()), std::atof(content[i + 1].c_str()));
    }
    if (isDebug) {
        std::cout << "FOUND MENU BUTTON :" << std::endl;
        std::cout << "X = " << button._pos.x << " Y = " << button._pos.y << std::endl;
        std::cout << "R = " << button._color.r << " G = " << button._color.g
                  << " B = " << button._color.b << std::endl;
        std::cout << "Width = " << button._size.x << " Height = " << button._size.y;
        std::cout << " Text = " << button._text << std::endl;
        std::cout << "Text R = " << button._textColor.r << " Text G = " << button._textColor.g
                  << " Text B: " << button._textColor.b << std::endl;
        std::cout << "Scale = " << button.scale.x << std::endl;
        std::cout << "id / Action = " << button.id << std::endl << std::endl;
    }
    _buttons.push_back(button);
}

void Menu::playMusic(int ind) {
    if (ind == 1)
        if (_music.has_value()) {
            _music->setLooping(true);
            _music->play();
            return;
        }
    if (ind == 2) {
        if (_optMusic.has_value()) {
            _optMusic->setLooping(true);
            _optMusic->play();
            return;
        }
    }
    if (ind == 3) {
        if (_lvlMusic.has_value()) {
            _lvlMusic->setLooping(true);
            _lvlMusic->play();
            return;
        }
    } else {
        if (_wpMusic.has_value()) {
            _wpMusic->setLooping(true);
            _wpMusic->play();
            return;
        }
    }
}

void Menu::setMusicVol(int vol) {
    if (_music.has_value()) {
        _music->setVolume(vol);
    }
    if (_lvlMusic.has_value()) {
        _lvlMusic->setVolume(vol);
    }
    if (_wpMusic.has_value()) {
        _wpMusic->setVolume(vol);
    }
    if (_optMusic.has_value()) {
        _optMusic->setVolume(vol);
    }
}

void Menu::stopMusic() {
    if (_music.has_value()) {
        _music->setLooping(false);
        _music->stop();
    }
    if (_lvlMusic.has_value()) {
        _lvlMusic->setLooping(false);
        _lvlMusic->stop();
    }
    if (_wpMusic.has_value()) {
        _wpMusic->setLooping(false);
        _wpMusic->stop();
    }
    if (_optMusic.has_value()) {
        _optMusic->setLooping(false);
        _optMusic->stop();
    }
}

void Menu::drawImage(sf::RenderWindow& win, int i) {
    sf::Texture texture;
    if (i == 1) {
        if (!texture.loadFromImage(_bg))
            throw Error::FileContentFailureException();
    }
    if (i == 2) {
        if (!texture.loadFromImage(_options))
            throw Error::FileContentFailureException();
    }
    if (i == 3) {
        if (!texture.loadFromImage(_lvlSelect))
            throw Error::FileContentFailureException();
    }
    if (i == 4) {
        if (!texture.loadFromImage(_wpSelect))
            throw Error::FileContentFailureException();
    }
    sf::Sprite sprite(texture);
    win.draw(sprite);
}

void Menu::drawButtons(sf::RenderWindow& win) {
    for (int i = 0; i < _buttons.size(); i++) {
        sf::RectangleShape rect;
        rect.setSize(_buttons[i]._size);
        rect.setPosition(_buttons[i]._pos);
        rect.setScale(_buttons[i].scale);
        rect.setFillColor(_buttons[i]._color);
        win.draw(rect);
        sf::Text text(_menuFont);
        text.setString(_buttons[i]._text);
        text.setCharacterSize(_buttons[i]._textSize);
        text.setFillColor(_buttons[i]._textColor);
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(
            {bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
        text.setPosition({rect.getPosition().x + rect.getGlobalBounds().size.x / 2.f,
                          rect.getPosition().y + rect.getGlobalBounds().size.y / 2.f});
        win.draw(text);
    }
}

int Menu::checkButtonClick(sf::RenderWindow& win, sf::RectangleShape rect, int id, bool clicked) {
    sf::Vector2f mousePos = win.mapPixelToCoords(sf::Mouse::getPosition(win));
    if (clicked && rect.getGlobalBounds().contains(mousePos))
        return id;
    return 0;
}

int Menu::checkButtons(sf::RenderWindow& win, bool clicked) {
    for (int i = 0; i < _buttons.size(); i++) {
        sf::RectangleShape rect;
        rect.setSize(_buttons[i]._size);
        rect.setPosition(_buttons[i]._pos);
        rect.setScale(_buttons[i].scale);
        rect.setFillColor(_buttons[i]._color);
        if (checkButtonClick(win, rect, _buttons[i].id, clicked) != 0) {
            return _buttons[i].id;
        }
    }
    return 0;
}

std::string Menu::getButtonLink(sf::RenderWindow& win, bool clicked) {
    for (int i = 0; i < _buttons.size(); i++) {
        sf::RectangleShape rect;
        rect.setSize(_buttons[i]._size);
        rect.setPosition(_buttons[i]._pos);
        rect.setScale(_buttons[i].scale);
        rect.setFillColor(_buttons[i]._color);
        if (checkButtonClick(win, rect, _buttons[i].id, clicked) != 0) {
            return _buttons[i]._link;
        }
    }
    return 0;
}

void Menu::drawFps(sf::RenderWindow& win, bool isFps, int Fc) {
    if (!isFps)
        return;
    sf::Text fpsText(_menuFont, "FPS: ", 20);
    fpsText.setString("FPS: " + std::to_string(Fc));
    fpsText.setFillColor(sf::Color::Green);
    fpsText.setPosition({10, 10});
    win.draw(fpsText);
}

const sf::Font Menu::getFont(int ind) const {
    if (ind == 1)
        return _menuFont;
    if (ind == 2)
        return _optFont;
    if (ind == 3)
        return _lvlFont;
    else
        return _wpFont;
}

const sf::Color Menu::getColor(int ind) const {
    if (ind == 2)
        return _optionsColor;
    if (ind == 3)
        return _levelColor;
    if (ind == 4)
        return _weaponsColor;
    if (ind == 5)
        return _selectedLColor;
    return _selectedOColor;
}

const float Menu::getBSize(int ind) const {
    if (ind == 2)
        return _optionsBSize;
    if (ind == 3)
        return _levelBSize;
    if (ind == 4)
        return _weaponsBSize;
    if (ind == 5)
        return _selectedLBSize;
    return _selectedOBSize;
}

const sf::Color Menu::getBColor(int ind) const {
    if (ind == 2)
        return _optionsBColor;
    if (ind == 3)
        return _levelBColor;
    if (ind == 4)
        return _weaponsBColor;
    if (ind == 5)
        return _selectedLBColor;
    return _selectedOBColor;
}

void Menu::setupColors(std::vector<std::string> content, bool isDebug) {
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("weapon_select_text_r") == 0 && i + 1 < content.size())
            _weaponsColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_g") == 0 && i + 1 < content.size())
            _weaponsColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_b") == 0 && i + 1 < content.size())
            _weaponsColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_r") == 0 && i + 1 < content.size())
            _levelColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_g") == 0 && i + 1 < content.size())
            _levelColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_b") == 0 && i + 1 < content.size())
            _levelColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_r") == 0 && i + 1 < content.size())
            _optionsColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_g") == 0 && i + 1 < content.size())
            _optionsColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_b") == 0 && i + 1 < content.size())
            _optionsColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_or") == 0 && i + 1 < content.size())
            _weaponsBColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_og") == 0 && i + 1 < content.size())
            _weaponsBColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_ob") == 0 && i + 1 < content.size())
            _weaponsBColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_or") == 0 && i + 1 < content.size())
            _levelBColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_og") == 0 && i + 1 < content.size())
            _levelBColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("level_select_text_ob") == 0 && i + 1 < content.size())
            _levelBColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_or") == 0 && i + 1 < content.size())
            _optionsBColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_og") == 0 && i + 1 < content.size())
            _optionsBColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_ob") == 0 && i + 1 < content.size())
            _optionsBColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("options_text_o_size") == 0 && i + 1 < content.size())
            _optionsBSize = std::atof(content[i + 1].c_str());
        if (content[i].compare("level_select_text_o_size") == 0 && i + 1 < content.size())
            _levelBSize = std::atof(content[i + 1].c_str());
        if (content[i].compare("weapon_select_text_o_size") == 0 && i + 1 < content.size())
            _weaponsBSize = std::atof(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_r") == 0 && i + 1 < content.size())
            _selectedLColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_g") == 0 && i + 1 < content.size())
            _selectedLColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_b") == 0 && i + 1 < content.size())
            _selectedLColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_or") == 0 && i + 1 < content.size())
            _selectedLBColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_og") == 0 && i + 1 < content.size())
            _selectedLBColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_ob") == 0 && i + 1 < content.size())
            _selectedLBColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_lvl_o_size") == 0 && i + 1 < content.size())
            _selectedLBSize = std::atof(content[i + 1].c_str());
        if (content[i].compare("selected_opt_r") == 0 && i + 1 < content.size())
            _selectedOColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_g") == 0 && i + 1 < content.size())
            _selectedOColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_b") == 0 && i + 1 < content.size())
            _selectedOColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_or") == 0 && i + 1 < content.size())
            _selectedOBColor.r = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_og") == 0 && i + 1 < content.size())
            _selectedOBColor.g = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_ob") == 0 && i + 1 < content.size())
            _selectedOBColor.b = std::atoi(content[i + 1].c_str());
        if (content[i].compare("selected_opt_o_size") == 0 && i + 1 < content.size())
            _selectedOBSize = std::atof(content[i + 1].c_str());
    }
}
