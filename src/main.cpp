#include "Framework.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    Framework app(hInstance, 800, 600);
    if (!app.Initialize())
    {
        MessageBoxW(nullptr, L"Failed to initialize DX12 Framework.", L"Error", MB_OK | MB_ICONERROR);
        return -1;
    }

    return app.Run();
}
