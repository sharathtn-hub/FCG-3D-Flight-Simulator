#pragma once

namespace FlightSim {
namespace Colors {

    struct Color4f {
        float r, g, b, a;
    };

    // Standard Cockpit / Avionics Palette
    inline constexpr Color4f HUD_GREEN      { 0.0f,  1.0f,  0.25f, 1.0f }; // Classic HUD Phosphor Green
    inline constexpr Color4f HUD_CYAN       { 0.1f,  0.85f, 1.0f,  1.0f }; // Nav / Waypoint Cyan
    inline constexpr Color4f HUD_AMBER      { 1.0f,  0.75f, 0.0f,  1.0f }; // Caution Amber
    inline constexpr Color4f HUD_RED        { 1.0f,  0.15f, 0.15f, 1.0f }; // Warning Red
    inline constexpr Color4f TEXT_WHITE     { 0.95f, 0.95f, 0.95f, 1.0f }; // Clean Readout White
    inline constexpr Color4f TEXT_MUTED     { 0.6f,  0.65f, 0.7f,  1.0f }; // Secondary Muted Grey

    // Horizon / Environment Palette
    inline constexpr Color4f SKY_BLUE       { 0.2f,  0.5f,  0.85f, 1.0f }; // Artificial Horizon Sky
    inline constexpr Color4f GROUND_BROWN   { 0.45f, 0.28f, 0.12f, 1.0f }; // Artificial Horizon Earth
    inline constexpr Color4f BACKGROUND_DARK{ 0.08f, 0.12f, 0.20f, 1.0f }; // Deep Slate Space

} // namespace Colors
} // namespace FlightSim
