#include "avionics/Radar.hpp"

#include "avionics/FontRenderer.hpp"
#include "graphics/ColorPalette.hpp"
#include "math/MathUtils.hpp"

#include <GL/gl.h>
#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace FlightSim {
namespace {

struct Waypoint {
    const char* name;
    float x;
    float z;
};

constexpr Waypoint WAYPOINTS[] = {
    { "ALPHA",    0.0f, -400.0f },
    { "BRAVO", -450.0f,    0.0f },
    { "CHARLIE", 420.0f,  420.0f }
};

constexpr int CIRCLE_SEGMENTS = 64;

float normalizeDegrees(float angle) {
    angle = std::fmod(angle, 360.0f);
    return angle < 0.0f ? angle + 360.0f : angle;
}

void drawCircle(float centerX, float centerY, float radius, bool filled) {
    glBegin(filled ? GL_TRIANGLE_FAN : GL_LINE_LOOP);
    if (filled) glVertex2f(centerX, centerY);
    for (int i = 0; i <= CIRCLE_SEGMENTS; ++i) {
        const float angle = static_cast<float>(i) * Math::TWO_PI / CIRCLE_SEGMENTS;
        glVertex2f(centerX + std::cos(angle) * radius,
                   centerY + std::sin(angle) * radius);
    }
    glEnd();
}

} // namespace

void Radar::update(float dt) {
    if (dt <= 0.0f) return;
    m_sweepAngle = normalizeDegrees(m_sweepAngle + 48.0f * dt);
}

void Radar::render(const FlightState& state, const Terrain& terrain,
                   float centerX, float centerY, float radius) {
    if (radius <= 0.0f) return;

    constexpr float border = 18.0f;
    const float scopeRadius = radius - border;
    if (scopeRadius <= 1.0f) return;

    const float pixelsPerMeter = scopeRadius / m_rangeMeters;

    glColor4f(0.008f, 0.025f, 0.035f, 0.94f);
    drawCircle(centerX, centerY, radius, true);

    glColor4f(0.015f, 0.065f, 0.075f, 0.94f);
    drawCircle(centerX, centerY, scopeRadius, true);

    constexpr float sampleSpacing = 35.0f;
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for (float dz = -m_rangeMeters; dz <= m_rangeMeters; dz += sampleSpacing) {
        for (float dx = -m_rangeMeters; dx <= m_rangeMeters; dx += sampleSpacing) {
            if (dx * dx + dz * dz > (m_rangeMeters - sampleSpacing) * (m_rangeMeters - sampleSpacing)) {
                continue;
            }

            const float worldX = state.position.x + dx;
            const float worldZ = state.position.z + dz;
            if (worldX < terrain.getWorldMinX() || worldX > terrain.getWorldMaxX()
                || worldZ < terrain.getWorldMinZ() || worldZ > terrain.getWorldMaxZ()) {
                continue;
            }

            const float elevation = terrain.getElevationAt(worldX, worldZ);
            if (elevation >= state.altitudeMSL - 15.0f) {
                glColor4f(Colors::HUD_AMBER.r, Colors::HUD_AMBER.g, Colors::HUD_AMBER.b, 0.9f);
            } else if (elevation >= state.altitudeMSL - 45.0f) {
                glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 0.8f);
            } else {
                glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.48f);
            }

            glVertex2f(centerX + dx * pixelsPerMeter,
                       centerY + dz * pixelsPerMeter);
        }
    }
    glEnd();

    // North-up range rings and cardinal reference lines.
    glLineWidth(1.0f);
    glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.34f);
    for (int ring = 1; ring <= 4; ++ring) {
        drawCircle(centerX, centerY, scopeRadius * static_cast<float>(ring) / 4.0f, false);
    }
    glBegin(GL_LINES);
        glVertex2f(centerX - scopeRadius, centerY);
        glVertex2f(centerX + scopeRadius, centerY);
        glVertex2f(centerX, centerY - scopeRadius);
        glVertex2f(centerX, centerY + scopeRadius);
    glEnd();

    // Waypoints use fixed world coordinates; their plotted offsets are relative
    // to the live aircraft world position.
    float nearestDistance = m_rangeMeters;
    const Waypoint* nearestWaypoint = nullptr;

    for (const Waypoint& waypoint : WAYPOINTS) {
        const float dx = waypoint.x - state.position.x;
        const float dz = waypoint.z - state.position.z;
        const float distance = std::sqrt(dx * dx + dz * dz);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestWaypoint = &waypoint;
        }
        if (distance > m_rangeMeters - 100.0f) continue;

        const float markerX = centerX + dx * pixelsPerMeter;
        const float markerY = centerY + dz * pixelsPerMeter;
        const float markerSize = 5.0f;

        glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 1.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(markerX, markerY - markerSize);
            glVertex2f(markerX + markerSize, markerY);
            glVertex2f(markerX, markerY + markerSize);
            glVertex2f(markerX - markerSize, markerY);
        glEnd();

        FontRenderer::drawText(markerX + 7.0f, markerY - 5.0f, waypoint.name, GLUT_BITMAP_HELVETICA_10);
    }

    // North marker and rotating sweep.
    glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 0.9f);
    FontRenderer::drawTextCentered(centerX, centerY - radius + 12.0f, "N", GLUT_BITMAP_HELVETICA_10);

    const float sweepRadians = Math::degToRad(m_sweepAngle - 90.0f);
    glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 0.55f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(centerX, centerY);
        glVertex2f(centerX + std::cos(sweepRadians) * scopeRadius,
                   centerY + std::sin(sweepRadians) * scopeRadius);
    glEnd();

    // Ownship points in the direction represented by FlightState::yaw.
    const float ownshipSize = 10.0f;
    const float headingRadians = Math::degToRad(state.yaw);
    const float forwardX = std::cos(headingRadians);
    const float forwardY = std::sin(headingRadians);
    const float rightX = -forwardY;
    const float rightY = forwardX;
    glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 1.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(centerX + forwardX * ownshipSize,
                   centerY + forwardY * ownshipSize);
        glVertex2f(centerX - forwardX * ownshipSize * 0.65f + rightX * ownshipSize * 0.65f,
                   centerY - forwardY * ownshipSize * 0.65f + rightY * ownshipSize * 0.65f);
        glVertex2f(centerX - forwardX * ownshipSize * 0.65f - rightX * ownshipSize * 0.65f,
                   centerY - forwardY * ownshipSize * 0.65f - rightY * ownshipSize * 0.65f);
    glEnd();

    // Circular bezel is drawn last so scope symbology stays inside its face.
    glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.8f);
    glLineWidth(1.5f);
    drawCircle(centerX, centerY, radius, false);
    glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 0.48f);
    drawCircle(centerX, centerY, scopeRadius, false);

    char rangeLabel[24];
    std::snprintf(rangeLabel, sizeof(rangeLabel), "RNG %.1f KM", m_rangeMeters / 1000.0f);
    glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 1.0f);
    FontRenderer::drawTextCentered(centerX, centerY + radius - 7.0f, rangeLabel, GLUT_BITMAP_HELVETICA_10);

    char headingLabel[24];
    std::snprintf(headingLabel, sizeof(headingLabel), "HDG %03.0f", state.yaw);
    glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 1.0f);
    FontRenderer::drawText(centerX - radius + 6.0f, centerY - radius + 12.0f,
                           headingLabel, GLUT_BITMAP_HELVETICA_10);

    if (nearestWaypoint != nullptr) {
        const float dx = nearestWaypoint->x - state.position.x;
        const float dz = nearestWaypoint->z - state.position.z;
        const float waypointBearing = normalizeDegrees(Math::radToDeg(std::atan2(dx, -dz)));
        const float aircraftBearing = normalizeDegrees(state.yaw - 270.0f);
        const float relativeBearing = normalizeDegrees(waypointBearing - aircraftBearing);

        char waypointInfo[48];
        std::snprintf(waypointInfo, sizeof(waypointInfo), "%s %0.0fM BRG %03.0f",
                      nearestWaypoint->name, nearestDistance, relativeBearing);
        glColor4f(Colors::HUD_CYAN.r, Colors::HUD_CYAN.g, Colors::HUD_CYAN.b, 1.0f);
        FontRenderer::drawTextCentered(centerX, centerY + radius + 7.0f,
                                       waypointInfo, GLUT_BITMAP_HELVETICA_10);
    }

}

} // namespace FlightSim
