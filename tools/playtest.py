"""Launch the game, start a new game, close the opening talk, run actions, kill the game.

    python -I tools/playtest.py [--exe run/HomelandD.exe] [--screen 960x540]
                                [--dump PREFIX] [--gap 5] [--quickload | --setup] [action ...]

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
    shot:<file>     screenshot of the game window as shown on screen (PIL ImageGrab).
    windows         log every visible game window with id, class and rect.

New game: BN_CLICKED to IDC_NEWGAME 155, IDC_PLUS_STR 163 x10, IDC_OK 160.
Opening talk: WM_COMMAND IDC_TRADE (1121) gives "Not a Store", whose OK closes both.
"""
import argparse, ctypes, os, subprocess, sys, time
from ctypes import wintypes
from pathlib import Path

u = ctypes.windll.user32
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
    if not t:
        return log("no talk window")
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


def act(pid, frame, a):
    if a.startswith("key:"):
        k = a[4:]
        vk = int(k, 0) if k.isdigit() or k.startswith("0x") else ord(k.upper())
        h = focus(frame)
        u.PostMessageW(h, WM_KEYDOWN, vk, 0); u.PostMessageW(h, WM_KEYUP, vk, 0)
        a += f" -> {h:#x}{' (frame)' if h == frame else ''}"
    elif a in ("ok", "cancel"):
        hs = with_id(pid, IDC_OK if a == "ok" else IDC_CANCEL)
        for h in hs:
            click(h)
        a += f" ({len(hs)})"
    elif a.startswith("wait:"):
        time.sleep(float(a[5:]))
    elif a.startswith("shot:"):
        from PIL import ImageGrab
        r = rect(frame)
        ImageGrab.grab((r.left, r.top, r.right, r.bottom), all_screens=True).save(a[5:])
    elif a == "windows":
        for h in windows(pid):
            r = rect(h)
            log(f"  {h:#x} id={u.GetDlgCtrlID(h)} {cls(h)} parent={u.GetParent(h):#x} "
                f"{r.left},{r.top}-{r.right},{r.bottom}")
    elif "," in a:
        x, y = map(int, a.split(","))
        hs = [h for h in windows(pid) if rect(h).left <= x < rect(h).right and rect(h).top <= y < rect(h).bottom]
        if not hs:
            return log(f"nothing at {a}")
        h = min(hs, key=lambda h: (rect(h).right - rect(h).left) * (rect(h).bottom - rect(h).top))
        r = rect(h); lp = ((y - r.top) << 16) | (x - r.left)
        u.PostMessageW(h, WM_MOUSEMOVE, 0, lp); u.PostMessageW(h, WM_LBUTTONDOWN, 1, lp)
        time.sleep(0.1); u.PostMessageW(h, WM_LBUTTONUP, 0, lp)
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
    ap.add_argument("actions", nargs="*")
    args = ap.parse_args()
    env = dict(os.environ)
    if args.screen:
        env["HOMELAND_SCREEN"] = args.screen
    if args.dump:
        env["HOMELAND_FRAMEDUMP"] = args.dump
    exe = Path(args.exe).resolve()
    p = subprocess.Popen([str(exe)], cwd=exe.parent, env=env)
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
