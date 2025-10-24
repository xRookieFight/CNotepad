#pragma once
#include <windows.h>
#define ID_LINENUM 2000

extern HWND editText;

void Editor_Init(HWND hEdit);
void Editor_OpenFile(HWND hwnd, HWND hEdit);
void Editor_SaveFile(HWND hwnd, HWND hEdit);
void Editor_ChangeFont(HWND hwnd, HWND hEdit);
void Editor_Cleanup();