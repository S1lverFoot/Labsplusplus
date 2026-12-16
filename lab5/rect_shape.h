#pragma once
#include "shape.h"

class RectShape : virtual public Shape {
protected:
    bool isWireframe = false; // для каркаса куба без заливки

public:
    void Show(HDC hdc) override;
    const wchar_t* GetName() const override { return L"Прямокутник"; }
    Shape* Clone() const override { return new RectShape(*this); }
};