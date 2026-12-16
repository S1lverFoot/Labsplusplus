#pragma once
#include <windows.h>
#include <vector>
#include <string>
#include <functional>

class MyTable {
public:
    using RowCallback = std::function<void(int)>;

private:
    struct RowData {
        std::wstring name;
        long x1, y1, x2, y2;
    };

    HWND hDlg = nullptr;
    std::vector<RowData> rows;
    RowCallback onSelectCallback;
    RowCallback onDeleteCallback;

    void InitListView(HWND hwndDlg);
    void InsertRowToListView(int index, const RowData& r);
    void RefreshListView();

    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

public:
    MyTable() = default;
    ~MyTable();

    void Toggle(HINSTANCE hInst, HWND hParent);
    void Close();
    bool IsOpen() const { return hDlg != nullptr; }

    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    void RemoveRow(int index);
    void Clear();

    void SetOnSelectCallback(RowCallback cb) { onSelectCallback = std::move(cb); }
    void SetOnDeleteCallback(RowCallback cb) { onDeleteCallback = std::move(cb); }
};