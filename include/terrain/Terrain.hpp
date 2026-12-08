#pragma once

#include "math/Vector3.hpp"
#include <GL/gl.h>

namespace FlightSim {

/**
 * @brief Terrain - Procedural low-poly mountain terrain mesh generator and renderer.
 * Manages grid elevation synthesis, normal vector calculation, altitude color stratification,
 * and high-performance OpenGL Display List rendering.
 */
class Terrain {
public:
    Terrain();
    ~Terrain();

    // Builds the terrain mesh and compiles it into an OpenGL Display List
    void init();

    // Renders the terrain geometry
    void render() const;

    // Queries elevation at arbitrary world coordinate (x, z)
    float getElevationAt(float x, float z) const;

    // World coverage queries
    float getWorldMinX() const { return -m_halfWidth; }
    float getWorldMaxX() const { return m_halfWidth; }
    float getWorldMinZ() const { return -m_halfDepth; }
    float getWorldMaxZ() const { return m_halfDepth; }

private:
    struct ColorRGB {
        float r, g, b;
    };

    ColorRGB getColorForElevation(float height, const Vector3& normal) const;

    int m_gridResolutionX{120}; // Number of grid cells along X
    int m_gridResolutionZ{120}; // Number of grid cells along Z
    float m_cellSpacing{10.0f};  // Distance between adjacent vertices (meters)

    float m_halfWidth{0.0f};
    float m_halfDepth{0.0f};

    GLuint m_displayListId{0};
    bool m_isInitialized{false};
};

} // namespace FlightSim
