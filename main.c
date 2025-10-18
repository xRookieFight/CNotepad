#include <windows.h>
#include "editor.h"
#include "resource.h"

#define ID_DOSYA_AC     1
#define ID_DOSYA_KAYDET 2
#define ID_DUZELT_GERI  3
#define ID_DUZELT_KES   4
#define ID_DUZELT_TEMIZLE 5
#define ID_BICIM_FONT   6
#define ID_CIKIS       100

HACCEL hAccel;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND hEdit;
    static BOOL isDialogOpen = FALSE;

    switch (msg) {
        case WM_CREATE: {
            hEdit = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
                ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL,
                0, 0, 0, 0,
                hwnd, (HMENU)1000, ((LPCREATESTRUCT)lParam)->hInstance, NULL
            );
            Editor_Init(hEdit);

            HMENU hMenubar = CreateMenu();
            HMENU hDosya = CreateMenu();
            HMENU hDuzelt = CreateMenu();
            HMENU hBicim = CreateMenu();

            AppendMenu(hDosya, MF_STRING, ID_DOSYA_AC, "Dosya Ac\tCtrl+O");
            AppendMenu(hDosya, MF_STRING, ID_DOSYA_KAYDET, "Kaydet\tCtrl+S");
            AppendMenu(hDosya, MF_SEPARATOR, 0, NULL);
            AppendMenu(hDosya, MF_STRING, ID_CIKIS, "Cikis");
            AppendMenu(hDuzelt, MF_STRING, ID_DUZELT_GERI, "Geri Al\tCtrl+Z");
            AppendMenu(hDuzelt, MF_STRING, ID_DUZELT_KES, "Kes\tCtrl+X");
            AppendMenu(hDuzelt, MF_STRING, ID_DUZELT_TEMIZLE, "Temizle");
            AppendMenu(hBicim, MF_STRING, ID_BICIM_FONT, "Yazi Tipi");
            AppendMenu(hMenubar, MF_POPUP, (UINT_PTR)hDosya, "Dosya");
            AppendMenu(hMenubar, MF_POPUP, (UINT_PTR)hDuzelt, "Duzenle");
            AppendMenu(hMenubar, MF_POPUP, (UINT_PTR)hBicim, "Bicim");

            SetMenu(hwnd, hMenubar);
            break;
        }

        case WM_SIZE:
            MoveWindow(hEdit, 0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
            break;

        case WM_COMMAND: {
            if (isDialogOpen) break;

            switch (LOWORD(wParam)) {
                case ID_DOSYA_AC:
                    isDialogOpen = TRUE;
                    EnableWindow(hwnd, FALSE);
                    Editor_OpenFile(hwnd, hEdit);
                    EnableWindow(hwnd, TRUE);
                    SetActiveWindow(hwnd);
                    isDialogOpen = FALSE;
                    break;

                case ID_DOSYA_KAYDET:
                    isDialogOpen = TRUE;
                    EnableWindow(hwnd, FALSE);
                    Editor_SaveFile(hwnd, hEdit);
                    EnableWindow(hwnd, TRUE);
                    SetActiveWindow(hwnd);
                    isDialogOpen = FALSE;
                    break;

                case ID_DUZELT_GERI:
                    SendMessage(hEdit, EM_UNDO, 0, 0);
                    break;

                case ID_DUZELT_KES:
                    SendMessage(hEdit, WM_CUT, 0, 0);
                    break;

                case ID_DUZELT_TEMIZLE:
                    SetWindowText(hEdit, "");
                    break;

                case ID_BICIM_FONT:
                    Editor_ChangeFont(hwnd, hEdit);
                    break;

                case ID_CIKIS:
                    PostQuitMessage(0);
                    break;
            }
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int ncmd) {
    WNDCLASS wc = {0};
    wc.hInstance = hInst;
    wc.lpszClassName = "CNotepad";
    wc.lpfnWndProc = WndProc;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_IBEAM);
    wc.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_APP_ICON));


    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        "CNotepad", "CNotepad",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL, NULL, hInst, NULL
    );

    ACCEL shortcuts[] = {
        { FCONTROL | FVIRTKEY, 'O', ID_DOSYA_AC },
        { FCONTROL | FVIRTKEY, 'S', ID_DOSYA_KAYDET },
        { FCONTROL | FVIRTKEY, 'Z', ID_DUZELT_GERI },
        { FCONTROL | FVIRTKEY, 'X', ID_DUZELT_KES },
    };

    hAccel = CreateAcceleratorTable(shortcuts, 4);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (!TranslateAccelerator(hwnd, hAccel, &msg)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    DestroyAcceleratorTable(hAccel);
    return 0;
}
