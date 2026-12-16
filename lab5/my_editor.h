#pragma once
#include <windows.h>
#include "shape.h"

class MyEditor {
private:
    static MyEditor* p_instance;
    static constexpr int MAX_SHAPES = 117; // 17 + 100

    Shape** pshape = nullptr;
    int count = 0;
    int selectedIndex = -1;

    Shape* pPrototype = nullptr;
    Shape* pCurrent = nullptr;
    bool isDrawing = false;
    bool hasDrawnGhost = false;
    long xStart = 0, yStart = 0, xEnd = 0, yEnd = 0;

    MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;
    ~MyEditor();

    void AppendToFile(const Shape* shape, const wchar_t* filename) const;

public:
    static MyEditor* getInstance();
    static void destroyInstance();

    void Start(Shape* prototype, HWND hWnd);
    void OnLBdown(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    bool OnLBup(HWND hWnd);
    void OnPaint(HWND hWnd, HDC hdc);

    // Допоміжні методи для таблиці та роботи з файлом (бонуси 1-3)
    const Shape* GetLastShape() const;
    void SelectShape(int index, HWND hWnd);
    bool RemoveShape(int index, HWND hWnd);
    bool AddLoadedShape(Shape* shape);
    void ClearAll(HWND hWnd);
    void SaveAllToFile(const wchar_t* filename) const;
};