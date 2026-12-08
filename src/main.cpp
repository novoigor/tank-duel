#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include <chrono>

void draw(HDC dc, int width, int height, float dt);

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_CLOSE || message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (message == WM_KEYDOWN && wparam == VK_ESCAPE) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    WNDCLASSW cls{};
    cls.style = CS_OWNDC;
    cls.lpfnWndProc = windowProc;
    cls.hInstance = instance;
    cls.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    cls.lpszClassName = L"TankDuel";
    if (!RegisterClassW(&cls)) return 1;
    HWND window = CreateWindowW(cls.lpszClassName, L"Tank Duel", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1060, 770, nullptr, nullptr, instance, nullptr);
    if (!window) return 1;

    HDC dc = GetDC(window);
    PIXELFORMATDESCRIPTOR pixel{};
    pixel.nSize = sizeof(pixel);
    pixel.nVersion = 1;
    pixel.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pixel.iPixelType = PFD_TYPE_RGBA;
    pixel.cColorBits = 24;
    const int format = ChoosePixelFormat(dc, &pixel);
    HGLRC context = nullptr;
    if (format && SetPixelFormat(dc, format, &pixel)) context = wglCreateContext(dc);
    if (!context || !wglMakeCurrent(dc, context)) {
        MessageBoxW(window, L"Could not initialize OpenGL.", L"Tank Duel", MB_ICONERROR);
        if (context) wglDeleteContext(context);
        ReleaseDC(window, dc);
        DestroyWindow(window);
        return 1;
    }
    ShowWindow(window, show);
    auto previous = std::chrono::steady_clock::now();
    for (;;) {
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) goto shutdown;
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        const auto now = std::chrono::steady_clock::now();
        const float dt = std::chrono::duration<float>(now - previous).count();
        previous = now;
        RECT rect{};
        GetClientRect(window, &rect);
        if (rect.right > 0 && rect.bottom > 0) {
            draw(dc, rect.right, rect.bottom, GetForegroundWindow() == window ? dt : 0.0f);
            SwapBuffers(dc);
        }
        Sleep(5);
    }
shutdown:
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(context);
    ReleaseDC(window, dc);
    if (IsWindow(window)) DestroyWindow(window);
    return 0;
}
