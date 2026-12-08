#pragma once

#include "core/TimeStep.hpp"
#include "camera/Camera.hpp"
#include "aircraft/AircraftModel.hpp"
#include "aircraft/FlightState.hpp"
#include "terrain/Terrain.hpp"
#include "graphics/Skybox.hpp"
#include "graphics/Lighting.hpp"
#include "avionics/HUD.hpp"
#include "avionics/Radar.hpp"

#include <string>

namespace FlightSim {

class Renderer {
public:
    Renderer();

    void init();
    void reshape(int width, int height);
    void render(const TimeStep& timeStep, const Camera& camera, const FlightState& flightState);
    void toggleHUDVisibility() { m_hud.toggleVisibility(); }
    void toggleRadarVisibility() { m_radar.toggleVisibility(); }
    void setAutopilotStatus(bool enabled, bool demoMode) {
        m_hud.setAutopilotStatus(enabled, demoMode);
    }

    int getWindowWidth() const { return m_windowWidth; }
    int getWindowHeight() const { return m_windowHeight; }

    const Terrain& getTerrain() const { return m_terrain; }

    // Captures current framebuffer contents to an uncompressed 24-bit BMP image
    bool captureScreenshot(const std::string& filepath) const;

private:
    void render3DScene(const Camera& camera, const FlightState& flightState);
    void render2DOverlay(const TimeStep& timeStep, const Camera& camera, const FlightState& flightState);
    void drawHudFrame();

    Terrain m_terrain;
    Skybox m_skybox;
    Lighting m_lighting;
    AircraftModel m_aircraftModel;
    HUD m_hud;
    Radar m_radar;

    int m_windowWidth{ 800 };
    int m_windowHeight{ 600 };
};

} // namespace FlightSim
