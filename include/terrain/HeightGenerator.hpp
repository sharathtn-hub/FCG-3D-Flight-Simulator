#pragma once

#include "math/Vector3.hpp"

namespace FlightSim {

/**
 * @brief HeightGenerator - Procedural mathematical terrain elevation synthesizer.
 * Uses multi-harmonic sinusoidal functions and ridge synthesis to create
 * naturalistic mountains, foothills, and valleys.
 */
class HeightGenerator {
public:
    // Computes elevation h = f(x, z) in world units
    static float getHeight(float x, float z);

    // Computes normalized surface normal at (x, z) via finite central differences
    static Vector3 getNormal(float x, float z, float sampleStep = 1.0f);

    // Elevation limits for color stratification and altitude clamping
    static constexpr float MIN_ELEVATION = 0.0f;
    static constexpr float MAX_ELEVATION = 140.0f;
};

} // namespace FlightSim
