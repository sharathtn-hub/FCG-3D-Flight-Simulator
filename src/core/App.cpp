#include "core/App.hpp"
#include "core/Config.hpp"

#include <GL/freeglut.h>
#include <cstdio>
#include <iostream>

namespace FlightSim {

App& App::getInstance() {
    static App instance;
    return instance;
}

App::App() = default;

int App::init(int* argc, char** argv) {
    glutInit(argc, argv);

    // Double buffering, RGB color, Depth buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);

    m_windowHandle = glutCreateWindow(Config::WINDOW_TITLE);
    if (m_windowHandle <= 0) {
        std::cerr << "[ERROR] Failed to create FreeGLUT window." << std::endl;
        return -1;
    }

    // Configure clean exit on window close without crashing
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    // Register FreeGLUT event callbacks
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutIdleFunc(idleCallback);
    glutKeyboardFunc(keyboardCallback);
    glutKeyboardUpFunc(keyboardUpCallback);
    glutSpecialFunc(specialCallback);
    glutSpecialUpFunc(specialUpCallback);
    glutCloseFunc(closeCallback);

    // Initialize renderer states, lighting, sky dome, and procedural terrain
    m_renderer.init();

    // Initialize flight physics and camera
    m_flightPhysics.reset();
    m_camera.reset();

    std::cout << "[INFO] FreeGLUT Window successfully created ("
              << Config::WINDOW_WIDTH << "x" << Config::WINDOW_HEIGHT << ")." << std::endl;
    std::cout << "[INFO] OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "[INFO] OpenGL Vendor:  " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "[INFO] OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "[INFO] Phase 3 Initialized: 3D Aircraft Model, 6-DOF Flight Dynamics, Chase Camera." << std::endl;
    std::cout << "[INFO] Phase 6: Press O for autopilot and M for demo mode." << std::endl;

    m_isRunning = true;
    return 0;
}

void App::run() {
    if (!m_isRunning) return;
    glutMainLoop();
    std::cout << "[INFO] Main loop completed cleanly. Application terminated." << std::endl;
}

void App::onDisplay() {
    m_renderer.render(m_timeStep, m_camera, m_flightPhysics.getState());

    // Automatically capture a benchmark screenshot once scene has initialized and rendered 40 frames
    if (!m_screenshotCaptured && m_timeStep.getTotalFrames() >= 40) {
        if (m_renderer.captureScreenshot("phase3_aircraft_benchmark.bmp")) {
            std::cout << "[INFO] Automated benchmark screenshot captured: phase3_aircraft_benchmark.bmp" << std::endl;
        } else {
            std::cerr << "[ERROR] Failed to save benchmark screenshot." << std::endl;
        }
        m_screenshotCaptured = true;
    }

    glutSwapBuffers();
}

void App::onReshape(int width, int height) {
    m_renderer.reshape(width, height);
}

void App::onIdle() {
    m_timeStep.update();

    if (m_inputManager.shouldClose()) {
        glutLeaveMainLoop();
        return;
    }

    if (m_inputManager.wasKeyJustPressed('h') || m_inputManager.wasKeyJustPressed('H')) {
        m_renderer.toggleHUDVisibility();
    }
    if (m_inputManager.wasKeyJustPressed('n') || m_inputManager.wasKeyJustPressed('N')) {
        m_renderer.toggleRadarVisibility();
    }
    if (m_inputManager.wasKeyJustPressed('o') || m_inputManager.wasKeyJustPressed('O')) {
        m_autopilot.toggleEnabled();
        if (m_autopilot.isEnabled()) {
            m_autopilot.captureTargets(m_flightPhysics.getState());
        }
        m_renderer.setAutopilotStatus(m_autopilot.isEnabled(), m_autopilot.isDemoMode());
    }
    if (m_inputManager.wasKeyJustPressed('m') || m_inputManager.wasKeyJustPressed('M')) {
        m_autopilot.toggleDemoMode();
        if (m_autopilot.isDemoMode()) {
            m_autopilot.captureTargets(m_flightPhysics.getState());
        }
        m_renderer.setAutopilotStatus(m_autopilot.isEnabled(), m_autopilot.isDemoMode());
    }

    float dt = static_cast<float>(m_timeStep.getDeltaTime());

    // 1. Update 6-DOF flight physics
    m_flightPhysics.update(dt, m_inputManager, m_renderer.getTerrain());

    if (m_inputManager.isKeyPressed('r') || m_inputManager.isKeyPressed('R')) {
        m_autopilot.captureTargets(m_flightPhysics.getState());
    }

    // 2. Apply smooth autonomous control after manual controls.
    m_autopilot.update(dt, m_flightPhysics.getState());

    // 3. Update camera tracking (Chase view following aircraft or Free view)
    m_camera.update(dt, m_inputManager, m_flightPhysics.getState());

    // Manual screenshot trigger on 'P'
    if (m_inputManager.wasKeyJustPressed('p') || m_inputManager.wasKeyJustPressed('P')) {
        if (m_renderer.captureScreenshot("phase3_user_screenshot.bmp")) {
            std::cout << "[INFO] User screenshot saved: phase3_user_screenshot.bmp" << std::endl;
        } else {
            std::cerr << "[ERROR] Failed to save user screenshot." << std::endl;
        }
    }

    // Update window title with measured telemetry
    static double lastTitleUpdate = 0.0;
    if (m_timeStep.getTotalElapsedTime() - lastTitleUpdate >= Config::FPS_REFRESH_INTERVAL) {
        char titleBuffer[180];
        const FlightState& state = m_flightPhysics.getState();
        std::snprintf(titleBuffer, sizeof(titleBuffer), 
                      "%s | FPS: %.1f | Spd: %.0f kts | Alt: %.0f m | Hdg: %03.0f | Thr: %.0f%%", 
                      Config::WINDOW_TITLE, m_timeStep.getFPS(), 
                      state.getAirspeedKnots(), state.altitudeMSL, state.yaw, state.throttle * 100.0f);
        glutSetWindowTitle(titleBuffer);
        lastTitleUpdate = m_timeStep.getTotalElapsedTime();
    }

    glutPostRedisplay();
}

void App::onKeyboard(unsigned char key, int x, int y) {
    m_inputManager.onKeyDown(key, x, y);
}

void App::onKeyboardUp(unsigned char key, int x, int y) {
    m_inputManager.onKeyUp(key, x, y);
}

void App::onSpecial(int key, int x, int y) {
    m_inputManager.onSpecialKeyDown(key, x, y);
}

void App::onSpecialUp(int key, int x, int y) {
    m_inputManager.onSpecialKeyUp(key, x, y);
}

void App::onClose() {
    m_isRunning = false;
    std::cout << "[INFO] Window close event received." << std::endl;
}

// Static FreeGLUT dispatchers
void App::displayCallback() {
    getInstance().onDisplay();
}

void App::reshapeCallback(int width, int height) {
    getInstance().onReshape(width, height);
}

void App::idleCallback() {
    getInstance().onIdle();
}

void App::keyboardCallback(unsigned char key, int x, int y) {
    getInstance().onKeyboard(key, x, y);
}

void App::keyboardUpCallback(unsigned char key, int x, int y) {
    getInstance().onKeyboardUp(key, x, y);
}

void App::specialCallback(int key, int x, int y) {
    getInstance().onSpecial(key, x, y);
}

void App::specialUpCallback(int key, int x, int y) {
    getInstance().onSpecialUp(key, x, y);
}

void App::closeCallback() {
    getInstance().onClose();
}

} // namespace FlightSim
