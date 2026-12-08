#include "physics/FlightPhysics.hpp"
#include "math/MathUtils.hpp"
#include <cmath>

namespace FlightSim {

FlightPhysics::FlightPhysics() {
    reset();
}

void FlightPhysics::reset() {
    m_state.reset();
}

void FlightPhysics::update(float dt, const InputManager& input, const Terrain& terrain) {
    if (dt <= 0.0f) return;

    // 1. Reset Flight State Trigger (R)
    if (input.isKeyPressed('r') || input.isKeyPressed('R')) {
        reset();
        return;
    }

    // 2. Throttle Control (Shift / '+' / ']' to increase, Ctrl / '-' / '[' to decrease)
    bool throttleUp = input.isShiftPressed() || input.isKeyPressed('=') || 
                      input.isKeyPressed('+') || input.isKeyPressed(']');
    bool throttleDown = input.isCtrlPressed() || input.isKeyPressed('-') || 
                        input.isKeyPressed('_') || input.isKeyPressed('[');

    if (throttleUp) {
        m_state.throttle = Math::clamp(m_state.throttle + m_throttleRate * dt, 0.0f, 1.0f);
    }
    if (throttleDown) {
        m_state.throttle = Math::clamp(m_state.throttle - m_throttleRate * dt, 0.0f, 1.0f);
    }

    // 3. Pitch Control (W = Nose Down / Dive, S = Nose Up / Climb)
    bool pitchUp = input.isKeyPressed('s') || input.isKeyPressed('S');
    bool pitchDown = input.isKeyPressed('w') || input.isKeyPressed('W');

    if (pitchUp) {
        m_state.pitch += m_pitchRate * dt;
    } else if (pitchDown) {
        m_state.pitch -= m_pitchRate * dt;
    }
    m_state.pitch = Math::clamp(m_state.pitch, -55.0f, 55.0f);

    // 4. Roll / Bank Control (A = Roll Left, D = Roll Right)
    bool rollLeft = input.isKeyPressed('a') || input.isKeyPressed('A');
    bool rollRight = input.isKeyPressed('d') || input.isKeyPressed('D');

    if (rollLeft) {
        m_state.roll -= m_rollRate * dt;
    } else if (rollRight) {
        m_state.roll += m_rollRate * dt;
    } else {
        // Aerodynamic dihedral self-leveling restoration
        if (std::abs(m_state.roll) > 0.1f) {
            float sign = (m_state.roll > 0.0f) ? 1.0f : -1.0f;
            m_state.roll -= sign * m_dihedralStability * dt;
            if (sign * m_state.roll < 0.0f) m_state.roll = 0.0f;
        }
    }
    m_state.roll = Math::clamp(m_state.roll, -70.0f, 70.0f);

    // 5. Yaw Control (Q = Rudder Left, E = Rudder Right) + Coordinated Turn
    float rudderInput = 0.0f;
    if (input.isKeyPressed('q') || input.isKeyPressed('Q')) {
        rudderInput -= m_yawRate;
    }
    if (input.isKeyPressed('e') || input.isKeyPressed('E')) {
        rudderInput += m_yawRate;
    }

    // Coordinated banking turn: Horizontal lift component induces heading change
    float bankRad = Math::degToRad(m_state.roll);
    float coordinatedTurnRate = std::sin(bankRad) * 32.0f; // Deg/sec heading turn

    m_state.yaw += (rudderInput + coordinatedTurnRate) * dt;
    while (m_state.yaw < 0.0f) m_state.yaw += 360.0f;
    while (m_state.yaw >= 360.0f) m_state.yaw -= 360.0f;

    // 6. Level Attitude Override (SPACE key)
    if (input.isKeyPressed(' ')) {
        m_state.roll = Math::lerp(m_state.roll, 0.0f, 8.0f * dt);
        m_state.pitch = Math::lerp(m_state.pitch, 0.0f, 8.0f * dt);
    }

    // 7. Airspeed & Thrust Integration
    float targetAirspeed = m_minAirspeed + m_state.throttle * (m_maxAirspeed - m_minAirspeed);

    // Gravity effects on forward speed: climbing trades kinetic for potential energy
    float pitchRad = Math::degToRad(m_state.pitch);
    float gravitySpeedChange = -std::sin(pitchRad) * 9.81f * 0.4f * dt;
    targetAirspeed += gravitySpeedChange;
    targetAirspeed = Math::clamp(targetAirspeed, m_minAirspeed, m_maxAirspeed);

    // Smooth engine inertia and drag acceleration
    m_state.airspeed = Math::lerp(m_state.airspeed, targetAirspeed, 1.2f * dt);

    // 8. Kinematic Position Integration
    Vector3 forward = m_state.getForwardVector();
    m_state.velocity = forward * m_state.airspeed;
    m_state.position += m_state.velocity * dt;

    // Vertical climb/descent rate (m/s)
    m_state.verticalSpeed = m_state.velocity.y;
    m_state.altitudeMSL = m_state.position.y;

    // 9. Ground Terrain Collision & Proximity Clamping
    float groundElevation = terrain.getElevationAt(m_state.position.x, m_state.position.z);
    float minSafeAltitude = groundElevation + 1.8f; // Gear / fuselage clearance

    if (m_state.position.y < minSafeAltitude) {
        m_state.position.y = minSafeAltitude;
        if (m_state.velocity.y < 0.0f) {
            m_state.velocity.y = 0.0f;
            m_state.verticalSpeed = 0.0f;
        }
        if (m_state.pitch < 0.0f) {
            m_state.pitch = 0.0f;
        }
    }

    m_state.altitudeAGL = m_state.position.y - groundElevation;
}

} // namespace FlightSim
