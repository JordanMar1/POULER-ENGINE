#include "Window.hpp"
#include "../Error/Error.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <string>
#include <vector>
#include <iostream>

Window::Window()
{}

Window::Window(GameData gameData, bool isDebug) {
    std::vector<std::vector<std::string>> content = gameData.getGameArray();
    _windowName = "Please Rename me it's ridiculous";
    _icon = sf::Image{};

    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0) {
            for (int j = 0; j < content[i].size(); j++) {
                if (content[i][j].compare("icon") == 0 && j + 1 < content[i].size()) {
                    if (isDebug)
                        std::cout << "FOUND ICON : " << content[i][j + 1] << std::endl;
                    if (!_icon.loadFromFile(content[i][j + 1])) {
                        if (isDebug)
                            std::cerr << "Unable to icon";
                        throw Error::FileFailureException();
                    }
                }
                if (content[i][j].compare("name") == 0 && j + 1 < content[i].size()) {
                    if (isDebug)
                        std::cout << "FOUND TITLE : " << content[i][j + 1] << std::endl;
                    _windowName = content[i][j + 1];
                }
            }
        }
    }
    _window.create(sf::VideoMode::getDesktopMode(), _windowName, sf::Style::Default, sf::State::Fullscreen);
    _window.setIcon(_icon.getSize(), _icon.getPixelsPtr());
    _window.setTitle(_windowName);
    _window.setFramerateLimit(60);
}

Window::~Window() {
}

Window::Window(std::vector<std::string> content, bool isDebug) {
    for (int j = 0; j < content.size(); j++) {
        if (content[j].compare("icon") == 0 && j + 1 < content.size()) {
            if (isDebug)
                std::cout << "FOUND ICON : " << content[j + 1] << std::endl;
            if (!_icon.loadFromFile(content[j + 1])) {
                if (isDebug)
                    std::cerr << "Unable to icon";
                throw Error::FileFailureException();
            }
        }
        if (content[j].compare("name") == 0 && j + 1 < content.size()) {
            if (isDebug)
                std::cout << "FOUND TITLE : " << content[j + 1] << std::endl;
            _windowName = content[j + 1];
        }
    }
}

sf::RenderWindow& Window::getWindow()
{
    return _window;
}

const sf::RenderWindow& Window::getWindow() const
{
    return _window;
}

void Window::toggleFullscreen(bool isDebug)
{
    if (fullscreenClock.getElapsedTime() < sf::milliseconds(150))
        return;
    if (!fullscreen) {
        _window.create(sf::VideoMode::getDesktopMode(), _windowName, sf::Style::Default, sf::State::Fullscreen);
        fullscreen = true;
    }
    else {
        _window.create(sf::VideoMode::getDesktopMode(), _windowName, sf::Style::Default, sf::State::Windowed);
        fullscreen = false;
    }
    _window.setIcon(_icon.getSize(), _icon.getPixelsPtr());
    _window.setTitle(_windowName);
    _window.setFramerateLimit(60);
    if (isDebug)
        std::cout << (fullscreen ? "ENABLED: Fullscreen" : "DISABLED: Fullscreen") << std::endl;
    fullscreenClock.restart();
}
