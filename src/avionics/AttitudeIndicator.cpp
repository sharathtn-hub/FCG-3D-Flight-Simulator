#include "avionics/AttitudeIndicator.hpp"
#include "avionics/FontRenderer.hpp"
#include "graphics/ColorPalette.hpp"
#include "math/MathUtils.hpp"

#include <GL/gl.h>
#include <GL/freeglut.h>
#include <cmath>
#include <cstdio>
#include <vector>

namespace FlightSim {
namespace {

struct Point2 {
    float x;
    float y;
};

float horizonDistance(const Point2& point, float rollRadians, float pitchOffset) {
    return -std::sin(rollRadians) * point.x
         + std::cos(rollRadians) * (point.y + pitchOffset);
}

std::vector<Point2> clipToHorizon(const std::vector<Point2>& polygon, float rollRadians,
                                  float pitchOffset, bool keepSky) {
    std::vector<Point2> clipped;
    if (polygon.empty()) return clipped;

    Point2 start = polygon.back();
    float startDistance = horizonDistance(start, rollRadians, pitchOffset);
    bool startInside = keepSky ? startDistance <= 0.0f : startDistance >= 0.0f;

    for (const Point2& end : polygon) {
        const float endDistance = horizonDistance(end, rollRadians, pitchOffset);
        const bool endInside = keepSky ? endDistance <= 0.0f : endDistance >= 0.0f;

        if (startInside != endInside) {
            const float t = startDistance / (startDistance - endDistance);
            clipped.push_back({
                start.x + (end.x - start.x) * t,
                start.y + (end.y - start.y) * t
            });
        }
        if (endInside) clipped.push_back(end);

        start = end;
        startDistance = endDistance;
        startInside = endInside;
    }

    return clipped;
}

void drawCircularFaceMask(float centerX, float centerY, float radius) {
    glPushMatrix();
    glTranslatef(centerX, centerY, 0.0f);
    glColor4f(0.015f, 0.045f, 0.060f, 1.0f);

    constexpr int arcSegments = 24;
    for (int quadrant = 0; quadrant < 4; ++quadrant) {
        const float startAngle = static_cast<float>(quadrant) * Math::HALF_PI;
        const float endAngle = startAngle + Math::HALF_PI;
        const float middleAngle = startAngle + Math::HALF_PI * 0.5f;
        const float cornerX = std::cos(middleAngle) >= 0.0f ? radius : -radius;
        const float cornerY = std::sin(middleAngle) >= 0.0f ? radius : -radius;

        glBegin(GL_POLYGON);
            glVertex2f(cornerX, cornerY);
            glVertex2f(std::cos(startAngle) * radius, std::sin(startAngle) * radius);
            for (int step = 1; step < arcSegments; ++step) {
                const float t = static_cast<float>(step) / static_cast<float>(arcSegments);
                const float angle = startAngle + (endAngle - startAngle) * t;
                glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
            }
            glVertex2f(std::cos(endAngle) * radius, std::sin(endAngle) * radius);
        glEnd();
    }

    glPopMatrix();
}

} // namespace

AttitudeIndicator::AttitudeIndicator() = default;

void AttitudeIndicator::render(const FlightState& state, float centerX, float centerY, float radius, int screenHeight) {
    // 1. Scissor Test to clip the moving horizon ball strictly inside the instrument gauge
    int scissorX = static_cast<int>(centerX - radius);
    int scissorY = screenHeight - static_cast<int>(centerY + radius);
    int scissorW = static_cast<int>(radius * 2.0f);
    int scissorH = static_cast<int>(radius * 2.0f);

    glEnable(GL_SCISSOR_TEST);
    glScissor(scissorX, scissorY, scissorW, scissorH);

    // 2. Moving Horizon Ball (Sky, Earth, Pitch Ladder)
    glPushMatrix();
    glTranslatef(centerX, centerY, 0.0f);
    drawHorizonBall(state.pitch, state.roll, radius);
    glPopMatrix();

    glDisable(GL_SCISSOR_TEST);

    // 3. Fixed Instrument Overlays (Drawn in unrotated screen coordinates)
    drawCircularFaceMask(centerX, centerY, radius);

    glPushMatrix();
    glTranslatef(centerX, centerY, 0.0f);

    drawBezelRing(radius);
    drawBankScale(state.roll, radius);
    drawAircraftSymbol(radius);

    glPopMatrix();
}

void AttitudeIndicator::drawHorizonBall(float pitch, float roll, float radius) const {
    constexpr int segments = 96;
    const float rollRadians = Math::degToRad(roll);
    const float pitchOffset = pitch * (radius / 30.0f);

    for (int segment = 0; segment < segments; ++segment) {
        const float angle0 = static_cast<float>(segment) * Math::TWO_PI / segments;
        const float angle1 = static_cast<float>(segment + 1) * Math::TWO_PI / segments;
        const std::vector<Point2> triangle = {
            { 0.0f, 0.0f },
            { std::cos(angle0) * radius, std::sin(angle0) * radius },
            { std::cos(angle1) * radius, std::sin(angle1) * radius }
        };

        const std::vector<Point2> sky = clipToHorizon(triangle, rollRadians, pitchOffset, true);
        if (sky.size() >= 3) {
            glColor4f(0.18f, 0.46f, 0.86f, 0.90f);
            glBegin(GL_POLYGON);
            for (const Point2& point : sky) glVertex2f(point.x, point.y);
            glEnd();
        }

        const std::vector<Point2> earth = clipToHorizon(triangle, rollRadians, pitchOffset, false);
        if (earth.size() >= 3) {
            glColor4f(0.48f, 0.30f, 0.14f, 0.90f);
            glBegin(GL_POLYGON);
            for (const Point2& point : earth) glVertex2f(point.x, point.y);
            glEnd();
        }
    }

    const float normalX = -std::sin(rollRadians);
    const float normalY = std::cos(rollRadians);
    const float lineOffset = normalY * pitchOffset;
    if (std::abs(lineOffset) < radius) {
        const float centerLineX = -lineOffset * normalX;
        const float centerLineY = -lineOffset * normalY;
        const float halfLength = std::sqrt(radius * radius - lineOffset * lineOffset);

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glLineWidth(2.5f);
        glBegin(GL_LINES);
            glVertex2f(centerLineX - normalY * halfLength, centerLineY + normalX * halfLength);
            glVertex2f(centerLineX + normalY * halfLength, centerLineY - normalX * halfLength);
        glEnd();
    }

    glPushMatrix();
    glRotatef(-roll, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, pitchOffset, 0.0f);
    drawPitchLadder(pitch, radius);
    glPopMatrix();
}

void AttitudeIndicator::drawPitchLadder(float /*pitch*/, float radius) const {
    float pixelsPerDegree = radius / 30.0f;
    glLineWidth(1.5f);

    // Draw pitch rungs from -50 deg to +50 deg in 5 deg increments
    for (int deg = -50; deg <= 50; deg += 5) {
        if (deg == 0) continue; // Horizon line already drawn

        float y = -deg * pixelsPerDegree; // Negative because OpenGL Y is down in 2D
        float halfWidth = (deg % 10 == 0) ? (radius * 0.32f) : (radius * 0.18f);
        float tabHeight = (deg > 0) ? 5.0f : -5.0f; // Tabs point towards horizon

        if (deg > 0) {
            // Sky Rungs: Solid white lines with downward hooks
            glColor4f(1.0f, 1.0f, 1.0f, 0.95f);
            glBegin(GL_LINE_STRIP);
                glVertex2f(-halfWidth, y + tabHeight);
                glVertex2f(-halfWidth, y);
                glVertex2f( halfWidth, y);
                glVertex2f( halfWidth, y + tabHeight);
            glEnd();
        } else {
            // Earth Rungs: Dashed / segmented white lines with upward hooks
            glColor4f(1.0f, 1.0f, 1.0f, 0.95f);
            float gap = halfWidth * 0.35f;

            glBegin(GL_LINE_STRIP);
                glVertex2f(-halfWidth, y + tabHeight);
                glVertex2f(-halfWidth, y);
                glVertex2f(-gap, y);
            glEnd();

            glBegin(GL_LINE_STRIP);
                glVertex2f(gap, y);
                glVertex2f(halfWidth, y);
                glVertex2f(halfWidth, y + tabHeight);
            glEnd();
        }

        // Numerical degree labels on major 10-degree rungs
        if (deg % 10 == 0 && std::abs(deg) <= 40) {
            char lbl[8];
            std::snprintf(lbl, sizeof(lbl), "%d", std::abs(deg));
            glColor4f(1.0f, 1.0f, 1.0f, 0.90f);
            FontRenderer::drawText(-halfWidth - 18.0f, y + 4.0f, lbl, GLUT_BITMAP_HELVETICA_10);
            FontRenderer::drawText( halfWidth + 5.0f,  y + 4.0f, lbl, GLUT_BITMAP_HELVETICA_10);
        }
    }
}

void AttitudeIndicator::drawBankScale(float roll, float radius) const {
    float arcRadius = radius - 6.0f;

    // 1. Fixed Bank Arc & Graduation Ticks
    glColor4f(1.0f, 1.0f, 1.0f, 0.85f);
    glLineWidth(1.5f);

    // Degree markings: 0, +/-10, +/-20, +/-30, +/-45, +/-60
    const int bankAngles[] = { -60, -45, -30, -20, -10, 0, 10, 20, 30, 45, 60 };

    for (int angle : bankAngles) {
        float rad = Math::degToRad(angle - 90.0f); // -90 aligns 0 deg with top (12 o'clock)
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        float tickLen = (angle == 0 || std::abs(angle) == 30 || std::abs(angle) == 60) ? 9.0f : 5.0f;
        float r1 = arcRadius;
        float r2 = arcRadius - tickLen;

        glBegin(GL_LINES);
            glVertex2f(r1 * cosA, r1 * sinA);
            glVertex2f(r2 * cosA, r2 * sinA);
        glEnd();
    }

    // Top zero bank reference triangle (pointing downward)
    glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, -arcRadius + 2.0f);
        glVertex2f(-5.0f, -arcRadius - 7.0f);
        glVertex2f( 5.0f, -arcRadius - 7.0f);
    glEnd();

    // 2. Rotating Roll Pointer (moves with aircraft roll)
    glPushMatrix();
    glRotatef(-roll, 0.0f, 0.0f, 1.0f);

    glColor4f(Colors::HUD_AMBER.r, Colors::HUD_AMBER.g, Colors::HUD_AMBER.b, 1.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.0f, -arcRadius + 5.0f);
        glVertex2f(-4.0f, -arcRadius + 14.0f);
        glVertex2f( 4.0f, -arcRadius + 14.0f);
    glEnd();

    glPopMatrix();
}

void AttitudeIndicator::drawAircraftSymbol(float radius) const {
    // Miniature aircraft boresight reticle (High-visibility amber / yellow)
    glColor4f(1.0f, 0.85f, 0.1f, 1.0f);
    glLineWidth(3.0f);

    float wingSpan = radius * 0.40f;
    float wingInner = radius * 0.15f;
    float tabLen = 6.0f;

    // Center boresight dot
    glPointSize(5.0f);
    glBegin(GL_POINTS);
        glVertex2f(0.0f, 0.0f);
    glEnd();

    glBegin(GL_LINES);
        // Left wing bar with downward tip
        glVertex2f(-wingSpan, 0.0f);
        glVertex2f(-wingInner, 0.0f);
        glVertex2f(-wingInner, 0.0f);
        glVertex2f(-wingInner, tabLen);

        // Right wing bar with downward tip
        glVertex2f(wingInner, 0.0f);
        glVertex2f(wingSpan, 0.0f);
        glVertex2f(wingInner, 0.0f);
        glVertex2f(wingInner, tabLen);
    glEnd();
}

void AttitudeIndicator::drawBezelRing(float radius) const {
    // Outer Circular Instrument Bezel Ring
    glColor4f(0.12f, 0.15f, 0.18f, 0.95f);
    glLineWidth(4.0f);

    int segments = 48;
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        float angle = static_cast<float>(i) * Math::TWO_PI / segments;
        glVertex2f(std::cos(angle) * radius, std::sin(angle) * radius);
    }
    glEnd();

    // Subtle metallic highlight ring
    glColor4f(0.35f, 0.40f, 0.45f, 0.6f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        float angle = static_cast<float>(i) * Math::TWO_PI / segments;
        glVertex2f(std::cos(angle) * (radius - 1.5f), std::sin(angle) * (radius - 1.5f));
    }
    glEnd();
}

} // namespace FlightSim
