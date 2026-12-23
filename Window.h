/*
nosamisnotme
12/20/2026
SamGL
File: Window.h
Description:
    
*/
#pragma once
#include <windows.h>
#include "Framebuffer.h"

class Window {
private:
    HWND hwnd;
    HINSTANCE hInstance;

    int width;
    int height;

    BITMAPINFO bitmapInfo{};

    // windows message handler
    static LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

public:
    // constructor
    Window(HINSTANCE hInstance, int width, int height);

    // create window
    bool create(const char* title);

    // display framebuffer
    void display(const Framebuffer& framebuffer);

    // process windows messages
    bool processMessages();

    // get window handle
    HWND getHandle() const;
};