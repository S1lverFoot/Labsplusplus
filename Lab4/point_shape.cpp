#include "point_shape.h"

void PointShape::Show(HDC hdc, bool isRubber) {
    long x = isRubber ? xs2 : xs1;
    long y = isRubber ? ys2 : ys1;
    SetPixel(hdc, x, y, RGB(0, 0, 0));
}