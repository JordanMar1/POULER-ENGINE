#include "../GameCore.hpp"

void GameCore::checkOptionsEvents(bool isDebug) {
    auto& win = _window->getWindow();
    while (const std::optional event = win.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _binds.save();
            _binds.getSettings().save();
            win.close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event, _discord, win);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11) {
                _window->toggleFullscreen(isDebug);
                applySettings();
            }
            if (key->code == sf::Keyboard::Key::Escape) {
                _binds.save();
                _binds.getSettings().save();
                _state = GameState::Menu;
            }
        }
        _binds.handleEvent(*event, _discord, win);
    }
}

void GameCore::runBinds(bool isDebug, float smoothedFps) {
    (void)isDebug;
    auto& win = _window->getWindow();
    applyMenuView();
    win.clear();
    _menu->drawImage(win, 2);
    _menu->drawFps(win, _window->getFps(), static_cast<int>(smoothedFps));
    _binds.displayBinds(win, _menu->getFont(2), _menu->getColor(2), _menu->getBColor(2),
                        _menu->getBSize(2), _menu->getColor(6), _menu->getBColor(6),
                        _menu->getBSize(6));
    win.display();
}

void GameCore::applySettings() {
    Settings& s = _binds.getSettings();
    _window->getWindow().setFramerateLimit(static_cast<unsigned>(_binds.fps));
    _musicVolume = s.getMusicVolume();
    _menu->setMusicVol(_binds.getSettings().getMusicVolume());
    setEnemiesVolume(_binds.getSettings().getSfxVolume());
    _enemyVolume = _binds.getSettings().getSfxVolume();
    for (const auto& weapon : _weapons)
        weapon->setVolume(_binds.getSettings().getSfxVolume());
}

void GameCore::runOptions(bool isDebug) {
    _menu->stopMusic();
    _menu->playMusic(2);
    resetFps();

    while (_window->getWindow().isOpen() && _state == GameState::Options) {
        updateFps();
        runBinds(isDebug, _smoothedFps);
        if (_binds.getSettings().consumeChanged())
            applySettings();
        checkOptionsEvents(isDebug);
    }
}
