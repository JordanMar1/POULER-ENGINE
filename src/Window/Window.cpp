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

Window::Window() {
}

Window::~Window() {
}

Window::Window(std::vector<std::string> content, bool isDebug, Binds binds) {
    for (int j = 0; j < content.size(); j++) {
        if (content[j].compare("icon") == 0 && j + 1 < content.size()) {
            if (isDebug)
                std::cout << "FOUND ICON : " << content[j + 1] << std::endl;
            if (!_icon.loadFromFile(content[j + 1])) {
                if (isDebug)
                    std::cerr << "Unable to load icon";
                throw Error::FileFailureException();
            }
        }
        if (content[j].compare("name") == 0 && j + 1 < content.size()) {
            if (isDebug)
                std::cout << "FOUND TITLE : " << content[j + 1] << std::endl;
            _windowName = content[j + 1];
        }
    }
    sf::VideoMode vm({binds.windowWidth, binds.windowHeight}, 32);
    _window.create(vm, _windowName, sf::Style::Default, sf::State::Fullscreen);
    _window.setIcon(_icon);
    _window.setFramerateLimit(binds.fps);
}

sf::RenderWindow& Window::getWindow() {
    return _window;
}

const sf::RenderWindow& Window::getWindow() const {
    return _window;
}

void Window::toggleFullscreen(bool isDebug) {
    if (!_fullscreen) {
        _window.create(sf::VideoMode::getDesktopMode(), _windowName, sf::Style::Default,
                       sf::State::Fullscreen);
        _fullscreen = true;
    } else {
        _window.create(sf::VideoMode::getDesktopMode(), _windowName, sf::Style::Default,
                       sf::State::Windowed);
        _fullscreen = false;
    }
    _window.setIcon(_icon.getSize(), _icon.getPixelsPtr());
    _window.setTitle(_windowName);
    _window.setFramerateLimit(60);
    if (isDebug)
        std::cout << (_fullscreen ? "ENABLED: Fullscreen" : "DISABLED: Fullscreen") << std::endl;
}

void Window::toggleFps(bool isDebug) {
    _fps = !_fps;
    if (isDebug)
        std::cout << (_fullscreen ? "ENABLED: Fps" : "DISABLED: Fps") << std::endl;
}

const bool Window::getFps() const {
    return _fps;
}
