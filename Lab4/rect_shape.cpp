#include "rect_shape.h"

void RectShape::Show(HDC hdc, bool isRubber) {
    long left = 2 * xs1 - xs2;
    long top = 2 * ys1 - ys2;
    long right = xs2;
    long bottom = ys2;

    HPEN hPen = CreatePen(isRubber ? PS_DOT : PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = static_cast<HPEN>(SelectObject(hdc, hPen));

    HBRUSH hBrush = nullptr;
    HBRUSH hBrushOld = nullptr;

    if (!isRubber && hasFill) {
        hBrush = CreateSolidBrush(RGB(192, 192, 192));
        hBrushOld = static_cast<HBRUSH>(SelectObject(hdc, hBrush));
    }
    else {
        hBrushOld = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));
    }

    Rectangle(hdc, left, top, right, bottom);

    SelectObject(hdc, hBrushOld);
    if (hBrush) {
        DeleteObject(hBrush);
    }

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}