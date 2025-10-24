#define CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include "editor.h"

HWND editText;
HFONT hFont = NULL;

void Editor_Init(HWND hEdit) {
    editText = hEdit;

    hFont = CreateFont(
        18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN,
        "Consolas"
    );

    if (hFont) {
        SendMessage(editText, WM_SETFONT, (WPARAM)hFont, TRUE);
    }

    HWND hParent = GetParent(hEdit);
    if (hParent) {
        HWND hLineNum = GetDlgItem(hParent, ID_LINENUM);
        if (hLineNum) {
            InvalidateRect(hLineNum, NULL, TRUE);
        }
    }
}

void Editor_OpenFile(HWND hwnd, HWND hEdit) {
    OPENFILENAME ofn;
    char fileName[260] = {0};

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = sizeof(fileName);
    ofn.lpstrFilter = "Metin Dosyalari\0*.txt\0Tum Dosyalar\0*.*\0";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileName(&ofn)) {
        HANDLE file = CreateFile(
            fileName,
            GENERIC_READ,
            0,
            NULL,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );

        if (file != INVALID_HANDLE_VALUE) {
            DWORD size = GetFileSize(file, NULL);
            if (size != INVALID_FILE_SIZE) {
                char* buffer = (char*)malloc(size + 1);
                if (buffer) {
                    DWORD read;
                    if (ReadFile(file, buffer, size, &read, NULL)) {
                        buffer[size] = '\0';

                        SetWindowText(hEdit, buffer);

                        HWND hParent = GetParent(hEdit);
                        if (hParent) {
                            HWND hLineNum = GetDlgItem(hParent, ID_LINENUM);
                            if (hLineNum) {
                                InvalidateRect(hLineNum, NULL, TRUE);
                            }
                        }
                    }
                    free(buffer);
                }
            }
            CloseHandle(file);
        } else {
            MessageBox(hwnd, "Dosya acilamadi!", "Hata", MB_OK | MB_ICONERROR);
        }
    }
}

void Editor_SaveFile(HWND hwnd, HWND hEdit) {
    OPENFILENAME ofn;
    char fileName[260] = {0};

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = sizeof(fileName);
    ofn.lpstrFilter = "Metin Dosyalari\0*.txt\0Tum Dosyalar\0*.*\0";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;

    if (GetSaveFileName(&ofn)) {
        if (strstr(fileName, ".") == NULL) {
            strcat(fileName, ".txt");
        }

        DWORD len = GetWindowTextLength(hEdit);
        if (len > 0) {
            char* buffer = (char*)malloc(len + 1);
            if (buffer) {
                GetWindowText(hEdit, buffer, len + 1);

                HANDLE file = CreateFile(
                    fileName,
                    GENERIC_WRITE,
                    0,
                    NULL,
                    CREATE_ALWAYS,
                    FILE_ATTRIBUTE_NORMAL,
                    NULL
                );

                if (file != INVALID_HANDLE_VALUE) {
                    DWORD written;
                    WriteFile(file, buffer, len, &written, NULL);
                    CloseHandle(file);

                    char successMsg[300];
                    wsprintf(successMsg, "Dosya basariyla kaydedildi: %s", fileName);
                    MessageBox(hwnd, successMsg, "Bilgi", MB_OK | MB_ICONINFORMATION);
                } else {
                    MessageBox(hwnd, "Dosya kaydedilemedi!", "Hata", MB_OK | MB_ICONERROR);
                }
                free(buffer);
            }
        } else {
            HANDLE file = CreateFile(
                fileName,
                GENERIC_WRITE,
                0,
                NULL,
                CREATE_ALWAYS,
                FILE_ATTRIBUTE_NORMAL,
                NULL
            );

            if (file != INVALID_HANDLE_VALUE) {
                CloseHandle(file);
                char successMsg[300];
                wsprintf(successMsg, "Bos dosya olusturuldu: %s", fileName);
                MessageBox(hwnd, successMsg, "Bilgi", MB_OK | MB_ICONINFORMATION);
            } else {
                MessageBox(hwnd, "Dosya olusturulamadi!", "Hata", MB_OK | MB_ICONERROR);
            }
        }
    }
}

void Editor_ChangeFont(HWND hwnd, HWND hEdit) {
    CHOOSEFONT cf = {0};
    LOGFONT lf = {0};

    if (hFont) {
        GetObject(hFont, sizeof(LOGFONT), &lf);
    } else {
        strcpy(lf.lfFaceName, "Consolas");
        lf.lfHeight = 18;
        lf.lfWeight = FW_NORMAL;
        lf.lfCharSet = ANSI_CHARSET;
    }

    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = hwnd;
    cf.lpLogFont = &lf;
    cf.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_EFFECTS;
    cf.rgbColors = RGB(0, 0, 0);

    if (ChooseFont(&cf)) {
        HFONT newFont = CreateFontIndirect(&lf);
        if (newFont) {
            SendMessage(hEdit, WM_SETFONT, (WPARAM)newFont, TRUE);

            if (hFont) {
                DeleteObject(hFont);
            }
            hFont = newFont;

            HWND hParent = GetParent(hEdit);
            if (hParent) {
                HWND hLineNum = GetDlgItem(hParent, ID_LINENUM);
                if (hLineNum) {
                    InvalidateRect(hLineNum, NULL, TRUE);
                }
            }
        }
    }
}

void Editor_Cleanup() {
    if (hFont) {
        DeleteObject(hFont);
        hFont = NULL;
    }
}