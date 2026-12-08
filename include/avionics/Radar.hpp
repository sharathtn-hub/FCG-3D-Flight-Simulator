#pragma once

#include "aircraft/FlightState.hpp"
#include "terrain/Terrain.hpp"

namespace FlightSim {

/**
 * @brief Radar - North-up plan position display with terrain and waypoints.
 */
class Radar {
public:
    void update(float dt);
    void render(const FlightState& state, const Terrain& terrain,
                float centerX, float centerY, float radius);
    void toggleVisibility() { m_visible = !m_visible; }
    bool isVisible() const { return m_visible; }

private:
    float m_sweepAngle{0.0f};
    float m_rangeMeters{1000.0f};
    bool m_visible{true};
};

} // namespace FlightSim
