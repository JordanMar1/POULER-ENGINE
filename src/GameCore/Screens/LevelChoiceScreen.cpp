#include "LevelChoiceScreen.hpp"
#include "../Views/ViewManager.hpp"
#include <SFML/Window/Keyboard.hpp>

void LevelChoiceScreen::handleEvents(bool isDebug) {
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
            if (key->code == sf::Keyboard::Key::Z)
                _arenaValue = !_arenaValue;
            if (key->code == sf::Keyboard::Key::Up)
                _ctx.chosenLevel =
                    (_ctx.chosenLevel == 0) ? _ctx.map.getNbLvl() - 1 : _ctx.chosenLevel - 1;
            if (key->code == sf::Keyboard::Key::Down)
                _ctx.chosenLevel = (_ctx.chosenLevel + 1) % _ctx.map.getNbLvl();
            if (key->code == sf::Keyboard::Key::Enter)
                _ctx.state = GameState::WeaponChoice;
            if (key->code == sf::Keyboard::Key::Escape) {
                _ctx.chosenLevel = 0;
                _ctx.state = GameState::Menu;
            }
        }
    }
}

void LevelChoiceScreen::run(bool isDebug, Steam& st, bool isArena) {
    Menu& menu = _ctx.menu;
    ViewManager::applyMenuView(win());
    menu.stopMusic();
    menu.playMusic(3);
    _ctx.fps.reset();

    while (win().isOpen() && _ctx.state == GameState::LevelChoice) {
        _ctx.fps.update();
        handleEvents(isDebug);
        win().clear();
        menu.drawImage(win(), 3);
        menu.drawFps(win(), _ctx.window.getFps(), static_cast<int>(_ctx.fps.smoothed()));
        _ctx.map.displayMaps(isDebug, _ctx.chosenLevel, win(), menu.getFont(3, _arenaValue),
                             menu.getColor(3, _arenaValue), menu.getBColor(3, _arenaValue),
                             menu.getBSize(3), menu.getColor(5, _arenaValue),
                             menu.getBColor(5, _arenaValue), menu.getBSize(5));
        st.update();
        win().display();
    }
}
