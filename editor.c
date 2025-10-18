#include <windows.h>
#include <commdlg.h>
#include <stdlib.h>
#include "editor.h"

void Editor_Init(HWND hEdit) {
    HFONT hFont = CreateFont(
        18,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,
        ANSI_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,FIXED_PITCH|FF_MODERN,"Consolas"
    );
    SendMessage(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
}

void Editor_OpenFile(HWND hwnd, HWND hEdit) {
    OPENFILENAME ofn;
    char szFile[260] = {0};
    ZeroMemory(&ofn,sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "Metin Dosyalari\0*.txt\0Tum Dosyalar\0*.*\0";
    ofn.Flags = OFN_FILEMUSTEXIST;

    if(GetOpenFileName(&ofn)) {
        HANDLE hFile = CreateFile(szFile,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
        if(hFile != INVALID_HANDLE_VALUE) {
            DWORD size = GetFileSize(hFile,NULL);
            char *buffer = malloc(size+1);
            DWORD read;
            ReadFile(hFile,buffer,size,&read,NULL);
            buffer[size]='\0';
            SetWindowText(hEdit,buffer);
            free(buffer);
            CloseHandle(hFile);
        }
    }
}

void Editor_SaveFile(HWND hwnd, HWND hEdit) {
    OPENFILENAME ofn;
    char szFile[260] = {0};
    ZeroMemory(&ofn,sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "Metin Dosyalari\0*.txt\0Tum Dosyalar\0*.*\0";
    ofn.Flags = OFN_OVERWRITEPROMPT;

    if(GetSaveFileName(&ofn)) {
        DWORD len = GetWindowTextLength(hEdit);
        char *buffer = malloc(len+1);
        GetWindowText(hEdit,buffer,len+1);
        HANDLE hFile = CreateFile(szFile,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,0,NULL);
        DWORD written;
        WriteFile(hFile,buffer,len,&written,NULL);
        CloseHandle(hFile);
        free(buffer);
    }
}

void Editor_ChangeFont(HWND hwnd, HWND hEdit) {
    CHOOSEFONT cf = {0};
    LOGFONT lf = {0};
    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = hwnd;
    cf.lpLogFont = &lf;
    cf.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT;
    if (ChooseFont(&cf)) {
        HFONT hFont = CreateFontIndirect(&lf);
        SendMessage(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
    }
}