#pragma once

#include "core/TimeStep.hpp"
#include "camera/Camera.hpp"
#include "physics/FlightPhysics.hpp"
#include "graphics/Renderer.hpp"
#include "input/InputManager.hpp"
#include "physics/Autopilot.hpp"

namespace FlightSim {

class App {
public:
    static App& getInstance();

    int init(int* argc, char** argv);
    void run();

    // Callback handlers
    void onDisplay();
    void onReshape(int width, int height);
    void onIdle();
    void onKeyboard(unsigned char key, int x, int y);
    void onKeyboardUp(unsigned char key, int x, int y);
    void onSpecial(int key, int x, int y);
    void onSpecialUp(int key, int x, int y);
    void onClose();

private:
    App();
    ~App() = default;
    App(const App&) = delete;
    App& operator=(const App&) = delete;

    // Static FreeGLUT callback dispatchers
    static void displayCallback();
    static void reshapeCallback(int width, int height);
    static void idleCallback();
    static void keyboardCallback(unsigned char key, int x, int y);
    static void keyboardUpCallback(unsigned char key, int x, int y);
    static void specialCallback(int key, int x, int y);
    static void specialUpCallback(int key, int x, int y);
    static void closeCallback();

    int m_windowHandle{ 0 };
    TimeStep m_timeStep;
    FlightPhysics m_flightPhysics;
    Camera m_camera;
    Renderer m_renderer;
    InputManager m_inputManager;
    Autopilot m_autopilot;
    bool m_isRunning{ false };
    bool m_screenshotCaptured{ false };
};

} // namespace FlightSim
