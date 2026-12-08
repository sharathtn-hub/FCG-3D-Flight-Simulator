#pragma once

namespace FlightSim {
namespace Config {

    // Window Configuration
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    inline const char* WINDOW_TITLE = "3D Flight Cockpit & Radar Navigation Display";
    inline constexpr char PROJECT_VERSION[] = "1.0.0";

    // Background Clear Color (Atmospheric Dark Cockpit Slate Blue)
    constexpr float CLEAR_COLOR_R = 0.08f;
    constexpr float CLEAR_COLOR_G = 0.12f;
    constexpr float CLEAR_COLOR_B = 0.20f;
    constexpr float CLEAR_COLOR_A = 1.0f;

    // Timing
    constexpr double FPS_REFRESH_INTERVAL = 0.25; // Seconds between window title FPS updates

} // namespace Config
} // namespace FlightSim
