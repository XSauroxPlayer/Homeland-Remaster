"""Print the call stacks of a running 32-bit Homeland process, with names and
lines from its PDB (dbghelp), by walking the EBP chain of each thread.

usage: python -I tools/stackdump.py <pid> <exe> [pdb dir]
The exe must be loaded at its preferred base (ASLR is off for Homeland).
"""
import ctypes, os, sys
from ctypes import wintypes as wt

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
dbg = ctypes.WinDLL("dbghelp", use_last_error=True)


class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [("ContextFlags", wt.DWORD), ("pad", ctypes.c_byte * 0xb0), ("Ebp", wt.DWORD),
                ("Eip", wt.DWORD), ("SegCs", wt.DWORD), ("EFlags", wt.DWORD), ("Esp", wt.DWORD),
                ("rest", ctypes.c_byte * 0x210)]


class THREADENTRY32(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("cntUsage", wt.DWORD), ("th32ThreadID", wt.DWORD),
                ("th32OwnerProcessID", wt.DWORD), ("tpBasePri", wt.LONG),
                ("tpDeltaPri", wt.LONG), ("dwFlags", wt.DWORD)]


class SYMBOL_INFO(ctypes.Structure):
    _fields_ = [("SizeOfStruct", wt.ULONG), ("TypeIndex", wt.ULONG), ("Reserved", ctypes.c_uint64 * 2),
                ("Index", wt.ULONG), ("Size", wt.ULONG), ("ModBase", ctypes.c_uint64),
                ("Flags", wt.ULONG), ("Value", ctypes.c_uint64), ("Address", ctypes.c_uint64),
                ("Register", wt.ULONG), ("Scope", wt.ULONG), ("Tag", wt.ULONG),
                ("NameLen", wt.ULONG), ("MaxNameLen", wt.ULONG), ("Name", ctypes.c_char * 512)]


class IMAGEHLP_LINE64(ctypes.Structure):
    _fields_ = [("SizeOfStruct", wt.DWORD), ("Key", ctypes.c_void_p), ("LineNumber", wt.DWORD),
                ("FileName", ctypes.c_char_p), ("Address", ctypes.c_uint64)]


dbg.SymFromAddr.argtypes = [wt.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64), ctypes.POINTER(SYMBOL_INFO)]
dbg.SymGetLineFromAddr64.argtypes = [wt.HANDLE, ctypes.c_uint64, ctypes.POINTER(wt.DWORD), ctypes.POINTER(IMAGEHLP_LINE64)]
dbg.SymLoadModuleEx.argtypes = [wt.HANDLE, wt.HANDLE, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint64,
                                wt.DWORD, ctypes.c_void_p, wt.DWORD]
dbg.SymLoadModuleEx.restype = ctypes.c_uint64
dbg.SymInitialize.argtypes = [wt.HANDLE, ctypes.c_char_p, wt.BOOL]
k32.OpenProcess.restype = wt.HANDLE
k32.OpenThread.restype = wt.HANDLE
k32.CreateToolhelp32Snapshot.restype = wt.HANDLE


def read_u32(hproc, addr):
    v, n = wt.DWORD(), ctypes.c_size_t()
    if not k32.ReadProcessMemory(hproc, ctypes.c_void_p(addr), ctypes.byref(v), 4, ctypes.byref(n)):
        return None
    return v.value


def name(hproc, addr):
    si = SYMBOL_INFO(SizeOfStruct=88, MaxNameLen=511)  # sizeof(SYMBOL_INFO) in C
    disp = ctypes.c_uint64()
    if not dbg.SymFromAddr(hproc, addr, ctypes.byref(disp), ctypes.byref(si)):
        return f"{addr:#010x}"
    s = f"{si.Name.decode()}+{disp.value:#x}"
    ln, d32 = IMAGEHLP_LINE64(SizeOfStruct=ctypes.sizeof(IMAGEHLP_LINE64)), wt.DWORD()
    if dbg.SymGetLineFromAddr64(hproc, addr, ctypes.byref(d32), ctypes.byref(ln)):
        s += f"  {os.path.basename(ln.FileName.decode())}:{ln.LineNumber}"
    return s


def main():
    pid, exe = int(sys.argv[1]), os.path.abspath(sys.argv[2])
    pdbdir = sys.argv[3] if len(sys.argv) > 3 else os.path.dirname(exe)
    hproc = k32.OpenProcess(0x1F0FFF, False, pid)
    if not hproc:
        sys.exit(f"OpenProcess failed: {ctypes.get_last_error()}")
    dbg.SymSetOptions(0x2 | 0x10)  # UNDNAME | LOAD_LINES
    dbg.SymInitialize(hproc, pdbdir.encode(), False)
    if not dbg.SymLoadModuleEx(hproc, None, exe.encode(), None, 0x400000, 0, None, 0):
        print(f"SymLoadModuleEx failed: {ctypes.get_last_error()}")
    snap = k32.CreateToolhelp32Snapshot(0x4, 0)  # TH32CS_SNAPTHREAD
    te = THREADENTRY32(dwSize=ctypes.sizeof(THREADENTRY32))
    ok = k32.Thread32First(snap, ctypes.byref(te))
    while ok:
        if te.th32OwnerProcessID == pid:
            h = k32.OpenThread(0x1FFFFF, False, te.th32ThreadID)
            k32.SuspendThread(h)
            ctx = WOW64_CONTEXT(ContextFlags=0x00010001)
            if k32.Wow64GetThreadContext(h, ctypes.byref(ctx)):
                print(f"thread {te.th32ThreadID}:")
                print(f"    {name(hproc, ctx.Eip)}")
                ebp = ctx.Ebp
                for _ in range(64):
                    ret = read_u32(hproc, ebp + 4) if ebp else None
                    nxt = read_u32(hproc, ebp) if ebp else None
                    if not ret:
                        break
                    print(f"    {name(hproc, ret)}")
                    if not nxt or nxt <= ebp:
                        break
                    ebp = nxt
            k32.ResumeThread(h)
            k32.CloseHandle(h)
        ok = k32.Thread32Next(snap, ctypes.byref(te))
    k32.CloseHandle(snap)


if __name__ == "__main__":
    main()
