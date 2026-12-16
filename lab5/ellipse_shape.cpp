#include "framework.h"
#include "ellipse_shape.h"

// Варіант (Ж_ЛР3 = 17):
// По двох протилежних кутах, чорний контур без заповнення
void EllipseShape::Show(HDC hdc) {
    HPEN hPen = nullptr;
    HPEN hOldPen = nullptr;
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    if (!isGhost) {
        hPen = CreatePen(PS_SOLID, isSelected ? 3 : 1,
            isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
    }

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hOldBrush);
    if (hPen) {
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}