#pragma once
#include <windows.h>

class MyToolbar {
private:
    HWND hwndToolBar = nullptr;
    HBITMAP hBitmap = nullptr;
    int activeCommandId = 0;

    HBITMAP CreateIconsBitmap(HWND hWnd);

public:
    MyToolbar() = default;
    ~MyToolbar();

    void OnCreate(HWND hWnd, HINSTANCE hInst);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void PressButton(int commandId);
};