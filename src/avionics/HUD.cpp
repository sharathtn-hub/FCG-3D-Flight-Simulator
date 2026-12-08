#include "avionics/HUD.hpp"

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

constexpr float PANEL_R = 0.015f;
constexpr float PANEL_G = 0.045f;
constexpr float PANEL_B = 0.060f;

void setColor(const Colors::Color4f& color) {
    glColor4f(color.r, color.g, color.b, color.a);
}

void drawPanel(float x, float y, float width, float height) {
    glColor4f(PANEL_R, PANEL_G, PANEL_B, 0.76f);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();

    glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.58f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
    glEnd();
}

float signedHeadingDifference(float angle, float heading) {
    float difference = std::fmod(angle - heading + 540.0f, 360.0f) - 180.0f;
    return difference;
}

} // namespace

HUD::HUD() = default;

void HUD::render(const FlightState& state, const Camera& camera, const TimeStep& timeStep,
                 int screenWidth, int screenHeight) {
    if (!m_visible || screenWidth <= 0 || screenHeight <= 0) return;

    drawFlightStatus(state, camera, timeStep, screenWidth, screenHeight);

    const float margin = std::min(20.0f, static_cast<float>(screenWidth) * 0.04f);
    const float centerX = static_cast<float>(screenWidth) * 0.5f;
    const float centerY = static_cast<float>(screenHeight) * 0.49f;
    const float horizontalRadius = centerX - margin - 88.0f - 10.0f - 58.0f - 12.0f;
    const float radius = std::max(24.0f, std::min({
        static_cast<float>(screenWidth) * 0.16f,
        static_cast<float>(screenHeight) * 0.19f,
        horizontalRadius
    }));

    const float tapeHeight = std::min(220.0f, static_cast<float>(screenHeight) * 0.38f);
    const float tapeY = centerY - tapeHeight * 0.5f;
    const float airspeedX = margin;
    const float verticalSpeedX = airspeedX + 88.0f + 10.0f;
    const float throttleX = centerX + radius + 18.0f;
    const float altitudeX = static_cast<float>(screenWidth) - margin - 88.0f;

    drawAirspeedTape(state.getAirspeedKnots(), airspeedX, tapeY, tapeHeight);
    drawVerticalSpeedIndicator(state.verticalSpeed, verticalSpeedX, tapeY, tapeHeight);

    m_attitudeIndicator.render(state, centerX, centerY, radius, screenHeight);

    drawThrottleIndicator(state.throttle, throttleX, tapeY, tapeHeight);
    drawAltitudeTape(state.altitudeMSL, state.altitudeAGL, altitudeX, tapeY, tapeHeight);
    drawHeadingCompass(state.yaw, centerX, static_cast<float>(screenHeight) - 86.0f,
                       std::min(360.0f, static_cast<float>(screenWidth) - margin * 2.0f));
}

void HUD::drawAirspeedTape(float airspeedKts, float x, float y, float height) const {
    constexpr float width = 88.0f;
    drawPanel(x, y, width, height);

    setColor(Colors::HUD_CYAN);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 15.0f, "AIRSPEED", GLUT_BITMAP_HELVETICA_10);
    setColor(Colors::TEXT_MUTED);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 28.0f, "KNOTS", GLUT_BITMAP_HELVETICA_10);

    const float centerY = y + height * 0.5f;
    const float pixelsPerKnot = height / 100.0f;
    const int firstTick = static_cast<int>(std::floor(airspeedKts / 10.0f)) * 10 - 50;

    glLineWidth(1.0f);
    for (int tick = firstTick; tick <= firstTick + 100; tick += 10) {
        const float tickY = centerY - (static_cast<float>(tick) - airspeedKts) * pixelsPerKnot;
        if (tickY < y + 36.0f || tickY > y + height - 31.0f) continue;

        glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 0.8f);
        glBegin(GL_LINES);
            glVertex2f(x + width - 18.0f, tickY);
            glVertex2f(x + width - 7.0f, tickY);
        glEnd();

        char label[8];
        std::snprintf(label, sizeof(label), "%d", tick);
        FontRenderer::drawText(x + 5.0f, tickY + 4.0f, label, GLUT_BITMAP_HELVETICA_10);
    }

    glColor4f(0.02f, 0.11f, 0.10f, 0.96f);
    glBegin(GL_QUADS);
        glVertex2f(x + 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY + 13.0f);
        glVertex2f(x + 2.0f, centerY + 13.0f);
    glEnd();
    glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.95f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x + 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY + 13.0f);
        glVertex2f(x + 2.0f, centerY + 13.0f);
    glEnd();

    char value[16];
    std::snprintf(value, sizeof(value), "%03.0f", airspeedKts);
    setColor(Colors::TEXT_WHITE);
    FontRenderer::drawTextCentered(x + width * 0.5f, centerY + 4.0f, value, GLUT_BITMAP_HELVETICA_12);
}

void HUD::drawAltitudeTape(float altMsl, float altAgl, float x, float y, float height) const {
    constexpr float width = 88.0f;
    drawPanel(x, y, width, height);

    setColor(Colors::HUD_CYAN);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 15.0f, "ALTITUDE", GLUT_BITMAP_HELVETICA_10);
    setColor(Colors::TEXT_MUTED);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 28.0f, "FEET MSL", GLUT_BITMAP_HELVETICA_10);

    const float altitudeFeet = altMsl * 3.28084f;
    const float centerY = y + height * 0.5f;
    const float pixelsPerFoot = height / 1000.0f;
    const int firstTick = static_cast<int>(std::floor(altitudeFeet / 100.0f)) * 100 - 500;

    glLineWidth(1.0f);
    for (int tick = firstTick; tick <= firstTick + 1000; tick += 100) {
        const float tickY = centerY - (static_cast<float>(tick) - altitudeFeet) * pixelsPerFoot;
        if (tickY < y + 36.0f || tickY > y + height - 37.0f) continue;

        glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 0.8f);
        glBegin(GL_LINES);
            glVertex2f(x + 7.0f, tickY);
            glVertex2f(x + 18.0f, tickY);
        glEnd();

        char label[12];
        std::snprintf(label, sizeof(label), "%d", tick);
        FontRenderer::drawText(x + 22.0f, tickY + 4.0f, label, GLUT_BITMAP_HELVETICA_10);
    }

    glColor4f(0.02f, 0.11f, 0.10f, 0.96f);
    glBegin(GL_QUADS);
        glVertex2f(x + 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY + 13.0f);
        glVertex2f(x + 2.0f, centerY + 13.0f);
    glEnd();
    glColor4f(Colors::HUD_GREEN.r, Colors::HUD_GREEN.g, Colors::HUD_GREEN.b, 0.95f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x + 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY - 13.0f);
        glVertex2f(x + width - 2.0f, centerY + 13.0f);
        glVertex2f(x + 2.0f, centerY + 13.0f);
    glEnd();

    char value[16];
    std::snprintf(value, sizeof(value), "%.0f", altitudeFeet);
    setColor(Colors::TEXT_WHITE);
    FontRenderer::drawTextCentered(x + width * 0.5f, centerY + 4.0f, value, GLUT_BITMAP_HELVETICA_12);

    char agl[24];
    std::snprintf(agl, sizeof(agl), "AGL %0.0f m", altAgl);
    setColor(altAgl < 15.0f ? Colors::HUD_RED : Colors::HUD_GREEN);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + height - 12.0f, agl, GLUT_BITMAP_HELVETICA_10);
}

void HUD::drawVerticalSpeedIndicator(float vsMps, float x, float y, float height) const {
    constexpr float width = 58.0f;
    drawPanel(x, y, width, height);

    setColor(Colors::HUD_CYAN);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 15.0f, "V/S", GLUT_BITMAP_HELVETICA_10);
    setColor(Colors::TEXT_MUTED);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 28.0f, "M/S", GLUT_BITMAP_HELVETICA_10);

    const float centerY = y + height * 0.5f;
    const float scale = (height * 0.38f) / 30.0f;
    const float top = y + 38.0f;
    const float bottom = y + height - 34.0f;

    glColor4f(Colors::TEXT_MUTED.r, Colors::TEXT_MUTED.g, Colors::TEXT_MUTED.b, 0.8f);
    glBegin(GL_LINES);
        glVertex2f(x + width * 0.5f, top);
        glVertex2f(x + width * 0.5f, bottom);
    glEnd();

    for (int tick = -30; tick <= 30; tick += 10) {
        const float tickY = centerY - static_cast<float>(tick) * scale;
        if (tickY < top || tickY > bottom) continue;

        glBegin(GL_LINES);
            glVertex2f(x + width * 0.5f - 7.0f, tickY);
            glVertex2f(x + width * 0.5f + 7.0f, tickY);
        glEnd();

        if (tick != 0) {
            char label[8];
            std::snprintf(label, sizeof(label), "%d", std::abs(tick));
            setColor(Colors::TEXT_MUTED);
            FontRenderer::drawTextCentered(x + width * 0.5f, tickY - 3.0f, label, GLUT_BITMAP_HELVETICA_10);
        }
    }

    const float indicatorY = Math::clamp(centerY - vsMps * scale, top, bottom);
    const Colors::Color4f& indicatorColor = (vsMps >= 0.0f) ? Colors::HUD_GREEN : Colors::HUD_AMBER;
    setColor(indicatorColor);
    glBegin(GL_TRIANGLES);
        glVertex2f(x + width * 0.5f, indicatorY);
        glVertex2f(x + width * 0.5f + 9.0f, indicatorY - 5.0f);
        glVertex2f(x + width * 0.5f + 9.0f, indicatorY + 5.0f);
    glEnd();

    char value[16];
    std::snprintf(value, sizeof(value), "%+.1f", vsMps);
    setColor(Colors::TEXT_WHITE);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + height - 12.0f, value, GLUT_BITMAP_HELVETICA_10);
}

void HUD::drawHeadingCompass(float headingDeg, float centerX, float y, float width,
                             float height) const {
    const float x = centerX - width * 0.5f;
    drawPanel(x, y, width, height);

    setColor(Colors::HUD_CYAN);
    FontRenderer::drawText(x + 24.0f, y + 12.0f, "HDG", GLUT_BITMAP_HELVETICA_10);

    const float halfRange = width * 0.5f - 18.0f;
    const float pixelsPerDegree = halfRange / 35.0f;
    const float tickTop = y + 18.0f;
    const float tickBottom = y + 31.0f;

    for (int angle = 0; angle < 360; angle += 10) {
        const float difference = signedHeadingDifference(static_cast<float>(angle), headingDeg);
        if (std::abs(difference) > 35.0f) continue;

        const float tickX = centerX + difference * pixelsPerDegree;
        const bool majorTick = angle % 30 == 0;
        glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 0.85f);
        glBegin(GL_LINES);
            glVertex2f(tickX, tickTop);
            glVertex2f(tickX, tickBottom + (majorTick ? 5.0f : 0.0f));
        glEnd();

        if (majorTick) {
            const char* cardinal = nullptr;
            switch (angle) {
                case 0: cardinal = "N"; break;
                case 90: cardinal = "E"; break;
                case 180: cardinal = "S"; break;
                case 270: cardinal = "W"; break;
                default: break;
            }

            char label[8];
            std::snprintf(label, sizeof(label), "%03d", angle);
            setColor(cardinal ? Colors::HUD_AMBER : Colors::TEXT_WHITE);
            FontRenderer::drawTextCentered(tickX, y + height - 7.0f,
                                           cardinal ? cardinal : label, GLUT_BITMAP_HELVETICA_10);
        }
    }

    setColor(Colors::HUD_GREEN);
    glBegin(GL_TRIANGLES);
        glVertex2f(centerX, y + 16.0f);
        glVertex2f(centerX - 5.0f, y + 23.0f);
        glVertex2f(centerX + 5.0f, y + 23.0f);
    glEnd();

    char heading[16];
    std::snprintf(heading, sizeof(heading), "%03.0f", headingDeg);
    setColor(Colors::HUD_GREEN);
    FontRenderer::drawTextCentered(centerX, y + 12.0f, heading, GLUT_BITMAP_HELVETICA_10);
}

void HUD::drawThrottleIndicator(float throttle, float x, float y, float height) const {
    constexpr float width = 62.0f;
    drawPanel(x, y, width, height);

    setColor(Colors::HUD_CYAN);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + 15.0f, "THROTTLE", GLUT_BITMAP_HELVETICA_10);

    const float barX = x + width * 0.5f - 9.0f;
    const float barY = y + 42.0f;
    const float barHeight = std::max(24.0f, height - 82.0f);
    const float normalizedThrottle = Math::clamp(throttle, 0.0f, 1.0f);

    glColor4f(0.06f, 0.12f, 0.13f, 0.95f);
    glBegin(GL_QUADS);
        glVertex2f(barX, barY);
        glVertex2f(barX + 18.0f, barY);
        glVertex2f(barX + 18.0f, barY + barHeight);
        glVertex2f(barX, barY + barHeight);
    glEnd();

    const float fillTop = barY + barHeight * (1.0f - normalizedThrottle);
    const Colors::Color4f& throttleColor = (normalizedThrottle > 0.7f) ? Colors::HUD_AMBER : Colors::HUD_GREEN;
    setColor(throttleColor);
    glBegin(GL_QUADS);
        glVertex2f(barX + 2.0f, fillTop);
        glVertex2f(barX + 16.0f, fillTop);
        glVertex2f(barX + 16.0f, barY + barHeight - 2.0f);
        glVertex2f(barX + 2.0f, barY + barHeight - 2.0f);
    glEnd();

    for (int percent = 0; percent <= 100; percent += 25) {
        const float tickY = barY + barHeight * (1.0f - static_cast<float>(percent) / 100.0f);
        glColor4f(Colors::TEXT_WHITE.r, Colors::TEXT_WHITE.g, Colors::TEXT_WHITE.b, 0.8f);
        glBegin(GL_LINES);
            glVertex2f(barX - 5.0f, tickY);
            glVertex2f(barX, tickY);
        glEnd();
    }

    char value[16];
    std::snprintf(value, sizeof(value), "%0.0f%%", normalizedThrottle * 100.0f);
    setColor(throttleColor);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + height - 25.0f, value, GLUT_BITMAP_HELVETICA_10);
    setColor(Colors::TEXT_MUTED);
    FontRenderer::drawTextCentered(x + width * 0.5f, y + height - 12.0f,
                                   normalizedThrottle > 0.7f ? "MIL+" : "MIL", GLUT_BITMAP_HELVETICA_10);
}

void HUD::drawFlightStatus(const FlightState& state, const Camera& camera, const TimeStep& timeStep,
                          int screenWidth, int screenHeight) const {
    const float width = static_cast<float>(screenWidth);
    const float height = static_cast<float>(screenHeight);

    drawPanel(16.0f, 12.0f, std::max(0.0f, width - 32.0f), 48.0f);

    setColor(Colors::HUD_GREEN);
    FontRenderer::drawTextCentered(width * 0.5f, 30.0f, "FLIGHT DISPLAY  |  PHASE 7", GLUT_BITMAP_HELVETICA_18);

    char status[160];
    std::snprintf(status, sizeof(status),
                  "PITCH %+5.1f deg   ROLL %+5.1f deg   HDG %03.0f deg   CAM %s   AUTOPILOT %s   %s   FPS %.0f",
                  state.pitch, state.roll, state.yaw, camera.getModeString(),
                  m_autopilotEnabled ? "ON" : "OFF",
                  m_demoMode ? "DEMO MODE ON" : "",
                  timeStep.getFPS());
    setColor(Colors::TEXT_WHITE);
    FontRenderer::drawTextCentered(width * 0.5f, 51.0f, status, GLUT_BITMAP_HELVETICA_10);

    setColor(Colors::TEXT_MUTED);
    FontRenderer::drawTextCentered(width * 0.5f, height - 13.0f,
        "[W/S] Pitch  [A/D] Roll  [Q/E] Rudder  [Shift/Ctrl or +/-] Throttle  [Space] Level  [C] Camera  [R] Reset  [P] Shot  [H] HUD  [N] Radar  [O] Autopilot  [M] Demo  [ESC] Exit",
        GLUT_BITMAP_HELVETICA_10);
}

} // namespace FlightSim
