#pragma once

#include <cmath>
#include <algorithm>

namespace FlightSim {
namespace Math {

    constexpr float PI = 3.14159265358979323846f;
    constexpr float TWO_PI = 6.28318530717958647692f;
    constexpr float HALF_PI = 1.57079632679489661923f;
    constexpr float DEG2RAD = PI / 180.0f;
    constexpr float RAD2DEG = 180.0f / PI;

    inline float degToRad(float deg) { return deg * DEG2RAD; }
    inline float radToDeg(float rad) { return rad * RAD2DEG; }

    inline float clamp(float value, float minVal, float maxVal) {
        return std::max(minVal, std::min(maxVal, value));
    }

    inline float lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

} // namespace Math
} // namespace FlightSim
