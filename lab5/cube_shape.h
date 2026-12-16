#pragma once
#include "line_shape.h"
#include "rect_shape.h"

class CubeShape : public LineShape, public RectShape {
public:
    void Show(HDC hdc) override;
    const wchar_t* GetName() const override { return L"Куб"; }
    Shape* Clone() const override { return new CubeShape(*this); }
};