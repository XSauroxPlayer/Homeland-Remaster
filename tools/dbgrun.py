"""Run a program under a minimal Win32 debugger and log what it does.

Prints OutputDebugString text (MFC TRACE), exceptions with the nearest symbol
from the linker .map file, DLL loads and the exit code. Kills the process after
--timeout seconds.

usage: python -I tools/dbgrun.py [--timeout S] [--map file.map] [--dlls] exe [args...]
"""
import argparse, bisect, ctypes, os, re, subprocess, sys, time
from ctypes import wintypes as wt

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.Wow64GetThreadContext.argtypes = [wt.HANDLE, ctypes.c_void_p]
k32.TerminateProcess.argtypes = [wt.HANDLE, wt.UINT]
k32.GetFinalPathNameByHandleW.argtypes = [wt.HANDLE, wt.LPWSTR, wt.DWORD, wt.DWORD]

DEBUG_ONLY_THIS_PROCESS = 0x2
EXCEPTION_DEBUG_EVENT, CREATE_THREAD, CREATE_PROCESS, EXIT_THREAD, EXIT_PROCESS = 1, 2, 3, 4, 5
LOAD_DLL, UNLOAD_DLL, OUTPUT_DEBUG_STRING, RIP = 6, 7, 8, 9
DBG_CONTINUE, DBG_EXCEPTION_NOT_HANDLED = 0x00010002, 0x80010001
EXC_NAMES = {0xC0000005: "ACCESS_VIOLATION", 0x80000003: "BREAKPOINT", 0x4000001F: "WX86_BREAKPOINT",
             0xC0000094: "INT_DIVIDE_BY_ZERO", 0xC00000FD: "STACK_OVERFLOW", 0xE06D7363: "C++ EXCEPTION",
             0xC0000409: "STACK_BUFFER_OVERRUN", 0x406D1388: "SET_THREAD_NAME", 0xC000001D: "ILLEGAL_INSTRUCTION"}


class EXCEPTION_RECORD(ctypes.Structure):
    pass


EXCEPTION_RECORD._fields_ = [("ExceptionCode", wt.DWORD), ("ExceptionFlags", wt.DWORD),
                             ("ExceptionRecord", ctypes.c_void_p), ("ExceptionAddress", ctypes.c_void_p),
                             ("NumberParameters", wt.DWORD), ("ExceptionInformation", ctypes.c_size_t * 15)]


class EXCEPTION_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("ExceptionRecord", EXCEPTION_RECORD), ("dwFirstChance", wt.DWORD)]


class OUTPUT_DEBUG_STRING_INFO(ctypes.Structure):
    _fields_ = [("lpDebugStringData", ctypes.c_void_p), ("fUnicode", wt.WORD), ("nDebugStringLength", wt.WORD)]


class LOAD_DLL_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("hFile", wt.HANDLE), ("lpBaseOfDll", ctypes.c_void_p), ("dwDebugInfoFileOffset", wt.DWORD),
                ("nDebugInfoSize", wt.DWORD), ("lpImageName", ctypes.c_void_p), ("fUnicode", wt.WORD)]


class CREATE_PROCESS_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("hFile", wt.HANDLE), ("hProcess", wt.HANDLE), ("hThread", wt.HANDLE),
                ("lpBaseOfImage", ctypes.c_void_p), ("dwDebugInfoFileOffset", wt.DWORD),
                ("nDebugInfoSize", wt.DWORD), ("lpThreadLocalBase", ctypes.c_void_p),
                ("lpStartAddress", ctypes.c_void_p), ("lpImageName", ctypes.c_void_p), ("fUnicode", wt.WORD)]


class EXIT_PROCESS_DEBUG_INFO(ctypes.Structure):
    _fields_ = [("dwExitCode", wt.DWORD)]


class U(ctypes.Union):
    _fields_ = [("Exception", EXCEPTION_DEBUG_INFO), ("CreateProcessInfo", CREATE_PROCESS_DEBUG_INFO),
                ("ExitProcess", EXIT_PROCESS_DEBUG_INFO), ("LoadDll", LOAD_DLL_DEBUG_INFO),
                ("DebugString", OUTPUT_DEBUG_STRING_INFO), ("pad", ctypes.c_byte * 160)]


class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [("dwDebugEventCode", wt.DWORD), ("dwProcessId", wt.DWORD), ("dwThreadId", wt.DWORD), ("u", U)]


class STARTUPINFO(ctypes.Structure):
    _fields_ = [("cb", wt.DWORD), ("lpReserved", wt.LPWSTR), ("lpDesktop", wt.LPWSTR), ("lpTitle", wt.LPWSTR),
                ("dwX", wt.DWORD), ("dwY", wt.DWORD), ("dwXSize", wt.DWORD), ("dwYSize", wt.DWORD),
                ("dwXCountChars", wt.DWORD), ("dwYCountChars", wt.DWORD), ("dwFillAttribute", wt.DWORD),
                ("dwFlags", wt.DWORD), ("wShowWindow", wt.WORD), ("cbReserved2", wt.WORD),
                ("lpReserved2", ctypes.c_void_p), ("hStdInput", wt.HANDLE), ("hStdOutput", wt.HANDLE),
                ("hStdError", wt.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", wt.HANDLE), ("hThread", wt.HANDLE), ("dwProcessId", wt.DWORD), ("dwThreadId", wt.DWORD)]


def load_map(path):
    """Return a sorted list of (address, symbol) from an MSVC .map file."""
    syms = []
    if path and os.path.exists(path):
        for line in open(path, errors="replace"):
            m = re.match(r"\s*(?!0000)[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s", line)
            if m:
                syms.append((int(m.group(2), 16), m.group(1)))
    syms.sort()
    return syms


def symbolize(syms, addr):
    i = bisect.bisect_right(syms, (addr, "￿")) - 1
    if i < 0 or addr - syms[i][0] > 0x10000:
        return hex(addr)
    return f"{syms[i][1]}+{addr - syms[i][0]:#x}"


def read_mem(hproc, addr, size):
    buf = ctypes.create_string_buffer(size)
    n = ctypes.c_size_t()
    k32.ReadProcessMemory(hproc, ctypes.c_void_p(addr), buf, size, ctypes.byref(n))
    return buf.raw[:n.value]


def read_stack(hproc, hthread, syms, depth=24, size=4096):
    """Best-effort: scan the 32-bit stack for return addresses inside the image."""

    class WOW64_CONTEXT(ctypes.Structure):
        _fields_ = [("ContextFlags", wt.DWORD), ("pad", ctypes.c_byte * 0xb0), ("Ebp", wt.DWORD),
                    ("Eip", wt.DWORD), ("SegCs", wt.DWORD), ("EFlags", wt.DWORD), ("Esp", wt.DWORD),
                    ("rest", ctypes.c_byte * 0x210)]

    ctx = WOW64_CONTEXT()
    ctx.ContextFlags = 0x00010001 | 0x00010002  # CONTROL | INTEGER
    if not k32.Wow64GetThreadContext(hthread, ctypes.byref(ctx)):
        return []
    raw = read_mem(hproc, ctx.Esp, size)
    lo, hi = (syms[0][0], syms[-1][0] + 0x10000) if syms else (0x400000, 0x2000000)
    out = []
    for i in range(0, len(raw) - 3, 4):
        v = int.from_bytes(raw[i:i + 4], "little")
        if lo <= v < hi:
            out.append(symbolize(syms, v))
            if len(out) >= depth:
                break
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--timeout", type=float, default=30)
    ap.add_argument("--map")
    ap.add_argument("--dlls", action="store_true")
    ap.add_argument("--cwd")
    ap.add_argument("--stack-on", help="regex: print the stack when a debug string matches")
    ap.add_argument("--stack-at", type=float, action="append", default=[],
                    help="seconds: print the main thread's stack then (repeatable)")
    ap.add_argument("cmd", nargs=argparse.REMAINDER)
    a = ap.parse_args()
    syms = load_map(a.map)
    si, pi = STARTUPINFO(), PROCESS_INFORMATION()
    si.cb = ctypes.sizeof(si)
    a.cmd[0] = os.path.abspath(a.cmd[0])
    cmdline = subprocess.list2cmdline(a.cmd)
    cwd = a.cwd or os.path.dirname(os.path.abspath(a.cmd[0]))
    if not k32.CreateProcessW(None, ctypes.create_unicode_buffer(cmdline), None, None, False,
                              DEBUG_ONLY_THIS_PROCESS, None, cwd, ctypes.byref(si), ctypes.byref(pi)):
        sys.exit(f"CreateProcess failed: {ctypes.get_last_error()}")
    threads = {pi.dwThreadId: pi.hThread}
    start = time.time()
    ev = DEBUG_EVENT()
    killed = False
    while True:
        while a.stack_at and time.time() - start > a.stack_at[0]:
            a.stack_at.pop(0)
            k32.SuspendThread(pi.hThread)
            print(f"{time.time() - start:7.2f} STACK main thread")
            for fr in read_stack(pi.hProcess, pi.hThread, syms, depth=400, size=65536):
                print(f"           {fr}")
            k32.ResumeThread(pi.hThread)
        if not k32.WaitForDebugEvent(ctypes.byref(ev), 500):
            if time.time() - start > a.timeout and not killed:
                print(f"[timeout {a.timeout}s: still running, terminating]")
                k32.TerminateProcess(pi.hProcess, 0xDEAD)
                killed = True
            continue
        t = f"{time.time() - start:7.2f}"
        status = DBG_CONTINUE
        code = ev.dwDebugEventCode
        if code == OUTPUT_DEBUG_STRING:
            d = ev.u.DebugString
            n = d.nDebugStringLength * (2 if d.fUnicode else 1)
            s = read_mem(pi.hProcess, d.lpDebugStringData, n)
            s = s.decode("utf-16le" if d.fUnicode else "latin1", "replace").rstrip("\0\r\n")
            print(f"{t} DBG  {s}")
            if a.stack_on and re.search(a.stack_on, s) and ev.dwThreadId in threads:
                for fr in read_stack(pi.hProcess, threads[ev.dwThreadId], syms):
                    print(f"           {fr}")
        elif code == EXCEPTION_DEBUG_EVENT:
            r = ev.u.Exception.ExceptionRecord
            ec = r.ExceptionCode
            first = ev.u.Exception.dwFirstChance
            addr = r.ExceptionAddress or 0
            name = EXC_NAMES.get(ec, hex(ec))
            if ec in (0x80000003, 0x4000001F) and not getattr(main, "seen_bp", False):
                main.seen_bp = True  # loader breakpoint
            elif ec == 0x406D1388:
                status = DBG_EXCEPTION_NOT_HANDLED
            else:
                info = ""
                if ec == 0xC0000005 and r.NumberParameters >= 2:
                    info = f" ({['read', 'write', '?', '?', '?', '?', '?', '?', 'exec'][r.ExceptionInformation[0]]} {r.ExceptionInformation[1]:#x})"
                print(f"{t} EXC  {name}{info} at {symbolize(syms, addr)} {'first' if first else 'SECOND'}-chance tid={ev.dwThreadId}")
                if not first or ec in (0xC0000005, 0x80000003, 0x4000001F, 0xE06D7363):
                    h = threads.get(ev.dwThreadId)
                    if h:
                        for fr in read_stack(pi.hProcess, h, syms):
                            print(f"           {fr}")
                status = DBG_EXCEPTION_NOT_HANDLED
                if ec in (0x80000003, 0x4000001F):
                    status = DBG_CONTINUE  # skip DebugBreak/ASSERT and go on
        elif code == CREATE_THREAD:
            threads[ev.dwThreadId] = ctypes.cast(ctypes.addressof(ev.u), ctypes.POINTER(wt.HANDLE))[0]
        elif code == CREATE_PROCESS:
            threads[ev.dwThreadId] = ev.u.CreateProcessInfo.hThread
        elif code == LOAD_DLL and a.dlls:
            h = ev.u.LoadDll.hFile
            buf = ctypes.create_unicode_buffer(520)
            k32.GetFinalPathNameByHandleW(h, buf, 520, 0)
            print(f"{t} DLL  {buf.value} @ {ev.u.LoadDll.lpBaseOfDll or 0:#x}")
        elif code == EXIT_PROCESS:
            print(f"{t} EXIT code={ev.u.ExitProcess.dwExitCode:#x}")
            k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, DBG_CONTINUE)
            break
        k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, status)


if __name__ == "__main__":
    main()
