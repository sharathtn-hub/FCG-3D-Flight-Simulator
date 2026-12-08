#pragma once

namespace FlightSim {

class InputManager {
public:
    InputManager();

    void onKeyDown(unsigned char key, int x, int y);
    void onKeyUp(unsigned char key, int x, int y);
    void onSpecialKeyDown(int key, int x, int y);
    void onSpecialKeyUp(int key, int x, int y);

    bool isKeyPressed(unsigned char key) const;
    bool isSpecialKeyPressed(int key) const;
    bool isShiftPressed() const { return m_shiftPressed; }
    bool isCtrlPressed() const { return m_ctrlPressed; }
    bool shouldClose() const { return m_shouldClose; }

    // One-shot key press detection (for toggles like 'C' camera mode)
    bool wasKeyJustPressed(unsigned char key);

private:
    bool m_keys[256]{false};
    bool m_previousKeys[256]{false};
    bool m_specialKeys[256]{false};
    bool m_shiftPressed{false};
    bool m_ctrlPressed{false};
    bool m_shouldClose{false};
};

} // namespace FlightSim
