#include "core/TimeStep.hpp"
#include "core/Config.hpp"
#include <algorithm>

namespace FlightSim {

TimeStep::TimeStep() {
    m_lastFrameTime = Clock::now();
    m_fpsLastTime = m_lastFrameTime;
}

void TimeStep::update() {
    auto currentTime = Clock::now();
    std::chrono::duration<double> frameDuration = currentTime - m_lastFrameTime;
    m_deltaTime = frameDuration.count();
    m_lastFrameTime = currentTime;

    // Prevent physics spiral-of-death during large hitches
    m_deltaTime = std::clamp(m_deltaTime, 0.0, 0.1);

    m_totalTime += m_deltaTime;
    m_frameCount++;
    m_fpsFrameCounter++;

    std::chrono::duration<double> fpsDuration = currentTime - m_fpsLastTime;
    if (fpsDuration.count() >= Config::FPS_REFRESH_INTERVAL) {
        m_currentFPS = static_cast<double>(m_fpsFrameCounter) / fpsDuration.count();
        m_fpsFrameCounter = 0;
        m_fpsLastTime = currentTime;
    }
}

} // namespace FlightSim
