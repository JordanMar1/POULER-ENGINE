#include "GameplayScreen.hpp"
#include "../Hud/HudBuilder.hpp"
#include "../Views/ViewManager.hpp"
#include <SFML/Window/Mouse.hpp>
#include <algorithm>

namespace {
sf::Vector2i windowCenter(const sf::RenderWindow& w) {
    return {static_cast<int>(w.getSize().x / 2), static_cast<int>(w.getSize().y / 2)};
}
} // namespace

void GameplayScreen::handleEvents(bool isDebug) {
    while (const std::optional event = win().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            win().close();
            _ctx.state = GameState::Exit;
            continue;
        }
        if (event->is<sf::Event::Resized>())
            ViewManager::applyPixelView(win());
        if (event->is<sf::Event::FocusGained>())
            sf::Mouse::setPosition(windowCenter(win()), win());
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            Weapon* w = _ctx.weapons.equipped();
            if (key->code == sf::Keyboard::Key::F3)
                _ctx.window.toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _ctx.window.toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape)
                _ctx.state = GameState::LevelChoice;
            if (w) {
                if (key->code == _ctx.binds.getKey("checkAmmo")) {
                    w->check();
                    _hud.triggerCheck();
                }
                if (key->code == _ctx.binds.getKey("reload"))
                    w->reload();
            }
            if (key->code == _ctx.binds.getKey("nextWeapon"))
                _ctx.weapons.switchWeapon(+1);
            if (key->code == _ctx.binds.getKey("prevWeapon"))
                _ctx.weapons.switchWeapon(-1);
            handleWeaponKeys(key->code);
            if (key->code == _ctx.binds.getKey("use"))
                _walls.use(_player.camera());
        }

        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            if (wheel->wheel == _ctx.binds.getMouseWheel("fastWeapon")) {
                if (wheel->delta > 0.f)
                    _ctx.weapons.switchWeapon(-1);
                else if (wheel->delta < 0.f)
                    _ctx.weapons.switchWeapon(+1);
            }
        }
    }
}

void GameplayScreen::handleShooting(float dt) {
    Weapon* w = _ctx.weapons.equipped();
    if (!w)
        return;
    const Camera& cam = _player.camera();
    int ammoBefore = w->getAmmo();
    if (sf::Keyboard::isKeyPressed(_shootKey) || sf::Mouse::isButtonPressed(_shootMouse))
        w->shoot();
    if (w->getAmmo() < ammoBefore) {
        const sf::Vector2u winSize = win().getSize();
        const float projScale = static_cast<float>(winSize.y) * 6.f;
        float enemyDist = _enemies.shoot(w->getDamage(), cam, _world, winSize);
        _walls.shoot(w->getDamage(), enemyDist, cam,
                     _world.eyeHeight(cam.posX, cam.posY) - cam.eyeDrop, projScale);
    }
    w->update(dt);
}

void GameplayScreen::handleWeaponKeys(sf::Keyboard::Key code) {
    const std::size_t count = std::min<std::size_t>(_ctx.weapons.size(), 10);

    for (std::size_t i = 0; i < count; i++) {
        if (code == _ctx.binds.getKey("Wp" + std::to_string(i + 1))) {
            _ctx.weapons.selectSlot(static_cast<int>(i));
            return;
        }
    }
}

void GameplayScreen::render(mapContent& level, float dt) {
    const Camera& cam = _player.camera();
    win().clear();
    _raycaster.render(win(), level, cam, _world, _walls);
    _enemies.draw(win(), cam, _raycaster, _world);
    _ctx.weapons.drawEquipped(win());
    _hud.render(win(), buildHudStats(_player.player(), _ctx.weapons.equipped()), dt);
    if (_heads && _player.player().maxHp > 0) {
        const int percent = static_cast<int>(_player.player().hp * 100 / _player.player().maxHp);
        for (const Head& head : *_heads)
            head.draw(win(), percent);
    }
    _ctx.menu.drawFps(win(), _ctx.window.getFps(), static_cast<int>(_ctx.fps.smoothed()));
    if (_isArena) {
        sf::Text waveText(_arenaFont, "Vague " + std::to_string(_arena.wave()), 32);
        waveText.setPosition({10.f, 40.f});
        win().draw(waveText);
    }
    win().display();
}

std::optional<bool> GameplayScreen::play(bool isDebug, Steam& st, bool isArena) {
    ViewManager::applyPixelView(win());
    std::optional<bool> end;
    _ctx.menu.stopMusic();
    mapContent& level = _ctx.map.getMap(_ctx.chosenLevel);
    level.playMusic();
    level.setMusicVol(_ctx.binds.getSettings().getMusicVolume());
    sf::Clock clock;
    _world.setLevel(level);
    _isArena = isArena;
    if (isArena) {
        _arena.reset(level._mapArray);
        _enemies.spawn({});
        _arenaFont = _ctx.menu.getFont(3, true);
    } else {
        _enemies.spawn(level._mapArray);
    }
    _walls.spawn(level._mapArray);
    win().setMouseCursorVisible(false);
    win().setMouseCursorGrabbed(true);
    sf::Mouse::setPosition(windowCenter(win()), win());
    _player.setup(level);
    _ctx.weapons.resetAll();
    _ctx.fps.reset();
    _shootKey = _ctx.binds.getKey("shoot");
    _shootMouse = _ctx.binds.getMouseButton("shootMouse");
    clock.restart();
    while (win().isOpen() && _ctx.state == GameState::Playing) {
        float dt = std::min(clock.restart().asSeconds(), 0.05f);
        _ctx.fps.update();
        handleEvents(isDebug);
        _player.update(dt, _world, _ctx.binds, win());
        _enemies.update(dt, _player.player(), _world, _walls);
        if (isArena &&
            _arena.update(dt, _enemies, _player.player().getPosX(), _player.player().getPosY()))
            _ctx.weapons.resetAll();
        _walls.update(dt);
        handleShooting(dt);
        st.update();
        render(level, dt);
        if (_player.player().hp <= 0) {
            _player.player().hp = _player.player().maxHp;
            _ctx.state = GameState::LevelChoice;
            end = false;
        }
        if (level._mapArray[_player.player().posY][_player.player().posX] == 'e') {
            _player.player().hp = _player.player().maxHp;
            _ctx.state = GameState::LevelChoice;
            end = true;
        }
    }
    level.stopMusic();
    win().setMouseCursorVisible(true);
    win().setMouseCursorGrabbed(false);
    _ctx.state = GameState::LevelChoice;
    return end;
}
