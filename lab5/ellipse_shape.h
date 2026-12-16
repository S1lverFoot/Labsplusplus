#pragma once
#include "shape.h"

class EllipseShape : virtual public Shape {
public:
    void Show(HDC hdc) override;
    const wchar_t* GetName() const override { return L"Еліпс"; }
    Shape* Clone() const override { return new EllipseShape(*this); }
};