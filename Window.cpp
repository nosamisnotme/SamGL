/*
nosamisnotme
12/20/2026
SamGL
File: Window.cpp
Description:

*/

#include"Window.h"

// constructor
Window::Window(HINSTANCE hInstance, int width, int height) {
    this->hwnd = nullptr;
    this->hInstance = hInstance;
    this->width = width;
    this->height = height;

    // initialize bitmap information
    bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;
}

// create window
bool Window::create(const char* title) {
    WNDCLASS wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = title;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClass(&wc)) {
        return false;
    }

    // create window
    RECT r{ 0, 0, width, height };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);

    hwnd = CreateWindowEx(
        0, title, title, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        r.right - r.left, r.bottom - r.top,
        nullptr, nullptr, hInstance, nullptr
    );

    return hwnd != nullptr;
}

// display framebuffer
void Window::display(const Framebuffer& framebuffer) {
    BITMAPINFO bi = bitmapInfo;
    bi.bmiHeader.biWidth = framebuffer.getWidth();
    bi.bmiHeader.biHeight = -framebuffer.getHeight();
    
    if (!hwnd)
        return;

    HDC hdc = GetDC(hwnd);
    SetStretchBltMode(hdc, COLORONCOLOR);

    RECT rect;
    GetClientRect(hwnd, &rect);

    StretchDIBits(
        hdc,
        0, 0,
        rect.right, rect.bottom,
        0, 0,
        framebuffer.getWidth(),
        framebuffer.getHeight(),
        framebuffer.getData(),
        &bi,
        DIB_RGB_COLORS,
        SRCCOPY
    );

    ReleaseDC(hwnd, hdc);
}

// process windows messages
bool Window::processMessages() {
    MSG msg{};

    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {

        if (msg.message == WM_QUIT)
            return false;

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return true;
}

// get window handle
HWND Window::getHandle() const {
    return hwnd;
}

// windows message handler
LRESULT CALLBACK Window::WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (msg) {

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}