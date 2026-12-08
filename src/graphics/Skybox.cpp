#include "graphics/Skybox.hpp"
#include "math/MathUtils.hpp"
#include <cmath>

namespace FlightSim {
namespace {

struct SkyPoint {
    float x;
    float y;
    float z;
};

SkyPoint normalized(const SkyPoint& point) {
    const float length = std::sqrt(point.x * point.x + point.y * point.y + point.z * point.z);
    return { point.x / length, point.y / length, point.z / length };
}

SkyPoint cloudPoint(float theta, float phi, float radius, float offsetX, float offsetY) {
    const SkyPoint direction{
        std::cos(phi) * std::sin(theta),
        std::sin(phi),
        std::cos(phi) * std::cos(theta)
    };
    const SkyPoint horizontal{ std::cos(theta), 0.0f, -std::sin(theta) };
    const SkyPoint vertical{
        -std::sin(phi) * std::sin(theta),
        std::cos(phi),
        -std::sin(phi) * std::cos(theta)
    };
    return normalized({
        direction.x * radius + horizontal.x * offsetX + vertical.x * offsetY,
        direction.y * radius + horizontal.y * offsetX + vertical.y * offsetY,
        direction.z * radius + horizontal.z * offsetX + vertical.z * offsetY
    });
}

void drawCloudPuff(float theta, float phi, float radius, float offsetX, float offsetY,
                   float width, float height, float opacity) {
    constexpr int segments = 20;
    const SkyPoint centerDirection = cloudPoint(theta, phi, radius, offsetX, offsetY);
    glColor4f(0.92f, 0.96f, 1.0f, opacity);
    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(centerDirection.x * radius, centerDirection.y * radius,
                   centerDirection.z * radius);
        for (int i = 0; i <= segments; ++i) {
            const float angle = static_cast<float>(i) * Math::TWO_PI / segments;
            const SkyPoint edge = cloudPoint(theta, phi, radius,
                offsetX + std::cos(angle) * width,
                offsetY + std::sin(angle) * height);
            glColor4f(0.92f, 0.96f, 1.0f, opacity * 0.08f);
            glVertex3f(edge.x * radius, edge.y * radius, edge.z * radius);
        }
    glEnd();
}

void drawProceduralClouds(float radius) {
    const float cloudRadius = radius * 0.94f;
    for (int cluster = 0; cluster < 12; ++cluster) {
        const float theta = Math::TWO_PI * static_cast<float>(cluster) / 12.0f;
        const float phi = 0.10f + 0.13f * static_cast<float>(cluster % 3);
        const float spread = 100.0f + 15.0f * static_cast<float>(cluster % 4);
        drawCloudPuff(theta, phi, cloudRadius, 0.0f, 0.0f,
                      spread * 1.30f, 56.0f, 0.28f);
        drawCloudPuff(theta, phi, cloudRadius, -spread * 0.72f, 18.0f,
                      spread, 50.0f, 0.24f);
        drawCloudPuff(theta, phi, cloudRadius, spread * 0.76f, 12.0f,
                      spread * 1.08f, 48.0f, 0.23f);
    }
}

} // namespace

Skybox::Skybox() = default;

Skybox::~Skybox() {
    if (m_displayListId != 0) {
        glDeleteLists(m_displayListId, 1);
        m_displayListId = 0;
    }
}

void Skybox::init() {
    // Configure OpenGL atmospheric distance fog
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);

    // Fog color matches the horizon haze
    GLfloat fogColor[4] = { 0.65f, 0.78f, 0.90f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogf(GL_FOG_DENSITY, 0.0008f);
    glHint(GL_FOG_HINT, GL_NICEST);

    // Build the sky dome geometry display list
    if (m_isInitialized && m_displayListId != 0) {
        glDeleteLists(m_displayListId, 1);
    }

    m_displayListId = glGenLists(1);
    glNewList(m_displayListId, GL_COMPILE);

    float radius = 1800.0f;
    int slices = 32; // Longitude segments
    int stacks = 16; // Latitude segments

    // Sky gradient palette
    struct ColorRGB { float r, g, b; };
    ColorRGB zenithColor  { 0.16f, 0.38f, 0.78f }; // Deep atmospheric blue
    ColorRGB midSkyColor  { 0.38f, 0.62f, 0.88f }; // Radiant sky cyan
    ColorRGB horizonColor { 0.65f, 0.78f, 0.90f }; // Atmospheric haze
    ColorRGB groundColor  { 0.18f, 0.22f, 0.28f }; // Dark earth base

    // Render hemisphere latitude bands
    for (int i = -4; i < stacks; ++i) {
        float phi0 = static_cast<float>(i) * (Math::PI * 0.5f) / static_cast<float>(stacks);
        float phi1 = static_cast<float>(i + 1) * (Math::PI * 0.5f) / static_cast<float>(stacks);

        float y0 = radius * std::sin(phi0);
        float r0 = radius * std::cos(phi0);

        float y1 = radius * std::sin(phi1);
        float r1 = radius * std::cos(phi1);

        // Calculate elevation-based colors
        auto computeColor = [&](float phi) -> ColorRGB {
            if (phi < 0.0f) {
                float t = Math::clamp(-phi / 0.5f, 0.0f, 1.0f);
                return {
                    Math::lerp(horizonColor.r, groundColor.r, t),
                    Math::lerp(horizonColor.g, groundColor.g, t),
                    Math::lerp(horizonColor.b, groundColor.b, t)
                };
            } else if (phi < 0.4f) {
                float t = phi / 0.4f;
                return {
                    Math::lerp(horizonColor.r, midSkyColor.r, t),
                    Math::lerp(horizonColor.g, midSkyColor.g, t),
                    Math::lerp(horizonColor.b, midSkyColor.b, t)
                };
            } else {
                float t = (phi - 0.4f) / (Math::HALF_PI - 0.4f);
                return {
                    Math::lerp(midSkyColor.r, zenithColor.r, t),
                    Math::lerp(midSkyColor.g, zenithColor.g, t),
                    Math::lerp(midSkyColor.b, zenithColor.b, t)
                };
            }
        };

        ColorRGB col0 = computeColor(phi0);
        ColorRGB col1 = computeColor(phi1);

        glBegin(GL_TRIANGLE_STRIP);
        for (int j = 0; j <= slices; ++j) {
            float theta = static_cast<float>(j) * Math::TWO_PI / static_cast<float>(slices);
            float cosTheta = std::cos(theta);
            float sinTheta = std::sin(theta);

            glColor3f(col0.r, col0.g, col0.b);
            glVertex3f(r0 * cosTheta, y0, r0 * sinTheta);

            glColor3f(col1.r, col1.g, col1.b);
            glVertex3f(r1 * cosTheta, y1, r1 * sinTheta);
        }
        glEnd();
    }

    // Keep atmospheric fog on the gradient, but let the clouds retain their contrast.
    glDisable(GL_FOG);
    drawProceduralClouds(radius);
    glEnable(GL_FOG);

    glEndList();
    m_isInitialized = true;
}

void Skybox::render(const Vector3& cameraPosition) const {
    if (!m_isInitialized || m_displayListId == 0) return;

    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE); // Sky renders behind everything

    glPushMatrix();
    // Translate sky dome with the camera so viewer never approaches the sky boundary
    glTranslatef(cameraPosition.x, cameraPosition.y, cameraPosition.z);
    glCallList(m_displayListId);
    glPopMatrix();

    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

} // namespace FlightSim
