#include "GameCore.hpp"
#include <SFML/Graphics/Color.hpp>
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
            if (key->code == sf::Keyboard::Key::Up)
                _actualWeapon = (_actualWeapon >= 5) ? _actualWeapon - 5 : _weapons.size();
            if (key->code == sf::Keyboard::Key::Down)
                _actualWeapon = (_actualWeapon + 5 <= _weapons.size()) ? _actualWeapon + 5 :  _weapons.size();
            if (key->code == sf::Keyboard::Key::Left)
                _actualWeapon = (_actualWeapon >= 1) ? _actualWeapon - 1 : _weapons.size();
            if (key->code == sf::Keyboard::Key::Right)
                _actualWeapon = (_actualWeapon + 1 <= _weapons.size() + 1) ? _actualWeapon + 1 : 0;
            if (key->code == sf::Keyboard::Key::Enter) {
                if (_actualWeapon == _weapons.size())
                    _state = GameState::LevelChoice;
                else
                    toggleWeapon();
            }
        }
        _binds.handleEvent(*event);
    }
}

bool GameCore::isToggledWeapon(int i)
{
    for (int j = 0; j < _selectedWeapons.size(); j++) {
        if (_selectedWeapons[j] == i)
            return true;
    }
    return false;
}

void GameCore::drawWeapons() {
    int x = 50;
    int y = 50;
    for (int i = 0; i < _weapons.size(); i++) {
        _weapons[i].drawSelect(_window.get()->getWindow(), x, y, isToggledWeapon(i) ? sf::Color::Red : sf::Color::White, i == _actualWeapon);
        if (i % 5 == 0 && i != 0) {
            y+=50 + _weapons[i].getIconHeight();
            x=50;
        } else
            x+=50 + _weapons[i].getIconWidth();
    }
}

void GameCore::drawPlayButton() {
    sf::Vector2u windowSize = _window.get()->getWindow().getSize();

    float buttonWidth = 150.f;
    float buttonHeight = 60.f;
    float margin = 30.f;
    sf::Vector2f buttonPos(windowSize.x - buttonWidth - margin, windowSize.y - buttonHeight - margin);
    sf::RectangleShape button(sf::Vector2f(buttonWidth, buttonHeight));
    button.setPosition(buttonPos);
    button.setFillColor(sf::Color::White);
    if (_actualWeapon == _weapons.size())
        button.setOutlineColor(sf::Color::Red);
    button.setOutlineThickness(2.f);
    const sf::Font& font = _menu.get()->getFont(4);
    sf::Text text(font, "Play", 24);
    text.setFillColor(_menu.get()->getColor(4));
    text.setOutlineColor(_menu.get()->getBColor(4));
    text.setOutlineThickness(_menu.get()->getBSize(4));
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.f, textBounds.position.y + textBounds.size.y / 2.f));
    text.setPosition(sf::Vector2f(buttonPos.x + buttonWidth / 2.f, buttonPos.y + buttonHeight / 2.f));
    _window.get()->getWindow().draw(button);
    _window.get()->getWindow().draw(text);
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
        _menu.get()->drawImage(_window.get()->getWindow(), 4);
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        drawWeapons();
        drawPlayButton();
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
        _menu.get()->drawImage(_window.get()->getWindow(), 2);
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _binds.displayBinds(_window.get()->getWindow(), _menu.get()->getFont(2), _menu.get()->getColor(2), _menu.get()->getBColor(2), _menu.get()->getBSize(2));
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
        _menu.get()->drawImage(_window.get()->getWindow(), 3);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _map->displayMaps(isDebug, _choosedLevel, _window->getWindow(), _menu->getFont(3), _menu->getColor(3), _menu->getBColor(3), _menu.get()->getBSize(3), _menu->getColor(5), _menu->getBColor(5), _menu->getBSize(5));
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
        _menu.get()->drawImage(_window.get()->getWindow(), 1);
        _menu.get()->drawButtons(_window.get()->getWindow());
        _menu.get()->drawFps(_window.get()->getWindow(), _window.get()->getFps(), static_cast<int>(smoothedFps));
        _window.get()->getWindow().display();
    }
}
