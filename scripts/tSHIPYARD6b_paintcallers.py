#!/usr/bin/env python3
"""tSHIPYARD-6b: enumerate paint-dispatch call sites (`call [reg+0xc]`, all
encodings) and, for each, the enclosing function's stack-frame extent, to find
which dispatcher's LOCALS can land at the callee-visible slot [callee_ebp-0x74]
== (caller esp at the call) - 0x70.

Frame law (measured): repaint 0x4e6f8 prologue push ebx,ecx,esi,edi,ebp;
mov ebp,esp; sub esp,0xf4; sub ebp,0x82  =>  callee [ebp+0xe] == entry-esp-0x74
== caller's frame bytes at (esp AT the call) - 0x70. A callee read of a caller
local is only meaningful if the CALLER has locals at that depth and writes them.
"""
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
LO, HI = 0x14bb0, 0x82bb0
md = Cs(CS_ARCH_X86, CS_MODE_32)
REGS = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"]

def call_sites(slot):
    """All `call [reg+disp8]`, `call [reg+disp32]`, `call [reg]` (mod 00/01/10,
    no SIB), any base register, reg field == 2."""
    out = []
    i = LO
    while i < HI - 7:
        if DATA[i] == 0xff:
            modrm = DATA[i + 1]
            mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
            if reg == 2 and rm != 4:  # exclude SIB
                if mod == 0 and rm != 5:
                    if DATA[i + 2] == slot:
                        out.append(i)
                    i += 3; continue
                if mod == 1:
                    off = DATA[i + 2] - 256 if DATA[i + 2] >= 0x80 else DATA[i + 2]
                    if off == slot:
                        out.append(i)
                    i += 3; continue
                if mod == 2:
                    off = struct.unpack_from("<i", DATA, i + 2)[0]
                    if off == slot:
                        out.append(i)
                    i += 6; continue
        i += 1
    return out

def func_frame(p):
    """Walk back to function start; return (start, push_count, sub_esp)."""
    for j in range(p - 1, max(LO, p - 0x1200), -1):
        if DATA[j] == 0xc3:
            k = j + 1
            while k < p and DATA[k] in (0x90, 0xcc):
                k += 1
            if k < p and DATA[k] in (0x55, 0x53, 0x56, 0x57, 0x51, 0x52, 0x50):
                # count pushes / sub esp until first non-prologue instr
                pushes = 0; subesp = 0
                for ins in md.disasm(DATA[k:k + 48], k):
                    m = ins.mnemonic
                    if m == "push":
                        pushes += 1
                    elif m == "sub" and ins.op_str.startswith("esp,"):
                        subesp += int(ins.op_str.split(",")[1], 16)
                    elif m in ("mov", "push", "and", "xor", "lea", "cld"):
                        pass
                    else:
                        break
                return k, pushes, subesp
    return None, 0, 0

if __name__ == "__main__":
    slot = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0xc
    sites = call_sites(slot)
    print(f"call [r+0x{slot:x}] sites: {len(sites)}")
    deep = []
    for p in sites:
        fs, pushes, subesp = func_frame(p)
        # caller locals depth below entry-esp = pushes*4 + subesp ; callee reads
        # caller bytes at (esp at call) - 0x70 -> caller must have >= 0x70+4
        # bytes of locals BELOW its esp-at-call. esp-at-call = entry - pushes*4 - subesp
        # callee-visible slot is 0x70 BELOW esp-at-call -> beyond even the caller's
        # locals UNLESS the value was written by a DEEPER (now-returned) frame
        # i.e. a stale leftover. Report frame sizes anyway.
        depth = pushes * 4 + subesp
        deep.append((hex(p), hex(fs) if fs else None, pushes, subesp, depth))
    for d in deep:
        print(d)
