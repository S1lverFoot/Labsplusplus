#include "framework.h"
#include "line_shape.h"

void LineShape::Show(HDC hdc) {
    HPEN hPen = nullptr;
    HPEN hOldPen = nullptr;
    if (!isGhost) {
        hPen = CreatePen(PS_SOLID, isSelected ? 3 : 1,
            isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
    }

    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);

    if (hPen) {
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}