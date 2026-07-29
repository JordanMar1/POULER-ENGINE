#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <variant>
#include <string>
#include <vector>
#include <optional>

using BindValue = std::variant<sf::Keyboard::Key, sf::Mouse::Button, sf::Mouse::Wheel>;

struct BindEntry {
    std::string label;   // Nom affiché, ex: "Avancer"
    std::string id;      // Clé utilisée pour la sauvegarde, ex: "forward"
    BindValue    value;
};

class Binds {
public:
    Binds();

    void displayBinds(sf::RenderWindow &win, sf::Font font);
    void handleEvent(const sf::Event &event); // navigation + capture du rebind

    bool isRebinding() const { return _rebindIndex.has_value(); }

    void save(const std::string &path = "binds.cfg") const;
    void load(const std::string &path = "binds.cfg");

    // Accesseurs utilisés par le reste du gameplay
    sf::Keyboard::Key getKey(const std::string &id) const;
    sf::Mouse::Button  getMouseButton(const std::string &id) const;
    sf::Mouse::Wheel   getMouseWheel(const std::string &id) const;
    int fps = 60;
    unsigned int windowWidth = 1920;
    unsigned int windowHeight = 1080;

private:
    std::vector<BindEntry> _entries;
    std::optional<size_t>  _rebindIndex; // index en attente de capture
    size_t _selected = 0;                // entrée surlignée dans le menu

    size_t findEntry(const std::string &id) const;
    static std::string valueToDisplayString(const BindValue &v);
    static std::string valueToSaveString(const BindValue &v);
    static BindValue    saveStringToValue(const std::string &s);
};
