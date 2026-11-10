#include "../GameCore.hpp"

void GameCore::checkOptionsEvents(bool isDebug) {
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _binds.save();
            _window->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event, _discord);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape) {
                _binds.save();
                _state = GameState::Menu;
            }
        }
        _binds.handleEvent(*event, _discord);
    }
}

void GameCore::runOptions(bool isDebug) {
    _menu->stopMusic();
    _menu->playMusic(2);
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window->getWindow().isOpen() && _state == GameState::Options) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkOptionsEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 2);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _binds.displayBinds(_window->getWindow(), _menu->getFont(2), _menu->getColor(2),
                            _menu->getBColor(2), _menu->getBSize(2), _menu->getColor(6),
                            _menu->getBColor(6), _menu->getBSize(6));
        _window->getWindow().display();
    }
}
