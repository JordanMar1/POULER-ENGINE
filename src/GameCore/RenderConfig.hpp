#pragma once

#include <cmath>


namespace rc {

constexpr float FOV = 1.0472f;
constexpr int RAY_COUNT = 320;
constexpr float MAX_DEPTH = 50.0f;
constexpr unsigned FLOOR_DIV = 3;
constexpr int RAY_COL_WIDTH = 2;
constexpr float PI = 3.14159265358979f;

inline float normalizeAngle(float a) {
    while (a > PI)
        a -= 2.f * PI;
    while (a < -PI)
        a += 2.f * PI;
    return a;
}

} // namespace rc
