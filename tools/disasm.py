"""Disassemble a range of a 32-bit PE by virtual address.

Usage: python -I tools/disasm.py <exe> <start_va_hex> [count]
"""
import sys

import capstone
import pefile


def main():
    exe, start = sys.argv[1], int(sys.argv[2], 16)
    count = int(sys.argv[3]) if len(sys.argv) > 3 else 40
    pe = pefile.PE(exe, fast_load=True)
    rva = start - pe.OPTIONAL_HEADER.ImageBase
    code = pe.get_data(rva, count * 16)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for i, ins in enumerate(md.disasm(code, start)):
        if i >= count:
            break
        print(f"{ins.address:08x}  {ins.mnemonic:7} {ins.op_str}")


if __name__ == "__main__":
    main()
