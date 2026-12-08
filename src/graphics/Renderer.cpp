#include "graphics/Renderer.hpp"
#include "core/Config.hpp"

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <vector>

namespace FlightSim {

Renderer::Renderer()
    : m_windowWidth(Config::WINDOW_WIDTH), m_windowHeight(Config::WINDOW_HEIGHT) {
}

void Renderer::init() {
    glClearColor(
        Config::CLEAR_COLOR_R,
        Config::CLEAR_COLOR_G,
        Config::CLEAR_COLOR_B,
        Config::CLEAR_COLOR_A
    );

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    // Initialize lighting, sky dome, and procedural terrain
    m_lighting.init();
    m_skybox.init();
    m_terrain.init();

    // Line antialiasing and alpha blending
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::reshape(int width, int height) {
    if (width <= 0) width = 1;
    if (height <= 0) height = 1;
    m_windowWidth = width;
    m_windowHeight = height;

    glViewport(0, 0, width, height);
}

void Renderer::render(const TimeStep& timeStep, const Camera& camera, const FlightState& flightState) {
    m_radar.update(static_cast<float>(timeStep.getDeltaTime()));

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Pass 1: 3D perspective world (skybox, lighting, terrain, and aircraft).
    render3DScene(camera, flightState);

    // Pass 2: 2D Orthographic Avionics & Telemetry Overlay
    render2DOverlay(timeStep, camera, flightState);

    glFlush();
}

void Renderer::render3DScene(const Camera& camera, const FlightState& flightState) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(m_windowWidth) / static_cast<float>(m_windowHeight);
    gluPerspective(60.0, static_cast<double>(aspect), 0.5, 3500.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // 1. Position camera view
    camera.applyView();

    // 2. Position directional light source relative to world
    m_lighting.apply();

    // 3. Render celestial sky dome and distance fog
    m_skybox.render(camera.getPosition());

    // 4. Render procedural 3D terrain
    m_terrain.render();

    m_aircraftModel.render(flightState);
}

void Renderer::drawHudFrame() {
    float w = static_cast<float>(m_windowWidth);
    float h = static_cast<float>(m_windowHeight);
    float margin = 16.0f;
    float corner = 24.0f;

    glColor4f(0.0f, 0.9f, 0.3f, 0.45f);
    glLineWidth(1.5f);

    glBegin(GL_LINE_LOOP);
        glVertex2f(margin + corner, margin);
        glVertex2f(w - margin - corner, margin);
        glVertex2f(w - margin, margin + corner);
        glVertex2f(w - margin, h - margin - corner);
        glVertex2f(w - margin - corner, h - margin);
        glVertex2f(margin + corner, h - margin);
        glVertex2f(margin, h - margin - corner);
        glVertex2f(margin, margin + corner);
    glEnd();

    // Corner crosshairs
    glBegin(GL_LINES);
        // Top Left
        glVertex2f(margin + 4.0f, margin + 4.0f);
        glVertex2f(margin + 16.0f, margin + 4.0f);
        glVertex2f(margin + 4.0f, margin + 4.0f);
        glVertex2f(margin + 4.0f, margin + 16.0f);

        // Top Right
        glVertex2f(w - margin - 4.0f, margin + 4.0f);
        glVertex2f(w - margin - 16.0f, margin + 4.0f);
        glVertex2f(w - margin - 4.0f, margin + 4.0f);
        glVertex2f(w - margin - 4.0f, margin + 16.0f);

        // Bottom Left
        glVertex2f(margin + 4.0f, h - margin - 4.0f);
        glVertex2f(margin + 16.0f, h - margin - 4.0f);
        glVertex2f(margin + 4.0f, h - margin - 4.0f);
        glVertex2f(margin + 4.0f, h - margin - 16.0f);

        // Bottom Right
        glVertex2f(w - margin - 4.0f, h - margin - 4.0f);
        glVertex2f(w - margin - 16.0f, h - margin - 4.0f);
        glVertex2f(w - margin - 4.0f, h - margin - 4.0f);
        glVertex2f(w - margin - 4.0f, h - margin - 16.0f);
    glEnd();
}

void Renderer::render2DOverlay(const TimeStep& timeStep, const Camera& camera, const FlightState& flightState) {
    glDisable(GL_LIGHTING);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(m_windowWidth), static_cast<double>(m_windowHeight), 0.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    if (m_hud.isVisible()) drawHudFrame();
    m_hud.render(flightState, camera, timeStep, m_windowWidth, m_windowHeight);

    if (m_radar.isVisible()) {
        const float radius = std::min({
            74.0f,
            static_cast<float>(m_windowWidth) * 0.13f,
            static_cast<float>(m_windowHeight) * 0.18f
        });
        m_radar.render(flightState, m_terrain, radius + 16.0f,
                       static_cast<float>(m_windowHeight) - radius - 42.0f, radius);
    }

    // Restore 3D states
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_LIGHTING);
}

bool Renderer::captureScreenshot(const std::string& filepath) const {
    int width = m_windowWidth;
    int height = m_windowHeight;

    // 24-bit RGB pixel buffer
    std::vector<unsigned char> rgbPixels(width * height * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, rgbPixels.data());

    int rowStride = (width * 3 + 3) & ~3;
    int dataSize = rowStride * height;

    std::ofstream file(filepath, std::ios::binary);
    if (!file.is_open()) return false;

    // 14-byte BMP Header
    unsigned char fileHeader[14] = {
        'B', 'M',           // Signature
        0, 0, 0, 0,         // File size (filled below)
        0, 0, 0, 0,         // Reserved
        54, 0, 0, 0         // Pixel data offset (14 + 40)
    };
    uint32_t fileSize = 54 + dataSize;
    fileHeader[2] = static_cast<unsigned char>(fileSize & 0xFF);
    fileHeader[3] = static_cast<unsigned char>((fileSize >> 8) & 0xFF);
    fileHeader[4] = static_cast<unsigned char>((fileSize >> 16) & 0xFF);
    fileHeader[5] = static_cast<unsigned char>((fileSize >> 24) & 0xFF);

    // 40-byte DIB Header (BITMAPINFOHEADER)
    unsigned char dibHeader[40] = {
        40, 0, 0, 0,        // DIB header size
        0, 0, 0, 0,         // Width (filled below)
        0, 0, 0, 0,         // Height (filled below)
        1, 0,               // Color planes (1)
        24, 0,              // Bits per pixel (24)
        0, 0, 0, 0,         // Compression (0 = BI_RGB)
        0, 0, 0, 0,         // Image data size
        0, 0, 0, 0,         // Horiz resolution
        0, 0, 0, 0,         // Vert resolution
        0, 0, 0, 0,         // Colors in palette
        0, 0, 0, 0          // Important colors
    };
    dibHeader[4] = static_cast<unsigned char>(width & 0xFF);
    dibHeader[5] = static_cast<unsigned char>((width >> 8) & 0xFF);
    dibHeader[6] = static_cast<unsigned char>((width >> 16) & 0xFF);
    dibHeader[7] = static_cast<unsigned char>((width >> 24) & 0xFF);

    dibHeader[8] = static_cast<unsigned char>(height & 0xFF);
    dibHeader[9] = static_cast<unsigned char>((height >> 8) & 0xFF);
    dibHeader[10] = static_cast<unsigned char>((height >> 16) & 0xFF);
    dibHeader[11] = static_cast<unsigned char>((height >> 24) & 0xFF);

    file.write(reinterpret_cast<const char*>(fileHeader), sizeof(fileHeader));
    file.write(reinterpret_cast<const char*>(dibHeader), sizeof(dibHeader));

    // Write pixel rows in BGR format with padding
    std::vector<unsigned char> rowBuffer(rowStride, 0);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int srcIdx = (y * width + x) * 3;
            int dstIdx = x * 3;
            rowBuffer[dstIdx + 0] = rgbPixels[srcIdx + 2]; // B
            rowBuffer[dstIdx + 1] = rgbPixels[srcIdx + 1]; // G
            rowBuffer[dstIdx + 2] = rgbPixels[srcIdx + 0]; // R
        }
        file.write(reinterpret_cast<const char*>(rowBuffer.data()), rowStride);
    }

    file.close();
    return true;
}

} // namespace FlightSim
