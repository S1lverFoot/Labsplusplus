#pragma once
#include "shape.h"

class LineShape : virtual public Shape {
public:
    void Show(HDC hdc) override;
    const wchar_t* GetName() const override { return L"Лінія"; }
    Shape* Clone() const override { return new LineShape(*this); }
};