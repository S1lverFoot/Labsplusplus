#pragma once
#include <windows.h>
#include <cstdlib>
#include "shape.h"

class Editor {
public:
    virtual ~Editor() {}
    virtual void OnLBdown(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnLBup(HWND hWnd, Shape** pcshape, int& count) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};

class ShapeEditor : public Editor {
protected:
    BOOL isDrawing = FALSE;
    BOOL hasTrace = FALSE;
    POINT ptStart = { 0, 0 };
    POINT ptCurrent = { 0, 0 };

    virtual void DrawRubberShape(HDC hdc) = 0;

    void DrawRubberBand(HWND hWnd) {
        HDC hdc = GetDC(hWnd);
        int oldRop = SetROP2(hdc, R2_NOTXORPEN);

        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

        DrawRubberShape(hdc);

        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        SetROP2(hdc, oldRop);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

    void EraseRubberBand(HWND hWnd) {
        if (hasTrace) {
            DrawRubberBand(hWnd);
            hasTrace = FALSE;
        }
    }

public:
    void OnLBdown(HWND hWnd) override {
        isDrawing = TRUE;
        hasTrace = FALSE;
        GetCursorPos(&ptStart);
        ScreenToClient(hWnd, &ptStart);
        ptCurrent = ptStart;
        SetCapture(hWnd);
    }

    void OnMouseMove(HWND hWnd) override {
        if (isDrawing) {
            EraseRubberBand(hWnd);
            GetCursorPos(&ptCurrent);
            ScreenToClient(hWnd, &ptCurrent);
            DrawRubberBand(hWnd);
            hasTrace = TRUE;
        }
    }

    void OnPaint(HWND hWnd) override {}
};

class PointEditor : public ShapeEditor {
protected:
    void DrawRubberShape(HDC hdc) override {
        (void)hdc;
    }

public:
    void OnMouseMove(HWND hWnd) override {
        (void)hWnd;
    }

    void OnLBup(HWND hWnd, Shape** pcshape, int& count) override {
        if (!isDrawing) return;
        isDrawing = FALSE;
        ReleaseCapture();

        GetCursorPos(&ptCurrent);
        ScreenToClient(hWnd, &ptCurrent);

        PointShape* p = new PointShape();
        p->Set(ptCurrent.x, ptCurrent.y, ptCurrent.x, ptCurrent.y);
        pcshape[count++] = p;

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class LineEditor : public ShapeEditor {
protected:
    void DrawRubberShape(HDC hdc) override {
        MoveToEx(hdc, ptStart.x, ptStart.y, NULL);
        LineTo(hdc, ptCurrent.x, ptCurrent.y);
    }

public:
    void OnLBup(HWND hWnd, Shape** pcshape, int& count) override {
        if (!isDrawing) return;
        EraseRubberBand(hWnd);
        isDrawing = FALSE;
        ReleaseCapture();

        LineShape* p = new LineShape();
        p->Set(ptStart.x, ptStart.y, ptCurrent.x, ptCurrent.y);
        pcshape[count++] = p;

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class RectEditor : public ShapeEditor {
protected:
    void DrawRubberShape(HDC hdc) override {
        long dx = std::labs(ptCurrent.x - ptStart.x);
        long dy = std::labs(ptCurrent.y - ptStart.y);
        Rectangle(hdc, ptStart.x - dx, ptStart.y - dy, ptStart.x + dx, ptStart.y + dy);
    }

public:
    void OnLBup(HWND hWnd, Shape** pcshape, int& count) override {
        if (!isDrawing) return;
        EraseRubberBand(hWnd);
        isDrawing = FALSE;
        ReleaseCapture();

        long dx = std::labs(ptCurrent.x - ptStart.x);
        long dy = std::labs(ptCurrent.y - ptStart.y);

        RectShape* p = new RectShape();
        p->Set(ptStart.x - dx, ptStart.y - dy, ptStart.x + dx, ptStart.y + dy);
        pcshape[count++] = p;

        InvalidateRect(hWnd, NULL, TRUE);
    }
};

class EllipseEditor : public ShapeEditor {
protected:
    void DrawRubberShape(HDC hdc) override {
        Ellipse(hdc, ptStart.x, ptStart.y, ptCurrent.x, ptCurrent.y);
    }

public:
    void OnLBup(HWND hWnd, Shape** pcshape, int& count) override {
        if (!isDrawing) return;
        EraseRubberBand(hWnd);
        isDrawing = FALSE;
        ReleaseCapture();

        EllipseShape* p = new EllipseShape();
        p->Set(ptStart.x, ptStart.y, ptCurrent.x, ptCurrent.y);
        pcshape[count++] = p;

        InvalidateRect(hWnd, NULL, TRUE);
    }
};
