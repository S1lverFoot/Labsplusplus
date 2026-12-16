#include "framework.h"
#include <cmath>
#include "lineoo_shape.h"

void LineOOShape::Show(HDC hdc) {
    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;
    const long r = 10;

    double dx = static_cast<double>(ox2 - ox1);
    double dy = static_cast<double>(oy2 - oy1);
    double len = std::sqrt(dx * dx + dy * dy);

    // 1. Лінія між кружечками через LineShape::Show
    if (len > 2.0 * r) {
        long lx1 = ox1 + static_cast<long>(dx * r / len);
        long ly1 = oy1 + static_cast<long>(dy * r / len);
        long lx2 = ox2 - static_cast<long>(dx * r / len);
        long ly2 = oy2 - static_cast<long>(dy * r / len);
        Set(lx1, ly1, lx2, ly2);
        LineShape::Show(hdc);
    }

    // 2. Два кружечки на кінцях через EllipseShape::Show
    Set(ox1 - r, oy1 - r, ox1 + r, oy1 + r);
    EllipseShape::Show(hdc);

    Set(ox2 - r, oy2 - r, ox2 + r, oy2 + r);
    EllipseShape::Show(hdc);

    Set(ox1, oy1, ox2, oy2);
}