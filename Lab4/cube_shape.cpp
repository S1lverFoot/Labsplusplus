#include "cube_shape.h"
#include <cmath>

CubeShape::CubeShape() {
    hasFill = false;
}

void CubeShape::Show(HDC hdc, bool isRubber) {
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;

    long left1 = 2 * x1 - x2;
    long top1 = 2 * y1 - y2;
    long right1 = x2;
    long bottom1 = y2;

    long dx = (x2 - x1) / 2;
    long dy = -std::abs(y2 - y1) / 2;

    // Передня грань
    Set(x1, y1, x2, y2);
    RectShape::Show(hdc, isRubber);

    // Задня грань
    Set(x1 + dx, y1 + dy, x2 + dx, y2 + dy);
    RectShape::Show(hdc, isRubber);

    // 4 сполучні ребра
    Set(left1, top1, left1 + dx, top1 + dy);
    LineShape::Show(hdc, isRubber);

    Set(right1, top1, right1 + dx, top1 + dy);
    LineShape::Show(hdc, isRubber);

    Set(left1, bottom1, left1 + dx, bottom1 + dy);
    LineShape::Show(hdc, isRubber);

    Set(right1, bottom1, right1 + dx, bottom1 + dy);
    LineShape::Show(hdc, isRubber);

    Set(x1, y1, x2, y2);
}