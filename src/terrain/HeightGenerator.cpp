#include "terrain/HeightGenerator.hpp"
#include <cmath>

namespace FlightSim {

float HeightGenerator::getHeight(float x, float z) {
    // 1. Primary macro-scale mountain massifs (low frequency, high amplitude)
    float macro1 = std::sin(x * 0.0035f) * std::cos(z * 0.0035f);
    float macro2 = std::sin(x * 0.0060f + 1.2f) * std::cos(z * 0.0050f + 0.8f);
    float macro = (macro1 * 0.65f + macro2 * 0.35f);

    // 2. Mountain ridges (sharp crests created via absolute sinusoidal folds)
    float ridgeWave1 = std::abs(std::sin(x * 0.008f + z * 0.005f));
    float ridgeWave2 = std::abs(std::cos(x * 0.005f - z * 0.008f));
    float ridge = std::pow(1.0f - (ridgeWave1 * 0.5f + ridgeWave2 * 0.5f), 2.2f);

    // 3. Rolling foothills and valleys (medium frequency)
    float hills = std::sin(x * 0.015f) * std::cos(z * 0.018f) * 0.5f
                + std::cos(x * 0.022f + z * 0.014f) * 0.3f;

    // 4. Fine detail ripples (higher frequency)
    float micro = std::sin(x * 0.045f) * std::sin(z * 0.045f) * 0.15f;

    // Combine layers: macro gives broad elevation, ridge creates sharp crests, hills add variety
    float combined = (macro * 0.50f + ridge * 0.35f + hills * 0.12f + micro * 0.03f);

    // Normalize and scale to [MIN_ELEVATION, MAX_ELEVATION]
    // combined roughly spans [-0.6, +0.9] -> shift to positive range
    float scaled = (combined + 0.5f) * 85.0f;

    if (scaled < MIN_ELEVATION) scaled = MIN_ELEVATION;
    if (scaled > MAX_ELEVATION) scaled = MAX_ELEVATION;

    return scaled;
}

Vector3 HeightGenerator::getNormal(float x, float z, float sampleStep) {
    // Central differences approximation for surface gradient
    float hL = getHeight(x - sampleStep, z);
    float hR = getHeight(x + sampleStep, z);
    float hD = getHeight(x, z - sampleStep);
    float hU = getHeight(x, z + sampleStep);

    float dh_dx = (hR - hL) / (2.0f * sampleStep);
    float dh_dz = (hU - hD) / (2.0f * sampleStep);

    // Tangent vectors: T_x = (1, dh_dx, 0), T_z = (0, dh_dz, 1)
    // Normal = T_z x T_x = (-dh_dx, 1, -dh_dz)
    Vector3 normal(-dh_dx, 1.0f, -dh_dz);
    return normal.normalized();
}

} // namespace FlightSim
