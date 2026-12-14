#include "my_editor.h"

#pragma comment(lib, "comctl32.lib")

MyEditor::~MyEditor() {
    if (pCurrent) {
        delete pCurrent;
        pCurrent = nullptr;
    }
    if (pshape) {
        for (int i = 0; i < count; ++i) {
            delete pshape[i];
        }
        delete[] pshape;
        pshape = nullptr;
    }
}

void MyEditor::AddShape(Shape* pShape) {
    if (!pShape) {
        return;
    }

    if (count >= capacity) {
        int newCapacity = (capacity == 0) ? 16 : capacity * 2;
        Shape** newArray = new Shape * [newCapacity];
        for (int i = 0; i < count && i < newCapacity; ++i) {
            newArray[i] = pshape[i];
        }
        delete[] pshape;
        pshape = newArray;
        capacity = newCapacity;
    }

    if (count >= 0 && count < capacity) {
        pshape[count++] = pShape;
    }
}

void MyEditor::InitToolbar(HWND hWndParent, HINSTANCE hInst) {
    INITCOMMONCONTROLSEX icex{ sizeof(INITCOMMONCONTROLSEX), ICC_BAR_CLASSES };
    InitCommonControlsEx(&icex);

    hwndToolBar = CreateWindowExW(
        0,
        TOOLBARCLASSNAMEW,
        nullptr,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        0, 0, 0, 0,
        hWndParent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_MY_TOOLBAR)),
        hInst,
        nullptr
    );

    if (!hwndToolBar) {
        return;
    }

    SendMessageW(hwndToolBar, TB_BUTTONSTRUCTSIZE, static_cast<WPARAM>(sizeof(TBBUTTON)), 0);
    SendMessageW(hwndToolBar, TB_SETBITMAPSIZE, 0, MAKELPARAM(16, 16));

    HDC hdcScreen = GetDC(hWndParent);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, 96, 16);
    HBITMAP hOldBmp = static_cast<HBITMAP>(SelectObject(hdcMem, hBmp));

    RECT rcBg{ 0, 0, 96, 16 };
    FillRect(hdcMem, &rcBg, GetSysColorBrush(COLOR_BTNFACE));

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hOldPen = static_cast<HPEN>(SelectObject(hdcMem, hPen));
    HBRUSH hOldBrush = static_cast<HBRUSH>(SelectObject(hdcMem, GetStockObject(NULL_BRUSH)));

    // 0. Крапка
    for (int y = 7; y <= 9; ++y)
        for (int x = 7; x <= 9; ++x)
            SetPixel(hdcMem, x, y, RGB(0, 0, 0));

    // 1. Лінія
    MoveToEx(hdcMem, 16 + 3, 12, nullptr);
    LineTo(hdcMem, 16 + 13, 2);

    // 2. Прямокутник
    Rectangle(hdcMem, 32 + 2, 4, 32 + 14, 12);

    // 3. Еліпс
    Ellipse(hdcMem, 48 + 2, 4, 48 + 14, 12);

    // 4. Лінія з кружечками
    MoveToEx(hdcMem, 64 + 4, 11, nullptr);
    LineTo(hdcMem, 64 + 12, 3);
    SelectObject(hdcMem, GetStockObject(WHITE_BRUSH));
    Ellipse(hdcMem, 64 + 2, 10, 64 + 6, 14);
    Ellipse(hdcMem, 64 + 10, 2, 64 + 14, 6);
    SelectObject(hdcMem, GetStockObject(NULL_BRUSH));

    // 5. Каркас куба
    Rectangle(hdcMem, 80 + 5, 2, 80 + 14, 11);
    Rectangle(hdcMem, 80 + 2, 5, 80 + 11, 14);
    MoveToEx(hdcMem, 80 + 2, 5, nullptr);   LineTo(hdcMem, 80 + 5, 2);
    MoveToEx(hdcMem, 80 + 10, 5, nullptr);  LineTo(hdcMem, 80 + 13, 2);
    MoveToEx(hdcMem, 80 + 2, 13, nullptr);  LineTo(hdcMem, 80 + 5, 10);
    MoveToEx(hdcMem, 80 + 10, 13, nullptr); LineTo(hdcMem, 80 + 13, 10);

    SelectObject(hdcMem, hOldBrush);
    SelectObject(hdcMem, hOldPen);
    DeleteObject(hPen);
    SelectObject(hdcMem, hOldBmp);
    DeleteDC(hdcMem);
    ReleaseDC(hWndParent, hdcScreen);

    TBADDBITMAP tbab{};
    tbab.hInst = nullptr;
    tbab.nID = reinterpret_cast<UINT_PTR>(hBmp);
    SendMessageW(hwndToolBar, TB_ADDBITMAP, 6, reinterpret_cast<LPARAM>(&tbab));

    TBBUTTON tbb[6]{};
    const int cmdIds[6] = {
        ID_OBJECTS_DOT,
        ID_OBJECTS_LINE,
        ID_OBJECTS_RECTANGLE,
        ID_OBJECTS_ELLIPSE,
        ID_OBJECTS_LINEOO,
        ID_OBJECTS_CUBE
    };

    for (int i = 0; i < 6; ++i) {
        tbb[i].iBitmap = i;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
        tbb[i].idCommand = cmdIds[i];
    }

    SendMessageW(hwndToolBar, TB_ADDBUTTONSW, 6, reinterpret_cast<LPARAM>(tbb));
    SendMessageW(hwndToolBar, TB_AUTOSIZE, 0, 0);
}

void MyEditor::OnSize(HWND hWnd) {
    if (hwndToolBar) {
        RECT rc, rw;
        GetClientRect(hWnd, &rc);
        GetWindowRect(hwndToolBar, &rw);
        MoveWindow(hwndToolBar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, FALSE);
    }
}

void MyEditor::OnNotify(LPARAM lParam) {
    LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
    if (pnmh && pnmh->code == TTN_NEEDTEXT) {
        LPTOOLTIPTEXTW lpttt = reinterpret_cast<LPTOOLTIPTEXTW>(lParam);
        switch (lpttt->hdr.idFrom) {
        case ID_OBJECTS_DOT:       lstrcpyW(lpttt->szText, L"Крапка"); break;
        case ID_OBJECTS_LINE:      lstrcpyW(lpttt->szText, L"Лінія"); break;
        case ID_OBJECTS_RECTANGLE: lstrcpyW(lpttt->szText, L"Прямокутник"); break;
        case ID_OBJECTS_ELLIPSE:   lstrcpyW(lpttt->szText, L"Еліпс"); break;
        case ID_OBJECTS_LINEOO:    lstrcpyW(lpttt->szText, L"Лінія з кружечками"); break;
        case ID_OBJECTS_CUBE:      lstrcpyW(lpttt->szText, L"Каркас куба"); break;
        }
    }
}

void MyEditor::Start(Shape* pShape) {
    if (pCurrent) {
        delete pCurrent;
    }
    pCurrent = pShape;
    isDrawing = false;
}

void MyEditor::OnLBdown(HWND hWnd) {
    if (!pCurrent) {
        return;
    }

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    xs1 = xs2 = pt.x;
    ys1 = ys2 = pt.y;
    isDrawing = true;
    SetCapture(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing || !pCurrent) {
        return;
    }

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);

    pCurrent->Set(xs1, ys1, xs2, ys2);
    pCurrent->Show(hdc, true);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xs2 = pt.x;
    ys2 = pt.y;

    pCurrent->Set(xs1, ys1, xs2, ys2);
    pCurrent->Show(hdc, true);

    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBup(HWND hWnd) {
    if (!isDrawing || !pCurrent) {
        return;
    }

    isDrawing = false;
    ReleaseCapture();

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xs2 = pt.x;
    ys2 = pt.y;

    pCurrent->Set(xs1, ys1, xs2, ys2);
    Shape* nextShape = pCurrent->Clone();
    AddShape(pCurrent);
    pCurrent = nextShape;

    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnPaint(HWND hWnd, HDC hdc) {
    for (int i = 0; i < count; ++i) {
        if (pshape[i]) {
            pshape[i]->Show(hdc);
        }
    }
}