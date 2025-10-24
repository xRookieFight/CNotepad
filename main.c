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

#define ID_EDIT 1000
#define ID_LINENUM 2000

HACCEL hAccel;
HWND hLineNumber;
HWND hEdit;
int lineNumberWidth = 50;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static BOOL isDialogOpen = FALSE;

    switch (msg) {
        case WM_CREATE: {
            hLineNumber = CreateWindowEx(
                0, "STATIC", NULL,
                WS_CHILD | WS_VISIBLE,
                0, 0, lineNumberWidth, 0,
                hwnd, (HMENU)ID_LINENUM, ((LPCREATESTRUCT)lParam)->hInstance, NULL
            );

            hEdit = CreateWindowEx(
                WS_EX_CLIENTEDGE, "EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
                ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL,
                lineNumberWidth, 0, 0, 0,
                hwnd, (HMENU)ID_EDIT, ((LPCREATESTRUCT)lParam)->hInstance, NULL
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

        case WM_SIZE: {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);

            MoveWindow(hLineNumber, 0, 0, lineNumberWidth, height, TRUE);
            MoveWindow(hEdit, lineNumberWidth, 0, width - lineNumberWidth, height, TRUE);
            InvalidateRect(hLineNumber, NULL, TRUE);
            break;
        }

        case WM_COMMAND: {
            if (isDialogOpen) break;

            switch (LOWORD(wParam)) {
                case ID_EDIT:
                    if (HIWORD(wParam) == EN_CHANGE) {
                        InvalidateRect(hLineNumber, NULL, TRUE);
                    }
                    break;

                case ID_DOSYA_AC:
                    isDialogOpen = TRUE;
                    EnableWindow(hwnd, FALSE);
                    Editor_OpenFile(hwnd, hEdit);
                    EnableWindow(hwnd, TRUE);
                    SetActiveWindow(hwnd);
                    isDialogOpen = FALSE;
                    InvalidateRect(hLineNumber, NULL, TRUE);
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
                    InvalidateRect(hLineNumber, NULL, TRUE);
                    break;

                case ID_DUZELT_KES:
                    SendMessage(hEdit, WM_CUT, 0, 0);
                    InvalidateRect(hLineNumber, NULL, TRUE);
                    break;

                case ID_DUZELT_TEMIZLE:
                    SetWindowText(hEdit, "");
                    InvalidateRect(hLineNumber, NULL, TRUE);
                    break;

                case ID_BICIM_FONT:
                    Editor_ChangeFont(hwnd, hEdit);
                    InvalidateRect(hLineNumber, NULL, TRUE);
                    break;

                case ID_CIKIS:
                    PostQuitMessage(0);
                    break;
            }
            break;
        }

        case WM_VSCROLL:
            DefWindowProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hLineNumber, NULL, TRUE);
            break;

        case WM_MOUSEWHEEL:
            DefWindowProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hLineNumber, NULL, TRUE);
            break;

        case WM_KEYDOWN:
            DefWindowProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hLineNumber, NULL, TRUE);
            break;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hLineNumber, &ps);

            HBRUSH bg = CreateSolidBrush(RGB(240,240,240));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);

            HFONT hEditFont = (HFONT)SendMessage(hEdit, WM_GETFONT, 0, 0);
            HFONT oldFont = (HFONT)SelectObject(hdc, hEditFont);

            TEXTMETRIC tm;
            GetTextMetrics(hdc, &tm);
            int lineHeight = tm.tmHeight + tm.tmExternalLeading;

            int firstVisible = (int)SendMessage(hEdit, EM_GETFIRSTVISIBLELINE, 0, 0);

            int totalLines = (int)SendMessage(hEdit, EM_GETLINECOUNT, 0, 0);

            RECT editRect;
            GetClientRect(hEdit, &editRect); // TODO: seçerek silince clientRect'leri silmesi gerek.

            int visibleLines = editRect.bottom / lineHeight + 1;

            for (int i = 0; i < visibleLines; i++) {
                int lineIndex = firstVisible + i;
                if (lineIndex >= totalLines) break;

                int y = i * lineHeight;

                char str[16];
                wsprintf(str, "%d", lineIndex + 1);

                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(100, 100, 100));

                RECT textRect = {2, y, lineNumberWidth - 2, y + lineHeight};
                DrawText(hdc, str, -1, &textRect, DT_RIGHT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            }

            HPEN pen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
            HPEN oldPen = (HPEN)SelectObject(hdc, pen);
            MoveToEx(hdc, lineNumberWidth - 1, 0, NULL);
            LineTo(hdc, lineNumberWidth - 1, editRect.bottom);
            SelectObject(hdc, oldPen);
            DeleteObject(pen);

            SelectObject(hdc, oldFont);
            EndPaint(hLineNumber, &ps);
            return 0;
        }

        case WM_DESTROY:
            Editor_Cleanup();
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    return 0;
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