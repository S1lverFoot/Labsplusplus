#include "framework.h"
#include <cstdio>
#include "my_editor.h"

MyEditor* MyEditor::p_instance = nullptr;

MyEditor::MyEditor() {
    pshape = new Shape * [MAX_SHAPES] {};
}

MyEditor::~MyEditor() {
    for (int i = 0; i < count; ++i) {
        delete pshape[i];
    }
    delete[] pshape;
    delete pPrototype;
    delete pCurrent;
}

MyEditor* MyEditor::getInstance() {
    if (!p_instance) {
        p_instance = new MyEditor();
    }
    return p_instance;
}

void MyEditor::destroyInstance() {
    delete p_instance;
    p_instance = nullptr;
}

void MyEditor::Start(Shape* prototype, HWND hWnd) {
    delete pPrototype;
    pPrototype = prototype;

    if (pPrototype && hWnd) {
        wchar_t title[128];
        swprintf_s(title, L"Lab5 — Режим: %ls", pPrototype->GetName());
        SetWindowTextW(hWnd, title);
    }
}

void MyEditor::OnLBdown(HWND hWnd) {
    if (!pPrototype || count >= MAX_SHAPES) return;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    xStart = xEnd = pt.x;
    yStart = yEnd = pt.y;

    delete pCurrent;
    pCurrent = pPrototype->Clone();
    pCurrent->Set(xStart, yStart, xEnd, yEnd);
    pCurrent->SetGhost(true);

    isDrawing = true;
    hasDrawnGhost = false;
    SetCapture(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing || !pCurrent) return;

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0)); // пунктирний "гумовий" слід
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

    if (hasDrawnGhost) {
        pCurrent->Show(hdc); // стирання попереднього сліду
    }

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xEnd = pt.x;
    yEnd = pt.y;

    pCurrent->Set(xStart, yStart, xEnd, yEnd);
    pCurrent->Show(hdc); // малювання нового сліду
    hasDrawnGhost = true;

    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

bool MyEditor::OnLBup(HWND hWnd) {
    if (!isDrawing || !pCurrent) return false;

    ReleaseCapture();
    isDrawing = false;
    hasDrawnGhost = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xEnd = pt.x;
    yEnd = pt.y;

    pCurrent->Set(xStart, yStart, xEnd, yEnd);
    pCurrent->SetGhost(false);

    pshape[count++] = pCurrent;
    AppendToFile(pCurrent, L"objects.txt");
    pCurrent = nullptr;

    InvalidateRect(hWnd, nullptr, TRUE);
    return true;
}

void MyEditor::OnPaint(HWND /*hWnd*/, HDC hdc) {
    for (int i = 0; i < count; ++i) {
        if (pshape[i]) {
            pshape[i]->SetSelected(i == selectedIndex);
            pshape[i]->Show(hdc);
        }
    }
}

const Shape* MyEditor::GetLastShape() const {
    return (count > 0) ? pshape[count - 1] : nullptr;
}

void MyEditor::SelectShape(int index, HWND hWnd) {
    selectedIndex = (index >= 0 && index < count) ? index : -1;
    InvalidateRect(hWnd, nullptr, TRUE);
}

bool MyEditor::RemoveShape(int index, HWND hWnd) {
    if (index < 0 || index >= count) return false;

    delete pshape[index];
    for (int i = index; i < count - 1; ++i) {
        pshape[i] = pshape[i + 1];
    }
    pshape[--count] = nullptr;

    if (selectedIndex == index) selectedIndex = -1;
    else if (selectedIndex > index) --selectedIndex;

    SaveAllToFile(L"objects.txt");
    InvalidateRect(hWnd, nullptr, TRUE);
    return true;
}

bool MyEditor::AddLoadedShape(Shape* shape) {
    if (!shape || count >= MAX_SHAPES) {
        delete shape;
        return false;
    }
    pshape[count++] = shape;
    return true;
}

void MyEditor::ClearAll(HWND hWnd) {
    for (int i = 0; i < count; ++i) {
        delete pshape[i];
        pshape[i] = nullptr;
    }
    count = 0;
    selectedIndex = -1;
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::AppendToFile(const Shape* shape, const wchar_t* filename) const {
    if (!shape) return;
    FILE* fout = nullptr;
    if (_wfopen_s(&fout, filename, L"at, ccs=UTF-8") == 0 && fout) {
        fwprintf(fout, L"%ls\t%ld\t%ld\t%ld\t%ld\n",
            shape->GetName(),
            shape->GetX1(), shape->GetY1(),
            shape->GetX2(), shape->GetY2());
        fclose(fout);
    }
}

void MyEditor::SaveAllToFile(const wchar_t* filename) const {
    FILE* fout = nullptr;
    if (_wfopen_s(&fout, filename, L"wt, ccs=UTF-8") == 0 && fout) {
        for (int i = 0; i < count; ++i) {
            if (pshape[i]) {
                fwprintf(fout, L"%ls\t%ld\t%ld\t%ld\t%ld\n",
                    pshape[i]->GetName(),
                    pshape[i]->GetX1(), pshape[i]->GetY1(),
                    pshape[i]->GetX2(), pshape[i]->GetY2());
            }
        }
        fclose(fout);
    }
}