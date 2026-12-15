#include "../GameCore.hpp"

void GameCore::checkLevelChoiceEvents(bool isDebug) {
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
            if (key->code == sf::Keyboard::Key::Up)
                _choosedLevel = (_choosedLevel == 0) ? _map->getNbLvl() - 1 : _choosedLevel - 1;
            if (key->code == sf::Keyboard::Key::Down)
                _choosedLevel = (_choosedLevel + 1) % _map->getNbLvl();
            if (key->code == sf::Keyboard::Key::Enter)
                _state = GameState::WeaponChoice;
            if (key->code == sf::Keyboard::Key::Escape) {
                _choosedLevel = 0;
                _state = GameState::Menu;
            }
        }
    }
}

void GameCore::runLevelChoice(bool isDebug) {
    applyMenuView();
    _menu->stopMusic();
    _menu->playMusic(3);
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window->getWindow().isOpen() && _state == GameState::LevelChoice) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkLevelChoiceEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 3);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _map->displayMaps(isDebug, _choosedLevel, _window->getWindow(), _menu->getFont(3),
                          _menu->getColor(3), _menu->getBColor(3), _menu->getBSize(3),
                          _menu->getColor(5), _menu->getBColor(5), _menu->getBSize(5));
        _window->getWindow().display();
    }
}
