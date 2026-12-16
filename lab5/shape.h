#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
    bool isGhost = false;
    bool isSelected = false;

public:
    virtual ~Shape() = default;

    virtual void Set(long x1, long y1, long x2, long y2);
    void SetGhost(bool ghost) { isGhost = ghost; }
    void SetSelected(bool selected) { isSelected = selected; }

    long GetX1() const { return xs1; }
    long GetY1() const { return ys1; }
    long GetX2() const { return xs2; }
    long GetY2() const { return ys2; }

    virtual void Show(HDC hdc) = 0;
    virtual const wchar_t* GetName() const = 0;
    virtual Shape* Clone() const = 0;
};
