#include "physics/Autopilot.hpp"
#include "math/MathUtils.hpp"
#include <cmath>

namespace FlightSim {

void Autopilot::setEnabled(bool enabled) {
    m_enabled = enabled;
    if (!enabled) {
        m_demoMode = false;
    }
}

void Autopilot::toggleEnabled() {
    m_enabled = !m_enabled;
    m_targetsCaptured = false;
    if (!m_enabled) {
        m_demoMode = false;
    }
}

void Autopilot::setDemoMode(bool enabled) {
    m_demoMode = enabled;
    if (enabled) {
        m_enabled = true;
        m_demoTime = 0.0f;
        m_targetsCaptured = false;
    }
}

void Autopilot::toggleDemoMode() {
    setDemoMode(!m_demoMode);
}

void Autopilot::captureTargets(const FlightState& state) {
    m_targetAltitude = state.altitudeMSL;
    m_targetHeading = state.yaw;
    m_demoTime = 0.0f;
    m_targetsCaptured = true;
}

void Autopilot::update(float dt, FlightState& state) {
    if (!m_enabled || dt <= 0.0f) return;

    if (!m_targetsCaptured) {
        captureTargets(state);
    }

    float targetPitch = 0.0f;
    float targetRoll = 0.0f;

    if (m_demoMode) {
        // Demo mode makes a slow, continuous circuit instead of fixed poses.
        m_demoTime += dt;
        m_targetHeading += 3.5f * dt;
        while (m_targetHeading >= 360.0f) m_targetHeading -= 360.0f;
        targetRoll = std::sin(m_demoTime * 0.35f) * 10.0f;
        targetPitch = std::sin(m_demoTime * 0.22f) * 2.5f;
    } else {
        // Altitude hold: convert a small altitude error into a gentle pitch command.
        float altitudeError = m_targetAltitude - state.altitudeMSL;
        targetPitch = Math::clamp(altitudeError * 0.012f, -4.0f, 4.0f);
    }

    // Heading hold uses the smallest signed turn error and limits bank angle.
    float headingError = std::fmod(state.yaw - m_targetHeading + 540.0f, 360.0f) - 180.0f;
    if (!m_demoMode) {
        targetRoll = Math::clamp(-headingError * 0.35f, -12.0f, 12.0f);
    }

    // Rate-limited smoothing prevents abrupt control reversal.
    float pitchStep = Math::clamp(targetPitch - state.pitch, -12.0f * dt, 12.0f * dt);
    float rollStep = Math::clamp(targetRoll - state.roll, -20.0f * dt, 20.0f * dt);
    state.pitch = Math::clamp(state.pitch + pitchStep, -55.0f, 55.0f);
    state.roll = Math::clamp(state.roll + rollStep, -70.0f, 70.0f);

    if (m_demoMode) {
        state.throttle = Math::lerp(state.throttle, 0.68f, 0.25f * dt);
    }
}

} // namespace FlightSim
