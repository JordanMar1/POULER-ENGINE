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

Window::Window(GameData gameData, bool isDebug) {
    std::vector<std::vector<std::string>> content = gameData.getGameArray();
    windowName = "I don't have a name";
    image = sf::Image{};

    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0) {
            for (int j = 0; j < content[i].size(); j++) {
                if (content[i][j].compare("icon") == 0 && j + 1 < content[i].size()) {
                    if (isDebug)
                        std::cout << "FOUND ICON : " << content[i][j + 1] << std::endl;
                    if (!image.loadFromFile(content[i][j + 1])) {
                        if (isDebug)
                            std::cerr << "Unable to load image";
                        throw Error::FileFailureException();
                    }
                }
                if (content[i][j].compare("name") == 0 && j + 1 < content[i].size()) {
                    if (isDebug)
                        std::cout << "FOUND TITLE : " << content[i][j + 1] << std::endl;
                    windowName = content[i][j + 1];
                }
            }
        }
    }
    window.create(sf::VideoMode::getDesktopMode(), windowName, sf::Style::Default, sf::State::Fullscreen);
    window.setIcon(image.getSize(), image.getPixelsPtr());
    window.setTitle(windowName);
    window.setFramerateLimit(60);
}

Window::~Window() {
}

sf::RenderWindow& Window::getWindow()
{
    return window;
}

const sf::RenderWindow& Window::getWindow() const
{
    return window;
}

void Window::toggleFullscreen(bool isDebug)
{
    if (fullscreenClock.getElapsedTime() < sf::milliseconds(150))
        return;
    if (!fullscreen) {
        window.create(sf::VideoMode::getDesktopMode(), windowName, sf::Style::Default, sf::State::Fullscreen);
        fullscreen = true;
    }
    else {
        window.create(sf::VideoMode::getDesktopMode(), windowName, sf::Style::Default, sf::State::Windowed);
        fullscreen = false;
    }
    window.setIcon(image.getSize(), image.getPixelsPtr());
    window.setTitle(windowName);
    window.setFramerateLimit(60);
    if (isDebug)
        std::cout << (fullscreen ? "ENABLED: Fullscreen" : "DISABLED: Fullscreen") << std::endl;
    fullscreenClock.restart();
}
