#pragma once

#include "aircraft/FlightState.hpp"
#include "input/InputManager.hpp"
#include "terrain/Terrain.hpp"

namespace FlightSim {

/**
 * @brief FlightPhysics - Simplified 6-DOF flight dynamics engine.
 * Computes throttle acceleration, pitch/roll/yaw response, aerodynamic drag,
 * gravity, coordinated banking turns, and ground terrain collision response.
 */
class FlightPhysics {
public:
    FlightPhysics();

    // Integrates flight equations over delta time using keyboard control states
    void update(float dt, const InputManager& input, const Terrain& terrain);

    // Telemetry accessors
    const FlightState& getState() const { return m_state; }
    FlightState& getState() { return m_state; }

    // Resets flight state to starting cruise profile
    void reset();

private:
    FlightState m_state;

    // Aerodynamic tuning parameters
    float m_pitchRate{ 38.0f };       // Deg/sec pitch response
    float m_rollRate{ 65.0f };        // Deg/sec roll response
    float m_yawRate{ 24.0f };         // Deg/sec manual rudder response
    float m_throttleRate{ 0.35f };    // Throttle change per second
    float m_dihedralStability{ 16.0f};// Deg/sec self-leveling roll restoring rate

    float m_minAirspeed{ 25.0f };     // Stall boundary (m/s)
    float m_maxAirspeed{ 140.0f };    // Top speed (m/s)
};

} // namespace FlightSim
