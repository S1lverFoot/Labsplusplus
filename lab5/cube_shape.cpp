#include "framework.h"
#include "cube_shape.h"

void CubeShape::Show(HDC hdc) {
    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;
    long dx = (ox2 - ox1) / 4;
    long dy = (oy2 - oy1) / 4;

    // Передня грань (враховуємо, що RectShape малює від центру до кута)
    long fx1 = ox1, fy1 = oy1 + dy, fx2 = ox2 - dx, fy2 = oy2;
    long fcx = (fx1 + fx2) / 2, fcy = (fy1 + fy2) / 2;
    long afx1 = 2 * fcx - fx2, afy1 = 2 * fcy - fy2;

    // Задня грань
    long bx1 = ox1 + dx, by1 = oy1, bx2 = ox2, by2 = oy2 - dy;
    long bcx = (bx1 + bx2) / 2, bcy = (by1 + by2) / 2;
    long abx1 = 2 * bcx - bx2, aby1 = 2 * bcy - by2;

    isWireframe = true;
    Set(fcx, fcy, fx2, fy2);
    RectShape::Show(hdc);

    Set(bcx, bcy, bx2, by2);
    RectShape::Show(hdc);
    isWireframe = false;

    // 4 бічні ребра через LineShape::Show
    Set(afx1, afy1, abx1, aby1); LineShape::Show(hdc);
    Set(fx2, afy1, bx2, aby1); LineShape::Show(hdc);
    Set(afx1, fy2, abx1, by2);  LineShape::Show(hdc);
    Set(fx2, fy2, bx2, by2);  LineShape::Show(hdc);

    Set(ox1, oy1, ox2, oy2);
}