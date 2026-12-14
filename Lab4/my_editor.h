#pragma once
#include "framework.h"
#include <commctrl.h>
#include "shape.h"
#include "Resource.h"

class MyEditor {
private:
    Shape** pshape = nullptr;
    int count = 0;
    int capacity = 0;

    Shape* pCurrent = nullptr;
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
    bool isDrawing = false;

    HWND hwndToolBar = nullptr;

    void AddShape(Shape* pShape);

public:
    MyEditor() = default;
    ~MyEditor();

    void InitToolbar(HWND hWndParent, HINSTANCE hInst);
    void OnSize(HWND hWnd);
    void OnNotify(LPARAM lParam);

    void Start(Shape* pShape);
    void OnLBdown(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnPaint(HWND hWnd, HDC hdc);
};