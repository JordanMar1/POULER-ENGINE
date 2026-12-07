#include "Binds.hpp"
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <fstream>
#include <sstream>

std::string keyToString(sf::Keyboard::Key key) {
    switch (key) {
    case sf::Keyboard::Key::A:
        return "A";
    case sf::Keyboard::Key::B:
        return "B";
    case sf::Keyboard::Key::C:
        return "C";
    case sf::Keyboard::Key::D:
        return "D";
    case sf::Keyboard::Key::E:
        return "E";
    case sf::Keyboard::Key::F:
        return "F";
    case sf::Keyboard::Key::G:
        return "G";
    case sf::Keyboard::Key::H:
        return "H";
    case sf::Keyboard::Key::I:
        return "I";
    case sf::Keyboard::Key::J:
        return "J";
    case sf::Keyboard::Key::K:
        return "K";
    case sf::Keyboard::Key::L:
        return "L";
    case sf::Keyboard::Key::M:
        return "M";
    case sf::Keyboard::Key::N:
        return "N";
    case sf::Keyboard::Key::O:
        return "O";
    case sf::Keyboard::Key::P:
        return "P";
    case sf::Keyboard::Key::Q:
        return "Q";
    case sf::Keyboard::Key::R:
        return "R";
    case sf::Keyboard::Key::S:
        return "S";
    case sf::Keyboard::Key::T:
        return "T";
    case sf::Keyboard::Key::U:
        return "U";
    case sf::Keyboard::Key::V:
        return "V";
    case sf::Keyboard::Key::W:
        return "W";
    case sf::Keyboard::Key::X:
        return "X";
    case sf::Keyboard::Key::Y:
        return "Y";
    case sf::Keyboard::Key::Z:
        return "Z";
    case sf::Keyboard::Key::Space:
        return "Espace";
    case sf::Keyboard::Key::LControl:
        return "Ctrl Gauche";
    case sf::Keyboard::Key::RControl:
        return "Ctrl Droit";
    case sf::Keyboard::Key::LShift:
        return "Maj Gauche";
    case sf::Keyboard::Key::RShift:
        return "Maj Droit";
    default:
        return "Touche #" + std::to_string(static_cast<int>(key));
    }
}

std::string mouseButtonToString(sf::Mouse::Button button) {
    switch (button) {
    case sf::Mouse::Button::Left:
        return "Clic Gauche";
    case sf::Mouse::Button::Right:
        return "Clic Droit";
    case sf::Mouse::Button::Middle:
        return "Clic Molette";
    default:
        return "Bouton Souris #" + std::to_string(static_cast<int>(button));
    }
}

std::string mouseWheelToString(sf::Mouse::Wheel wheel) {
    return wheel == sf::Mouse::Wheel::Vertical ? "Molette Verticale" : "Molette Horizontale";
}

Binds::Binds() {
    load();
    syncSettings();
}

Set Binds::getPage() {
    return _page;
}
void Binds::setPage(Set nPage) {
    _page = nPage;
}

sf::FloatRect Binds::pageButtonRect(const sf::RenderWindow& win) const {
    const float w = 220.f;
    const float h = 50.f;
    const float margin = 30.f;
    sf::Vector2f size = win.getView().getSize();
    return sf::FloatRect({size.x - w - margin, margin}, {w, h});
}

void Binds::drawPageButton(sf::RenderWindow& win, const sf::Font& font, sf::Color color,
                           sf::Color sColor) const {
    sf::FloatRect r = pageButtonRect(win);
    sf::Vector2f mouse = win.mapPixelToCoords(sf::Mouse::getPosition(win));
    bool hover = r.contains(mouse);

    sf::RectangleShape box(r.size);
    box.setPosition(r.position);
    box.setFillColor(sf::Color(30, 30, 30, 200));
    box.setOutlineColor(hover ? sColor : color);
    box.setOutlineThickness(2.f);
    win.draw(box);

    sf::Text text(font, _page == Set::binds ? "Reglages >" : "< Touches", 20);
    text.setFillColor(hover ? sColor : color);
    sf::FloatRect b = text.getLocalBounds();
    text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    text.setPosition({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
    win.draw(text);
}

std::string Binds::valueToDisplayString(const BindValue& v) {
    if (std::holds_alternative<sf::Keyboard::Key>(v))
        return keyToString(std::get<sf::Keyboard::Key>(v));
    if (std::holds_alternative<sf::Mouse::Button>(v))
        return mouseButtonToString(std::get<sf::Mouse::Button>(v));
    return mouseWheelToString(std::get<sf::Mouse::Wheel>(v));
}

void Binds::displayBinds(sf::RenderWindow& win, const sf::Font& font, sf::Color color, sf::Color ol,
                         float osize, sf::Color sColor, sf::Color sOl, float sOsize) {
    drawPageButton(win, font, color, sColor);
    if (_page == Set::settings) {
        _settings.display(win, font, color, ol, osize, sColor, sOl, sOsize);
        return;
    }

    const float startX = 50.f;
    const float startY = 50.f;
    const float lineSpacing = 30.f;
    const unsigned int charSize = 20;
    for (size_t i = 0; i < _entries.size(); ++i) {
        float yPos = startY + static_cast<float>(i) * lineSpacing;
        std::ostringstream oss;
        oss << _entries[i].label << " : ";
        if (isRebinding() && *_rebindIndex == i)
            oss << "...";
        else
            oss << valueToDisplayString(_entries[i].value);
        sf::Text text(font, oss.str(), charSize);
        text.setPosition({startX, yPos});
        text.setFillColor(i == _selected ? sColor : color);
        text.setOutlineColor(i == _selected ? sOl : ol);
        text.setOutlineThickness(i == _selected ? sOsize : osize);
        win.draw(text);
    }

    sf::Text help(font, "Haut/Bas : naviguer | Entree : modifier | Echap : annuler", charSize - 4);
    help.setPosition({startX, startY + static_cast<float>(_entries.size()) * lineSpacing + 20.f});
    help.setFillColor(color);
    help.setOutlineColor(sf::Color::Black);
    help.setOutlineThickness(1.0f);
    win.draw(help);
}

void Binds::handleEvent(const sf::Event& event, Discord& discord, sf::RenderWindow& win) {
    if (!isRebinding()) {
        if (const auto* btn = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (btn->button == sf::Mouse::Button::Left &&
                pageButtonRect(win).contains(win.mapPixelToCoords(btn->position))) {
                _page = (_page == Set::binds) ? Set::settings : Set::binds;
                return;
            }
        }
    }
    if (_page == Set::settings) {
        _settings.handleEvent(event, win);
        syncSettings();
        return;
    }
    handleBindsEvent(event, discord);
}

void Binds::handleEvent(const sf::Event& event, Discord& discord) {
    if (_page == Set::settings)
        return;
    handleBindsEvent(event, discord);
}

void Binds::handleBindsEvent(const sf::Event& event, Discord& discord) {
    if (_rebindIndex.has_value()) {
        BindEntry& entry = _entries[*_rebindIndex];
        std::string action = "Rebinding: " + entry.label;
        discord.updatePresence("In Menu", action.c_str());
        if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                _rebindIndex.reset();
                return;
            }
            if (std::holds_alternative<sf::Keyboard::Key>(entry.value)) {
                entry.value = key->code;
                _rebindIndex.reset();
            }
            return;
        }
        if (const auto* btn = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (std::holds_alternative<sf::Mouse::Button>(entry.value)) {
                entry.value = btn->button;
                _rebindIndex.reset();
            }
            return;
        }
        if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
            if (std::holds_alternative<sf::Mouse::Wheel>(entry.value)) {
                entry.value = wheel->wheel;
                _rebindIndex.reset();
            }
            return;
        }
        return;
    }
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Up)
            _selected = (_selected == 0) ? _entries.size() - 1 : _selected - 1;
        else if (key->code == sf::Keyboard::Key::Down)
            _selected = (_selected + 1) % _entries.size();
        else if (key->code == sf::Keyboard::Key::Enter)
            _rebindIndex = _selected;
    }
}

std::string Binds::valueToSaveString(const BindValue& v) {
    std::ostringstream oss;
    if (std::holds_alternative<sf::Keyboard::Key>(v))
        oss << "K:" << static_cast<int>(std::get<sf::Keyboard::Key>(v));
    else if (std::holds_alternative<sf::Mouse::Button>(v))
        oss << "B:" << static_cast<int>(std::get<sf::Mouse::Button>(v));
    else
        oss << "W:" << static_cast<int>(std::get<sf::Mouse::Wheel>(v));
    return oss.str();
}

BindValue Binds::saveStringToValue(const std::string& s) {
    char type = s[0];
    int value = std::stoi(s.substr(2));
    switch (type) {
    case 'K':
        return static_cast<sf::Keyboard::Key>(value);
    case 'B':
        return static_cast<sf::Mouse::Button>(value);
    default:
        return static_cast<sf::Mouse::Wheel>(value);
    }
}

void Binds::save(const std::string& path) const {
    std::ofstream file(path);
    if (!file.is_open())
        return;
    for (const auto& entry : _entries)
        file << entry.id << "=" << valueToSaveString(entry.value) << "\n";
}

void Binds::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open())
        return;
    std::string line;
    while (std::getline(file, line)) {
        auto sep = line.find('=');
        if (sep == std::string::npos)
            continue;
        std::string id = line.substr(0, sep);
        std::string valStr = line.substr(sep + 1);
        size_t idx = findEntry(id);
        if (idx < _entries.size())
            _entries[idx].value = saveStringToValue(valStr);
    }
}

size_t Binds::findEntry(const std::string& id) const {
    for (size_t i = 0; i < _entries.size(); ++i)
        if (_entries[i].id == id)
            return i;
    return _entries.size();
}

sf::Keyboard::Key Binds::getKey(const std::string& id) const {
    size_t idx = findEntry(id);
    if (idx < _entries.size() && std::holds_alternative<sf::Keyboard::Key>(_entries[idx].value))
        return std::get<sf::Keyboard::Key>(_entries[idx].value);
    return sf::Keyboard::Key::Unknown;
}

sf::Mouse::Button Binds::getMouseButton(const std::string& id) const {
    size_t idx = findEntry(id);
    if (idx < _entries.size() && std::holds_alternative<sf::Mouse::Button>(_entries[idx].value))
        return std::get<sf::Mouse::Button>(_entries[idx].value);
    return sf::Mouse::Button::Left;
}

sf::Mouse::Wheel Binds::getMouseWheel(const std::string& id) const {
    size_t idx = findEntry(id);
    if (idx < _entries.size() && std::holds_alternative<sf::Mouse::Wheel>(_entries[idx].value))
        return std::get<sf::Mouse::Wheel>(_entries[idx].value);
    return sf::Mouse::Wheel::Vertical;
}
