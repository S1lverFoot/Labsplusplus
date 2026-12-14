#include "ellipse_shape.h"

void EllipseShape::Show(HDC hdc, bool isRubber) {
    HPEN hPen = CreatePen(isRubber ? PS_DOT : PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = static_cast<HPEN>(SelectObject(hdc, hPen));
    HBRUSH hBrushOld = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hBrushOld);
    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}