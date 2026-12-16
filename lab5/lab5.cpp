#include "framework.h"
#include <commctrl.h>
#include <cstdio>
#include <cwchar>
#include "Lab5.h"

#include "my_editor.h"
#include "my_table.h"
#include "toolbar.h"

#include "point_shape.h"
#include "line_shape.h"
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "lineoo_shape.h"
#include "cube_shape.h"

#define MAX_LOADSTRING 100

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

MyToolbar g_toolbar;
MyTable g_table;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
void                LoadObjectsFromFile(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    INITCOMMONCONTROLSEX icex{};
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB5, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow)) {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAcceleratorsW(hInstance, MAKEINTRESOURCEW(IDC_LAB5));
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        if (!TranslateAcceleratorW(msg.hwnd, hAccelTable, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance) {
    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB5));
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB5);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIconW(wcex.hInstance, MAKEINTRESOURCEW(IDI_SMALL));
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
    hInst = hInstance;
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 900, 600, nullptr, nullptr, hInstance, nullptr);
    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return TRUE;
}

static Shape* CreateShapeByName(const wchar_t* name) {
    if (wcscmp(name, L"Точка") == 0)              return new PointShape();
    if (wcscmp(name, L"Лінія") == 0)              return new LineShape();
    if (wcscmp(name, L"Прямокутник") == 0)        return new RectShape();
    if (wcscmp(name, L"Еліпс") == 0)              return new EllipseShape();
    if (wcscmp(name, L"Лінія з кружечками") == 0) return new LineOOShape();
    if (wcscmp(name, L"Куб") == 0)                return new CubeShape();
    return nullptr;
}

void LoadObjectsFromFile(HWND hWnd) {
    FILE* fin = nullptr;
    if (_wfopen_s(&fin, L"objects.txt", L"rt, ccs=UTF-8") != 0 || !fin) {
        MessageBoxW(hWnd, L"Файл objects.txt не знайдено.", L"Завантаження", MB_OK | MB_ICONINFORMATION);
        return;
    }

    MyEditor* ed = MyEditor::getInstance();
    ed->ClearAll(hWnd);
    g_table.Clear();

    wchar_t line[256];
    while (fgetws(line, 256, fin)) {
        wchar_t* ctx = nullptr;
        wchar_t* tokName = wcstok_s(line, L"\t\r\n", &ctx);
        wchar_t* tokX1 = wcstok_s(nullptr, L"\t\r\n", &ctx);
        wchar_t* tokY1 = wcstok_s(nullptr, L"\t\r\n", &ctx);
        wchar_t* tokX2 = wcstok_s(nullptr, L"\t\r\n", &ctx);
        wchar_t* tokY2 = wcstok_s(nullptr, L"\t\r\n", &ctx);

        if (!tokName || !tokX1 || !tokY1 || !tokX2 || !tokY2) continue;

        Shape* s = CreateShapeByName(tokName);
        if (!s) continue;

        long x1 = wcstol(tokX1, nullptr, 10);
        long y1 = wcstol(tokY1, nullptr, 10);
        long x2 = wcstol(tokX2, nullptr, 10);
        long y2 = wcstol(tokY2, nullptr, 10);
        s->Set(x1, y1, x2, y2);

        if (ed->AddLoadedShape(s)) {
            g_table.Add(s->GetName(), s->GetX1(), s->GetY1(), s->GetX2(), s->GetY2());
        }
    }
    fclose(fin);
    InvalidateRect(hWnd, nullptr, TRUE);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    MyEditor* ed = MyEditor::getInstance();

    switch (message) {
    case WM_CREATE:
        g_toolbar.OnCreate(hWnd, hInst);
        // Прив'язка Callback-ів таблиці без залежності my_table від my_editor
        g_table.SetOnSelectCallback([hWnd](int idx) {
            MyEditor::getInstance()->SelectShape(idx, hWnd);
            });
        g_table.SetOnDeleteCallback([hWnd](int idx) {
            if (MyEditor::getInstance()->RemoveShape(idx, hWnd)) {
                g_table.RemoveRow(idx);
            }
            });
        break;

    case WM_SIZE:
        g_toolbar.OnSize(hWnd);
        break;

    case WM_NOTIFY:
        g_toolbar.OnNotify(hWnd, wParam, lParam);
        break;

    case WM_LBUTTONDOWN:
        ed->OnLBdown(hWnd);
        break;

    case WM_MOUSEMOVE:
        ed->OnMouseMove(hWnd);
        break;

    case WM_LBUTTONUP:
        if (ed->OnLBup(hWnd)) {
            const Shape* s = ed->GetLastShape();
            if (s) {
                g_table.Add(s->GetName(), s->GetX1(), s->GetY1(), s->GetX2(), s->GetY2());
            }
        }
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        ed->OnPaint(hWnd, hdc);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_COMMAND: {
        int wmId = LOWORD(wParam);
        switch (wmId) {
        case IDM_POINT:
            ed->Start(new PointShape(), hWnd);
            g_toolbar.PressButton(IDM_POINT);
            break;
        case IDM_LINE:
            ed->Start(new LineShape(), hWnd);
            g_toolbar.PressButton(IDM_LINE);
            break;
        case IDM_RECT:
            ed->Start(new RectShape(), hWnd);
            g_toolbar.PressButton(IDM_RECT);
            break;
        case IDM_ELLIPSE:
            ed->Start(new EllipseShape(), hWnd);
            g_toolbar.PressButton(IDM_ELLIPSE);
            break;
        case IDM_LINEOO:
            ed->Start(new LineOOShape(), hWnd);
            g_toolbar.PressButton(IDM_LINEOO);
            break;
        case IDM_CUBE:
            ed->Start(new CubeShape(), hWnd);
            g_toolbar.PressButton(IDM_CUBE);
            break;
        case IDM_TABLE:
            g_table.Toggle(hInst, hWnd);
            break;
        case IDM_LOAD_FILE:
            LoadObjectsFromFile(hWnd);
            break;
        case IDM_ABOUT:
            DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
        break;
    }

    case WM_DESTROY:
        g_table.Close();
        MyEditor::destroyInstance();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    UNREFERENCED_PARAMETER(lParam);
    switch (message) {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}