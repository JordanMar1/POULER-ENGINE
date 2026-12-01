#include "Settings.hpp"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>

Settings::Settings() {
    //            id          label                      toggle min  max    val   step decimals
    _rows = {
        {"fps",       "FPS max",                  false, 30.f, 300.f, 60.f,  1.f,  0},
        {"music",     "Volume musique",           false, 0.f,  100.f, 50.f,  1.f,  0},
        {"sfx",       "Volume sons",              false, 0.f,  100.f, 50.f,  1.f,  0},
        {"sens_h",    "Sensibilite horizontale",  false, 1.f,  10.f,  1.f,   0.1f, 1},
        {"invert_h",  "Inverser horizontal",      true,  0.f,  1.f,   0.f,   1.f,  0},
        {"sens_v",    "Sensibilite verticale",    false, 1.f,  10.f,  1.f,   0.1f, 1},
        {"invert_v",  "Inverser vertical",        true,  0.f,  1.f,   0.f,   1.f,  0},
    };
    load();
}

void Settings::setValue(size_t i, float v) {
    Row& r = _rows[i];
    v = std::clamp(v, r.min, r.max);
    v = r.min + std::round((v - r.min) / r.step) * r.step;
    v = std::clamp(v, r.min, r.max);
    if (v != r.value) {
        r.value = v;
        _changed = true;
    }
}

void Settings::setFromX(size_t i, float x) {
    const Row& r = _rows[i];
    float t = std::clamp((x - TRACK_X) / TRACK_W, 0.f, 1.f);
    setValue(i, r.min + t * (r.max - r.min));
}

void Settings::adjust(size_t i, int dir) {
    Row& r = _rows[i];
    if (r.toggle)
        setValue(i, r.value > 0.5f ? 0.f : 1.f);
    else
        setValue(i, r.value + static_cast<float>(dir) * r.step);
}

std::optional<size_t> Settings::rowAt(sf::Vector2f p) const {
    for (size_t i = 0; i < _rows.size(); ++i) {
        float y = rowY(i);
        if (p.y >= y - 4.f && p.y <= y + SPACING - 8.f)
            return i;
    }
    return std::nullopt;
}

bool Settings::consumeChanged() {
    bool c = _changed;
    _changed = false;
    return c;
}

void Settings::handleEvent(const sf::Event& event, sf::RenderWindow& win) {
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        switch (key->code) {
        case sf::Keyboard::Key::Up:
            _selected = (_selected == 0) ? _rows.size() - 1 : _selected - 1;
            break;
        case sf::Keyboard::Key::Down:
            _selected = (_selected + 1) % _rows.size();
            break;
        case sf::Keyboard::Key::Left:
            if (!_rows[_selected].toggle) {
                adjust(_selected, key->shift ? -10 : -1);
                save();
            }
            break;
        case sf::Keyboard::Key::Right:
            if (!_rows[_selected].toggle) {
                adjust(_selected, key->shift ? 10 : 1);
                save();
            }
            break;
        case sf::Keyboard::Key::Enter:
        case sf::Keyboard::Key::Space:
            if (_rows[_selected].toggle) {
                adjust(_selected, 1);
                save();
            }
            break;
        default:
            break;
        }
        return;
    }

    if (const auto* btn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (btn->button != sf::Mouse::Button::Left)
            return;
        sf::Vector2f p = win.mapPixelToCoords(btn->position);
        auto row = rowAt(p);
        if (!row)
            return;
        _selected = *row;
        if (_rows[*row].toggle) {
            // clic sur la ligne ou sur la case
            if (p.x >= LABEL_X && p.x <= TRACK_X + 150.f) {
                adjust(*row, 1);
                save();
            }
        } else if (p.x >= TRACK_X - 12.f && p.x <= TRACK_X + TRACK_W + 12.f) {
            _dragging = *row;
            setFromX(*row, p.x);
        }
        return;
    }

    if (const auto* mv = event.getIf<sf::Event::MouseMoved>()) {
        if (_dragging)
            setFromX(*_dragging, win.mapPixelToCoords(mv->position).x);
        return;
    }

    if (const auto* rel = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (rel->button == sf::Mouse::Button::Left && _dragging) {
            _dragging.reset();
            save();
        }
    }
}

std::string Settings::valueText(const Row& r) const {
    if (r.toggle)
        return r.value > 0.5f ? "[X] Oui" : "[ ] Non";
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(r.decimals) << r.value;
    return oss.str();
}

void Settings::display(sf::RenderWindow& win, const sf::Font& font, sf::Color color, sf::Color ol,
                       float osize, sf::Color sColor, sf::Color sOl, float sOsize) const {
    for (size_t i = 0; i < _rows.size(); ++i) {
        const Row& r = _rows[i];
        const bool sel = (i == _selected);
        const float y = rowY(i);

        sf::Text label(font, r.label, CHAR_SIZE);
        label.setPosition({LABEL_X, y});
        label.setFillColor(sel ? sColor : color);
        label.setOutlineColor(sel ? sOl : ol);
        label.setOutlineThickness(sel ? sOsize : osize);
        win.draw(label);

        if (!r.toggle) {
            sf::RectangleShape track({TRACK_W, 6.f});
            track.setPosition({TRACK_X, y + 12.f});
            track.setFillColor(sf::Color(80, 80, 80));
            win.draw(track);

            float t = (r.value - r.min) / (r.max - r.min);
            sf::RectangleShape fill({TRACK_W * t, 6.f});
            fill.setPosition({TRACK_X, y + 12.f});
            fill.setFillColor(sel ? sColor : color);
            win.draw(fill);

            sf::CircleShape knob(9.f);
            knob.setOrigin({9.f, 9.f});
            knob.setPosition({TRACK_X + TRACK_W * t, y + 15.f});
            knob.setFillColor(sel ? sColor : color);
            knob.setOutlineColor(sf::Color::Black);
            knob.setOutlineThickness(1.f);
            win.draw(knob);
        }

        sf::Text val(font, valueText(r), CHAR_SIZE);
        val.setPosition({r.toggle ? TRACK_X : TRACK_X + TRACK_W + 25.f, y});
        val.setFillColor(sel ? sColor : color);
        val.setOutlineColor(sel ? sOl : ol);
        val.setOutlineThickness(sel ? sOsize : osize);
        win.draw(val);
    }

    sf::Text help(font,
                  "Haut/Bas : naviguer | Gauche/Droite : modifier (Maj = x10) | Entree : "
                  "activer | Souris : glisser",
                  CHAR_SIZE - 4);
    help.setPosition({LABEL_X, rowY(_rows.size()) + 20.f});
    help.setFillColor(color);
    help.setOutlineColor(sf::Color::Black);
    help.setOutlineThickness(1.f);
    win.draw(help);
}

void Settings::save(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open())
        return;
    for (const auto& r : _rows)
        file << r.id << "=" << r.value << "\n";
}

void Settings::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open())
        return;
    std::string line;
    while (std::getline(file, line)) {
        auto sep = line.find('=');
        if (sep == std::string::npos)
            continue;
        std::string id = line.substr(0, sep);
        for (size_t i = 0; i < _rows.size(); ++i) {
            if (_rows[i].id != id)
                continue;
            try {
                setValue(i, std::stof(line.substr(sep + 1)));
            } catch (...) {
            }
        }
    }
    _changed = true; // force l'application au démarrage
}
