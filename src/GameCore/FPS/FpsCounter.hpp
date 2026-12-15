#pragma once

#include <SFML/System/Clock.hpp>

class FpsCounter {
  public:
    void reset();
    void update();
    float smoothed() const {
        return _smoothed;
    }

  private:
    sf::Clock _clock;
    float _smoothed = 0.f;
    bool _first = true;
};
