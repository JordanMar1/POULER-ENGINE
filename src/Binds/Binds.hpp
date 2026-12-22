#pragma once
#include "../Discord/Discord.hpp"
#include "../Settings/Settings.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <optional>
#include <string>
#include <variant>
#include <vector>

using BindValue = std::variant<sf::Keyboard::Key, sf::Mouse::Button, sf::Mouse::Wheel>;

struct BindEntry {
    std::string label;
    std::string id;
    BindValue value;
};

enum Set { binds, settings };

class Binds {
  public:
    Binds();
    Set getPage();
    void setPage(Set nPage);
    void displayBinds(sf::RenderWindow& win, const sf::Font& font, sf::Color color, sf::Color ol,
                      float osize, sf::Color sColor, sf::Color sOl, float sOsize);
    void handleEvent(const sf::Event& event, Discord& discord); // binds only
    void handleEvent(const sf::Event& event, Discord& discord,
                     sf::RenderWindow& win); // manages settings
    bool isRebinding() const {
        return _rebindIndex.has_value();
    }
    void save(const std::string& path = "binds.cfg") const;
    void load(const std::string& path = "binds.cfg");
    sf::Keyboard::Key getKey(const std::string& id) const;
    sf::Mouse::Button getMouseButton(const std::string& id) const;
    sf::Mouse::Wheel getMouseWheel(const std::string& id) const;

    Settings& getSettings() {
        return _settings;
    }
    float getVSens() const {
        return _settings.getSensY();
    }
    float getHSens() const {
        return _settings.getSensX();
    }

    int fps = 60;
    unsigned int windowWidth = 1920;
    unsigned int windowHeight = 1080;

  private:
    Settings _settings;
    void syncSettings() {
        fps = _settings.getFpsLimit();
    }

    void handleBindsEvent(const sf::Event& event, Discord& discord);
    std::optional<size_t> _rebindIndex;
    size_t _selected = 0;
    size_t findEntry(const std::string& id) const;
    static std::string valueToDisplayString(const BindValue& v);
    static std::string valueToSaveString(const BindValue& v);
    static BindValue saveStringToValue(const std::string& s);
    std::vector<BindEntry> _entries = {
        {"Avancer", "forward", sf::Keyboard::Key::Z},
        {"Reculer", "backward", sf::Keyboard::Key::S},
        {"Gauche", "left", sf::Keyboard::Key::Q},
        {"Droite", "right", sf::Keyboard::Key::D},
        {"S'accroupir", "crouch", sf::Keyboard::Key::LControl},
        {"Pencher Gauche", "leanLeft", sf::Keyboard::Key::A},
        {"Pencher Droite", "leanRight", sf::Keyboard::Key::E},
        {"Tirer", "shoot", sf::Keyboard::Key::Space},
        {"Sprint", "sprint", sf::Keyboard::Key::LShift},
        {"Viser", "aim", sf::Mouse::Button::Right},
        {"Tirer (souris)", "shootMouse", sf::Mouse::Button::Left},
        {"Verifier munitions", "checkAmmo", sf::Keyboard::Key::R},
        {"Recharger", "reload", sf::Keyboard::Key::T},
        {"Arme suivante", "nextWeapon", sf::Keyboard::Key::Y},
        {"Arme precedente", "prevWeapon", sf::Keyboard::Key::U},
        {"Utiliser", "use", sf::Keyboard::Key::F},
        {"Changement rapide", "fastWeapon", sf::Mouse::Wheel::Vertical},
        {"Arme 1", "Wp1", sf::Keyboard::Key::Num1},
        {"Arme 2", "Wp2", sf::Keyboard::Key::Num2},
        {"Arme 3", "Wp3", sf::Keyboard::Key::Num3},
        {"Arme 4", "Wp4", sf::Keyboard::Key::Num4},
        {"Arme 5", "Wp5", sf::Keyboard::Key::Num5},
        {"Arme 6", "Wp6", sf::Keyboard::Key::Num6},
        {"Arme 7", "Wp7", sf::Keyboard::Key::Num7},
        {"Arme 8", "Wp8", sf::Keyboard::Key::Num8},
        {"Arme 9", "Wp9", sf::Keyboard::Key::Num9},
        {"Arme 10", "Wp10", sf::Keyboard::Key::Num0},
    };
    Set _page = Set::binds;
    sf::FloatRect pageButtonRect(const sf::RenderWindow& win) const;
    void drawPageButton(sf::RenderWindow& win, const sf::Font& font, sf::Color color,
                        sf::Color sColor) const;
};
