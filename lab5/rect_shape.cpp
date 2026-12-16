#include "framework.h"
#include "rect_shape.h"

// Варіант (Ж_ЛР3 = 17):
// Ввід від центру (xs1, ys1) до кута (xs2, ys2), сіра заливка RGB(192, 192, 192)
void RectShape::Show(HDC hdc) {
    long left = 2 * xs1 - xs2;
    long top = 2 * ys1 - ys2;
    long right = xs2;
    long bottom = ys2;

    HPEN hPen = nullptr;
    HPEN hOldPen = nullptr;
    HBRUSH hBrush = nullptr;
    HBRUSH hOldBrush = nullptr;

    if (isGhost || isWireframe) {
        hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        if (!isGhost) {
            hPen = CreatePen(PS_SOLID, isSelected ? 3 : 1,
                isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
            hOldPen = (HPEN)SelectObject(hdc, hPen);
        }
    }
    else {
        hPen = CreatePen(PS_SOLID, isSelected ? 3 : 1,
            isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
        hBrush = CreateSolidBrush(RGB(192, 192, 192)); // сірий колір
        hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
    }

    Rectangle(hdc, left, top, right, bottom);

    if (hOldBrush) SelectObject(hdc, hOldBrush);
    if (hBrush) DeleteObject(hBrush);
    if (hPen) {
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}