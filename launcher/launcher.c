/* Homeland.exe: asks the language, then starts HomelandGame.exe, the game, from the same folder.

   Homeland.exe [arguments...]   (the arguments go to the game; with arguments nothing is asked)

   The choice is written to Homeland.ini next to this program ([Homeland] Language = it or en, Difficulty =
   0 easy, 1 normal, 2 hard, read by the game's Settings.cpp). [Launcher] Ask=0 ("don't ask again") starts the game at once; holding Shift while
   starting shows the choice again. Nothing goes outside the game folder or to the registry. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include "resource.h"

static WCHAR g_dir[MAX_PATH], g_ini[MAX_PATH];

/* The window's texts in the language chosen in it. */
static void set_texts(HWND d, BOOL it)
{
    static const struct { int id; const WCHAR *it, *en; } texts[] = {
        { IDC_LANG_GROUP, L"Lingua", L"Language" },
        { IDC_DIFF_GROUP, L"Difficoltà", L"Difficulty" },
        { IDC_DONT_ASK, L"Non chiedere più (tieni premuto Maiusc all'avvio per vedere di nuovo questa finestra)",
          L"Don't ask again (hold Shift while starting to see this window again)" },
        { IDOK, L"Gioca", L"Play" },
        { IDCANCEL, L"Esci", L"Quit" },
    };
    for (int i = 0; i < ARRAYSIZE(texts); i++) SetDlgItemTextW(d, texts[i].id, it ? texts[i].it : texts[i].en);

    /* the difficulties, the choice kept */
    static const WCHAR *levels[][2] = {
        { L"Facile: i nemici colpiscono meno forte", L"Easy: enemies hit softer" },
        { L"Normale: come il gioco originale", L"Normal: as the original game" },
        { L"Difficile: i nemici colpiscono più forte e resistono di più", L"Hard: enemies hit harder and last longer" },
    };
    HWND combo = GetDlgItem(d, IDC_DIFFICULTY);
    LRESULT sel = SendMessageW(combo, CB_GETCURSEL, 0, 0);
    if (sel == CB_ERR) sel = GetPrivateProfileIntW(L"Homeland", L"Difficulty", 1, g_ini);
    if (sel < 0 || sel > 2) sel = 1;
    SendMessageW(combo, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < ARRAYSIZE(levels); i++) SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)levels[i][it ? 0 : 1]);
    SendMessageW(combo, CB_SETCURSEL, (WPARAM)sel, 0);
}

static INT_PTR CALLBACK choice_proc(HWND d, UINT msg, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (msg) {
    case WM_INITDIALOG: {
        WCHAR v[32];
        GetPrivateProfileStringW(L"Homeland", L"Language", L"auto", v, ARRAYSIZE(v), g_ini);
        BOOL it = !lstrcmpiW(v, L"it") ||
                  (lstrcmpiW(v, L"en") && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_ITALIAN);
        CheckRadioButton(d, IDC_ITALIAN, IDC_ENGLISH, it ? IDC_ITALIAN : IDC_ENGLISH);
        set_texts(d, it);
        HICON icon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(IDI_GAME));
        if (icon) {
            SendMessageW(d, WM_SETICON, ICON_BIG, (LPARAM)icon);
            SendMessageW(d, WM_SETICON, ICON_SMALL, (LPARAM)icon);
        }
        SetForegroundWindow(d);
        return TRUE;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_ITALIAN:
        case IDC_ENGLISH:
            set_texts(d, IsDlgButtonChecked(d, IDC_ITALIAN) == BST_CHECKED);
            return TRUE;
        case IDOK:
            WritePrivateProfileStringW(L"Homeland", L"Language",
                                       IsDlgButtonChecked(d, IDC_ITALIAN) == BST_CHECKED ? L"it" : L"en", g_ini);
            {
                WCHAR v[4];
                wsprintfW(v, L"%d", (int)SendDlgItemMessageW(d, IDC_DIFFICULTY, CB_GETCURSEL, 0, 0));
                WritePrivateProfileStringW(L"Homeland", L"Difficulty", v, g_ini);
            }
            WritePrivateProfileStringW(L"Launcher", L"Ask",
                                       IsDlgButtonChecked(d, IDC_DONT_ASK) == BST_CHECKED ? L"0" : L"1", g_ini);
            EndDialog(d, IDOK);
            return TRUE;
        case IDCANCEL:
            EndDialog(d, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR cmd, int show)
{
    (void)prev; (void)cmd;
    GetModuleFileNameW(NULL, g_dir, MAX_PATH);
    *wcsrchr(g_dir, L'\\') = 0;
    wsprintfW(g_ini, L"%s\\Homeland.ini", g_dir);

    int argc;
    LPWSTR *argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    BOOL ask = GetPrivateProfileIntW(L"Launcher", L"Ask", 1, g_ini) || GetKeyState(VK_SHIFT) < 0;
    if (argc <= 1 && ask && DialogBoxW(inst, MAKEINTRESOURCEW(IDD_CHOICE), NULL, choice_proc) != IDOK) return 0;

    WCHAR exe[MAX_PATH];
    wsprintfW(exe, L"%s\\HomelandGame.exe", g_dir);
    static WCHAR line[8192];
    int len = wsprintfW(line, L"\"%s\"", exe);
    for (int i = 1; argv && i < argc; i++)
        if (len + lstrlenW(argv[i]) + 4 < (int)ARRAYSIZE(line)) len += wsprintfW(line + len, L" \"%s\"", argv[i]);

    STARTUPINFOW si = { sizeof si };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = (WORD)show;
    PROCESS_INFORMATION pi;
    if (!CreateProcessW(exe, line, NULL, NULL, FALSE, 0, NULL, g_dir, &si, &pi)) {
        WCHAR msg[MAX_PATH + 64];
        wsprintfW(msg, L"Cannot start %s (error %lu).", exe, GetLastError());
        MessageBoxW(NULL, msg, L"Homeland", MB_ICONERROR);
        return 1;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 0;
}
