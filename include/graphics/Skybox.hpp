#pragma once

#include "math/Vector3.hpp"
#include <GL/gl.h>

namespace FlightSim {

/**
 * @brief Skybox - Atmospheric celestial gradient dome and distance fog manager.
 * Renders an expansive sky gradient around the viewer and blends distant terrain
 * seamlessly into the horizon using OpenGL fog.
 */
class Skybox {
public:
    Skybox();
    ~Skybox();

    void init();
    void render(const Vector3& cameraPosition) const;

private:
    GLuint m_displayListId{0};
    bool m_isInitialized{false};
};

} // namespace FlightSim
