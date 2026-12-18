#include "InputDevice.h"

InputDevice::InputDevice()
{
    Reset();
}

void InputDevice::OnKeyDown(WPARAM key)
{
    if (key < m_keys.size())
    {
        m_keys[key] = true;
    }
}

void InputDevice::OnKeyUp(WPARAM key)
{
    if (key < m_keys.size())
    {
        m_keys[key] = false;
    }
}

void InputDevice::OnMouseMove(int x, int y)
{
    m_mouseX = x;
    m_mouseY = y;
}

void InputDevice::OnMouseButtonDown(int button)
{
    if (button >= 0 && button < static_cast<int>(m_mouseButtons.size()))
    {
        m_mouseButtons[button] = true;
    }
}

void InputDevice::OnMouseButtonUp(int button)
{
    if (button >= 0 && button < static_cast<int>(m_mouseButtons.size()))
    {
        m_mouseButtons[button] = false;
    }
}

bool InputDevice::IsKeyDown(int key) const
{
    if (key >= 0 && key < static_cast<int>(m_keys.size()))
    {
        return m_keys[key];
    }
    return false;
}

bool InputDevice::IsMouseButtonDown(int button) const
{
    if (button >= 0 && button < static_cast<int>(m_mouseButtons.size()))
    {
        return m_mouseButtons[button];
    }
    return false;
}

void InputDevice::Reset()
{
    m_keys.fill(false);
    m_mouseButtons.fill(false);
    m_mouseX = 0;
    m_mouseY = 0;
}
