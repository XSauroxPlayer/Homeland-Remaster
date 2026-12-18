/* Homeland Remaster.exe: asks the language, then starts HomelandRemasterGame.exe, the game, from the same folder.

   "Homeland Remaster.exe" [arguments...]   (the arguments go to the game; with arguments nothing is asked)

   The choice is written to Homeland.ini next to this program ([Homeland] Language = it or en, Difficulty =
   0 easy, 1 normal, 2 hard; ScreenWidth, ScreenHeight, ScreenScale and HDCharacters, as the game's Options write
   them: see src/Screen.cpp, whose rules for the screen sizes are repeated here). [Launcher] Ask=0 ("don't ask again") starts the game at once; holding Shift while
   starting shows the choice again. Nothing goes outside the game folder or to the registry. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include "resource.h"

static WCHAR g_dir[MAX_PATH], g_ini[MAX_PATH];

/* ---- screen: the same choices as the game's Options (src/Screen.cpp) ---- */

static SIZE g_res[32];   /* resolutions offered, smallest first */
static int g_nres;

static SIZE monitor_size(void)
{
    MONITORINFO mi = { sizeof mi };
    POINT pt = { 0, 0 };
    GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi);
    SIZE sz = { mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top };
    return sz;
}

/* The logical screen the game draws at for a resolution and scale; FALSE when the game would refuse it. */
static BOOL mode_size(int width, int height, int scale, int *w, int *h)
{
    if (scale < 1) return FALSE;
    *w = (width / scale) & ~1;
    *h = (height / scale) & ~1;
    SIZE mon = monitor_size();
    return *w >= 640 && *h >= 480 && *w <= 2048 && *h <= 1536 && *w <= mon.cx && *h <= mon.cy;
}

static int largest_scale(int width, int height)
{
    int w, h;
    for (int s = width / 640; s >= 1; s--)
        if (mode_size(width, height, s, &w, &h)) return s;
    return 0;
}

static void add_resolution(int cx, int cy)
{
    if (g_nres == ARRAYSIZE(g_res) || !largest_scale(cx, cy)) return;
    int i = 0;
    while (i < g_nres && (g_res[i].cx < cx || (g_res[i].cx == cx && g_res[i].cy < cy))) i++;
    if (i < g_nres && g_res[i].cx == cx && g_res[i].cy == cy) return;
    MoveMemory(g_res + i + 1, g_res + i, (g_nres - i) * sizeof *g_res);
    g_res[i].cx = cx;
    g_res[i].cy = cy;
    g_nres++;
}

/* The scale list for the chosen resolution, keeping the scale if it still fits, else the largest that does. */
static void fill_scales(HWND d, int scale)
{
    HWND combo = GetDlgItem(d, IDC_SCALE);
    LRESULT r = SendDlgItemMessageW(d, IDC_RESOLUTION, CB_GETCURSEL, 0, 0);
    if (r < 0 || r >= g_nres) return;
    SIZE res = g_res[r];
    int w, h;
    if (!mode_size(res.cx, res.cy, scale, &w, &h)) scale = largest_scale(res.cx, res.cy);
    SendMessageW(combo, CB_RESETCONTENT, 0, 0);
    for (int s = 1; s <= res.cx / 640; s++) {
        if (!mode_size(res.cx, res.cy, s, &w, &h)) continue;
        WCHAR item[48];
        wsprintfW(item, L"%dx  (%d x %d)", s, w, h);
        LRESULT i = SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)item);
        SendMessageW(combo, CB_SETITEMDATA, (WPARAM)i, s);
        if (s == scale) SendMessageW(combo, CB_SETCURSEL, (WPARAM)i, 0);
    }
}

static int chosen_scale(HWND d)
{
    LRESULT i = SendDlgItemMessageW(d, IDC_SCALE, CB_GETCURSEL, 0, 0);
    return i < 0 ? 1 : (int)SendDlgItemMessageW(d, IDC_SCALE, CB_GETITEMDATA, (WPARAM)i, 0);
}

/* HD pictures are drawn only at scale 2x or more. */
static void update_hd(HWND d)
{
    EnableWindow(GetDlgItem(d, IDC_HD), chosen_scale(d) >= 2);
}

/* The lists, set to the mode in Homeland.ini; without one, the game's own default: the monitor's resolution at
   the largest scale that fits. */
static void init_screen(HWND d)
{
    static const SIZE common[] = {
        { 640, 480 }, { 800, 600 }, { 1024, 768 }, { 1280, 720 }, { 1280, 800 },
        { 1280, 1024 }, { 1366, 768 }, { 1440, 900 }, { 1600, 900 }, { 1680, 1050 },
        { 1920, 1080 }, { 1920, 1200 }, { 2560, 1080 }, { 2560, 1440 }, { 2560, 1600 },
        { 3440, 1440 }, { 3840, 1600 }, { 3840, 2160 },
    };
    SIZE mon = monitor_size();
    for (int i = 0; i < ARRAYSIZE(common); i++) add_resolution(common[i].cx, common[i].cy);
    add_resolution(mon.cx, mon.cy);

    int width = GetPrivateProfileIntW(L"Homeland", L"ScreenWidth", 0, g_ini);
    int height = GetPrivateProfileIntW(L"Homeland", L"ScreenHeight", 0, g_ini);
    int scale = GetPrivateProfileIntW(L"Homeland", L"ScreenScale", 0, g_ini);
    int w, h;
    if (!mode_size(width, height, scale, &w, &h)) scale = largest_scale(width, height);
    if (!scale) {
        width = mon.cx;
        height = mon.cy;
        scale = largest_scale(width, height);
    }
    add_resolution(width, height);   /* the one in use, also if it is not a common size */

    HWND combo = GetDlgItem(d, IDC_RESOLUTION);
    for (int i = 0; i < g_nres; i++) {
        WCHAR item[32];
        wsprintfW(item, L"%d x %d", g_res[i].cx, g_res[i].cy);
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)item);
        if (g_res[i].cx == width && g_res[i].cy == height) SendMessageW(combo, CB_SETCURSEL, (WPARAM)i, 0);
    }
    fill_scales(d, scale);
    CheckDlgButton(d, IDC_HD, GetPrivateProfileIntW(L"Homeland", L"HDCharacters", 1, g_ini) ? BST_CHECKED : BST_UNCHECKED);
    update_hd(d);
}

static void write_int(const WCHAR *key, int value)
{
    WCHAR v[16];
    wsprintfW(v, L"%d", value);
    WritePrivateProfileStringW(L"Homeland", key, v, g_ini);
}

/* The window's texts in the language chosen in it. */
static void set_texts(HWND d, BOOL it)
{
    static const struct { int id; const WCHAR *it, *en; } texts[] = {
        { IDC_LANG_GROUP, L"Lingua", L"Language" },
        { IDC_DIFF_GROUP, L"Difficoltà", L"Difficulty" },
        { IDC_SCREEN_GROUP, L"Schermo (si cambia anche nelle opzioni del gioco)",
          L"Screen (also in the game's options)" },
        { IDC_RES_LABEL, L"Risoluzione", L"Resolution" },
        { IDC_SCALE_LABEL, L"Scala", L"Scale" },
        { IDC_HD, L"Grafica HD (con scala 2x o più)", L"HD graphics (at scale 2x or more)" },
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
        init_screen(d);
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
        case IDC_RESOLUTION:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                fill_scales(d, chosen_scale(d));
                update_hd(d);
            }
            return TRUE;
        case IDC_SCALE:
            if (HIWORD(wp) == CBN_SELCHANGE) update_hd(d);
            return TRUE;
        case IDOK:
            WritePrivateProfileStringW(L"Homeland", L"Language",
                                       IsDlgButtonChecked(d, IDC_ITALIAN) == BST_CHECKED ? L"it" : L"en", g_ini);
            write_int(L"Difficulty", (int)SendDlgItemMessageW(d, IDC_DIFFICULTY, CB_GETCURSEL, 0, 0));
            {
                LRESULT r = SendDlgItemMessageW(d, IDC_RESOLUTION, CB_GETCURSEL, 0, 0);
                if (r >= 0 && r < g_nres) {
                    write_int(L"ScreenWidth", g_res[r].cx);
                    write_int(L"ScreenHeight", g_res[r].cy);
                    write_int(L"ScreenScale", chosen_scale(d));
                }
                write_int(L"HDCharacters", IsDlgButtonChecked(d, IDC_HD) == BST_CHECKED);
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
    wsprintfW(exe, L"%s\\HomelandRemasterGame.exe", g_dir);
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
