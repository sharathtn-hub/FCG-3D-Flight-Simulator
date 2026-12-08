#pragma once

#include <GL/gl.h>

namespace FlightSim {

/**
 * @brief Lighting - Configures OpenGL fixed-function illumination pipeline.
 * Manages directional sunlight (GL_LIGHT0), ambient fill light, and color material tracking.
 */
class Lighting {
public:
    void init();
    void apply() const;
};

} // namespace FlightSim
