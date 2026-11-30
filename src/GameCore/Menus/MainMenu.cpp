#include "../GameCore.hpp"

void GameCore::runMenu(bool isDebug) {
    _menu->stopMusic();
    _menu->playMusic(1);
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window->getWindow().isOpen() && _state == GameState::Menu) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;

        checkMenuEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 1);
        _menu->drawButtons(_window->getWindow());
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _window->getWindow().display();
    }
}

void GameCore::checkMenuEvents(bool isDebug) {
    bool clicked = false;
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window->getWindow().close();
            _state = GameState::Exit;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
        }
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left)
                clicked = true;
        }
    }

    int res = _menu->checkButtons(_window->getWindow(), clicked);
    switch (res) {
    case 5:
        _state = GameState::Exit;
        _window->getWindow().close();
        break;
    case 4:
        openURL(_menu->getButtonLink(_window->getWindow(), clicked));
        break;
    case 3:
        _state = GameState::Credits;
        break;
    case 2:
        _state = GameState::Options;
        break;
    case 1:
        _state = GameState::LevelChoice;
        break;
    default:
        break;
    }
}
