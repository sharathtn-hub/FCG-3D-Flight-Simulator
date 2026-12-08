#include "terrain/Terrain.hpp"
#include "terrain/HeightGenerator.hpp"
#include "math/MathUtils.hpp"

#include <iostream>
#include <vector>

namespace FlightSim {

Terrain::Terrain() {
    m_halfWidth = (m_gridResolutionX * m_cellSpacing) * 0.5f;
    m_halfDepth = (m_gridResolutionZ * m_cellSpacing) * 0.5f;
}

Terrain::~Terrain() {
    if (m_displayListId != 0) {
        glDeleteLists(m_displayListId, 1);
        m_displayListId = 0;
    }
}

Terrain::ColorRGB Terrain::getColorForElevation(float height, const Vector3& normal) const {
    // Sloped cliffs expose more rock regardless of altitude
    float steepness = 1.0f - normal.y; // 0 = flat, 1 = vertical cliff

    // Base elevation bands
    ColorRGB valleyGreen  { 0.16f, 0.44f, 0.18f };
    ColorRGB hillGreen    { 0.30f, 0.55f, 0.22f };
    ColorRGB earthBrown   { 0.48f, 0.36f, 0.22f };
    ColorRGB rockGrey     { 0.55f, 0.56f, 0.58f };
    ColorRGB snowWhite    { 0.94f, 0.96f, 0.98f };

    ColorRGB baseColor;

    if (height < 25.0f) {
        float t = height / 25.0f;
        baseColor = {
            Math::lerp(valleyGreen.r, hillGreen.r, t),
            Math::lerp(valleyGreen.g, hillGreen.g, t),
            Math::lerp(valleyGreen.b, hillGreen.b, t)
        };
    } else if (height < 60.0f) {
        float t = (height - 25.0f) / 35.0f;
        baseColor = {
            Math::lerp(hillGreen.r, earthBrown.r, t),
            Math::lerp(hillGreen.g, earthBrown.g, t),
            Math::lerp(hillGreen.b, earthBrown.b, t)
        };
    } else if (height < 95.0f) {
        float t = (height - 60.0f) / 35.0f;
        baseColor = {
            Math::lerp(earthBrown.r, rockGrey.r, t),
            Math::lerp(earthBrown.g, rockGrey.g, t),
            Math::lerp(earthBrown.b, rockGrey.b, t)
        };
    } else {
        float t = Math::clamp((height - 95.0f) / 25.0f, 0.0f, 1.0f);
        baseColor = {
            Math::lerp(rockGrey.r, snowWhite.r, t),
            Math::lerp(rockGrey.g, snowWhite.g, t),
            Math::lerp(rockGrey.b, snowWhite.b, t)
        };
    }

    // Blend in rock color on steep slopes
    if (steepness > 0.35f && height < 100.0f) {
        float rockBlend = Math::clamp((steepness - 0.35f) / 0.35f, 0.0f, 0.85f);
        baseColor.r = Math::lerp(baseColor.r, rockGrey.r, rockBlend);
        baseColor.g = Math::lerp(baseColor.g, rockGrey.g, rockBlend);
        baseColor.b = Math::lerp(baseColor.b, rockGrey.b, rockBlend);
    }

    return baseColor;
}

void Terrain::init() {
    if (m_isInitialized && m_displayListId != 0) {
        glDeleteLists(m_displayListId, 1);
    }

    m_displayListId = glGenLists(1);
    glNewList(m_displayListId, GL_COMPILE);

    // Render terrain grid using continuous triangle strips
    for (int zIdx = 0; zIdx < m_gridResolutionZ; ++zIdx) {
        float z0 = -m_halfDepth + zIdx * m_cellSpacing;
        float z1 = z0 + m_cellSpacing;

        glBegin(GL_TRIANGLE_STRIP);
        for (int xIdx = 0; xIdx <= m_gridResolutionX; ++xIdx) {
            float x = -m_halfWidth + xIdx * m_cellSpacing;

            // Vertex 0: (x, z0)
            float h0 = HeightGenerator::getHeight(x, z0);
            Vector3 norm0 = HeightGenerator::getNormal(x, z0);
            ColorRGB col0 = getColorForElevation(h0, norm0);

            glNormal3f(norm0.x, norm0.y, norm0.z);
            glColor3f(col0.r, col0.g, col0.b);
            glVertex3f(x, h0, z0);

            // Vertex 1: (x, z1)
            float h1 = HeightGenerator::getHeight(x, z1);
            Vector3 norm1 = HeightGenerator::getNormal(x, z1);
            ColorRGB col1 = getColorForElevation(h1, norm1);

            glNormal3f(norm1.x, norm1.y, norm1.z);
            glColor3f(col1.r, col1.g, col1.b);
            glVertex3f(x, h1, z1);
        }
        glEnd();
    }

    glEndList();
    m_isInitialized = true;

    std::cout << "[INFO] Procedural Terrain compiled: " 
              << m_gridResolutionX << "x" << m_gridResolutionZ 
              << " cells covering " << (m_halfWidth * 2.0f) << "x" << (m_halfDepth * 2.0f) 
              << " world units." << std::endl;
}

void Terrain::render() const {
    if (m_isInitialized && m_displayListId != 0) {
        glCallList(m_displayListId);
    }
}

float Terrain::getElevationAt(float x, float z) const {
    return HeightGenerator::getHeight(x, z);
}

} // namespace FlightSim
