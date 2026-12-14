#pragma once
#include "line_shape.h"
#include "rect_shape.h"

class CubeShape : public LineShape, public RectShape {
public:
    CubeShape();
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() const override { return new CubeShape(*this); }
};