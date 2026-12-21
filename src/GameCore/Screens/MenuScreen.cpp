#include "MenuScreen.hpp"
#include "../Views/ViewManager.hpp"
#include "../openURL/openURL.hpp"

void MenuScreen::run(bool isDebug, Steam& st, bool isArena) {
    ViewManager::applyMenuView(win());
    _ctx.menu.stopMusic();
    _ctx.menu.playMusic(1);
    _ctx.fps.reset();
    while (win().isOpen() && _ctx.state == GameState::Menu) {
        _ctx.fps.update();
        handleEvents(isDebug);
        win().clear();
        _ctx.menu.drawImage(win(), 1);
        _ctx.menu.drawButtons(win());
        _ctx.menu.drawFps(win(), _ctx.window.getFps(), static_cast<int>(_ctx.fps.smoothed()));
        st.update();
        win().display();
    }
}

void MenuScreen::handleEvents(bool isDebug) {
    bool clicked = false;
    while (const std::optional event = win().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            win().close();
            _ctx.state = GameState::Exit;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _ctx.window.toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _ctx.window.toggleFullscreen(isDebug);
        }
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left)
                clicked = true;
        }
    }

    int res = _ctx.menu.checkButtons(win(), clicked);
    switch (res) {
    case 5:
        _ctx.state = GameState::Exit;
        win().close();
        break;
    case 4:
        openURL(_ctx.menu.getButtonLink(win(), clicked));
        break;
    case 3:
        _ctx.state = GameState::Credits;
        break;
    case 2:
        _ctx.state = GameState::Options;
        break;
    case 1:
        _ctx.state = GameState::LevelChoice;
        break;
    default:
        break;
    }
}
