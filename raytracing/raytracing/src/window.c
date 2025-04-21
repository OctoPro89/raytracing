#include "window.h"
#include <glad/glad.h>
#undef APIENTRY

#ifdef _WIN64

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

MSG msg = { 0 };
HWND hwnd = { 0 };
HGLRC gl_context = { 0 };
HDC hdc = { 0 };

LRESULT CALLBACK WindowProc(HWND wnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(wnd, uMsg, wParam, lParam);
}

u8 create_window(u32 width, u32 height) {
    // Win32 Window Setup
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"WINDOWCLASS";
    RegisterClass(&wc);

    DWORD window_style = WS_OVERLAPPEDWINDOW;

    RECT rect = { 0, 0, (LONG)width, (LONG)height };
    AdjustWindowRect(&rect, window_style, FALSE);

    int actual_width = rect.right - rect.left;
    int actual_height = rect.bottom - rect.top;

    hwnd = CreateWindowEx(0, wc.lpszClassName, L"C Raytracer (CPU)", window_style,
        CW_USEDEFAULT, CW_USEDEFAULT, actual_width, actual_height,
        NULL, NULL, wc.hInstance, NULL);

    hdc = GetDC(hwnd);

    // Pixel format setup
    PIXELFORMATDESCRIPTOR pfd = { 0 };
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;

    int pf = ChoosePixelFormat(hdc, &pfd);
    SetPixelFormat(hdc, pf, &pfd);

    gl_context = wglCreateContext(hdc);
    wglMakeCurrent(hdc, gl_context);

    if (!gladLoadGL()) {
        MessageBox(NULL, L"Failed to initialize OpenGL", L"Error", MB_OK);
        return false;
    }

    ShowWindow(hwnd, SW_SHOW);

    return true;
}

u8 message_loop() {
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return true;
}

u8 should_quit() {
    return msg.message == WM_QUIT;
}

void swap_buffers() {
    SwapBuffers(hdc);
}

void destroy_window() {
    // Cleanup
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(gl_context);
    ReleaseDC(hwnd, hdc);
    DestroyWindow(hwnd);
}

LARGE_INTEGER timer_frequency;
LARGE_INTEGER timer_start_time;
LARGE_INTEGER timer_end_time;

void start_timer()
{
    QueryPerformanceFrequency(&timer_frequency);
    QueryPerformanceCounter(&timer_start_time);
}

double end_timer()
{
    QueryPerformanceCounter(&timer_end_time);

    // calculate elapsed time in seconds
    return (double)(timer_end_time.QuadPart - timer_start_time.QuadPart) / timer_frequency.QuadPart;
}

#else
    #error "Invalid platform!"
#endif