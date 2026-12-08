#pragma once

#include <chrono>
#include <cstdint>

namespace FlightSim {

class TimeStep {
public:
    TimeStep();

    // Call once at the start of each frame
    void update();

    // Accessors
    double getDeltaTime() const { return m_deltaTime; }
    double getFPS() const { return m_currentFPS; }
    uint64_t getTotalFrames() const { return m_frameCount; }
    double getTotalElapsedTime() const { return m_totalTime; }

private:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    TimePoint m_lastFrameTime;
    TimePoint m_fpsLastTime;

    double m_deltaTime{0.0};
    double m_currentFPS{0.0};
    double m_totalTime{0.0};

    uint64_t m_frameCount{0};
    uint32_t m_fpsFrameCounter{0};
};

} // namespace FlightSim
