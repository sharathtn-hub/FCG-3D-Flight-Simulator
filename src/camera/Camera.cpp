#include "camera/Camera.hpp"
#include "math/MathUtils.hpp"

#include <GL/glu.h>
#include <GL/freeglut.h>
#include <cmath>

namespace FlightSim {

Camera::Camera() {
    reset();
}

void Camera::reset() {
    m_mode = CameraMode::Chase;
    m_position = { 0.0f, 99.0f, 172.0f };
    m_target = { 0.0f, 95.0f, 150.0f };
    m_up = { 0.0f, 1.0f, 0.0f };
    m_yaw = 270.0f;
    m_pitch = -8.0f;
    updateVectors();
}

void Camera::toggleMode() {
    switch (m_mode) {
        case CameraMode::Chase: {
            m_mode = CameraMode::Free;
            Vector3 direction = (m_target - m_position).normalized();
            m_pitch = Math::radToDeg(std::asin(Math::clamp(direction.y, -1.0f, 1.0f)));
            m_yaw = Math::radToDeg(std::atan2(direction.z, direction.x));
            updateVectors();
            break;
        }
        case CameraMode::Free:
            m_mode = CameraMode::Chase;
            break;
    }
}

void Camera::updateVectors() {
    float yawRad = Math::degToRad(m_yaw);
    float pitchRad = Math::degToRad(m_pitch);

    Vector3 front;
    front.x = std::cos(pitchRad) * std::cos(yawRad);
    front.y = std::sin(pitchRad);
    front.z = std::cos(pitchRad) * std::sin(yawRad);
    m_forward = front.normalized();

    Vector3 worldUp(0.0f, 1.0f, 0.0f);
    m_right = m_forward.cross(worldUp).normalized();
    m_up = m_right.cross(m_forward).normalized();
}

void Camera::update(float dt, InputManager& input, const FlightState& flightState) {
    if (dt <= 0.0f) return;

    // Toggle Camera Mode on 'C'
    if (input.wasKeyJustPressed('c') || input.wasKeyJustPressed('C')) {
        toggleMode();
    }

    switch (m_mode) {
        case CameraMode::Chase:
            updateChaseCamera(dt, flightState);
            break;
        case CameraMode::Free:
            updateFreeCamera(dt, input);
            break;
    }
}

void Camera::updateChaseCamera(float dt, const FlightState& flightState) {
    Vector3 forward = flightState.getForwardVector();

    // Ideal camera position: behind and above the aircraft
    Vector3 idealPos = flightState.position - (forward * m_chaseDistance) + Vector3(0.0f, m_chaseHeight, 0.0f);

    // Target point: look ahead of the aircraft along its flight path
    Vector3 idealTarget = flightState.position + (forward * 6.0f) + Vector3(0.0f, 0.8f, 0.0f);

    // Smooth spring-damper tracking without sudden snapping
    float tPos = Math::clamp(7.5f * dt, 0.0f, 1.0f);
    float tTarget = Math::clamp(14.0f * dt, 0.0f, 1.0f);

    m_position = Vector3::lerp(m_position, idealPos, tPos);
    m_target = Vector3::lerp(m_target, idealTarget, tTarget);

    // Dynamic bank tilt for cinematic feel
    float bankRad = Math::degToRad(flightState.roll * 0.25f);
    m_up = Vector3(-std::sin(bankRad), std::cos(bankRad), 0.0f).normalized();
}

void Camera::updateFreeCamera(float dt, const InputManager& input) {
    // 1. Rotation via Arrow Keys
    float turnDelta = m_freeTurnSpeed * dt;
    if (input.isSpecialKeyPressed(GLUT_KEY_LEFT))  m_yaw -= turnDelta;
    if (input.isSpecialKeyPressed(GLUT_KEY_RIGHT)) m_yaw += turnDelta;
    if (input.isSpecialKeyPressed(GLUT_KEY_UP))    m_pitch += turnDelta;
    if (input.isSpecialKeyPressed(GLUT_KEY_DOWN))  m_pitch -= turnDelta;

    m_pitch = Math::clamp(m_pitch, -89.0f, 89.0f);
    updateVectors();

    // 2. Translational Movement
    float velocity = m_freeMoveSpeed * dt;
    if (input.isKeyPressed('w') || input.isKeyPressed('W')) m_position += m_forward * velocity;
    if (input.isKeyPressed('s') || input.isKeyPressed('S')) m_position -= m_forward * velocity;
    if (input.isKeyPressed('a') || input.isKeyPressed('A')) m_position -= m_right * velocity;
    if (input.isKeyPressed('d') || input.isKeyPressed('D')) m_position += m_right * velocity;
    if (input.isSpecialKeyPressed(GLUT_KEY_PAGE_UP))        m_position.y += velocity;
    if (input.isSpecialKeyPressed(GLUT_KEY_PAGE_DOWN))      m_position.y -= velocity;

    m_target = m_position + m_forward;
}

void Camera::applyView() const {
    gluLookAt(
        static_cast<double>(m_position.x), static_cast<double>(m_position.y), static_cast<double>(m_position.z),
        static_cast<double>(m_target.x),   static_cast<double>(m_target.y),   static_cast<double>(m_target.z),
        static_cast<double>(m_up.x),       static_cast<double>(m_up.y),       static_cast<double>(m_up.z)
    );
}

} // namespace FlightSim
