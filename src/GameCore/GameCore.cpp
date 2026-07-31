#include "GameCore.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Sleep.hpp>
#include <memory>
#include <vector>
#include <iostream>
#include <cmath>

GameCore::GameCore(const GameData& gamedata, bool isDebug) {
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

// MAIN LOOP
void GameCore::run(bool isDebug) {
    _binds.load();
    while (_window->getWindow().isOpen() && _state != GameState::Exit) {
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
            runGame(isDebug);
            break;
        case GameState::Exit:
            return;
        default:
            break;
        }
    }
}

void GameCore::drawRaycast() {
    const std::vector<std::string>& map = _map->getMap(_choosedLevel)._mapArray;
    if (map.empty())
        return;
    sf::RenderWindow& window = _window->getWindow();
    sf::Vector2u winSize = window.getSize();
    float playerX = _player->getPosX();
    float playerY = _player->getPosY();
    float playerAngle = _player->getAngle();
    float rayAngleStep = FOV / static_cast<float>(RAY_COUNT);
    float startAngle = playerAngle - FOV / 2.f;
    float colWidth = static_cast<float>(winSize.x) / static_cast<float>(RAY_COUNT);
    sf::VertexArray floorCeiling(sf::PrimitiveType::TriangleStrip, 4);
    floorCeiling[0].position = {0.f, 0.f};
    floorCeiling[1].position = {static_cast<float>(winSize.x), 0.f};
    floorCeiling[0].color = sf::Color(40, 40, 60);
    floorCeiling[1].color = sf::Color(40, 40, 60);
    window.draw(floorCeiling);
    for (int i = 0; i < RAY_COUNT; i++) {
        float rayAngle = startAngle + i * rayAngleStep;
        float rayDirX = std::cos(rayAngle);
        float rayDirY = std::sin(rayAngle);
        float distance = 0.f;
        bool hitWall = false;
        float sampleX = playerX;
        float sampleY = playerY;
        float step = 0.02f;
        while (!hitWall && distance < MAX_DEPTH) {
            distance += step;
            sampleX = playerX + rayDirX * distance;
            sampleY = playerY + rayDirY * distance;
            int mapX = static_cast<int>(sampleX);
            int mapY = static_cast<int>(sampleY);
            if (mapY < 0 || mapY >= static_cast<int>(map.size()) || mapX < 0 ||
                mapX >= static_cast<int>(map[mapY].size())) {
                hitWall = true;
                distance = MAX_DEPTH;
            } else if (map[mapY][mapX] != '0' && map[mapY][mapX] != ' ') {
                hitWall = true;
            }
        }
        float correctedDist = distance * std::cos(rayAngle - playerAngle);
        if (correctedDist < 0.0001f)
            correctedDist = 0.0001f;
        float wallHeight = (winSize.y / correctedDist);
        if (wallHeight > winSize.y)
            wallHeight = static_cast<float>(winSize.y);
        float lineTop = (winSize.y - wallHeight) / 2.f;
        float lineBottom = lineTop + wallHeight;
        int shade = static_cast<int>(255 - std::min(255.f, correctedDist / MAX_DEPTH * 255.f));
        sf::Color wallColor(shade, shade, shade);
        sf::RectangleShape wallSlice(sf::Vector2f(colWidth + 1.f, lineBottom - lineTop));
        wallSlice.setPosition({i * colWidth, lineTop});
        wallSlice.setFillColor(wallColor);
        window.draw(wallSlice);
        sf::RectangleShape floorSlice(sf::Vector2f(colWidth + 1.f, winSize.y - lineBottom));
        floorSlice.setPosition({i * colWidth, lineBottom});
        floorSlice.setFillColor(sf::Color(70, 70, 70));
        window.draw(floorSlice);
    }
}

void GameCore::runGame(bool isDebug) {
    _menu->stopMusic();
    _map->getMap(_choosedLevel).playMusic();
    while (_window->getWindow().isOpen() && _state == GameState::Playing) {
        while (const std::optional event = _window->getWindow().pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                _window->getWindow().close();
                _state = GameState::Exit;
                continue;
            }
        }
        _window->getWindow().clear();
        drawRaycast();
        _window->getWindow().display();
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
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event);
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
        _binds.handleEvent(*event);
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
    for (int i = 0; i < _weapons.size(); i++) {
        _weapons[i].drawSelect(_window->getWindow(), x, y,
                               isToggledWeapon(i) ? sf::Color::Red : sf::Color::White,
                               i == _actualWeapon);
        if (i % 5 == 0 && i != 0) {
            y += 50 + _weapons[i].getIconHeight();
            x = 50;
        } else
            x += 50 + _weapons[i].getIconWidth();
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
    sf::Text text(font, "Play", 24);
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

// OPTIONS'S LOOP
void GameCore::checkOptionsEvents(bool isDebug) {
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _binds.save();
            _window->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        if (_binds.isRebinding()) {
            _binds.handleEvent(*event);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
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
    _menu->stopMusic();
    _menu->playMusic(2);
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window->getWindow().isOpen() && _state == GameState::Options) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;
        checkOptionsEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 2);
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _binds.displayBinds(_window->getWindow(), _menu->getFont(2), _menu->getColor(2),
                            _menu->getBColor(2), _menu->getBSize(2), _menu->getColor(6),
                            _menu->getBColor(6), _menu->getBSize(6));
        _window->getWindow().display();
    }
}

// LEVEL CHOICE'S LOOP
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

// MENU'S LOOP
void GameCore::checkMenuEvents(bool isDebug) {
    bool clicked = false;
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
        }
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouse->button == sf::Mouse::Button::Left)
                clicked = true;
        }
    }

    int res = _menu->checkButtons(_window->getWindow(), clicked);
    switch (res) {
    case 3:
        _state = GameState::Exit;
        _window->getWindow().close();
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

void GameCore::runMenu(bool isDebug) {
    _menu->stopMusic();
    _menu->playMusic(1);
    sf::Clock fpsClock;
    float smoothedFps = 0.f;
    const float smoothing = 0.9f;

    while (_window->getWindow().isOpen() && _state == GameState::Menu) {
        sf::Time dt = fpsClock.restart();
        float currentFps = 1.f / dt.asSeconds();
        smoothedFps = smoothing * smoothedFps + (1.f - smoothing) * currentFps;

        checkMenuEvents(isDebug);
        _window->getWindow().clear();
        _menu->drawImage(_window->getWindow(), 1);
        _menu->drawButtons(_window->getWindow());
        _menu->drawFps(_window->getWindow(), _window->getFps(), static_cast<int>(smoothedFps));
        _window->getWindow().display();
    }
}
