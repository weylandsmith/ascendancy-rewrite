#!/usr/bin/env python3
"""tSHIPYARD-6b: find every indirect slot-0xc (paint) call site with a correct
modrm decode, and the [ebp-0x74] writers in the caller chain.

Frame law (measured this task): repaint 0x4e6f8's prologue is
  push ebx/ecx/esi/edi/ebp (5x4=20) ; mov ebp,esp ; sub esp,0xf4 ; sub ebp,0x82
so [ebp+0xe] == entry-esp - 0x74. At a `call [reg+0xc]` site the stack holds
retaddr at entry-esp, so the value read is caller-frame bytes at
(caller esp AT the call) - 0x70.
"""
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
LO, HI = 0x14bb0, 0x82bb0
md = Cs(CS_ARCH_X86, CS_MODE_32)
REGS = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"]

def call_sites(slot):
    """All `call qword [reg+disp]` with disp==slot (mod=00/01/10, no SIB)."""
    out = []
    i = LO
    while i < HI - 7:
        if DATA[i] == 0xff:
            modrm = DATA[i + 1]
            mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
            if reg == 2:  # call r/m32
                if mod == 0 and rm not in (4, 5):
                    off = DATA[i + 2] - 256 if DATA[i + 2] >= 0x80 else DATA[i + 2]
                    if off == slot: out.append(i)
                    i += 3; continue
                if mod == 1 and rm != 4:
                    off = DATA[i + 2] - 256 if DATA[i + 2] >= 0x80 else DATA[i + 2]
                    if off == slot: out.append(i)
                    i += 3; continue
                if mod == 2 and rm != 4:
                    off = struct.unpack_from("<i", DATA, i + 2)[0]
                    if off == slot: out.append(i)
                    i += 6; continue
        i += 1
    return out

def func_start(p):
    """Heuristic: last 0xc3 (ret) before p followed by a push-family byte."""
    for j in range(p - 1, max(LO, p - 0x1200), -1):
        if DATA[j] == 0xc3:
            k = j + 1
            while k < p and DATA[k] in (0x90, 0xcc):
                k += 1
            if k < p and DATA[k] in (0x55, 0x53, 0x56, 0x57, 0x51, 0x52, 0x50):
                return k
    return None

if __name__ == "__main__":
    mode = sys.argv[1] if len(sys.argv) > 1 else "slot10"
    if mode == "slot10":
        sites = call_sites(0x10)
        print(f"call [r+0x10] sites: {len(sites)}")
        for p in sites:
            # decode the modrm to show which reg and the preceding load
            i = p
            modrm = DATA[i + 1]; mod = modrm >> 6; rm = modrm & 7
            reg = REGS[rm] if rm != 4 else "SIB"
            print(hex(p), f"call [{reg}+0x10]")
    elif mode == "slot0c":
        sites = call_sites(0xc)
        print(f"call [r+0xc] sites: {len(sites)}")
        print([hex(s) for s in sites])
    elif mode == "frame":
        # disassemble the function containing a given address; report prologue
        p = int(sys.argv[2], 16)
        fs = func_start(p)
        print(f"func start heuristic for {hex(p)}: {hex(fs) if fs else None}")
        if fs:
            for ins in md.disasm(DATA[fs:fs + 96], fs):
                print(f"{ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
