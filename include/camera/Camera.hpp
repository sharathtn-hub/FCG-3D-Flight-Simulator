#pragma once

#include "math/Vector3.hpp"
#include "aircraft/FlightState.hpp"
#include "input/InputManager.hpp"

namespace FlightSim {

enum class CameraMode {
    Chase, // 3rd-person chase camera following aircraft
    Free   // 6-DOF free inspection camera
};

/**
 * @brief Camera - Chase and free inspection views.
 */
class Camera {
public:
    Camera();

    // Updates camera position/target based on active mode, delta time, and input
    void update(float dt, InputManager& input, const FlightState& flightState);

    // Applies view matrix to OpenGL Modelview stack via gluLookAt
    void applyView() const;

    // Mode management
    CameraMode getMode() const { return m_mode; }
    void setMode(CameraMode mode) { m_mode = mode; }
    void toggleMode();

    // Resets camera to default vantage point
    void reset();

    // Accessors
    const Vector3& getPosition() const { return m_position; }
    const Vector3& getTarget() const { return m_target; }
    float getYaw() const { return m_yaw; }
    float getPitch() const { return m_pitch; }
    const char* getModeString() const {
        switch (m_mode) {
            case CameraMode::Chase: return "CHASE";
            case CameraMode::Free: return "FREE";
        }
        return "CHASE";
    }

private:
    void updateFreeCamera(float dt, const InputManager& input);
    void updateChaseCamera(float dt, const FlightState& flightState);
    void updateVectors();

    CameraMode m_mode{ CameraMode::Chase };

    Vector3 m_position{ 0.0f, 98.0f, 175.0f };
    Vector3 m_target{ 0.0f, 95.0f, 150.0f };
    Vector3 m_up{ 0.0f, 1.0f, 0.0f };

    // Free camera orientation
    float m_yaw{ 270.0f };
    float m_pitch{ -8.0f };
    Vector3 m_forward{ 0.0f, 0.0f, -1.0f };
    Vector3 m_right{ 1.0f, 0.0f, 0.0f };

    float m_freeMoveSpeed{ 90.0f };
    float m_freeTurnSpeed{ 75.0f };

    // Chase camera parameters
    float m_chaseDistance{ 18.0f }; // Distance behind aircraft (m)
    float m_chaseHeight{ 4.8f };    // Height above aircraft (m)
};

} // namespace FlightSim
