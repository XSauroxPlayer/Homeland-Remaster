"""Launch the game, start a new game, close the opening talk, run actions, kill the game.

    python -I tools/playtest.py [--exe run/HomelandD.exe] [--screen 960x540]
                                [--dump PREFIX] [--gap 5] [--quickload | --setup]
                                [--ini FILE] [--visible] [action ...]

The game runs on a desktop of its own that is never shown (CreateDesktop, as the
ports' deskrun does): it does not cover the screen, take the keyboard or clip the
mouse, so the user can keep working. It is silent (HOMELAND_MUTE=1: no sound card)
and has its own settings (HOMELAND_INI): run/playtest.ini, made anew each run
unless --ini names a file to keep. --visible runs it on the user's desktop instead.
The game is in a job object: it ends with this script.

--quickload starts from the setup screen's QuickLoad (run/quicksave) instead of a new game;
--setup runs the actions on the setup screen itself (IDC_VIEWINTRO 157, IDC_EXIT 159).

Run it WITHOUT the debugger (a Debug build under dbgrun is so slow it looks hung).
--dump sets HOMELAND_FRAMEDUMP: SoftDraw saves the shown frame once a second as
PREFIX_NNN.bmp (NNN = seconds since start). Each action is logged with its time,
so the frame to look at is the one a few seconds after the action's timestamp.

Actions, `--gap` seconds apart (control ids from src/resource.h):
    key:<char|vk>   WM_KEYDOWN/UP posted to the game thread's focus window (the main
                    frame when no dialog is up), as a real key press would go.
                    In-game keys: Q equipment, S status, K skills, C items/spells
                    in the right panel (toggles), I or ESC (key:27) options;
                    the same key closes the overlay.
    ok / cancel     BN_CLICKED on every visible IDC_OK (160) / IDC_CANCEL (161).
    <id>            BN_CLICKED on the first visible control with that id
                    (Options: IDC_SAVE 1121, IDC_LOAD 1122).
    x,y             mouse click posted to the smallest window under that screen point.
                    Clicks on the right HUD panel buttons do nothing: use keys.
    wait:<s>        extra pause.
    walk:<d>:<s>    hold numpad key <d> (1-9 but 5) for <s> seconds: the party walks.
    wheel:x,y,n     mouse wheel, n notches (up > 0) at screen point x,y.
    drag:x1,y1,x2,y2  left button down at x1,y1, moved to x2,y2 and up there, all posted to
                    the window under x1,y1 (the editor drags parts out of its list).
    shot:<file>     PrintWindow capture of the main window (child windows included).
    shotall:<file>  the same, with the game's other top-level windows (the editor's
                    Controls, its dialogs) pasted over it where they are.
    windows         log every visible game window with id, class and rect.

New game: BN_CLICKED to IDC_NEWGAME 155, IDC_PLUS_STR 163 x10, IDC_OK 160.
Opening talk: WM_COMMAND IDC_TRADE (1121) gives "Not a Store", whose OK closes both.
"""
import argparse, ctypes, os, sys, time
from ctypes import wintypes
from pathlib import Path

u = ctypes.windll.user32
k32 = ctypes.WinDLL("kernel32", use_last_error=True)
WNDENUM = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
WM_COMMAND, WM_KEYDOWN, WM_KEYUP = 0x0111, 0x0100, 0x0101
WM_MOUSEMOVE, WM_LBUTTONDOWN, WM_LBUTTONUP = 0x0200, 0x0201, 0x0202
IDC_NEWGAME, IDC_OK, IDC_CANCEL, IDC_PLUS_STR, IDC_TRADE = 155, 160, 161, 163, 1121
IDC_QUICKLOAD = 172
REPO = Path(__file__).resolve().parent.parent
t0 = time.time()


def log(msg):
    print(f"{time.time() - t0:6.2f} {msg}", flush=True)


def windows(pid, hidden=False):
    out = []
    def child(h, _):
        out.append(h); return True
    def top(h, _):
        p = wintypes.DWORD(); u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid:
            out.append(h); u.EnumChildWindows(h, WNDENUM(child), 0)
        return True
    u.EnumWindows(WNDENUM(top), 0)
    return [h for h in dict.fromkeys(out) if hidden or u.IsWindowVisible(h)]


def cls(h):
    b = ctypes.create_unicode_buffer(64); u.GetClassNameW(h, b, 64); return b.value


def rect(h):
    r = wintypes.RECT(); u.GetWindowRect(h, ctypes.byref(r)); return r


def with_id(pid, cid):
    return [h for h in windows(pid) if u.GetDlgCtrlID(h) == cid]


def click(h):
    u.PostMessageW(u.GetParent(h), WM_COMMAND, u.GetDlgCtrlID(h), h)  # BN_CLICKED = 0


class STARTUPINFO(ctypes.Structure):
    _fields_ = [("cb", wintypes.DWORD), ("lpReserved", wintypes.LPWSTR), ("lpDesktop", wintypes.LPWSTR),
                ("lpTitle", wintypes.LPWSTR), ("dwX", wintypes.DWORD), ("dwY", wintypes.DWORD),
                ("dwXSize", wintypes.DWORD), ("dwYSize", wintypes.DWORD), ("dwXCountChars", wintypes.DWORD),
                ("dwYCountChars", wintypes.DWORD), ("dwFillAttribute", wintypes.DWORD),
                ("dwFlags", wintypes.DWORD), ("wShowWindow", wintypes.WORD), ("cbReserved2", wintypes.WORD),
                ("lpReserved2", ctypes.c_void_p), ("hStdInput", wintypes.HANDLE),
                ("hStdOutput", wintypes.HANDLE), ("hStdError", wintypes.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", wintypes.HANDLE), ("hThread", wintypes.HANDLE),
                ("dwProcessId", wintypes.DWORD), ("dwThreadId", wintypes.DWORD)]


class JOBOBJECT_EXTENDED_LIMIT_INFORMATION(ctypes.Structure):
    _fields_ = [("PerProcessUserTimeLimit", ctypes.c_int64), ("PerJobUserTimeLimit", ctypes.c_int64),
                ("LimitFlags", wintypes.DWORD), ("MinimumWorkingSetSize", ctypes.c_size_t),
                ("MaximumWorkingSetSize", ctypes.c_size_t), ("ActiveProcessLimit", wintypes.DWORD),
                ("Affinity", ctypes.c_size_t), ("PriorityClass", wintypes.DWORD),
                ("SchedulingClass", wintypes.DWORD), ("IoInfo", ctypes.c_uint64 * 6),
                ("ProcessMemoryLimit", ctypes.c_size_t), ("JobMemoryLimit", ctypes.c_size_t),
                ("PeakProcessMemoryUsed", ctypes.c_size_t), ("PeakJobMemoryUsed", ctypes.c_size_t)]


k32.CreateJobObjectW.restype = k32.OpenProcess.restype = wintypes.HANDLE
u.CreateDesktopW.restype = wintypes.HANDLE
u.CreateDesktopW.argtypes = [wintypes.LPCWSTR, wintypes.LPCWSTR, ctypes.c_void_p, wintypes.DWORD,
                             wintypes.DWORD, ctypes.c_void_p]
u.SetThreadDesktop.argtypes = [wintypes.HANDLE]
u.GetAncestor.argtypes = [wintypes.HWND, wintypes.UINT]
u.GetAncestor.restype = wintypes.HWND
k32.WaitForSingleObject.argtypes = k32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.DWORD]
k32.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
k32.ResumeThread.argtypes = [wintypes.HANDLE]
k32.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]


class Game:
    """The game started with CreateProcess, on a hidden desktop unless visible, in a
    job that ends it when this script ends."""

    def __init__(self, exe, visible):
        si = STARTUPINFO(cb=ctypes.sizeof(STARTUPINFO))
        if not visible:
            name = f"homeland_test_{os.getpid()}"
            self.desk = u.CreateDesktopW(name, None, None, 0, 0x10000000, None)  # GENERIC_ALL
            if not self.desk:
                raise OSError(f"CreateDesktop failed: {ctypes.get_last_error()}")
            # this thread has no windows: it moves to the test desktop, where
            # EnumWindows, FindWindow and PrintWindow then see the game
            if not u.SetThreadDesktop(self.desk):
                raise OSError("SetThreadDesktop failed")
            si.lpDesktop = "WinSta0\\" + name
        self.job = k32.CreateJobObjectW(None, None)
        lim = JOBOBJECT_EXTENDED_LIMIT_INFORMATION(LimitFlags=0x2000)  # KILL_ON_JOB_CLOSE
        k32.SetInformationJobObject(self.job, 9, ctypes.byref(lim), ctypes.sizeof(lim))
        pi = PROCESS_INFORMATION()
        cmd = ctypes.create_unicode_buffer(f'"{exe}"')
        if not k32.CreateProcessW(None, cmd, None, None, False, 4, None, str(exe.parent),  # CREATE_SUSPENDED
                                  ctypes.byref(si), ctypes.byref(pi)):
            raise OSError(f"CreateProcess failed: {ctypes.get_last_error()}")
        k32.AssignProcessToJobObject(self.job, pi.hProcess)
        k32.ResumeThread(pi.hThread)
        self.proc, self.pid, self.returncode = pi.hProcess, pi.dwProcessId, None

    def poll(self):
        if k32.WaitForSingleObject(self.proc, 0) == 0:
            code = wintypes.DWORD()
            k32.GetExitCodeProcess(self.proc, ctypes.byref(code))
            self.returncode = code.value
        return self.returncode

    def kill(self):
        k32.TerminateProcess(self.proc, 1)
        k32.WaitForSingleObject(self.proc, 5000)


def print_window(h, path):
    from PIL import Image
    r = rect(h); w, ht = r.right - r.left, r.bottom - r.top
    g = ctypes.windll.gdi32
    g.CreateCompatibleDC.restype = g.CreateDIBSection.restype = g.SelectObject.restype = wintypes.HANDLE
    g.SelectObject.argtypes = [wintypes.HANDLE] * 2
    g.CreateDIBSection.argtypes = [wintypes.HANDLE, ctypes.c_void_p, wintypes.UINT,
                                   ctypes.POINTER(ctypes.c_void_p), wintypes.HANDLE, wintypes.DWORD]
    g.DeleteObject.argtypes = g.DeleteDC.argtypes = [wintypes.HANDLE]
    u.PrintWindow.argtypes = [wintypes.HWND, wintypes.HANDLE, wintypes.UINT]
    dc = g.CreateCompatibleDC(None)
    bi = (ctypes.c_int32 * 10)(40, w, -ht, 1 | (32 << 16), 0, 0, 0, 0, 0, 0)
    bits = ctypes.c_void_p()
    bmp = g.CreateDIBSection(dc, bi, 0, ctypes.byref(bits), None, 0)
    old = g.SelectObject(dc, bmp)
    ok = u.PrintWindow(h, dc, 2)  # PW_RENDERFULLCONTENT
    if ok:
        Image.frombuffer("RGB", (w, ht), ctypes.string_at(bits, w * ht * 4), "raw", "BGRX", 0, 1).save(path)
    g.SelectObject(dc, old); g.DeleteObject(bmp); g.DeleteDC(dc)
    return ok


def wait_for(what, timeout):
    end = time.time() + timeout
    while time.time() < end:
        r = what()
        if r:
            return r
        time.sleep(0.25)
    return None


def new_game(pid):
    b = wait_for(lambda: with_id(pid, IDC_NEWGAME), 60)
    if not b:
        return log("no New Game button")
    time.sleep(1); click(b[0]); log("New Game")
    plus = wait_for(lambda: with_id(pid, IDC_PLUS_STR), 20)
    if not plus:
        return log("no new-game dialog")
    dlg = u.GetParent(plus[0])
    time.sleep(1)
    for _ in range(10):
        click(plus[0]); time.sleep(0.1)
    ok = [h for h in with_id(pid, IDC_OK) if u.GetParent(h) == dlg]
    for h in ok:
        click(h)
    log(f"new-game OK ({len(ok)})")
    return True


def quick_load(pid):
    # Created hidden in full screen, but it still takes BN_CLICKED.
    b = wait_for(lambda: [h for h in windows(pid, True) if u.GetDlgCtrlID(h) == IDC_QUICKLOAD], 60)
    if not b:
        return log("no QuickLoad button")
    time.sleep(1); click(b[0]); log("QuickLoad")
    time.sleep(8)
    return True


def close_talk(pid):
    talk = lambda: [u.GetParent(h) for h in windows(pid) if cls(h) == "ListBox"]
    t = wait_for(talk, 60)
    if not t:  # none after HOMELAND_LOADWORLD: the game goes on all the same
        log("no talk window")
        return True
    time.sleep(4)
    for h in t:
        u.PostMessageW(h, WM_COMMAND, IDC_TRADE, 0)
    time.sleep(3)
    ok = with_id(pid, IDC_OK)
    for h in ok:
        click(h)
    time.sleep(2)
    log(f"talk closed ({len(ok)} OK, talk windows left: {len(talk())})")
    return True


class GUITHREADINFO(ctypes.Structure):
    _fields_ = [("cbSize", wintypes.DWORD), ("flags", wintypes.DWORD),
                ("hwndActive", wintypes.HWND), ("hwndFocus", wintypes.HWND),
                ("hwndCapture", wintypes.HWND), ("hwndMenuOwner", wintypes.HWND),
                ("hwndMoveSize", wintypes.HWND), ("hwndCaret", wintypes.HWND),
                ("rcCaret", wintypes.RECT)]


def focus(frame):
    gi = GUITHREADINFO(cbSize=ctypes.sizeof(GUITHREADINFO))
    tid = u.GetWindowThreadProcessId(frame, None)
    if u.GetGUIThreadInfo(tid, ctypes.byref(gi)) and gi.hwndFocus:
        return gi.hwndFocus
    return frame


# numpad keys (NumLock on) and their scan codes, for walk:
WALK = {"1": (0x61, 79), "2": (0x62, 80), "3": (0x63, 81), "4": (0x64, 75), "6": (0x66, 77),
        "7": (0x67, 71), "8": (0x68, 72), "9": (0x69, 73)}


def act(pid, frame, a):
    if a.startswith("key:"):
        k = a[4:]
        vk = int(k, 0) if len(k) > 1 and (k.isdigit() or k.startswith("0x")) else ord(k.upper())  # key:1 is the 1 key
        h = focus(frame)
        u.PostMessageW(h, WM_KEYDOWN, vk, 0); u.PostMessageW(h, WM_KEYUP, vk, 0)
        a += f" -> {h:#x}{' (frame)' if h == frame else ''}"
    elif a.startswith("walk:"):
        # walk:<dir>:<seconds>, dir a numpad digit (8 up-right... see the manual): the key
        # held down, auto-repeat included, then released
        d, secs = a[5:].split(":")
        vk, scan = WALK[d]
        h = focus(frame)
        end = time.time() + float(secs)
        while time.time() < end:
            u.PostMessageW(h, WM_KEYDOWN, vk, 1 | scan << 16)
            time.sleep(0.05)
        u.PostMessageW(h, WM_KEYUP, vk, 1 | scan << 16 | 0xC0000000)
    elif a.startswith("drag:"):
        x1, y1, x2, y2 = map(int, a[5:].split(","))
        hs = [h for h in windows(pid) if rect(h).left <= x1 < rect(h).right and rect(h).top <= y1 < rect(h).bottom]
        if not hs:
            return log(f"nothing at {a}")
        h = min(hs, key=lambda h: (rect(h).right - rect(h).left) * (rect(h).bottom - rect(h).top))
        r = rect(h)
        lp = lambda x, y: ((y - r.top) & 0xFFFF) << 16 | ((x - r.left) & 0xFFFF)
        u.PostMessageW(h, WM_MOUSEMOVE, 0, lp(x1, y1)); u.PostMessageW(h, WM_LBUTTONDOWN, 1, lp(x1, y1))
        time.sleep(0.3)
        for i in range(1, 9):
            u.PostMessageW(h, WM_MOUSEMOVE, 1, lp(x1 + (x2 - x1) * i // 8, y1 + (y2 - y1) * i // 8))
            time.sleep(0.05)
        u.PostMessageW(h, WM_LBUTTONUP, 0, lp(x2, y2))
    elif a.startswith("wheel:"):
        # wheel:<x>,<y>,<notches>: WM_MOUSEWHEEL at that screen point (notches > 0 up)
        x, y, n = map(int, a[6:].split(","))
        u.PostMessageW(focus(frame), 0x020A, (n * 120 & 0xFFFF) << 16, (y & 0xFFFF) << 16 | (x & 0xFFFF))
    elif a in ("ok", "cancel"):
        hs = with_id(pid, IDC_OK if a == "ok" else IDC_CANCEL)
        for h in hs:
            click(h)
        a += f" ({len(hs)})"
    elif a.startswith("wait:"):
        time.sleep(float(a[5:]))
    elif a.startswith("shotall:"):
        if not print_window(frame, a[8:]):
            a += " FAILED"
        else:
            from PIL import Image
            img = Image.open(a[8:])
            tops = [h for h in windows(pid) if h != frame and u.GetAncestor(h, 2) == h]  # GA_ROOT
            for h in reversed(tops):  # bottom of the z-order first
                tmp = a[8:] + ".part.png"
                r = rect(h)
                if r.right > r.left and r.bottom > r.top and print_window(h, tmp):
                    img.paste(Image.open(tmp), (r.left, r.top))
                    os.remove(tmp)
            img.save(a[8:])
    elif a.startswith("shot:"):
        if not print_window(frame, a[5:]):
            a += " FAILED"
    elif a == "windows":
        for h in windows(pid):
            r = rect(h)
            log(f"  {h:#x} id={u.GetDlgCtrlID(h)} {cls(h)} parent={u.GetParent(h):#x} "
                f"{r.left},{r.top}-{r.right},{r.bottom}")
    elif "," in a:  # x,y left click, rclick:x,y right click (screen coordinates)
        right = a.startswith("rclick:")
        x, y = map(int, a.split(":")[-1].split(","))
        hs = [h for h in windows(pid) if rect(h).left <= x < rect(h).right and rect(h).top <= y < rect(h).bottom]
        if not hs:
            return log(f"nothing at {a}")
        h = min(hs, key=lambda h: (rect(h).right - rect(h).left) * (rect(h).bottom - rect(h).top))
        r = rect(h); lp = ((y - r.top) << 16) | (x - r.left)
        down, up, flag = (0x0204, 0x0205, 2) if right else (WM_LBUTTONDOWN, WM_LBUTTONUP, 1)
        u.PostMessageW(h, WM_MOUSEMOVE, 0, lp); u.PostMessageW(h, down, flag, lp)
        time.sleep(0.1); u.PostMessageW(h, up, 0, lp)
    else:
        hs = with_id(pid, int(a))
        if not hs:
            return log(f"id {a} not found")
        click(hs[0])
    log(a + (" [frame minimized]" if u.IsIconic(frame) else ""))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", default=str(REPO / "run" / "HomelandD.exe"))
    ap.add_argument("--screen", help="HOMELAND_SCREEN=WxH")
    ap.add_argument("--dump", help="HOMELAND_FRAMEDUMP prefix")
    ap.add_argument("--gap", type=float, default=5)
    ap.add_argument("--quickload", action="store_true")
    ap.add_argument("--setup", action="store_true")
    ap.add_argument("--ini", help="settings file to use and keep (default: a new run/playtest.ini)")
    ap.add_argument("--visible", action="store_true", help="run on the user's desktop")
    ap.add_argument("actions", nargs="*")
    args = ap.parse_args()
    env = os.environ  # CreateProcess passes ours on
    if args.screen:
        env["HOMELAND_SCREEN"] = args.screen
    if args.dump:
        env["HOMELAND_FRAMEDUMP"] = args.dump
    exe = Path(args.exe).resolve()
    ini = Path(args.ini).resolve() if args.ini else exe.parent / "playtest.ini"
    if not args.ini:
        ini.unlink(missing_ok=True)
    env["HOMELAND_INI"] = str(ini)
    env["HOMELAND_MUTE"] = "1"
    p = Game(exe, args.visible)
    log(f"pid {p.pid}")
    try:
        if args.setup:
            started = wait_for(lambda: with_id(p.pid, IDC_NEWGAME), 60)
        elif args.quickload:
            started = quick_load(p.pid)
        else:
            started = new_game(p.pid) and close_talk(p.pid)
        if started:
            frame = u.FindWindowW(None, "Homeland")
            for a in args.actions:
                act(p.pid, frame, a)
                time.sleep(args.gap)
        if p.poll() is not None:
            log(f"exited with code {p.returncode & 0xffffffff:#010x}")
            return
        res = ctypes.c_size_t()
        alive = u.SendMessageTimeoutW(u.FindWindowW(None, "Homeland"), 0, 0, 0, 2, 3000, ctypes.byref(res))
        log("alive" if alive else "HUNG")
    finally:
        p.kill()
        log("killed")


if __name__ == "__main__":
    sys.exit(main())
