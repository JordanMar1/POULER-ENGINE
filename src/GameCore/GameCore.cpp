#include "GameCore.hpp"
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Sleep.hpp>
#include <memory>
#include <vector>
#include <iostream>

GameCore::GameCore(GameData gamedata, bool isDebug) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    _map = std::make_unique<Map>();
    for (int i = 0; i < content.size(); i++) {
        if (content[i][0].compare("program") == 0)
            _window = std::make_unique<Window>(content[i], isDebug, _binds);
        if (content[i][0].compare("menu") == 0)
            _menu = std::make_unique<Menu>(content[i], isDebug);
        if (content[i][0].compare("menu_button") == 0)
            _menu->pushButton(content[i], isDebug);
        if (content[i][0].compare("weapon") == 0) {
            Weapon wp(content[i], isDebug);
            _weapons.push_back(wp);
        }
        if (content[i][0].compare("map") == 0)
            _map->pushMap(content[i], isDebug);
        if (content[i][0].compare("player") == 0)
            _player = std::make_unique<Player>(content[i], isDebug);
        if (content[i][0].compare("enemy") == 0)
            std::cout << "enemies to add" << std::endl;
        if (content[i][0].compare("interface_item") == 0)
            std::cout << "iterface items to add" << std::endl;
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add" << std::endl;
    }
}

GameCore::~GameCore() {
}

//MAIN LOOP
void GameCore::run(bool isDebug)
{
    _binds.load();
    while (_window.get()->getWindow().isOpen() && _state != GameState::Exit) {
        switch (_state) {
            case GameState::Menu:
                runMenu(isDebug);
                break;
            case GameState::Options:
                runOptions(isDebug);
                break;
            case GameState::LevelChoice:
                runLevelChoice(isDebug);
                break;
            case GameState::WeaponChoice:
                runWeaponChoice(isDebug);
                break;
            case GameState::Playing:
                // runGame(isDebug);
                break;
            case GameState::Exit:
                return;
            default:
                break;
        }
    }
}

// WEAPON CHOICE'S LOOP

void GameCore::checkWeaponChoiceEvents(bool isDebug) {
    while (const std::optional event = _window.get()->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window.get()->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event);
            continue;
        }
        if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape)
                _state = GameState::LevelChoice;
        }
        _binds.handleEvent(*event);
    }
}

void GameCore::runWeaponChoice(bool isDebug) {
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window.get()->getWindow().isOpen() && _state == GameState::WeaponChoice) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkWeaponChoiceEvents(isDebug);
        _window.get()->getWindow().clear();
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _window.get()->getWindow().display();
    }
}


//OPTIONS'S LOOP
void GameCore::checkOptionsEvents(bool isDebug) {
    while (const std::optional event = _window.get()->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _binds.save();
            _window.get()->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event);
            continue;
        }
        if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape) {
                _binds.save();
                _state = GameState::Menu;
            }
        }
        _binds.handleEvent(*event);
    }
}

void GameCore::runOptions(bool isDebug) {
    _menu.get()->stopMusic();
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window.get()->getWindow().isOpen() && _state == GameState::Options) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkOptionsEvents(isDebug);
        _window.get()->getWindow().clear();
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _binds.displayBinds(_window.get()->getWindow(), _menu.get()->getFont());
        _window.get()->getWindow().display();
    }
}

//LEVEL CHOICE'S LOOP
void GameCore::checkLevelChoiceEvents(bool isDebug) {
    while (const std::optional event = _window.get()->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window.get()->getWindow().close();
            _state = GameState::Exit;
        }
        if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Up)
                _choosedLevel = (_choosedLevel == 0) ? _map->getNbLvl() - 1 : _choosedLevel - 1;
            if (key->code == sf::Keyboard::Key::Down)
                _choosedLevel = (_choosedLevel + 1) % _map.get()->getNbLvl();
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
    _menu.get()->stopMusic();
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window.get()->getWindow().isOpen() && _state == GameState::LevelChoice) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkLevelChoiceEvents(isDebug);
        _window.get()->getWindow().clear();
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _map.get()->displayMaps(isDebug, _choosedLevel, _window.get()->getWindow(), _menu.get()->getFont());
        _window.get()->getWindow().display();
    }
}

//MENU'S LOOP
void GameCore::checkMenuEvents(bool isDebug)
{
    bool clicked = false;
    while (const std::optional event = _window.get()->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window.get()->getWindow().close();
            _state = GameState::Exit;
        }
        if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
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

    int res = _menu.get()->checkButtons(_window.get()->getWindow(), clicked);
    switch (res) {
        case 3:
            _state = GameState::Exit;
            _window.get()->getWindow().close();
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

void GameCore::runMenu(bool isDebug)
{
    _menu.get()->playMusic();
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window.get()->getWindow().isOpen() && _state == GameState::Menu) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;

        checkMenuEvents(isDebug);
        _window.get()->getWindow().clear();
        _menu.get()->drawBackground(_window.get()->getWindow());
        _menu.get()->drawButtons(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _window.get()->getWindow().display();
    }
}
