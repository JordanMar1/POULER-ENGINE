/*
** Enemy logic of GameCore: loading, spawn, AI, player hitscan, rendering
*/

#include "../GameCore.hpp"
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

static constexpr float PI = 3.14159265358979f;

static float normalizeAngle(float a) {
    while (a > PI)
        a -= 2.f * PI;
    while (a < -PI)
        a += 2.f * PI;
    return a;
}

void GameCore::loadEnemyType(const std::vector<std::string>& content, bool isDebug) {
    _enemyTypes.push_back(std::make_unique<Enemy>(content, isDebug));
}

void GameCore::setEnemiesVolume(int vol) {
    _enemyVolume = std::clamp(vol, 0, 100);
    setWallsVolume(_enemyVolume);
    const float v = static_cast<float>(_enemyVolume);
    for (auto& e : _enemies) {
        if (e._shootSd)
            e._shootSd->setVolume(v);
        if (e._hitSd)
            e._hitSd->setVolume(v);
        if (e._deathSd)
            e._deathSd->setVolume(v);
    }
}

void GameCore::spawnEnemies() {
    _enemies.clear();
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            for (const auto& t : _enemyTypes) {
                if (t->getChar() == '\0' || t->getChar() != map[y][x])
                    continue;
                EnemyInstance e;
                e.type = t.get();
                e.x = x + 0.5f;
                e.y = y + 0.5f;
                e.hp = t->getHp();
                e.ammo = t->getAmmo();
                if (auto* b = t->getShootBuffer())
                    e._shootSd.emplace(*b);
                if (auto* b = t->getHitBuffer())
                    e._hitSd.emplace(*b);
                if (auto* b = t->getDeathBuffer())
                    e._deathSd.emplace(*b);
                _enemies.push_back(e);
            }
        }
    }
    setEnemiesVolume(_enemyVolume);
}

bool GameCore::hasLineOfSight(float x0, float y0, float x1, float y1) const {
    const auto& map = _map->getMap(_choosedLevel)._mapArray;
    float dx = x1 - x0, dy = y1 - y0;
    float len = std::sqrt(dx * dx + dy * dy);
    int steps = std::max(1, static_cast<int>(len / 0.05f));
    for (int i = 1; i < steps; i++) {
        int mx = static_cast<int>(x0 + dx * i / steps);
        int my = static_cast<int>(y0 + dy * i / steps);
        if (my < 0 || my >= static_cast<int>(map.size()) || mx < 0 ||
            mx >= static_cast<int>(map[my].size()) || isSolidAt(mx, my))
            return false;
    }
    return true;
}

static void setEnemyState(EnemyInstance& e, EnemyState s, float timer = 0.f) {
    e.state = s;
    e.stateTimer = timer;
    e.animTimer = 0.f;
}

void GameCore::updateEnemies(float dt) {
    const float px = _player->getPosX();
    const float py = _player->getPosY();
    for (auto& e : _enemies) {
        if (e.state == EnemyState::Dead)
            continue;
        const Enemy& t = *e.type;
        e.hitFlash = std::max(0.f, e.hitFlash - dt);
        e.cooldown = std::max(0.f, e.cooldown - dt);
        e.animTimer += dt;
        float dx = px - e.x, dy = py - e.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        bool los = dist < t.getAggroDist() && hasLineOfSight(e.x, e.y, px, py);
        switch (e.state) {
        case EnemyState::Idle:
            if (los)
                setEnemyState(e, EnemyState::Chase);
            break;
        case EnemyState::Shoot:
            e.stateTimer -= dt;
            if (e.stateTimer <= 0.f)
                setEnemyState(e, EnemyState::Chase);
            break;
        case EnemyState::Reload:
            e.stateTimer -= dt;
            if (e.stateTimer <= 0.f) {
                e.ammo = t.getAmmo();
                setEnemyState(e, EnemyState::Chase);
            }
            break;
        case EnemyState::Chase:
            if (!los && dist > t.getAggroDist() * 1.5f) {
                setEnemyState(e, EnemyState::Idle);
                break;
            }
            if (los && dist <= t.getDist()) {
                if (e.cooldown > 0.f)
                    break;
                if (e.ammo <= 0) {
                    setEnemyState(e, EnemyState::Reload, t.getReloadTime());
                    break;
                }
                e.ammo--;
                e.cooldown = t.getReshootTime();
                float animDur = std::max(0.1f, t.getShootAnim().size() * t.getAnimTime());
                setEnemyState(e, EnemyState::Shoot, animDur);
                if (e._shootSd)
                    e._shootSd->play();
                if (std::rand() % 100 < t.getAccuracy())
                    _player->hp = std::max(0, static_cast<int>(_player->hp) - t.getDmg());
            } else if (dist > t.getMinDist()) {
                float step = t.getSpeed() * dt;
                float nx = e.x + dx / dist * step;
                float ny = e.y + dy / dist * step;
                int h = getTileHeight(static_cast<int>(e.x), static_cast<int>(e.y));
                if (canWalkTo(nx, e.y, h))
                    e.x = nx;
                if (canWalkTo(e.x, ny, h))
                    e.y = ny;
            }
            break;
        default:
            break;
        }
    }
}

float GameCore::computeCamHeight() const {
    const auto& level = _map->getMap(_choosedLevel);
    const float eyeOffset = level._stairSize * level._maxStepUp + 1.f;
    int h =
        getTileHeight(static_cast<int>(_player->getPosX()), static_cast<int>(_player->getPosY()));
    return h * level._stairSize + eyeOffset;
}

// Called when the player fired: nearest enemy in the crosshair takes damage
float GameCore::shootEnemies(float damage) {
    auto& level = _map->getMap(_choosedLevel);
    const sf::Vector2u winSize = _window->getWindow().getSize();
    const float pa = _player->getAngle();
    const float cx = _player->getPosX() - std::sin(pa) * _leanOffset;
    const float cy = _player->getPosY() + std::cos(pa) * _leanOffset;
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    const float horizon = static_cast<float>(winSize.y) / 2.f + _pitch;
    const float crossY = static_cast<float>(winSize.y) / 2.f;
    const float camHeight = computeCamHeight();
    EnemyInstance* best = nullptr;
    float bestDist = 1e9f;
    for (auto& e : _enemies) {
        if (e.state == EnemyState::Dead)
            continue;
        float dx = e.x - cx, dy = e.y - cy;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 0.1f || dist >= bestDist)
            continue;
        float ang = normalizeAngle(std::atan2(dy, dx) - pa);
        if (std::fabs(ang) >= std::atan2(e.type->getRadius(), dist))
            continue;
        float corrected = std::max(0.05f, dist * std::cos(ang));
        float invDist = PROJ_SCALE / (corrected * 100.f);
        float floorH =
            getTileHeight(static_cast<int>(e.x), static_cast<int>(e.y)) * level._stairSize;
        float bottom = horizon - (floorH - camHeight) * invDist;
        float top = horizon - (floorH + e.type->getHeight() - camHeight) * invDist;
        if (crossY < top || crossY > bottom)
            continue;
        if (!hasLineOfSight(cx, cy, e.x, e.y))
            continue;
        best = &e;
        bestDist = dist;
    }
    if (!best)
        return -1.f;
    best->hp -= static_cast<int>(damage);
    best->hitFlash = 0.15f;
    if (best->hp <= 0) {
        setEnemyState(*best, EnemyState::Dead);
        if (best->_deathSd)
            best->_deathSd->play();
    } else {
        if (best->state == EnemyState::Idle)
            setEnemyState(*best, EnemyState::Chase);
        if (best->_hitSd)
            best->_hitSd->play();
    }
    return bestDist;
}

// Billboard sprites, clipped column by column with the raycaster depth buffer
void GameCore::drawEnemies() {
    if (_enemies.empty() || _depth.empty())
        return;
    auto& level = _map->getMap(_choosedLevel);
    sf::RenderWindow& window = _window->getWindow();
    sf::Vector2u winSize = window.getSize();
    const float HORIZON = static_cast<float>(winSize.y) / 2.f + _pitch;
    const float PROJ_SCALE = static_cast<float>(winSize.y) * 6.f;
    const int numRays = static_cast<int>(_depth.size());
    const float screenW = static_cast<float>(numRays * RAY_COL_WIDTH);
    const float px = _camX;
    const float py = _camY;
    const float pa = _player->getAngle();
    const float camHeight = computeCamHeight();
    const float halfW = winSize.x * 0.5f;
    std::vector<Item> items;
    for (const auto& e : _enemies) {
        if (e.state == EnemyState::Dead || !e.type->hasTexture())
            continue;
        float dx = e.x - px, dy = e.y - py;
        float dist = std::sqrt(dx * dx + dy * dy);
        if (dist < 0.1f)
            continue;
        float ang = normalizeAngle(std::atan2(dy, dx) - pa);
        if (std::fabs(ang) > FOV / 2.f + 0.5f)
            continue;
        items.push_back({&e, dist, ang});
    }
    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) { return a.dist > b.dist; });

    for (const auto& it : items) {
        const Enemy& t = *it.e->type;
        sf::IntRect r = t.getFrame(*it.e);
        if (r.size.x <= 0 || r.size.y <= 0)
            continue;

        float corrected = std::max(0.05f, it.dist * std::cos(it.ang));
        float invDist = PROJ_SCALE / (corrected * 100.f);
        float floorH =
            getTileHeight(static_cast<int>(it.e->x), static_cast<int>(it.e->y)) * level._stairSize;
        float bottom = HORIZON - (floorH - camHeight) * invDist;
        float top = HORIZON - (floorH + t.getHeight() - camHeight) * invDist;
        float h = bottom - top;
        float w = h * static_cast<float>(r.size.x) / static_cast<float>(r.size.y);
        if (h < 1.f || w < 1.f)
            continue;

        float left = (it.ang / FOV + 0.5f) * screenW - w / 2.f;
        int colStart = std::max(0, static_cast<int>(std::floor(left / RAY_COL_WIDTH)));
        int colEnd =
            std::min(numRays - 1, static_cast<int>(std::floor((left + w) / RAY_COL_WIDTH)));

        int shade = static_cast<int>(255 - std::min(200.f, it.dist / MAX_DEPTH * 255.f));
        sf::Color col =
            it.e->hitFlash > 0.f ? sf::Color(255, 90, 90) : sf::Color(shade, shade, shade);

        sf::VertexArray va(sf::PrimitiveType::Triangles);
        for (int c = colStart; c <= colEnd; c++) {
            if (it.dist >= _depth[c])
                continue;
            float x0 = static_cast<float>(c * RAY_COL_WIDTH);
            float x1 = x0 + RAY_COL_WIDTH;
            float rollOff = (x0 + RAY_COL_WIDTH * 0.5f - halfW) * _rollSlope;
            float colTop = top + rollOff;
            float colBottom = bottom + rollOff;
            float rx = static_cast<float>(r.position.x), rw = static_cast<float>(r.size.x);
            float u0 = std::clamp(rx + (x0 - left) / w * rw, rx, rx + rw);
            float u1 = std::clamp(rx + (x1 - left) / w * rw, rx, rx + rw);
            float v0 = static_cast<float>(r.position.y);
            float v1 = v0 + static_cast<float>(r.size.y);
            sf::Vertex a{{x0, colTop}, col, {u0, v0}};
            sf::Vertex b{{x1, colTop}, col, {u1, v0}};
            sf::Vertex d{{x1, colBottom}, col, {u1, v1}};
            sf::Vertex e{{x0, colBottom}, col, {u0, v1}};
            sf::Vertex vBottomLeft{{x0, colBottom}, col, {u0, v1}};
            va.append(a);
            va.append(b);
            va.append(d);
            va.append(d);
            va.append(vBottomLeft);
            va.append(a);
        }
        if (va.getVertexCount() == 0)
            continue;
        sf::RenderStates states;
        states.texture = &t.getTexture();
        window.draw(va, states);
    }
}
