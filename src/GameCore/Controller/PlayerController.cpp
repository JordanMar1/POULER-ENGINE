#include "PlayerController.hpp"
#include "../RenderConfig.hpp"
#include <SFML/Window/Mouse.hpp>

using namespace rc;

namespace {
bool isTeleportChar(char c) {
    return c >= '0' && c <= '9';
}
} // namespace

void PlayerController::load(const std::vector<std::string>& content, bool isDebug) {
    _player = std::make_unique<Player>(content, isDebug);
}

void PlayerController::setup(const mapContent& level) {
    _cam.pitch = 0.f;
    _cam.leanOffset = 0.f;
    _cam.rollSlope = 0.f;
    _lean = 0.f;
    _crouchT = 0.f;
    _cam.eyeDrop = 0.f;
    _player->hp = _player->maxHp;
    _player->stamina = _player->maxStamina;
    for (size_t i = 0; i < level._mapArray.size(); i++) {
        size_t pos = level._mapArray[i].find('S');
        if (pos != std::string::npos) {
            _player->posY = i;
            _player->posX = pos;
            break;
        }
    }
    refreshCamera();
}

void PlayerController::refreshCamera() {
    _cam.posX = _player->getPosX();
    _cam.posY = _player->getPosY();
    _cam.angle = _player->getAngle();
    _cam.x = _cam.posX - std::sin(_cam.angle) * _cam.leanOffset;
    _cam.y = _cam.posY + std::cos(_cam.angle) * _cam.leanOffset;
}

sf::Vector2f PlayerController::consumeMouseDelta(sf::RenderWindow& win) {
    if (!win.hasFocus())
        return {0.f, 0.f};

    sf::Vector2i center(static_cast<int>(win.getSize().x / 2),
                        static_cast<int>(win.getSize().y / 2));
    sf::Vector2i pos = sf::Mouse::getPosition(win);
    sf::Vector2f d(static_cast<float>(pos.x - center.x), static_cast<float>(pos.y - center.y));
    sf::Mouse::setPosition(center, win);
    return d;
}

void PlayerController::tryTeleport(const mapContent& level) {
    const auto& map = level._mapArray;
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

void PlayerController::update(float dt, const LevelWorld& world, Binds& binds,
                              sf::RenderWindow& win) {
    const float BASE_SENS = 0.0005f;
    sf::Vector2f d = consumeMouseDelta(win);
    auto down = [&](const char* id) { return sf::Keyboard::isKeyPressed(binds.getKey(id)); };
    const bool crouching = down("crouch");
    const float crouchDrop = static_cast<float>(_player->height - _player->crouchHeight);
    const float crouchTime = _player->crouchTime;
    const float crouchStep = dt / crouchTime;
    _crouchT += std::clamp((crouching ? 1.f : 0.f) - _crouchT, -crouchStep, crouchStep);
    _cam.eyeDrop = crouchDrop * _crouchT;
    const float bodyHeight = static_cast<float>(_player->height) - crouchDrop * _crouchT;

    const bool forward = down("forward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
    const bool backward = down("backward") || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);
    const bool left = down("left");
    const bool right = down("right");
    const bool isMoving = forward || backward || left || right;

    const bool sprinting = down("sprint") && isMoving && !crouching &&
                           _player->stamina > 0.0 && !_player->exhausted;
    if (sprinting) {
        _player->stamina -= _player->staminaConsumption * dt;
        if (_player->stamina <= 0.0) {
            _player->stamina = 0.0;
            _player->exhausted = true;
        }
    } else {
        _player->stamina = std::min(_player->stamina + _player->staminaRecovery * dt,
                                    _player->maxStamina);
        if (_player->stamina >= _player->staminaCooldown)
            _player->exhausted = false;
    }

    const float standSpeed =
        static_cast<float>(sprinting ? _player->sprintSpeed : _player->speed);
    float moveSpeed =
        standSpeed + (static_cast<float>(_player->crouchSpeed) - standSpeed) * _crouchT;
    float angle = _player->getAngle();
    float posX = _player->getPosX();
    float posY = _player->getPosY();
    int playerHeight = world.tileHeight(static_cast<int>(posX), static_cast<int>(posY));
    angle += d.x * static_cast<float>(binds.getHSens()) * BASE_SENS;
    const float pxPerRad = static_cast<float>(win.getSize().x) / FOV;
    _cam.pitch -= d.y * static_cast<float>(binds.getVSens()) * BASE_SENS * pxPerRad;
    const float maxPitch = win.getSize().y * 0.4f;
    _cam.pitch = std::clamp(_cam.pitch, -maxPitch, maxPitch);
    float dirX = std::cos(angle);
    float dirY = std::sin(angle);
    float newX = posX;
    float newY = posY;

    if (forward) {
        newX += dirX * moveSpeed * dt;
        newY += dirY * moveSpeed * dt;
    }
    if (backward) {
        newX -= dirX * moveSpeed * dt;
        newY -= dirY * moveSpeed * dt;
    }
    if (left) {
        newX += dirY * moveSpeed * dt;
        newY -= dirX * moveSpeed * dt;
    }
    if (right) {
        newX -= dirY * moveSpeed * dt;
        newY += dirX * moveSpeed * dt;
    }
    if (world.canWalkTo(newX, posY, playerHeight, bodyHeight))
        posX = newX;
    if (world.canWalkTo(posX, newY, playerHeight, bodyHeight))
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
    _cam.leanOffset = world.leanOffset(posX, posY, angle, _lean * maxLeanDist, bodyHeight);
    _cam.rollSlope = -(_cam.leanOffset / maxLeanDist) * std::tan(maxRollRad);
    tryTeleport(world.level());
    refreshCamera();
}
