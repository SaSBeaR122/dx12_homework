#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <array>

class InputDevice
{
public:
    InputDevice();

    void OnKeyDown(WPARAM key);
    void OnKeyUp(WPARAM key);
    void OnMouseMove(int x, int y);
    void OnMouseButtonDown(int button);
    void OnMouseButtonUp(int button);

    bool IsKeyDown(int key) const;
    bool IsMouseButtonDown(int button) const;
    int GetMouseX() const { return m_mouseX; }
    int GetMouseY() const { return m_mouseY; }

    void Reset();

private:
    std::array<bool, 256> m_keys;
    std::array<bool, 3> m_mouseButtons;
    int m_mouseX = 0;
    int m_mouseY = 0;
};
