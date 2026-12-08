#pragma once

#include "aircraft/FlightState.hpp"

namespace FlightSim {

/**
 * @brief Autopilot - Altitude and heading hold with an optional demo flight profile.
 */
class Autopilot {
public:
    void setEnabled(bool enabled);
    void toggleEnabled();
    bool isEnabled() const { return m_enabled; }

    void setDemoMode(bool enabled);
    void toggleDemoMode();
    bool isDemoMode() const { return m_demoMode; }

    void captureTargets(const FlightState& state);
    void update(float dt, FlightState& state);

private:
    bool m_enabled{ false };
    bool m_demoMode{ false };
    bool m_targetsCaptured{ false };
    float m_targetAltitude{ 95.0f };
    float m_targetHeading{ 270.0f };
    float m_demoTime{ 0.0f };
};

} // namespace FlightSim
