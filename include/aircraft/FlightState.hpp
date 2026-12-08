#pragma once

#include "math/Vector3.hpp"
#include "math/MathUtils.hpp"
#include <cmath>

namespace FlightSim {

/**
 * @brief FlightState - Centralized flight telemetry and kinematic state.
 * All units are standard metric internally; display conversions provided for knots.
 */
struct FlightState {
    // Spatial coordinates (World Space, meters)
    // +X = East, +Y = Up (Altitude), -Z = North (Forward standard)
    Vector3 position{ 0.0f, 95.0f, 150.0f };

    // Linear Velocity vector (m/s)
    Vector3 velocity{ 0.0f, 0.0f, -60.0f };

    // Flight Attitude (Euler Angles in degrees)
    float pitch{ 0.0f };  // Elevation angle: >0 nose up (climb), <0 nose down (dive) [-60 deg to +60 deg]
    float roll{ 0.0f };   // Bank angle: >0 bank right, <0 bank left [-75 deg to +75 deg]
    float yaw{ 270.0f };  // True heading compass angle [0.0 deg to 360.0 deg]

    // Propulsion & Performance Metrics
    float throttle{ 0.65f };    // Engine power setting: 0.0 (idle) to 1.0 (full military afterburner)
    float airspeed{ 65.0f };    // Forward speed (meters per second)
    float verticalSpeed{ 0.0f };// Climb / descent rate (meters per second)
    float altitudeMSL{ 95.0f }; // Altitude above Mean Sea Level (meters)
    float altitudeAGL{ 60.0f }; // Radar Altitude above Ground Level (meters)

    // Unit conversion helpers
    float getAirspeedKnots() const { return airspeed * 1.94384f; }
    float getAltitudeFeet() const { return altitudeMSL * 3.28084f; }

    // Computes normalized 3D forward direction vector from yaw and pitch
    Vector3 getForwardVector() const {
        float yawRad = Math::degToRad(yaw);
        float pitchRad = Math::degToRad(pitch);
        return Vector3(
            std::cos(pitchRad) * std::cos(yawRad),
            std::sin(pitchRad),
            std::cos(pitchRad) * std::sin(yawRad)
        ).normalized();
    }

    // Resets flight state to stable initial cruise profile
    void reset() {
        position = { 0.0f, 95.0f, 150.0f };
        velocity = { 0.0f, 0.0f, -65.0f };
        pitch = 0.0f;
        roll = 0.0f;
        yaw = 270.0f;
        throttle = 0.65f;
        airspeed = 65.0f;
        verticalSpeed = 0.0f;
        altitudeMSL = 95.0f;
        altitudeAGL = 60.0f;
    }
};

} // namespace FlightSim
