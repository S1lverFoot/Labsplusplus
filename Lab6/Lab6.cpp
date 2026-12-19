#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <cstdint>
#include "Lab6_res.h"
#include "protocol.h"

enum AppState {
    STATE_IDLE = 0,
    STATE_WAIT_OBJ2_START,
    STATE_WAIT_OBJ2_DONE,
    STATE_WAIT_OBJ3_START,
    STATE_WAIT_OBJ3_DONE
};

static HINSTANCE g_hInst = nullptr;
static HWND      g_hWndMain = nullptr;
static HWND      g_hWndObj2 = nullptr;
static HWND      g_hWndObj3 = nullptr;
static AppState  g_state = STATE_IDLE;

// Поточні параметри (за замовчуванням)
static long g_params[5] = { 20, -10, 10, -50, 50 }; // nPoint, xMin, xMax, yMin, yMax
static std::vector<std::wstring> g_log;

static void AddLog(const std::wstring& msg) {
    g_log.push_back(msg);
    if (g_log.size() > 10) g_log.erase(g_log.begin());
    if (g_hWndMain) InvalidateRect(g_hWndMain, nullptr, TRUE);
}

// Формує шлях до сусіднього .exe у тій самій папці, де лежить Lab6.exe
static bool LaunchComponent(const char* exeName, HWND hWndSelf) {
    char selfPath[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, selfPath, MAX_PATH);
    char* lastSlash = strrchr(selfPath, '\\');
    if (lastSlash) *(lastSlash + 1) = '\0';
    else selfPath[0] = '\0';

    char cmdLine[MAX_PATH + 64] = {};
    unsigned long long hwndVal = static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(hWndSelf));
    snprintf(cmdLine, sizeof(cmdLine), "\"%s%s\" %llu", selfPath, exeName, hwndVal);

    UINT res = WinExec(cmdLine, SW_SHOW);
    return res > 31;
}

static LRESULT SendCopyData(HWND hWndDest, HWND hWndSrc, void* lp, DWORD cb) {
    COPYDATASTRUCT cds{};
    cds.dwData = COPYDATA_PARAMS;
    cds.cbData = cb;
    cds.lpData = lp;
    return SendMessageW(hWndDest, WM_COPYDATA, reinterpret_cast<WPARAM>(hWndSrc), reinterpret_cast<LPARAM>(&cds));
}

static void SendParamsToObject2(HWND hWnd) {
    g_state = STATE_WAIT_OBJ2_DONE;
    AddLog(L"Стан 3-4: Надсилання параметрів у Object2 (WM_COPYDATA)...");
    SendCopyData(g_hWndObj2, hWnd, g_params, sizeof(g_params));
}

static void SendRunToObject3(HWND hWnd) {
    g_state = STATE_WAIT_OBJ3_DONE;
    AddLog(L"Стан 7-8: Надсилання команди побудови графіка у Object3...");
    PostMessageW(g_hWndObj3, WM_COMMAND, CMD_OBJ3_RUN, reinterpret_cast<LPARAM>(hWnd));
}

static void StartWorkflow(HWND hWnd) {
    g_log.clear();
    wchar_t buf[160];
    swprintf(buf, 160, L"Параметри: nPoint=%ld, X=[%ld; %ld], Y=[%ld; %ld]",
        g_params[0], g_params[1], g_params[2], g_params[3], g_params[4]);
    AddLog(buf);

    g_hWndObj2 = FindWindowW(CLASS_OBJECT2, nullptr);
    if (g_hWndObj2) {
        AddLog(L"Стан 1: Object2 вже запущено (FindWindow знайшов вікно).");
        SendParamsToObject2(hWnd);
    }
    else {
        g_state = STATE_WAIT_OBJ2_START;
        AddLog(L"Стан 1-2: Запуск Object2.exe через WinExec...");
        if (!LaunchComponent("Object2.exe", hWnd)) {
            g_state = STATE_IDLE;
            AddLog(L"Помилка: не вдалося запустити Object2.exe!");
            MessageBoxW(hWnd, L"Не вдалося запустити Object2.exe.\nПеревірте, чи є файл поруч із Lab6.exe.",
                L"Помилка запуску", MB_OK | MB_ICONERROR);
        }
    }
}

static void ContinueToObject3(HWND hWnd) {
    g_hWndObj3 = FindWindowW(CLASS_OBJECT3, nullptr);
    if (g_hWndObj3) {
        AddLog(L"Стан 5: Object3 вже запущено (FindWindow знайшов вікно).");
        SendRunToObject3(hWnd);
    }
    else {
        g_state = STATE_WAIT_OBJ3_START;
        AddLog(L"Стан 5-6: Запуск Object3.exe через WinExec...");
        if (!LaunchComponent("Object3.exe", hWnd)) {
            g_state = STATE_IDLE;
            AddLog(L"Помилка: не вдалося запустити Object3.exe!");
            MessageBoxW(hWnd, L"Не вдалося запустити Object3.exe.\nПеревірте, чи є файл поруч із Lab6.exe.",
                L"Помилка запуску", MB_OK | MB_ICONERROR);
        }
    }
}

static bool ParseIntField(HWND hDlg, int ctrlId, long& outVal) {
    wchar_t text[64] = {};
    GetDlgItemTextW(hDlg, ctrlId, text, 64);
    wchar_t* endPtr = nullptr;
    long val = wcstol(text, &endPtr, 10);
    if (endPtr == text || *endPtr != L'\0') return false;
    outVal = val;
    return true;
}

static INT_PTR CALLBACK ParamsDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    switch (message) {
    case WM_INITDIALOG: {
        wchar_t buf[32];
        const int ids[5] = { IDC_EDIT_NPOINT, IDC_EDIT_XMIN, IDC_EDIT_XMAX, IDC_EDIT_YMIN, IDC_EDIT_YMAX };
        for (int i = 0; i < 5; ++i) {
            swprintf(buf, 32, L"%ld", g_params[i]);
            SetDlgItemTextW(hDlg, ids[i], buf);
        }
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            long tmp[5] = {};
            if (!ParseIntField(hDlg, IDC_EDIT_NPOINT, tmp[0]) ||
                !ParseIntField(hDlg, IDC_EDIT_XMIN, tmp[1]) ||
                !ParseIntField(hDlg, IDC_EDIT_XMAX, tmp[2]) ||
                !ParseIntField(hDlg, IDC_EDIT_YMIN, tmp[3]) ||
                !ParseIntField(hDlg, IDC_EDIT_YMAX, tmp[4])) {
                MessageBoxW(hDlg, L"Усі поля мають містити коректні цілі числа.", L"Помилка вводу", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            if (tmp[0] < 2 || tmp[0] > 500) {
                MessageBoxW(hDlg, L"Кількість точок nPoint має бути в межах від 2 до 500.", L"Помилка вводу", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            if (tmp[1] > tmp[2] || tmp[3] > tmp[4]) {
                MessageBoxW(hDlg, L"Перевірте діапазони: xMin <= xMax та yMin <= yMax.", L"Помилка вводу", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            for (int i = 0; i < 5; ++i) g_params[i] = tmp[i];
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static INT_PTR CALLBACK AboutDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    if (message == WM_INITDIALOG) return TRUE;
    if (message == WM_COMMAND && (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)) {
        EndDialog(hDlg, LOWORD(wParam));
        return TRUE;
    }
    return FALSE;
}

static void CloseChildPrograms() {
    HWND h2 = FindWindowW(CLASS_OBJECT2, nullptr);
    if (h2) PostMessageW(h2, WM_CLOSE, 0, 0);
    HWND h3 = FindWindowW(CLASS_OBJECT3, nullptr);
    if (h3) PostMessageW(h3, WM_CLOSE, 0, 0);
}

static void OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    HFONT hFont = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));
    SetBkMode(hdc, TRANSPARENT);

    int y = 12;
    const wchar_t* header = L"Оберіть меню «Робота -> Ввести параметри...» для запуску сеансу.";
    TextOutW(hdc, 12, y, header, static_cast<int>(wcslen(header)));
    y += 26;

    for (const auto& line : g_log) {
        TextOutW(hdc, 12, y, line.c_str(), static_cast<int>(line.size()));
        y += 20;
    }

    SelectObject(hdc, hOldFont);
    DeleteObject(hFont);
    EndPaint(hWnd, &ps);
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_COMMAND: {
        WPARAM cmd = LOWORD(wParam);
        switch (cmd) {
        case IDM_RUN:
            if (g_state != STATE_IDLE) {
                MessageBoxW(hWnd, L"Попередній обмін ще триває. Зачекайте завершення.", L"Lab6", MB_OK | MB_ICONINFORMATION);
                break;
            }
            if (DialogBoxW(g_hInst, MAKEINTRESOURCEW(IDD_PARAMS_DLG), hWnd, ParamsDlgProc) == IDOK) {
                StartWorkflow(hWnd);
            }
            break;

        case CMD_OBJ2_READY:
            g_hWndObj2 = reinterpret_cast<HWND>(lParam);
            AddLog(L"Стан 2: Отримано hWnd від Object2.");
            if (g_state == STATE_WAIT_OBJ2_START && g_hWndObj2) {
                SendParamsToObject2(hWnd);
            }
            break;

        case CMD_OBJ2_DONE:
            AddLog(L"Стан 4: Object2 згенерував дані та записав їх у Clipboard.");
            if (g_state == STATE_WAIT_OBJ2_DONE) {
                ContinueToObject3(hWnd);
            }
            break;

        case CMD_OBJ3_READY:
            g_hWndObj3 = reinterpret_cast<HWND>(lParam);
            AddLog(L"Стан 6: Отримано hWnd від Object3.");
            if (g_state == STATE_WAIT_OBJ3_START && g_hWndObj3) {
                SendRunToObject3(hWnd);
            }
            break;

        case CMD_OBJ3_DONE:
            g_state = STATE_IDLE;
            AddLog(L"Стан 0: Object3 побудував графік. Система готова до нового сеансу.");
            SetForegroundWindow(hWnd);
            break;

        case IDM_ABOUT:
            DialogBoxW(g_hInst, MAKEINTRESOURCEW(IDD_ABOUTBOX), hWnd, AboutDlgProc);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
        break;
    }
    case WM_PAINT:
        OnPaint(hWnd);
        break;

    case WM_DESTROY:
        CloseChildPrograms();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ LPWSTR, _In_ int nCmdShow) {
    g_hInst = hInstance;

    wchar_t szTitle[100] = {};
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, 100);

    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB6);
    wcex.lpszClassName = CLASS_LAB6;
    RegisterClassExW(&wcex);

    // Розташування Lab6: верхній лівий кут (не перекриває Object2 і Object3)
    g_hWndMain = CreateWindowW(CLASS_LAB6, szTitle, WS_OVERLAPPEDWINDOW,
        30, 30, 440, 270,
        nullptr, nullptr, hInstance, nullptr);
    if (!g_hWndMain) return FALSE;

    ShowWindow(g_hWndMain, nCmdShow);
    UpdateWindow(g_hWndMain);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
