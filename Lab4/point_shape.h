#pragma once
#include "shape.h"

class PointShape : virtual public Shape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() const override { return new PointShape(*this); }
};