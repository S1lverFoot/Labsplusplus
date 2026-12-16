#include "framework.h"
#include "point_shape.h"

void PointShape::Set(long x1, long y1, long /*x2*/, long /*y2*/) {
    xs1 = xs2 = x1;
    ys1 = ys2 = y1;
}

void PointShape::Show(HDC hdc) {
    COLORREF color = isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0);
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            SetPixel(hdc, xs1 + dx, ys1 + dy, color);
        }
    }
    if (isSelected && !isGhost) {
        HPEN hPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Ellipse(hdc, xs1 - 5, ys1 - 5, xs1 + 6, ys1 + 6);
        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}