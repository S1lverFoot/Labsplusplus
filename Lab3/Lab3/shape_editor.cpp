#include "shape_editor.h"

#pragma comment(lib, "comctl32.lib")

ShapeObjectsEditor::ShapeObjectsEditor() {
    for (int i = 0; i < MAX_SHAPES; ++i) pcshape[i] = nullptr;
    pse = new PointEditor();
}

ShapeObjectsEditor::~ShapeObjectsEditor() {
    if (pse) delete pse;
    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) delete pcshape[i];
    }
}

void ShapeObjectsEditor::InitToolbar(HWND hWndParent, HINSTANCE hInst) {
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES;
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

    HIMAGELIST hImgList = ImageList_LoadImageW(
        hInst,
        MAKEINTRESOURCEW(IDB_SHAPES_TOOLBAR),
        16,
        4,
        CLR_NONE,
        IMAGE_BITMAP,
        LR_CREATEDIBSECTION
    );

    if (hImgList) {
        SendMessageW(hwndToolBar, TB_SETIMAGELIST, 0, reinterpret_cast<LPARAM>(hImgList));
    }

    TBBUTTON tbb[4];
    ZeroMemory(tbb, sizeof(tbb));

    const int cmdIds[4] = {
        ID_OBJECTS_DOT,
        ID_OBJECTS_LINE,
        ID_OBJECTS_RECTANGLE,
        ID_OBJECTS_ELLIPSE
    };

    for (int i = 0; i < 4; ++i) {
        tbb[i].iBitmap = i;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
        tbb[i].idCommand = cmdIds[i];
    }

    SendMessageW(hwndToolBar, TB_ADDBUTTONSW, 4, reinterpret_cast<LPARAM>(tbb));
    SendMessageW(hwndToolBar, TB_AUTOSIZE, 0, 0);
}

void ShapeObjectsEditor::OnSize(HWND hWnd) {
    if (hwndToolBar) {
        RECT rc, rw;
        GetClientRect(hWnd, &rc);
        GetWindowRect(hwndToolBar, &rw);
        MoveWindow(hwndToolBar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, FALSE);
    }
}

void ShapeObjectsEditor::OnNotify(LPARAM lParam) {
    LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
    if (pnmh && pnmh->code == TTN_NEEDTEXT) {
        LPTOOLTIPTEXT lpttt = reinterpret_cast<LPTOOLTIPTEXT>(lParam);
        switch (lpttt->hdr.idFrom) {
        case ID_OBJECTS_DOT:       lstrcpy(lpttt->szText, L"Крапка"); break;
        case ID_OBJECTS_LINE:      lstrcpy(lpttt->szText, L"Лінія"); break;
        case ID_OBJECTS_RECTANGLE: lstrcpy(lpttt->szText, L"Прямокутник"); break;
        case ID_OBJECTS_ELLIPSE:   lstrcpy(lpttt->szText, L"Еліпс"); break;
        }
    }
}

void ShapeObjectsEditor::StartPointEditor() {
    if (pse) delete pse;
    pse = new PointEditor();
    currentMode = ID_OBJECTS_DOT;
}

void ShapeObjectsEditor::StartLineEditor() {
    if (pse) delete pse;
    pse = new LineEditor();
    currentMode = ID_OBJECTS_LINE;
}

void ShapeObjectsEditor::StartRectEditor() {
    if (pse) delete pse;
    pse = new RectEditor();
    currentMode = ID_OBJECTS_RECTANGLE;
}

void ShapeObjectsEditor::StartEllipseEditor() {
    if (pse) delete pse;
    pse = new EllipseEditor();
    currentMode = ID_OBJECTS_ELLIPSE;
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd) {
    if (pse) pse->OnLBdown(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd) {
    if (pse) pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnLBup(HWND hWnd) {
    if (pse && shapeCount < MAX_SHAPES) {
        pse->OnLBup(hWnd, pcshape, shapeCount);
    }
}

void ShapeObjectsEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < shapeCount; ++i) {
        if (pcshape[i]) pcshape[i]->Show(hdc);
    }

    EndPaint(hWnd, &ps);
}