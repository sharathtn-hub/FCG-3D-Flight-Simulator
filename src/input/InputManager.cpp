#include "input/InputManager.hpp"
#include <GL/freeglut.h>

namespace FlightSim {

InputManager::InputManager() {
    for (int i = 0; i < 256; ++i) {
        m_keys[i] = false;
        m_previousKeys[i] = false;
        m_specialKeys[i] = false;
    }
}

void InputManager::onKeyDown(unsigned char key, int /*x*/, int /*y*/) {
    m_keys[key] = true;

    // ESC (27) triggers clean exit (Q/E are reserved for flight rudder control)
    if (key == 27) {
        m_shouldClose = true;
    }

    // Query active modifiers during callback
    int mod = glutGetModifiers();
    m_shiftPressed = (mod & GLUT_ACTIVE_SHIFT) != 0;
    m_ctrlPressed = (mod & GLUT_ACTIVE_CTRL) != 0;
}

void InputManager::onKeyUp(unsigned char key, int /*x*/, int /*y*/) {
    m_keys[key] = false;

    int mod = glutGetModifiers();
    m_shiftPressed = (mod & GLUT_ACTIVE_SHIFT) != 0;
    m_ctrlPressed = (mod & GLUT_ACTIVE_CTRL) != 0;
}

void InputManager::onSpecialKeyDown(int key, int /*x*/, int /*y*/) {
    if (key >= 0 && key < 256) {
        m_specialKeys[key] = true;
    }

    int mod = glutGetModifiers();
    m_shiftPressed = (mod & GLUT_ACTIVE_SHIFT) != 0;
    m_ctrlPressed = (mod & GLUT_ACTIVE_CTRL) != 0;
}

void InputManager::onSpecialKeyUp(int key, int /*x*/, int /*y*/) {
    if (key >= 0 && key < 256) {
        m_specialKeys[key] = false;
    }

    int mod = glutGetModifiers();
    m_shiftPressed = (mod & GLUT_ACTIVE_SHIFT) != 0;
    m_ctrlPressed = (mod & GLUT_ACTIVE_CTRL) != 0;
}

bool InputManager::isKeyPressed(unsigned char key) const {
    return m_keys[key];
}

bool InputManager::isSpecialKeyPressed(int key) const {
    if (key >= 0 && key < 256) {
        return m_specialKeys[key];
    }
    return false;
}

bool InputManager::wasKeyJustPressed(unsigned char key) {
    bool current = m_keys[key];
    bool justPressed = current && !m_previousKeys[key];
    m_previousKeys[key] = current;
    return justPressed;
}

} // namespace FlightSim
