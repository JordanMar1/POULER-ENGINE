#include "WeaponChoiceScreen.hpp"
#include "../Views/ViewManager.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

void WeaponChoiceScreen::handleEvents(bool isDebug) {
    const int n = static_cast<int>(_ctx.weapons.size());
    while (const std::optional event = win().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            win().close();
            _ctx.state = GameState::Exit;
            continue;
        }
        if (_ctx.binds.isRebinding()) {
            _ctx.binds.handleEvent(*event, _ctx.discord);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _ctx.window.toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _ctx.window.toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape)
                _ctx.state = GameState::LevelChoice;
            if (key->code == sf::Keyboard::Key::Up)
                _cursor = (_cursor >= 5) ? _cursor - 5 : n;
            if (key->code == sf::Keyboard::Key::Down)
                _cursor = (_cursor + 5 <= n) ? _cursor + 5 : n;
            if (key->code == sf::Keyboard::Key::Left)
                _cursor = (_cursor >= 1) ? _cursor - 1 : n;
            if (key->code == sf::Keyboard::Key::Right)
                _cursor = (_cursor + 1 <= n) ? _cursor + 1 : 0;
            if (key->code == sf::Keyboard::Key::Enter) {
                if (_cursor == n)
                    _ctx.state = GameState::Playing;
                else
                    _ctx.weapons.toggleSelected(_cursor,
                                                static_cast<size_t>(_player.player().maxWeapons));
            }
        }
    }
}

void WeaponChoiceScreen::drawWeapons(bool isArena) {
    int x = 50;
    int y = 50;
    for (size_t i = 0; i < _ctx.weapons.size(); i++) {
        Weapon& w = _ctx.weapons.at(i);
        w.drawSelect(win(), x, y,
            _ctx.weapons.isSelected(static_cast<int>(i)) ? (isArena ?sf::Color::Green : sf::Color::Red)
                                                                  : sf::Color::White,
                     static_cast<int>(i) == _cursor);
        if ((i + 1) % 5 == 0) {
            y += 50 + w.getIconHeight();
            x = 50;
        } else
            x += 50 + w.getIconWidth();
    }
}

void WeaponChoiceScreen::layoutPlayButton() {
    Menu& menu = _ctx.menu;
    sf::Vector2u windowSize = win().getSize();

    float buttonWidth = 150.f;
    float buttonHeight = 60.f;
    float margin = 30.f;
    sf::Vector2f buttonPos(windowSize.x - buttonWidth - margin,
                           windowSize.y - buttonHeight - margin);
    _button.setSize(sf::Vector2f(buttonWidth, buttonHeight));
    _button.setPosition(buttonPos);
    _button.setFillColor(sf::Color::White);
    _button.setOutlineThickness(2.f);
    _playText.reset();
    _playFont = menu.getFont(4);
    _playText.emplace(_playFont, "Pley", 24);
    _playText->setFillColor(menu.getColor(4));
    _playText->setOutlineColor(menu.getBColor(4));
    _playText->setOutlineThickness(menu.getBSize(4));
    sf::FloatRect textBounds = _playText->getLocalBounds();
    _playText->setOrigin(sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.f,
                                      textBounds.position.y + textBounds.size.y / 2.f));
    _playText->setPosition(
        sf::Vector2f(buttonPos.x + buttonWidth / 2.f, buttonPos.y + buttonHeight / 2.f));
    _buttonLayoutSize = windowSize;
}

void WeaponChoiceScreen::drawPlayButton(bool isArena) {
    if (!_playText || win().getSize() != _buttonLayoutSize)
        layoutPlayButton();
    _button.setOutlineColor(_cursor == static_cast<int>(_ctx.weapons.size()) ? (isArena ?sf::Color::Green : sf::Color::Red)
                                                                             : sf::Color::White);
    win().draw(_button);
    win().draw(*_playText);
}

void WeaponChoiceScreen::run(bool isDebug, Steam& st, bool isArena) {
    Menu& menu = _ctx.menu;
    ViewManager::applyMenuView(win());
    menu.stopMusic();
    menu.playMusic(4);
    _ctx.fps.reset();
    while (win().isOpen() && _ctx.state == GameState::WeaponChoice) {
        _ctx.fps.update();
        handleEvents(isDebug);
        win().clear();
        menu.drawImage(win(), 4);
        menu.drawFps(win(), _ctx.window.getFps(), static_cast<int>(_ctx.fps.smoothed()));
        drawWeapons(isArena);
        drawPlayButton(isArena);
        st.update();
        win().display();
    }
}
