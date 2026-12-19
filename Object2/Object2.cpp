#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include "Object2_res.h"
#include "protocol.h"

struct IntPoint {
    int x;
    int y;
};

static HWND g_hWndLab6 = nullptr;
static long g_params[5] = { 0, 0, 0, 0, 0 };
static std::vector<IntPoint> g_points;
static int  g_scrollPos = 0;

static const int ROW_HEIGHT = 20;
static const int HEADER_HEIGHT = 56;

static int PutTextToClipboard(HWND hWnd, const char* src) {
    if (!src || src[0] == '\0') return 0;
    size_t len = strlen(src);

    HGLOBAL hglbCopy = GlobalAlloc(GHND, len + 1);
    if (!hglbCopy) return 0;

    void* pTmp = GlobalLock(hglbCopy);
    if (!pTmp) {
        GlobalFree(hglbCopy);
        return 0;
    }
    memcpy(pTmp, src, len + 1);
    GlobalUnlock(hglbCopy);

    bool opened = false;
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (OpenClipboard(hWnd)) {
            opened = true;
            break;
        }
        Sleep(15);
    }
    if (!opened) {
        GlobalFree(hglbCopy);
        return 0;
    }

    EmptyClipboard();
    if (!SetClipboardData(CF_TEXT, hglbCopy)) {
        GlobalFree(hglbCopy);
        CloseClipboard();
        return 0;
    }
    CloseClipboard();
    return 1;
}

static void UpdateScrollBar(HWND hWnd) {
    RECT rc{};
    GetClientRect(hWnd, &rc);
    int visibleRows = std::max(1, static_cast<int>((rc.bottom - HEADER_HEIGHT) / ROW_HEIGHT));
    int totalRows = static_cast<int>(g_points.size());

    SCROLLINFO si{};
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = std::max(0, totalRows - 1);
    si.nPage = static_cast<UINT>(visibleRows);
    g_scrollPos = std::clamp(g_scrollPos, 0, std::max(0, totalRows - visibleRows));
    si.nPos = g_scrollPos;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
}

static void GenerateAndPublish(HWND hWnd) {
    long nPoint = g_params[0];
    int  xMin = static_cast<int>(g_params[1]);
    int  xMax = static_cast<int>(g_params[2]);
    int  yMin = static_cast<int>(g_params[3]);
    int  yMax = static_cast<int>(g_params[4]);

    g_points.clear();
    g_points.reserve(static_cast<size_t>(nPoint));

    std::random_device rd;
    std::mt19937 gen(rd() ^ GetTickCount());
    std::uniform_int_distribution<int> distX(xMin, xMax);
    std::uniform_int_distribution<int> distY(yMin, yMax);

    std::string clipText = "x\ty\r\n";
    char lineBuf[64];

    for (long i = 0; i < nPoint; ++i) {
        int x = distX(gen);
        int y = distY(gen);
        g_points.push_back({ x, y });
        snprintf(lineBuf, sizeof(lineBuf), "%d\t%d\r\n", x, y);
        clipText += lineBuf;
    }

    PutTextToClipboard(hWnd, clipText.c_str());

    g_scrollPos = 0;
    UpdateScrollBar(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);

    if (g_hWndLab6) {
        PostMessageW(g_hWndLab6, WM_COMMAND, CMD_OBJ2_DONE, 0);
    }
}

static void OnCopyData(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    g_hWndLab6 = reinterpret_cast<HWND>(wParam);
    auto* cds = reinterpret_cast<COPYDATASTRUCT*>(lParam);
    if (!cds || cds->dwData != COPYDATA_PARAMS || cds->cbData < sizeof(g_params)) return;

    const long* p = static_cast<const long*>(cds->lpData);
    for (int i = 0; i < 5; ++i) g_params[i] = p[i];

    GenerateAndPublish(hWnd);
}

static void OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    HFONT hFont = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));
    SetBkMode(hdc, TRANSPARENT);

    RECT rc{};
    GetClientRect(hWnd, &rc);

    if (g_points.empty()) {
        const wchar_t* waitMsg = L"Очікування параметрів від Lab6...";
        TextOutW(hdc, 14, 16, waitMsg, static_cast<int>(wcslen(waitMsg)));
    }
    else {
        wchar_t buf[160];
        swprintf(buf, 160, L"Згенеровано точок: %zu  |  X:[%ld..%ld]  Y:[%ld..%ld]",
            g_points.size(), g_params[1], g_params[2], g_params[3], g_params[4]);
        TextOutW(hdc, 12, 10, buf, static_cast<int>(wcslen(buf)));

        const wchar_t* colHdr = L"   №        X           Y";
        TextOutW(hdc, 12, 32, colHdr, static_cast<int>(wcslen(colHdr)));

        MoveToEx(hdc, 10, HEADER_HEIGHT - 4, nullptr);
        LineTo(hdc, rc.right - 10, HEADER_HEIGHT - 4);

        int yPos = HEADER_HEIGHT;
        for (size_t i = static_cast<size_t>(g_scrollPos); i < g_points.size(); ++i) {
            if (yPos > rc.bottom) break;
            swprintf(buf, 160, L"%4zu   %8d    %8d", i + 1, g_points[i].x, g_points[i].y);
            TextOutW(hdc, 12, yPos, buf, static_cast<int>(wcslen(buf)));
            yPos += ROW_HEIGHT;
        }
    }

    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);
    EndPaint(hWnd, &ps);
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        if (g_hWndLab6) {
            PostMessageW(g_hWndLab6, WM_COMMAND, CMD_OBJ2_READY, reinterpret_cast<LPARAM>(hWnd));
        }
        break;

    case WM_COPYDATA:
        OnCopyData(hWnd, wParam, lParam);
        return TRUE;

    case WM_SIZE:
        UpdateScrollBar(hWnd);
        break;

    case WM_VSCROLL: {
        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_ALL;
        GetScrollInfo(hWnd, SB_VERT, &si);
        int oldPos = si.nPos;

        switch (LOWORD(wParam)) {
        case SB_LINEUP:        si.nPos -= 1; break;
        case SB_LINEDOWN:      si.nPos += 1; break;
        case SB_PAGEUP:        si.nPos -= static_cast<int>(si.nPage); break;
        case SB_PAGEDOWN:      si.nPos += static_cast<int>(si.nPage); break;
        case SB_THUMBTRACK:
        case SB_THUMBPOSITION: si.nPos = si.nTrackPos; break;
        }
        si.fMask = SIF_POS;
        SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
        GetScrollInfo(hWnd, SB_VERT, &si);
        if (si.nPos != oldPos) {
            g_scrollPos = si.nPos;
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        break;
    }

    case WM_MOUSEWHEEL: {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        SendMessageW(hWnd, WM_VSCROLL, (delta > 0) ? SB_LINEUP : SB_LINEDOWN, 0);
        break;
    }

    case WM_PAINT:
        OnPaint(hWnd);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR lpCmdLine, int nCmdShow) {
    if (lpCmdLine && lpCmdLine[0] != L'\0') {
        unsigned long long val = wcstoull(lpCmdLine, nullptr, 10);
        g_hWndLab6 = reinterpret_cast<HWND>(static_cast<uintptr_t>(val));
    }

    wchar_t szTitle[100] = {};
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, 100);

    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszClassName = CLASS_OBJECT2;
    RegisterClassExW(&wcex);

    // Розташування Object2: нижній лівий кут під Lab6
    HWND hWnd = CreateWindowW(CLASS_OBJECT2, szTitle, WS_OVERLAPPEDWINDOW | WS_VSCROLL,
        30, 315, 500, 420,
        nullptr, nullptr, hInstance, nullptr);
    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}