#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <string>

class InputDevice;

class Window
{
public:
    Window(HINSTANCE hInstance, const std::wstring& title, int width, int height, InputDevice* inputDevice);
    ~Window();

    bool Initialize();
    bool ProcessMessages();

    HWND GetHandle() const { return m_hwnd; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HINSTANCE m_hInstance = nullptr;
    HWND m_hwnd = nullptr;
    std::wstring m_title;
    std::wstring m_className = L"DX12HomeworkWindowClass";
    int m_width = 800;
    int m_height = 600;
    InputDevice* m_input = nullptr;
};
