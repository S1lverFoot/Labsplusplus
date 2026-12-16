#include "framework.h"
#include <commctrl.h>
#include "my_table.h"
#include "my_table.rh"

MyTable::~MyTable() {
    Close();
}

void MyTable::Toggle(HINSTANCE hInst, HWND hParent) {
    if (hDlg) {
        Close();
        return;
    }
    hDlg = CreateDialogParamW(hInst, MAKEINTRESOURCEW(IDD_MY_TABLE),
        hParent, DlgProc, reinterpret_cast<LPARAM>(this));
    if (hDlg) {
        ShowWindow(hDlg, SW_SHOW);
    }
}

void MyTable::Close() {
    if (hDlg) {
        DestroyWindow(hDlg);
        hDlg = nullptr;
    }
}

void MyTable::Add(const wchar_t* name, long x1, long y1, long x2, long y2) {
    RowData r{ name ? name : L"", x1, y1, x2, y2 };
    int idx = static_cast<int>(rows.size());
    rows.push_back(r);
    if (hDlg) {
        InsertRowToListView(idx, r);
    }
}

void MyTable::RemoveRow(int index) {
    if (index < 0 || index >= static_cast<int>(rows.size())) return;
    rows.erase(rows.begin() + index);
    if (hDlg) {
        HWND hList = GetDlgItem(hDlg, IDC_LIST_OBJECTS);
        ListView_DeleteItem(hList, index);
    }
}

void MyTable::Clear() {
    rows.clear();
    if (hDlg) {
        HWND hList = GetDlgItem(hDlg, IDC_LIST_OBJECTS);
        ListView_DeleteAllItems(hList);
    }
}

void MyTable::InitListView(HWND hwndDlg) {
    HWND hList = GetDlgItem(hwndDlg, IDC_LIST_OBJECTS);
    ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const wchar_t* headers[5] = { L"Назва", L"x1", L"y1", L"x2", L"y2" };
    const int widths[5] = { 135, 65, 65, 65, 65 };

    LVCOLUMNW col{};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    for (int i = 0; i < 5; ++i) {
        col.iSubItem = i;
        col.cx = widths[i];
        col.pszText = const_cast<LPWSTR>(headers[i]);
        ListView_InsertColumn(hList, i, &col);
    }
}

void MyTable::InsertRowToListView(int index, const RowData& r) {
    HWND hList = GetDlgItem(hDlg, IDC_LIST_OBJECTS);
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = index;
    item.iSubItem = 0;
    item.pszText = const_cast<LPWSTR>(r.name.c_str());
    ListView_InsertItem(hList, &item);

    wchar_t buf[32];
    swprintf_s(buf, L"%ld", r.x1); ListView_SetItemText(hList, index, 1, buf);
    swprintf_s(buf, L"%ld", r.y1); ListView_SetItemText(hList, index, 2, buf);
    swprintf_s(buf, L"%ld", r.x2); ListView_SetItemText(hList, index, 3, buf);
    swprintf_s(buf, L"%ld", r.y2); ListView_SetItemText(hList, index, 4, buf);
}

void MyTable::RefreshListView() {
    HWND hList = GetDlgItem(hDlg, IDC_LIST_OBJECTS);
    ListView_DeleteAllItems(hList);
    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        InsertRowToListView(i, rows[i]);
    }
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    MyTable* self = reinterpret_cast<MyTable*>(GetWindowLongPtrW(hwndDlg, GWLP_USERDATA));

    switch (message) {
    case WM_INITDIALOG:
        self = reinterpret_cast<MyTable*>(lParam);
        SetWindowLongPtrW(hwndDlg, GWLP_USERDATA, lParam);
        if (self) {
            self->hDlg = hwndDlg;
            self->InitListView(hwndDlg);
            self->RefreshListView();
        }
        return (INT_PTR)TRUE;

    case WM_NOTIFY:
        if (self && ((LPNMHDR)lParam)->idFrom == IDC_LIST_OBJECTS) {
            LPNMHDR hdr = (LPNMHDR)lParam;
            if (hdr->code == LVN_ITEMCHANGED) {
                LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
                if ((pnmv->uChanged & LVIF_STATE) && (pnmv->uNewState & LVIS_SELECTED)) {
                    if (self->onSelectCallback) self->onSelectCallback(pnmv->iItem);
                }
                else if ((pnmv->uChanged & LVIF_STATE) && !(pnmv->uNewState & LVIS_SELECTED)) {
                    int sel = ListView_GetNextItem(hdr->hwndFrom, -1, LVNI_SELECTED);
                    if (sel == -1 && self->onSelectCallback) self->onSelectCallback(-1);
                }
            }
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BTN_DELETE && self) {
            HWND hList = GetDlgItem(hwndDlg, IDC_LIST_OBJECTS);
            int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
            if (sel >= 0 && self->onDeleteCallback) {
                self->onDeleteCallback(sel);
            }
            return (INT_PTR)TRUE;
        }
        if (LOWORD(wParam) == IDC_BTN_CLOSE || LOWORD(wParam) == IDCANCEL) {
            DestroyWindow(hwndDlg);
            return (INT_PTR)TRUE;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(hwndDlg);
        return (INT_PTR)TRUE;

    case WM_DESTROY:
        if (self) {
            self->hDlg = nullptr;
            if (self->onSelectCallback) self->onSelectCallback(-1);
        }
        break;
    }
    return (INT_PTR)FALSE;
}