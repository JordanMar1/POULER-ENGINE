#include "OptionsScreen.hpp"
#include "../Views/ViewManager.hpp"

void OptionsScreen::handleEvents(bool isDebug) {
    auto& w = win();
    while (const std::optional event = w.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _ctx.binds.save();
            _ctx.binds.getSettings().save();
            w.close();
            _ctx.state = GameState::Exit;
            continue;
        }
        if (_ctx.binds.isRebinding()) {
            _ctx.binds.handleEvent(*event, _ctx.discord, w);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _ctx.window.toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11) {
                _ctx.window.toggleFullscreen(isDebug);
                _onSettingsChanged();
            }
            if (key->code == sf::Keyboard::Key::Escape) {
                _ctx.binds.save();
                _ctx.binds.getSettings().save();
                _ctx.state = GameState::Menu;
            }
        }
        _ctx.binds.handleEvent(*event, _ctx.discord, w);
    }
}

void OptionsScreen::drawBinds(float smoothedFps, Steam& st) {
    auto& w = win();
    Menu& menu = _ctx.menu;
    ViewManager::applyMenuView(w);
    w.clear();
    menu.drawImage(w, 2);
    menu.drawFps(w, _ctx.window.getFps(), static_cast<int>(smoothedFps));
    _ctx.binds.displayBinds(w, menu.getFont(2), menu.getColor(2), menu.getBColor(2),
                            menu.getBSize(2), menu.getColor(6), menu.getBColor(6),
                            menu.getBSize(6));
    st.update();
    w.display();
}

void OptionsScreen::run(bool isDebug, Steam& st, bool isArena) {
    _ctx.menu.stopMusic();
    _ctx.menu.playMusic(2);
    _ctx.fps.reset();

    while (win().isOpen() && _ctx.state == GameState::Options) {
        _ctx.fps.update();
        drawBinds(_ctx.fps.smoothed(), st);
        if (_ctx.binds.getSettings().consumeChanged())
            _onSettingsChanged();
        handleEvents(isDebug);
    }
}
