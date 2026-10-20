#include "InterfaceItems.hpp"
#include <SFML/Graphics/Font.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>

static sf::Color getGradientColor(const InterfaceItemDef& d, float ratio) {
    ratio = std::clamp(ratio, 0.f, 1.f);
    int mr = d.mid_r == -1 ? d.r : d.mid_r;
    int mg = d.mid_g == -1 ? d.g : d.mid_g;
    int mb = d.mid_b == -1 ? d.b : d.mid_b;
    int lr = d.low_r == -1 ? mr : d.low_r;
    int lg = d.low_g == -1 ? mg : d.low_g;
    int lb = d.low_b == -1 ? mb : d.low_b;

    auto mix = [](int a, int b, float t) {
        return static_cast<std::uint8_t>(std::clamp(a + (b - a) * t, 0.f, 255.f));
    };
    if (ratio >= 0.5f) {
        float t = (ratio - 0.5f) * 2.f;
        return sf::Color(mix(mr, d.r, t), mix(mg, d.g, t), mix(mb, d.b, t));
    }
    float t = ratio * 2.f;
    return sf::Color(mix(lr, mr, t), mix(lg, mg, t), mix(lb, mb, t));
}

static float heartbeatScale(float timer, float ratio) {
    float t = std::fmod(timer, BEAT_PERIOD) / BEAT_PERIOD;
    auto gauss = [](float t, float c, float w) {
        float d = (t - c) / w;
        return std::exp(-d * d * 8.f);
    };
    float pulse = gauss(t, BEAT_PULSE1 / BEAT_PERIOD, 0.06f) +
                  gauss(t, BEAT_PULSE2 / BEAT_PERIOD, 0.05f) * 0.7f;
    float intensity = 1.f + (1.f - ratio) * 0.6f;
    return 1.f + pulse * (BEAT_MAX_SCALE - 1.f) * intensity;
}

static float safeRatio(float v, float m) {
    return m > 0.f ? std::clamp(v / m, 0.f, 1.f) : 0.f;
}

// ---------- chargement depuis GameData ----------
void InterfaceItems::load(const std::vector<std::vector<std::string>>& content, bool debug) {
    _fallbackFont.reset();
    sf::Font f;
    if (f.openFromFile("assets/fonts/menu.ttf"))
        _fallbackFont = std::move(f);
    else
        std::cerr << "[UI] cannot load fallback font: assets/fonts/menu.ttf\n";
    _items.clear();
    for (const auto& row : content) {
        if (row.empty() || row[0] != "interface_item")
            continue;
        InterfaceItemDef def;
        for (size_t j = 1; j + 1 < row.size(); j += 2) {
            const std::string& k = row[j];
            const std::string& v = row[j + 1];
            try {
                if (k == "info")
                    def.info = v;
                else if (k == "image")
                    def.image = v;
                else if (k == "font")
                    def.font_path = v;
                else if (k == "x")
                    def.x = std::stof(v);
                else if (k == "y")
                    def.y = std::stof(v);
                else if (k == "r")
                    def.r = std::stoi(v);
                else if (k == "g")
                    def.g = std::stoi(v);
                else if (k == "b")
                    def.b = std::stoi(v);
                else if (k == "mid_r")
                    def.mid_r = std::stoi(v);
                else if (k == "mid_g")
                    def.mid_g = std::stoi(v);
                else if (k == "mid_b")
                    def.mid_b = std::stoi(v);
                else if (k == "low_r")
                    def.low_r = std::stoi(v);
                else if (k == "low_g")
                    def.low_g = std::stoi(v);
                else if (k == "low_b")
                    def.low_b = std::stoi(v);
                else if (k == "beating")
                    def.beating = (v == "true");
                else if (k == "on_check")
                    def.on_check = (v == "true");
                else {
                    j -= 1;
                    continue;
                } // clé inconnue : on décale d'un seul
            } catch (const std::exception&) {
                std::cerr << "[UI] invalid value '" << v << "' for '" << k << "'\n";
            }
        }

        Item item;
        item.def = def;
        if (!def.image.empty()) {
            item.texture = std::make_unique<sf::Texture>();
            if (item.texture->loadFromFile(def.image))
                item.sprite.emplace(*item.texture);
            else {
                std::cerr << "[UI] cannot load image: " << def.image << "\n";
                item.texture.reset();
            }
        }
        if (!def.font_path.empty()) {
            item.font = std::make_unique<sf::Font>();
            if (!item.font->openFromFile(def.font_path)) {
                std::cerr << "[UI] cannot load font: " << def.font_path << "\n";
                item.font.reset();
            }
        }
        _items.push_back(std::move(item));
    }
    if (debug)
        std::cout << "[UI] " << _items.size() << " interface item(s) loaded\n";
}

void InterfaceItems::triggerCheck(float duration) {
    for (auto& it : _items)
        if (it.def.on_check)
            it.check_timer = duration;
}

// ---------- rendu ----------
void InterfaceItems::drawText(sf::RenderWindow& w, const sf::Font& font, const std::string& str,
                              unsigned size, sf::Color color, float x, float y) {
    sf::Text t(font, str, size);
    t.setFillColor(color);
    t.setPosition({x, y});
    w.draw(t);
}

void InterfaceItems::renderText(sf::RenderWindow& w, Item& it, const std::string& str,
                                float ratio) {
    const sf::Font* f = it.font ? it.font.get() : fallback();
    if (!f)
        return;
    drawText(w, *f, str, 20, getGradientColor(it.def, ratio), it.def.x, it.def.y);
}

// x,y = centre de l'image complète ; l'image se "vide" par le haut
void InterfaceItems::renderImage(sf::RenderWindow& w, Item& it, float ratio, float dt) {
    if (!it.sprite || !it.texture)
        return;
    sf::Vector2u sz = it.texture->getSize();
    int visibleH = static_cast<int>(sz.y * ratio);
    if (visibleH <= 0)
        return;
    int cropTop = static_cast<int>(sz.y) - visibleH;

    it.sprite->setTextureRect(sf::IntRect({0, cropTop}, {static_cast<int>(sz.x), visibleH}));
    it.sprite->setColor(getGradientColor(it.def, ratio));

    float scale = 1.f;
    if (it.def.beating) {
        it.beat_timer += dt;
        scale = heartbeatScale(it.beat_timer, ratio);
    }
    it.sprite->setScale({scale, scale});
    // origine = centre de l'image complète (en coordonnées locales du rect croppé)
    it.sprite->setOrigin({sz.x / 2.f, sz.y / 2.f - cropTop});
    it.sprite->setPosition({it.def.x, it.def.y});
    w.draw(*it.sprite);
}

void InterfaceItems::render(sf::RenderWindow& window, const HudStats& s, float dt) {
    if (_items.empty()) {
        drawFallback(window, s);
        return;
    }
    float hpR = safeRatio((float)s.hp, (float)s.maxHp);
    float stR = safeRatio(s.stamina, s.maxStamina);
    float amR = safeRatio((float)s.ammo, (float)s.maxAmmo);

    for (auto& it : _items) {
        if (it.def.on_check) {
            if (it.check_timer > 0.f)
                it.check_timer -= dt;
            if (!(it.check_timer > 0.f))
                continue;
        }
        const std::string& info = it.def.info;
        if (info == "hp")
            renderImage(window, it, hpR, dt);
        else if (info == "hp_text")
            renderText(window, it, "HP: " + std::to_string(s.hp) + " / " + std::to_string(s.maxHp),
                       hpR);
        else if (info == "stamina")
            renderImage(window, it, stR, dt);
        else if (info == "stamina_text")
            renderText(window, it,
                       "STAMINA: " + std::to_string((int)s.stamina) + " / " +
                           std::to_string((int)s.maxStamina),
                       stR);
        else if (info == "ammo") {
            if (s.hasWeapon)
                renderImage(window, it, amR, dt);
        } else if (info == "ammo_text") {
            if (s.hasWeapon)
                renderText(window, it,
                           std::to_string(s.ammo) + " | " + std::to_string(s.mag) + "/" +
                               std::to_string(s.maxMag),
                           amR);
        } else
            std::cerr << "[UI] unknown info type: '" << info << "'\n";
    }
}

// HUD par défaut si aucun interface_item n'est défini dans le fichier de jeu
void InterfaceItems::drawFallback(sf::RenderWindow& w, const HudStats& s) {
    if (!fallback())
        return;
    sf::Vector2u win = w.getSize();

    auto bar = [&](float x, float y, float bw, float bh, float ratio, sf::Color c) {
        sf::RectangleShape bg({bw, bh});
        bg.setPosition({x, y});
        bg.setFillColor(sf::Color::Black);
        bg.setOutlineThickness(2.f);
        bg.setOutlineColor(sf::Color::White);
        w.draw(bg);
        sf::RectangleShape fill({std::max(0.f, (bw - 4.f) * ratio), bh - 4.f});
        fill.setPosition({x + 2.f, y + 2.f});
        fill.setFillColor(c);
        w.draw(fill);
    };

    float hpR = safeRatio((float)s.hp, (float)s.maxHp);
    sf::Color hc = hpR < 0.3f ? sf::Color::Red : hpR < 0.6f ? sf::Color::Yellow : sf::Color::Green;
    float bx = 20.f, by = (float)win.y - 75.f;
    bar(bx, by, 200.f, 25.f, hpR, hc);
    drawText(w, *_fallbackFont, "HP: " + std::to_string(s.hp) + "/" + std::to_string(s.maxHp), 12,
             sf::Color::White, bx + 50.f, by + 5.f);
    bar(bx, by + 33.f, 200.f, 12.f, safeRatio(s.stamina, s.maxStamina), sf::Color(0, 150, 255));

    if (s.hasWeapon) {
        float ax = (float)win.x - 250.f, ay = (float)win.y - 60.f;
        sf::RectangleShape bg({220.f, 50.f});
        bg.setPosition({ax, ay});
        bg.setFillColor(sf::Color::Black);
        bg.setOutlineThickness(2.f);
        bg.setOutlineColor(sf::Color::White);
        w.draw(bg);
        drawText(w, *_fallbackFont, s.weaponName, 16, sf::Color::Yellow, ax + 10.f, ay + 5.f);
        drawText(w, *_fallbackFont,
                 "Ammo: " + std::to_string(s.ammo) + " | Mag: " + std::to_string(s.mag) + "/" +
                     std::to_string(s.maxMag),
                 14, sf::Color::White, ax + 10.f, ay + 25.f);
    }
}
