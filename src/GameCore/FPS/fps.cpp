#include "../GameCore.hpp"

void GameCore::resetFps() {
    _smoothedFps = 0.f;
    _fpsFirstFrame = true;
    _fpsClock.restart();
}

void GameCore::updateFps() {
    float dt = _fpsClock.restart().asSeconds();
    if (_fpsFirstFrame) {
        _fpsFirstFrame = false;
        return;
    }
    if (dt <= 0.f)
        return;

    float currentFps = 1.f / dt;
    _smoothedFps = (_smoothedFps == 0.f)
        ? currentFps
        : 0.9f * _smoothedFps + 0.1f * currentFps;
}
