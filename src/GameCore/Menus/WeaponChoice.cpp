#include "../GameCore.hpp"

void GameCore::toggleWeapon() {
    for (int i = 0; i < _selectedWeapons.size(); i++) {
        if (_selectedWeapons[i] == _actualWeapon) {
            _selectedWeapons.erase(_selectedWeapons.begin() + i);
            return;
        }
    }
    if (_selectedWeapons.size() == _player->maxWeapons)
        return;
    else {
        _selectedWeapons.push_back(_actualWeapon);
    }
}

void GameCore::checkWeaponChoiceEvents(bool isDebug) {
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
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
            if (key->code == sf::Keyboard::Key::Escape)
                _state = GameState::LevelChoice;
            if (key->code == sf::Keyboard::Key::Up)
                _actualWeapon = (_actualWeapon >= 5) ? _actualWeapon - 5 : _weapons.size();
            if (key->code == sf::Keyboard::Key::Down)
                _actualWeapon =
                    (_actualWeapon + 5 <= _weapons.size()) ? _actualWeapon + 5 : _weapons.size();
            if (key->code == sf::Keyboard::Key::Left)
                _actualWeapon = (_actualWeapon >= 1) ? _actualWeapon - 1 : _weapons.size();
            if (key->code == sf::Keyboard::Key::Right)
                _actualWeapon = (_actualWeapon + 1 <= _weapons.size() + 1) ? _actualWeapon + 1 : 0;
            if (key->code == sf::Keyboard::Key::Enter) {
                if (_actualWeapon == _weapons.size())
                    _state = GameState::Playing;
                else
                    toggleWeapon();
            }
        }
    }
}

bool GameCore::isToggledWeapon(int i) {
    for (int j = 0; j < _selectedWeapons.size(); j++) {
        if (_selectedWeapons[j] == i)
            return true;
    }
    return false;
}

void GameCore::drawWeapons() {
    int x = 50;
    int y = 50;
    for (size_t i = 0; i < _weapons.size(); i++) {
        _weapons[i]->drawSelect(_window->getWindow(), x, y,
                                isToggledWeapon(i) ? sf::Color::Red : sf::Color::White,
                                i == _actualWeapon);
        if (i % 5 == 0 && i != 0) {
            y += 50 + _weapons[i]->getIconHeight();
            x = 50;
        } else
            x += 50 + _weapons[i]->getIconWidth();
    }
}

void GameCore::drawPlayButton() {
    sf::Vector2u windowSize = _window->getWindow().getSize();

    float buttonWidth = 150.f;
    float buttonHeight = 60.f;
    float margin = 30.f;
    sf::Vector2f buttonPos(windowSize.x - buttonWidth - margin,
                           windowSize.y - buttonHeight - margin);
    sf::RectangleShape button(sf::Vector2f(buttonWidth, buttonHeight));
    button.setPosition(buttonPos);
    button.setFillColor(sf::Color::White);
    if (_actualWeapon == _weapons.size())
        button.setOutlineColor(sf::Color::Red);
    button.setOutlineThickness(2.f);
    const sf::Font& font = _menu->getFont(4);
    sf::Text text(font, "Pley", 24);
    text.setFillColor(_menu->getColor(4));
    text.setOutlineColor(_menu->getBColor(4));
    text.setOutlineThickness(_menu->getBSize(4));
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.f,
                                textBounds.position.y + textBounds.size.y / 2.f));
    text.setPosition(
        sf::Vector2f(buttonPos.x + buttonWidth / 2.f, buttonPos.y + buttonHeight / 2.f));
    _window->getWindow().draw(button);
    _window->getWindow().draw(text);
}

void GameCore::runWeaponChoice(bool isDebug) {
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    applyMenuView();
    _menu->stopMusic();
    _menu->playMusic(4);
    while (_window->getWindow().isOpen() && _state == GameState::WeaponChoice) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkWeaponChoiceEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 4);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        drawWeapons();
        drawPlayButton();
        _window->getWindow().display();
    }
}
