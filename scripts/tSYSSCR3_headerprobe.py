#!/usr/bin/env python3
"""tSYSSCR-3 S2b: locate the state-16 HEADER painter via the star-class string
getter call sites (static.txt slots 178..190 = the 13 class names, fetched via
FUN_00021a20 per the t402 getter law), then disassemble the enclosing function
to find the sun-disc draw call. base-0 image: addr == file offset.
Usage: tSYSSCR3_headerprobe.py [img]"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = sys.argv[1] if len(sys.argv) > 1 else "work/ascend_restored.bin"
data = open(IMG, "rb").read()
CODE_LO, CODE_HI = 0x14bb0, 0x82bb0
GETTER = 0x21a20

def sites(idx):
    out = []
    pat = b"\xb8" + idx.to_bytes(3, "little") + b"\x00"  # MOV EAX, imm32
    i = CODE_LO
    while True:
        i = data.find(pat, i + 1)
        if i < 0 or i >= CODE_HI:
            break
        j = i
        while True:
            j = data.find(b"\xe8", j + 1, i + 16)
            if j < 0:
                break
            rel = int.from_bytes(data[j + 1:j + 5], "little", signed=True)
            if (j + 5 + rel) & 0xFFFFFFFF == GETTER:
                out.append(i)
                break
    return out

md = Cs(CS_ARCH_X86, CS_MODE_32)
# class names 178..190; also 176/177 neighbours and star-name getters nearby
for g in range(176, 192):
    s = sites(g)
    if s:
        print(f"getter {g}: sites {[hex(x) for x in s]}")
