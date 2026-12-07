#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <optional>
#include <string>
#include <vector>

class Settings {
  public:
    enum Id { Fps, Music, Sfx, SensH, InvertH, SensV, InvertV, Count };

    Settings();

    void load(const std::string& path = "settings.cfg");
    void save(const std::string& path = "settings.cfg") const;

    void handleEvent(const sf::Event& event, sf::RenderWindow& win);
    void display(sf::RenderWindow& win, const sf::Font& font, sf::Color color, sf::Color ol,
                 float osize, sf::Color sColor, sf::Color sOl, float sOsize) const;
    bool consumeChanged();

    int getFpsLimit() const {
        return static_cast<int>(_rows[Fps].value);
    }
    float getMusicVolume() const {
        return _rows[Music].value;
    }
    float getSfxVolume() const {
        return _rows[Sfx].value;
    }
    float getSensX() const {
        return _rows[SensH].value * (_rows[InvertH].value > 0.5f ? -1.f : 1.f);
    }
    float getSensY() const {
        return _rows[SensV].value * (_rows[InvertV].value > 0.5f ? -1.f : 1.f);
    }

  private:
    struct Row {
        std::string id;
        std::string label;
        bool toggle = false;
        float min = 0.f;
        float max = 100.f;
        float value = 0.f;
        float step = 1.f;
        int decimals = 0;
    };

    static constexpr float LABEL_X = 50.f;
    static constexpr float START_Y = 50.f;
    static constexpr float SPACING = 40.f;
    static constexpr float TRACK_X = 450.f;
    static constexpr float TRACK_W = 300.f;
    static constexpr unsigned CHAR_SIZE = 20;

    std::vector<Row> _rows;
    size_t _selected = 0;
    std::optional<size_t> _dragging;
    bool _changed = false;

    float rowY(size_t i) const {
        return START_Y + static_cast<float>(i) * SPACING;
    }
    void setValue(size_t i, float v);
    void setFromX(size_t i, float x);
    void adjust(size_t i, int dir);
    std::optional<size_t> rowAt(sf::Vector2f p) const;
    std::string valueText(const Row& r) const;
};
