#pragma once
#include "shape.h"

class PointShape : virtual public Shape {
public:
    void Set(long x1, long y1, long x2, long y2) override;
    void Show(HDC hdc) override;
    const wchar_t* GetName() const override { return L"Точка"; }
    Shape* Clone() const override { return new PointShape(*this); }
};