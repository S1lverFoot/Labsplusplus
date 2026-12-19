#pragma once
#include <windows.h>

// Імена класів головних вікон для пошуку через FindWindowW
constexpr const wchar_t* CLASS_LAB6 = L"LAB6_MANAGER_CLASS";
constexpr const wchar_t* CLASS_OBJECT2 = L"OBJECT2_GENERATOR_CLASS";
constexpr const wchar_t* CLASS_OBJECT3 = L"OBJECT3_PLOTTER_CLASS";

// Ідентифікатори службових команд WM_COMMAND (не перетинаються з меню)
constexpr WPARAM CMD_OBJ2_READY = 10001;
constexpr WPARAM CMD_OBJ2_DONE = 10002; 
constexpr WPARAM CMD_OBJ3_READY = 10003; 
constexpr WPARAM CMD_OBJ3_RUN = 10004; 
constexpr WPARAM CMD_OBJ3_DONE = 10005; 

// Ідентифікатор пакета для WM_COPYDATA
constexpr ULONG_PTR COPYDATA_PARAMS = 1;