#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include "Object3_res.h"
#include "protocol.h"

struct IntPoint {
    int x;
    int y;
};

static HWND g_hWndLab6 = nullptr;
static std::vector<IntPoint> g_points;

static bool GetTextFromClipboard(HWND hWnd, std::string& outText) {
    outText.clear();
    if (!IsClipboardFormatAvailable(CF_TEXT)) return false;

    bool opened = false;
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (OpenClipboard(hWnd)) {
            opened = true;
            break;
        }
        Sleep(15);
    }
    if (!opened) return false;

    HGLOBAL hglb = GetClipboardData(CF_TEXT);
    if (hglb) {
        const char* pData = static_cast<const char*>(GlobalLock(hglb));
        if (pData) {
            outText = pData;
            GlobalUnlock(hglb);
        }
    }
    CloseClipboard();
    return !outText.empty();
}

static void LoadPointsFromClipboard(HWND hWnd) {
    g_points.clear();
    std::string text;
    if (GetTextFromClipboard(hWnd, text)) {
        std::istringstream iss(text);
        std::string line;
        while (std::getline(iss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            int x = 0, y = 0;
            if (sscanf_s(line.c_str(), "%d %d", &x, &y) == 2) {
                g_points.push_back({ x, y });
            }
        }
        // Сортування за зростанням x (як у математиці для y = f(x))
        std::stable_sort(g_points.begin(), g_points.end(),
            [](const IntPoint& a, const IntPoint& b) {
                if (a.x != b.x) return a.x < b.x;
                return a.y < b.y;
            });
    }

    InvalidateRect(hWnd, nullptr, TRUE);

    if (g_hWndLab6) {
        PostMessageW(g_hWndLab6, WM_COMMAND, CMD_OBJ3_DONE, 0);
    }
}

static void DrawArrow(HDC hdc, int x1, int y1, int x2, int y2) {
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
    // Стрілка на кінці (x2, y2)
    double angle = std::atan2(static_cast<double>(y2 - y1), static_cast<double>(x2 - x1));
    const double len = 9.0;
    const double spread = 0.42;
    POINT tri[3];
    tri[0] = { x2, y2 };
    tri[1] = { static_cast<LONG>(std::lround(x2 - len * std::cos(angle - spread))),
               static_cast<LONG>(std::lround(y2 - len * std::sin(angle - spread))) };
    tri[2] = { static_cast<LONG>(std::lround(x2 - len * std::cos(angle + spread))),
               static_cast<LONG>(std::lround(y2 - len * std::sin(angle + spread))) };
    HBRUSH hBr = CreateSolidBrush(RGB(0, 0, 0));
    HBRUSH hOld = static_cast<HBRUSH>(SelectObject(hdc, hBr));
    Polygon(hdc, tri, 3);
    SelectObject(hdc, hOld);
    DeleteObject(hBr);
}

static void OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    RECT rc{};
    GetClientRect(hWnd, &rc);

    HFONT hFont = CreateFontW(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hBold = CreateFontW(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));
    SetBkMode(hdc, TRANSPARENT);

    if (g_points.empty()) {
        const wchar_t* msg = L"Очікування даних у Clipboard від Lab6 / Object2...";
        TextOutW(hdc, 20, 20, msg, static_cast<int>(wcslen(msg)));
        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
        DeleteObject(hBold);
        EndPaint(hWnd, &ps);
        return;
    }

    // Поле побудови графіка з відступами для підписів осей
    const int left = 70;
    const int top = 46;
    const int right = std::max(left + 100, static_cast<int>(rc.right) - 36);
    const int bottom = std::max(top + 100, static_cast<int>(rc.bottom) - 48);

    int minX = g_points.front().x, maxX = g_points.front().x;
    int minY = g_points.front().y, maxY = g_points.front().y;
    for (const auto& pt : g_points) {
        minX = std::min(minX, pt.x);
        maxX = std::max(maxX, pt.x);
        minY = std::min(minY, pt.y);
        maxY = std::max(maxY, pt.y);
    }

    double xLo = minX, xHi = maxX;
    double yLo = minY, yHi = maxY;
    if (xLo == xHi) { xLo -= 1.0; xHi += 1.0; }
    if (yLo == yHi) { yLo -= 1.0; yHi += 1.0; }

    auto mapX = [&](double x) -> int {
        return left + static_cast<int>(std::lround((x - xLo) / (xHi - xLo) * (right - left)));
        };
    auto mapY = [&](double y) -> int {
        return bottom - static_cast<int>(std::lround((y - yLo) / (yHi - yLo) * (bottom - top)));
        };

    // Заголовок
    SelectObject(hdc, hBold);
    wchar_t hdr[160];
    swprintf(hdr, 160, L"Графік y = f(x)  |  Точок: %zu  |  X: [%d; %d],  Y: [%d; %d]",
        g_points.size(), minX, maxX, minY, maxY);
    TextOutW(hdc, left, 12, hdr, static_cast<int>(wcslen(hdr)));
    SelectObject(hdc, hFont);

    // Координатна сітка та підписи значень X, Y
    HPEN hGridPen = CreatePen(PS_DOT, 1, RGB(210, 210, 210));
    HPEN hFramePen = CreatePen(PS_SOLID, 1, RGB(170, 170, 170));
    HPEN hOldPen = static_cast<HPEN>(SelectObject(hdc, hGridPen));

    const int ticksX = 6;
    const int ticksY = 6;
    wchar_t label[32];

    for (int i = 0; i <= ticksX; ++i) {
        double val = xLo + (xHi - xLo) * i / ticksX;
        int sx = mapX(val);
        MoveToEx(hdc, sx, top, nullptr);
        LineTo(hdc, sx, bottom);

        swprintf(label, 32, L"%.1f", val);
        SetTextAlign(hdc, TA_CENTER | TA_TOP);
        TextOutW(hdc, sx, bottom + 8, label, static_cast<int>(wcslen(label)));
    }

    for (int i = 0; i <= ticksY; ++i) {
        double val = yLo + (yHi - yLo) * i / ticksY;
        int sy = mapY(val);
        MoveToEx(hdc, left, sy, nullptr);
        LineTo(hdc, right, sy);

        swprintf(label, 32, L"%.1f", val);
        SetTextAlign(hdc, TA_RIGHT | TA_TOP);
        TextOutW(hdc, left - 8, sy - 8, label, static_cast<int>(wcslen(label)));
    }
    SetTextAlign(hdc, TA_LEFT | TA_TOP);

    // Рамка області графіка
    SelectObject(hdc, hFramePen);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, left, top, right + 1, bottom + 1);

    // Координатні осі (через 0, якщо 0 потрапляє в діапазон, інакше по краю області)
    int axisY = (yLo <= 0.0 && yHi >= 0.0) ? mapY(0.0) : bottom;
    int axisX = (xLo <= 0.0 && xHi >= 0.0) ? mapX(0.0) : left;

    HPEN hAxisPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    SelectObject(hdc, hAxisPen);
    DrawArrow(hdc, left - 6, axisY, right + 18, axisY); // Вісь X
    DrawArrow(hdc, axisX, bottom + 6, axisX, top - 16); // Вісь Y

    // Засічки на осях
    for (int i = 0; i <= ticksX; ++i) {
        int sx = mapX(xLo + (xHi - xLo) * i / ticksX);
        MoveToEx(hdc, sx, axisY - 4, nullptr);
        LineTo(hdc, sx, axisY + 4);
    }
    for (int i = 0; i <= ticksY; ++i) {
        int sy = mapY(yLo + (yHi - yLo) * i / ticksY);
        MoveToEx(hdc, axisX - 4, sy, nullptr);
        LineTo(hdc, axisX + 4, sy);
    }

    SelectObject(hdc, hBold);
    TextOutW(hdc, right + 12, axisY - 22, L"X", 1);
    TextOutW(hdc, axisX + 10, top - 22, L"Y", 1);

    // Ламана лінія графіка y = f(x) у порядку зростання x
    HPEN hGraphPen = CreatePen(PS_SOLID, 2, RGB(0, 95, 210));
    SelectObject(hdc, hGraphPen);
    MoveToEx(hdc, mapX(g_points[0].x), mapY(g_points[0].y), nullptr);
    for (size_t i = 1; i < g_points.size(); ++i) {
        LineTo(hdc, mapX(g_points[i].x), mapY(g_points[i].y));
    }

    // Маркери точок
    HPEN hPtPen = CreatePen(PS_SOLID, 1, RGB(180, 20, 20));
    HBRUSH hPtBrush = CreateSolidBrush(RGB(230, 50, 50));
    SelectObject(hdc, hPtPen);
    HBRUSH hOldBrush = static_cast<HBRUSH>(SelectObject(hdc, hPtBrush));
    for (const auto& pt : g_points) {
        int sx = mapX(pt.x);
        int sy = mapY(pt.y);
        Ellipse(hdc, sx - 3, sy - 3, sx + 4, sy + 4);
    }

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldFont);
    DeleteObject(hPtBrush);
    DeleteObject(hPtPen);
    DeleteObject(hGraphPen);
    DeleteObject(hAxisPen);
    DeleteObject(hFramePen);
    DeleteObject(hGridPen);
    DeleteObject(hFont);
    DeleteObject(hBold);

    EndPaint(hWnd, &ps);
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        if (g_hWndLab6) {
            PostMessageW(g_hWndLab6, WM_COMMAND, CMD_OBJ3_READY, reinterpret_cast<LPARAM>(hWnd));
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == CMD_OBJ3_RUN) {
            g_hWndLab6 = reinterpret_cast<HWND>(lParam);
            LoadPointsFromClipboard(hWnd);
        }
        break;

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
    wcex.lpszClassName = CLASS_OBJECT3;
    RegisterClassExW(&wcex);

    // Розташування Object3: праворуч від Lab6 та Object2
    HWND hWnd = CreateWindowW(CLASS_OBJECT3, szTitle, WS_OVERLAPPEDWINDOW,
        490, 30, 740, 705,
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