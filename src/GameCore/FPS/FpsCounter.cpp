#include "FpsCounter.hpp"
#include <SFML/System/Time.hpp>

void FpsCounter::reset() {
    _smoothed = 0.f;
    _first = true;
    _clock.restart();
}

void FpsCounter::update() {
    float dt = _clock.restart().asSeconds();
    if (_first) {
        _first = false;
        return;
    }
    if (dt <= 0.f)
        return;

    float currentFps = 1.f / dt;
    _smoothed = (_smoothed == 0.f) ? currentFps : 0.9f * _smoothed + 0.1f * currentFps;
}
