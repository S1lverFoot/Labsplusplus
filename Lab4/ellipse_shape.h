#pragma once
#include "shape.h"

class EllipseShape : virtual public Shape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() const override { return new EllipseShape(*this); }
};