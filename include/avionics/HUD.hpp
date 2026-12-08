#pragma once

#include "aircraft/FlightState.hpp"
#include "camera/Camera.hpp"
#include "core/TimeStep.hpp"
#include "avionics/AttitudeIndicator.hpp"

namespace FlightSim {

/**
 * @brief HUD - Master 2D Head-Up Display and Flight Instrument Suite coordinator.
 * Renders the Primary Flight Display (PFD) including airspeed tape, altitude tape,
 * heading compass ribbon, vertical speed indicator, engine throttle bar,
 * central artificial horizon, and avionics telemetry.
 */
class HUD {
public:
    HUD();

    // Renders the complete HUD overlay in orthographic 2D space
    void render(const FlightState& state, const Camera& camera, const TimeStep& timeStep,
                int screenWidth, int screenHeight);

    // Visibility management (toggled via 'H' key)
    void toggleVisibility() { m_visible = !m_visible; }
    void setVisible(bool visible) { m_visible = visible; }
    bool isVisible() const { return m_visible; }
    void setAutopilotStatus(bool enabled, bool demoMode) {
        m_autopilotEnabled = enabled;
        m_demoMode = demoMode;
    }

private:
    void drawAirspeedTape(float airspeedKts, float x, float y, float height) const;
    void drawAltitudeTape(float altMsl, float altAgl, float x, float y, float height) const;
    void drawVerticalSpeedIndicator(float vsMps, float x, float y, float height) const;
    void drawHeadingCompass(float headingDeg, float centerX, float y, float width,
                            float height = 56.0f) const;
    void drawThrottleIndicator(float throttle, float x, float y, float height) const;
    void drawFlightStatus(const FlightState& state, const Camera& camera, const TimeStep& timeStep,
                          int screenWidth, int screenHeight) const;

    AttitudeIndicator m_attitudeIndicator;
    bool m_visible{ true };
    bool m_autopilotEnabled{ false };
    bool m_demoMode{ false };
};

} // namespace FlightSim
