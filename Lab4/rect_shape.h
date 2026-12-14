#pragma once
#include "shape.h"

class RectShape : virtual public Shape {
protected:
    bool hasFill = true;

public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() const override { return new RectShape(*this); }
};