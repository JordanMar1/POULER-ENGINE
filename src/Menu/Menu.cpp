#include "Menu.hpp"
#include "../Error/Error.hpp"
#include "MenuButton.hpp"
#include <iostream>

Menu::Menu(std::vector<std::string> content, bool isDebug)
{
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("sprite") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_image.loadFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load background image" << content[i+1] << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("music") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "MUSIC FOUND : " << content[i + 1] << std::endl;
            if (!_music.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load menu's music" << std::endl;
                throw Error::FileFailureException();
            }
        }
        if (content[i].compare("font") == 0 && i + 1 < content.size()) {
            if (isDebug)
                std::cout << "BACKGROUND FOUND : " << content[i + 1] << std::endl;
            if (!_font.openFromFile(content[i + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load Menu's font" << std::endl;
                throw Error::FileFailureException();
            }
        }
    }
}

Menu::~Menu() {
}

void Menu::pushButton(std::vector<std::string> content, bool isDebug) {
    MenuButton button;
    for (int i = 0; i < content.size(); i++) {
        if (content[i].compare("x") == 0 && i + 1 < content.size())
            button._pos.first = std::atoi(content[i + 1].c_str());
        if (content[i].compare("y") == 0 && i + 1 < content.size())
            button._pos.second = std::atoi(content[i + 1].c_str());
        if (content[i].compare("r") == 0 && i + 1 < content.size())
            std::get<0>(button._color) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("g") == 0 && i + 1 < content.size())
            std::get<1>(button._color) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("b") == 0 && i + 1 < content.size())
            std::get<2>(button._color) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("width") == 0 && i + 1 < content.size())
            button._size.first = std::atoi(content[i + 1].c_str());
        if (content[i].compare("height") == 0 && i + 1 < content.size())
            button._size.second = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text") == 0 && i + 1 < content.size())
            button._text = content[i + 1];
        if (content[i].compare("text_r") == 0 && i + 1 < content.size())
            std::get<0>(button._textColor) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_g") == 0 && i + 1 < content.size())
            std::get<1>(button._textColor) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_b") == 0 && i + 1 < content.size())
            std::get<2>(button._textColor) = std::atoi(content[i + 1].c_str());
        if (content[i].compare("id") == 0 && i + 1 < content.size())
            button.id = std::atoi(content[i + 1].c_str());
        if (content[i].compare("text_s") == 0 && i + 1 < content.size())
            button._textSize = std::atoi(content[i + 1].c_str());
        if (content[i].compare("scale") == 0 && i + 1 < content.size())
            button.scale = std::atof(content[i + 1].c_str());
    }
    if (isDebug) {
        std::cout << "ADDED MENU BUTTON :" << std::endl;
        std::cout << "X = " << button._pos.first << " Y = " << button._pos.second << std::endl;
        std::cout << "R = " << std::get<0>(button._color) << " G = " << std::get<1>(button._color) << " B = " << std::get<2>(button._color) << std::endl;
        std::cout << "Width = " << button._size.first << " Height = " << button._size.second;
        std::cout << " Text = " << button._text << std::endl;
        std::cout << "Text R = " << std::get<0>(button._textColor) << " Text G = " << std::get<1>(button._textColor) << " Text B: " << std::get<2>(button._textColor) << std::endl;
        std::cout << "Scale = " << button.scale << std::endl;
        std::cout << "id / Action = " << button.id << std::endl << std::endl;
    }
    _buttons.push_back(button);
}
