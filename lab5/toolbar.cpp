#include "framework.h"
#include <commctrl.h>
#include "Resource.h"
#include "toolbar.h"

#pragma comment(lib, "comctl32.lib")

MyToolbar::~MyToolbar() {
    if (hBitmap) DeleteObject(hBitmap);
}

HBITMAP MyToolbar::CreateIconsBitmap(HWND hWnd) {
    const int iconSize = 24;
    const int count = 7;
    HDC hdcScreen = GetDC(hWnd);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, iconSize * count, iconSize);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hdcMem, hBmp);

    // Фон кнопок
    RECT rcAll{ 0, 0, iconSize * count, iconSize };
    FillRect(hdcMem, &rcAll, (HBRUSH)(COLOR_BTNFACE + 1));

    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdcMem, hPen);
    HBRUSH hNullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    HBRUSH hGrayBrush = CreateSolidBrush(RGB(192, 192, 192));

    // 0: Точка
    SelectObject(hdcMem, GetStockObject(BLACK_BRUSH));
    Ellipse(hdcMem, 9, 9, 15, 15);

    // 1: Лінія
    int x = iconSize * 1;
    MoveToEx(hdcMem, x + 4, 19, nullptr);
    LineTo(hdcMem, x + 20, 5);

    // 2: Прямокутник (сірий)
    x = iconSize * 2;
    SelectObject(hdcMem, hGrayBrush);
    Rectangle(hdcMem, x + 4, 6, x + 20, 18);

    // 3: Еліпс (контур)
    x = iconSize * 3;
    SelectObject(hdcMem, hNullBrush);
    Ellipse(hdcMem, x + 4, 6, x + 20, 18);

    // 4: Лінія з кружечками
    x = iconSize * 4;
    MoveToEx(hdcMem, x + 7, 17, nullptr);
    LineTo(hdcMem, x + 17, 7);
    Ellipse(hdcMem, x + 3, 14, x + 9, 20);
    Ellipse(hdcMem, x + 15, 4, x + 21, 10);

    // 5: Каркас куба
    x = iconSize * 5;
    HPEN hThin = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    SelectObject(hdcMem, hThin);
    Rectangle(hdcMem, x + 4, 9, x + 15, 20);
    Rectangle(hdcMem, x + 9, 4, x + 20, 15);
    MoveToEx(hdcMem, x + 4, 9, nullptr);  LineTo(hdcMem, x + 9, 4);
    MoveToEx(hdcMem, x + 15, 9, nullptr); LineTo(hdcMem, x + 20, 4);
    MoveToEx(hdcMem, x + 4, 20, nullptr); LineTo(hdcMem, x + 9, 15);
    MoveToEx(hdcMem, x + 15, 20, nullptr); LineTo(hdcMem, x + 20, 15);

    // 6: Таблиця
    x = iconSize * 6;
    Rectangle(hdcMem, x + 4, 5, x + 20, 19);
    MoveToEx(hdcMem, x + 4, 10, nullptr); LineTo(hdcMem, x + 20, 10);
    MoveToEx(hdcMem, x + 4, 15, nullptr); LineTo(hdcMem, x + 20, 15);
    MoveToEx(hdcMem, x + 11, 5, nullptr); LineTo(hdcMem, x + 11, 19);

    SelectObject(hdcMem, hOldPen);
    DeleteObject(hThin);
    DeleteObject(hPen);
    DeleteObject(hGrayBrush);
    SelectObject(hdcMem, hOldBmp);
    DeleteDC(hdcMem);
    ReleaseDC(hWnd, hdcScreen);
    return hBmp;
}

void MyToolbar::OnCreate(HWND hWnd, HINSTANCE hInst) {
    hwndToolBar = CreateWindowExW(
        0, TOOLBARCLASSNAMEW, nullptr,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        0, 0, 0, 0, hWnd, (HMENU)IDC_MY_TOOLBAR, hInst, nullptr);

    SendMessageW(hwndToolBar, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);
    SendMessageW(hwndToolBar, TB_SETBITMAPSIZE, 0, MAKELONG(24, 24));

    hBitmap = CreateIconsBitmap(hWnd);
    TBADDBITMAP tbab{};
    tbab.hInst = nullptr;
    tbab.nID = reinterpret_cast<UINT_PTR>(hBitmap);
    SendMessageW(hwndToolBar, TB_ADDBITMAP, 7, (LPARAM)&tbab);

    TBBUTTON tbb[8]{};
    const int cmds[6] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE };
    for (int i = 0; i < 6; ++i) {
        tbb[i].iBitmap = i;
        tbb[i].idCommand = cmds[i];
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
    }
    tbb[6].fsStyle = TBSTYLE_SEP;
    tbb[7].iBitmap = 6;
    tbb[7].idCommand = IDM_TABLE;
    tbb[7].fsState = TBSTATE_ENABLED;
    tbb[7].fsStyle = TBSTYLE_BUTTON;

    SendMessageW(hwndToolBar, TB_ADDBUTTONS, 8, (LPARAM)&tbb);
    SendMessageW(hwndToolBar, TB_AUTOSIZE, 0, 0);
}

void MyToolbar::OnSize(HWND hWnd) {
    if (!hwndToolBar) return;
    RECT rc, rw;
    GetClientRect(hWnd, &rc);
    GetWindowRect(hwndToolBar, &rw);
    MoveWindow(hwndToolBar, 0, 0, rc.right - rc.left, rw.bottom - rw.top, TRUE);
}

void MyToolbar::OnNotify(HWND /*hWnd*/, WPARAM /*wParam*/, LPARAM lParam) {
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code == TTN_NEEDTEXTW) {
        LPTOOLTIPTEXTW lpttt = (LPTOOLTIPTEXTW)lParam;
        switch (lpttt->hdr.idFrom) {
        case IDM_POINT:   lstrcpyW(lpttt->szText, L"Точка"); break;
        case IDM_LINE:    lstrcpyW(lpttt->szText, L"Лінія"); break;
        case IDM_RECT:    lstrcpyW(lpttt->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: lstrcpyW(lpttt->szText, L"Еліпс"); break;
        case IDM_LINEOO:  lstrcpyW(lpttt->szText, L"Лінія з кружечками"); break;
        case IDM_CUBE:    lstrcpyW(lpttt->szText, L"Каркас куба"); break;
        case IDM_TABLE:   lstrcpyW(lpttt->szText, L"Таблиця об'єктів"); break;
        default:          lstrcpyW(lpttt->szText, L""); break;
        }
    }
}

void MyToolbar::PressButton(int commandId) {
    if (!hwndToolBar) return;
    if (activeCommandId != 0) {
        SendMessageW(hwndToolBar, TB_PRESSBUTTON, activeCommandId, MAKELPARAM(FALSE, 0));
    }
    activeCommandId = commandId;
    SendMessageW(hwndToolBar, TB_PRESSBUTTON, activeCommandId, MAKELPARAM(TRUE, 0));
}