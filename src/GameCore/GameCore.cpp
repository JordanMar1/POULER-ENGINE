#include "GameCore.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/System/Sleep.hpp>
#include <memory>
#include <vector>
#include <iostream>
#include <cmath>
#include <algorithm>

GameCore::GameCore(const GameData& gamedata, bool isDebug) {
    std::vector<std::vector<std::string>> content = gamedata.getGameArray();

    _onTeleporter = false;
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
            _weapons.push_back(std::make_unique<Weapon>(content[i], isDebug));
        }
        if (content[i][0].compare("map") == 0)
            _map->pushMap(content[i], isDebug);
        if (content[i][0].compare("player") == 0)
            _player = std::make_unique<Player>(content[i], isDebug);
        if (content[i][0].compare("enemy") == 0)
            loadEnemyType(content[i], isDebug);
        if (content[i][0].compare("interface_item") == 0)
            _hud.load(content, isDebug);
        if (content[i][0].compare("head") == 0)
            std::cout << "head to add" << std::endl;
    }
}

HudStats GameCore::buildHudStats() {
    HudStats s;
    s.hp = _player->hp;
    s.maxHp = _player->maxHp;
    s.stamina = _player->stamina;
    s.maxStamina = _player->maxStamina;
    if (Weapon* w = getEquippedWeapon()) {
        s.hasWeapon = true;
        s.weaponName = w->getName();
        s.ammo = w->getAmmo();
        s.maxAmmo = w->getMaxAmmo();
        s.mag = w->getMag();
        s.maxMag = w->getMaxMag();
    }
    return s;
}

GameCore::~GameCore() {
}

// MAIN LOOP
void GameCore::run(bool isDebug) {
    _discord.initDiscord();
    std::string lvlPres = "Level - " + _map->getMap(_choosedLevel)._name;
    _binds.load();
    while (_window->getWindow().isOpen() && _state != GameState::Exit) {
        switch (_state) {
        case GameState::Menu:
            _discord.updatePresence("In Menu", "Waiting...");
            runMenu(isDebug);
            break;
        case GameState::Options:
            _discord.updatePresence("Changing Settings", "Waiting...");
            runOptions(isDebug);
            break;
        case GameState::LevelChoice:
            _discord.updatePresence("Choosing Level", "Waiting...");
            runLevelChoice(isDebug);
            break;
        case GameState::WeaponChoice:
            lvlPres = "Level choosed :" + _map->getMap(_choosedLevel)._name;
            _discord.updatePresence("Choosing Weapons", lvlPres.c_str());
            runWeaponChoice(isDebug);
            break;
        case GameState::Playing:
            lvlPres = "Level - " + _map->getMap(_choosedLevel)._name;
            _discord.updatePresence("Playing...", lvlPres.c_str());
            runGame(isDebug);
            break;
        case GameState::Exit:
            _discord.shutdownDiscord();
            return;
        default:
            break;
        }
    }
}

void GameCore::tryTeleport() {
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    int tx = static_cast<int>(_player->posX);
    int ty = static_cast<int>(_player->posY);
    if (ty < 0 || ty >= static_cast<int>(map.size()) || tx < 0 ||
        tx >= static_cast<int>(map[ty].size()))
        return;
    char c = map[ty][tx];
    if (!isTeleportChar(c)) {
        _onTeleporter = false;
        return;
    }
    if (_onTeleporter)
        return;
    for (int y = 0; y < static_cast<int>(map.size()); y++) {
        for (int x = 0; x < static_cast<int>(map[y].size()); x++) {
            if ((x == tx && y == ty) || map[y][x] != c)
                continue;
            _player->posX = x + 0.5f;
            _player->posY = y + 0.5f;
            _onTeleporter = true;
            return;
        }
    }
}

int GameCore::getTileHeight(int mapX, int mapY) const {
    const auto& currentLevel = _map->getMap(_choosedLevel);
    const auto& map = currentLevel._mapArray;
    const auto& heatmap = currentLevel._Heatmap;
    if (mapY < 0 || mapY >= static_cast<int>(map.size()) || mapX < 0 ||
        mapX >= static_cast<int>(map[mapY].size()))
        return 99;
    if (isWallChar(map[mapY][mapX]))
        return 99;
    if (mapY < static_cast<int>(heatmap.size()) && mapX < static_cast<int>(heatmap[mapY].size())) {
        return heatmap[mapY][mapX];
    }
    return 0;
}

bool GameCore::canWalkTo(float x, float y, int playerHeight) const {
    int targetHeight = getTileHeight(static_cast<int>(x), static_cast<int>(y));
    return targetHeight <= playerHeight + _map->getMap(_choosedLevel)._maxStepUp;
}

void GameCore::computeColumnRange(int startCol, int endCol, int colWidth, float startAngle,
                                  float rayAngleStep, float playerX, float playerY,
                                  float playerAngle, float camHeight, float projScale,
                                  const std::vector<std::string>& map, sf::Vector2u winSize,
                                  std::vector<RaySlice>& out) {
    const float HORIZON = static_cast<float>(winSize.y) / 2.f;
    const int mapH = static_cast<int>(map.size());
    for (int i = startCol; i < endCol; i++) {
        float rayAngle = startAngle + i * rayAngleStep;
        float cosCorrection = std::cos(rayAngle - playerAngle);
        if (std::fabs(cosCorrection) < 0.0001f)
            cosCorrection = 0.0001f;
        float rayDirX = std::cos(rayAngle);
        float rayDirY = std::sin(rayAngle);
        float screenX = static_cast<float>(i * colWidth);
        const float horizon = HORIZON + (screenX + colWidth * 0.5f - winSize.x * 0.5f) * _rollSlope;
        float topDrawn = static_cast<float>(winSize.y);
        float distance = 0.f;
        bool stopped = false;
        while (!stopped && distance < MAX_DEPTH) {
            distance += 0.03f + distance * 0.01f;
            float sampleX = playerX + rayDirX * distance;
            float sampleY = playerY + rayDirY * distance;
            int mapX = static_cast<int>(sampleX);
            int mapY = static_cast<int>(sampleY);
            float correctedDist = std::max(0.05f, distance * cosCorrection);
            float invDist = projScale / (correctedDist * 100.f);
            bool isWall =
                (mapY < 0 || mapY >= mapH || mapX < 0 ||
                 mapX >= static_cast<int>(map[mapY].size()) || isWallChar(map[mapY][mapX]));
            float worldH =
                isWall ? 99.f : getTileHeight(mapX, mapY) * _map->getMap(_choosedLevel)._stairSize;
            float y = horizon - (worldH - camHeight) * invDist;
            if (isWall) {
                _depth[i] = distance;
                float wallBaseY = HORIZON - (0.f - camHeight) * invDist;
                if (wallBaseY > topDrawn)
                    wallBaseY = topDrawn;
                float wallTopY = std::max(0.f, y);
                if (wallBaseY > wallTopY) {
                    int shade =
                        static_cast<int>(255 - std::min(255.f, distance / MAX_DEPTH * 255.f));
                    out.push_back(
                        {screenX, wallTopY, wallBaseY - wallTopY, sf::Color(shade, shade, shade)});
                }
                stopped = true;
            } else if (y < topDrawn) {
                if (y < 0.f)
                    y = 0.f;
                int shade = static_cast<int>(200 - std::min(150.f, distance / MAX_DEPTH * 150.f));
                out.push_back({screenX, y, topDrawn - y, sf::Color(shade, shade, shade)});
                topDrawn = y;
            }
        }
    }
}

void GameCore::drawRaycast() {
    auto& currentLevel = _map->getMap(_choosedLevel);
    const std::vector<std::string>& map = currentLevel._mapArray;
    if (map.empty())
        return;
    sf::RenderWindow& window = _window->getWindow();
    sf::Vector2u winSize = window.getSize();
    float playerX = _player->getPosX();
    float playerY = _player->getPosY();
    float playerAngle = _player->getAngle();
    float camX = playerX - std::sin(playerAngle) * _leanOffset;
    float camY = playerY + std::cos(playerAngle) * _leanOffset;
    const float EYE_OFFSET = 5.f;
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    int playerTileHeight = getTileHeight(static_cast<int>(playerX), static_cast<int>(playerY));
    float camHeight = playerTileHeight * _map->getMap(_choosedLevel)._stairSize + EYE_OFFSET;
    int numRays = std::max(1, static_cast<int>(winSize.x) / RAY_COL_WIDTH);
    float rayAngleStep = FOV / static_cast<float>(numRays);
    float startAngle = playerAngle - FOV / 2.f;
    sf::RectangleShape sky(
        sf::Vector2f(static_cast<float>(winSize.x), static_cast<float>(winSize.y)));
    sky.setFillColor(sf::Color(40, 40, 60));
    window.draw(sky);
    _depth.assign(numRays, MAX_DEPTH);
    unsigned int nThreads = std::max(1u, std::thread::hardware_concurrency());
    nThreads = std::min(nThreads, static_cast<unsigned int>(numRays));
    if (_buffers.size() != nThreads)
        _buffers.resize(nThreads);
    std::vector<std::thread> threads;
    threads.reserve(nThreads);
    int chunkSize = (numRays + nThreads - 1) / nThreads;
    for (unsigned int t = 0; t < nThreads; t++) {
        _buffers[t].clear();
        int startCol = static_cast<int>(t) * chunkSize;
        int endCol = std::min(numRays, startCol + chunkSize);
        if (startCol >= endCol)
            continue;
        threads.emplace_back(&GameCore::computeColumnRange, this, startCol, endCol, RAY_COL_WIDTH,
                             startAngle, rayAngleStep, camX, camY, playerAngle, camHeight,
                             PROJ_SCALE, std::cref(map), winSize, std::ref(_buffers[t]));
    }
    for (auto& th : threads)
        th.join();
    size_t total = 0;
    for (const auto& b : _buffers)
        total += b.size();
    sf::VertexArray quads(sf::PrimitiveType::Triangles, total * 6);
    size_t idx = 0;
    const float w = static_cast<float>(RAY_COL_WIDTH);
    for (const auto& buf : _buffers) {
        for (const auto& s : buf) {
            const float x0 = s.x, x1 = s.x + w;
            const float y0 = s.yTop, y1 = s.yTop + s.height;
            quads[idx + 0].position = sf::Vector2f(x0, y0);
            quads[idx + 1].position = sf::Vector2f(x1, y0);
            quads[idx + 2].position = sf::Vector2f(x1, y1);
            quads[idx + 3].position = sf::Vector2f(x1, y1);
            quads[idx + 4].position = sf::Vector2f(x0, y1);
            quads[idx + 5].position = sf::Vector2f(x0, y0);
            for (int k = 0; k < 6; k++)
                quads[idx + k].color = s.color;
            idx += 6;
        }
    }
    window.draw(quads);
}

float GameCore::computeLeanOffset(float px, float py, float angle, float want) const {
    if (std::fabs(want) < 0.001f)
        return 0.f;
    const float sign = want < 0.f ? -1.f : 1.f;
    const float maxD = std::fabs(want);
    const float margin = 0.12f;
    const float step = 0.02f;
    const float rightX = -std::sin(angle);
    const float rightY = std::cos(angle);
    int pH = getTileHeight(static_cast<int>(px), static_cast<int>(py));
    float d = 0.f;
    while (d < maxD) {
        float next = std::min(maxD, d + step);
        float x = px + rightX * sign * (next + margin);
        float y = py + rightY * sign * (next + margin);
        if (!canWalkTo(x, y, pH))
            break;
        d = next;
    }
    return sign * d;
}

bool GameCore::isWalkable(float x, float y) {
    return !isWallChar(_map.get()->getMap(_choosedLevel)._mapArray[y][x]);
}
void GameCore::switchWeapon(int dir) {
    int n = (int)_selectedWeapons.size();
    if (n <= 1)
        return;
    Weapon* cur = getEquippedWeapon();
    if (cur && cur->getState() != WeaponState::Idle)
        return;
    _equippedSlot = ((_equippedSlot + dir) % n + n) % n;
}

void GameCore::checkGameEvents(bool isDebug) {
    while (const std::optional event = _window->getWindow().pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window->getWindow().close();
            _state = GameState::Exit;
            continue;
        }
        Weapon* w = getEquippedWeapon();
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F3)
                _window->toggleFps(isDebug);
            if (key->code == sf::Keyboard::Key::F11)
                _window->toggleFullscreen(isDebug);
            if (key->code == sf::Keyboard::Key::Escape)
                _state = GameState::LevelChoice;
            if (w) {
                if (key->code == _binds.getKey("checkAmmo")) {
                    w->check();
                    _hud.triggerCheck();
                }
                if (key->code == _binds.getKey("reload"))
                    w->reload();
            }
            if (key->code == _binds.getKey("nextWeapon"))
                switchWeapon(+1);
            if (key->code == _binds.getKey("prevWeapon"))
                switchWeapon(-1);
        }

        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            if (wheel->wheel == _binds.getMouseWheel("fastWeapon")) {
                if (wheel->delta > 0.f)
                    switchWeapon(-1);
                else if (wheel->delta < 0.f)
                    switchWeapon(+1);
            }
        }
    }
}

void GameCore::updatePlayer(float dt) {
    const float walkSpeed = 3.f;
    const float sprintMult = 1.6f;
    const float rotSpeed = 2.5f;
    auto down = [&](const char* id) { return sf::Keyboard::isKeyPressed(_binds.getKey(id)); };
    float moveSpeed = walkSpeed * (down("sprint") ? sprintMult : 1.f);
    float angle = _player->getAngle();
    float posX = _player->getPosX();
    float posY = _player->getPosY();
    int playerHeight = getTileHeight(static_cast<int>(posX), static_cast<int>(posY));
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        angle -= rotSpeed * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        angle += rotSpeed * dt;
    float dirX = std::cos(angle);
    float dirY = std::sin(angle);
    float newX = posX;
    float newY = posY;

    if (down("forward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        newX += dirX * moveSpeed * dt;
        newY += dirY * moveSpeed * dt;
    }
    if (down("backward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        newX -= dirX * moveSpeed * dt;
        newY -= dirY * moveSpeed * dt;
    }
    if (down("left")) {
        newX += dirY * moveSpeed * dt;
        newY -= dirX * moveSpeed * dt;
    }
    if (down("right")) {
        newX -= dirY * moveSpeed * dt;
        newY += dirX * moveSpeed * dt;
    }
    if (canWalkTo(newX, posY, playerHeight))
        posX = newX;
    if (canWalkTo(posX, newY, playerHeight))
        posY = newY;
    _player->angle = angle;
    _player->posX = posX;
    _player->posY = posY;
    const float leanSpeed = 8.f;
    const float maxLeanDist = 0.35f;
    const float maxRollRad = 0.14f;
    float leanTarget = 0.f;
    if (down("leanLeft"))
        leanTarget -= 1.f;
    if (down("leanRight"))
        leanTarget += 1.f;
    _lean += (leanTarget - _lean) * std::min(1.f, leanSpeed * dt);
    _leanOffset = computeLeanOffset(posX, posY, angle, _lean * maxLeanDist);
    _rollSlope = -(_leanOffset / maxLeanDist) * std::tan(maxRollRad);
    tryTeleport();
}

Weapon* GameCore::getEquippedWeapon() {
    if (_selectedWeapons.empty())
        return nullptr;
    if (_equippedSlot >= (int)_selectedWeapons.size())
        _equippedSlot = 0;
    return _weapons[_selectedWeapons[_equippedSlot]].get();
}

void GameCore::drawWeapon() {
    if (Weapon* w = getEquippedWeapon())
        w->draw(_window->getWindow());
}

void GameCore::runGame(bool isDebug) {
    _menu->stopMusic();
    _map->getMap(_choosedLevel).playMusic();
    sf::Clock clock;
    spawnEnemies();
    _lean = 0.f;
    _leanOffset = 0.f;
    _rollSlope = 0.f;
    while (_window->getWindow().isOpen() && _state == GameState::Playing) {
        float dt = clock.restart().asSeconds();
        checkGameEvents(isDebug);
        updatePlayer(dt);
        updateEnemies(dt);
        if (Weapon* w = getEquippedWeapon()) {
            int ammoBefore = w->getAmmo();
            if (sf::Keyboard::isKeyPressed(_binds.getKey("shoot")) ||
                sf::Mouse::isButtonPressed(_binds.getMouseButton("shootMouse")))
                w->shoot();
            if (w->getAmmo() < ammoBefore)
                shootEnemies(w->getDamage());
            w->update(dt);
        }
        _window->getWindow().clear();
        drawRaycast();
        drawEnemies();
        drawWeapon();
        _hud.render(_window->getWindow(), buildHudStats(), dt);
        _window->getWindow().display();
        if (_player->hp <= 0) {
            _player->hp = _player->maxHp;
            _state = GameState::LevelChoice;
        }
    }
    _map->getMap(_choosedLevel).stopMusic();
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
        _binds.handleEvent(*event, _discord);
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
            _binds.handleEvent(*event, _discord);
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
        _binds.handleEvent(*event, _discord);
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
