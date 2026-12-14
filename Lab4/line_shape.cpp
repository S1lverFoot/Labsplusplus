#include "line_shape.h"

void LineShape::Show(HDC hdc, bool isRubber) {
    HPEN hPen = CreatePen(isRubber ? PS_DOT : PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = static_cast<HPEN>(SelectObject(hdc, hPen));

    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}