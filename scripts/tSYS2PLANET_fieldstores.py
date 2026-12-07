#!/usr/bin/env python3
"""tSYS2-PLANET-ART: byte-pattern census of stores into the display-list item
fields the renderer fn 0x1a4f8 reads for its SHAPE-BLIT arm (0x1a6d8..0x1a707):

    item+0x05 WORD   shape slot   (0xffff => renderer skips the shape arm, 0x1a5a7)
    item+0x07 DWORD  shape record index -> arg3 of blitter 0x5d5a1
    item+0x0f DWORD  uniform 16.16 scale -> args 8+9 of 0x5d5a1

Byte patterns are used instead of a linear capstone pass (linear disasm of the
whole 450 KB code object desyncs). Encodings covered (mod/reg/rm for disp8 and
disp32 forms, plus [reg] with base+index where unlikely — skip):
  89 40/41/42/43/46/47 dd   mov [reg+dd], eax..edi   (dd = 7)
  89 80/81/82/83/86/87 dd00 mov [reg+dd32], ...
  66 89 4x 05 / 66 89 8x 05 00 00 00  mov word [reg+5], ...
Group hits by enclosing function from work/functions_full.tsv.
"""
import struct, bisect, re

data = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

funcs = []
with open("work/functions_full.tsv") as f:
    f.readline()
    for line in f:
        p = line.split("\t")
        if len(p) < 2:
            continue
        try:
            funcs.append((int(p[0], 16), int(p[1], 16)))
        except ValueError:
            pass
funcs.sort()
starts = [s for s, _ in funcs]

def owner(addr):
    i = bisect.bisect_right(starts, addr) - 1
    if i >= 0:
        s, sz = funcs[i]
        if s <= addr < s + sz:
            return f"fn_{s:x}"
    return "dark"

code = data[CODE_LO:CODE_HI]
hits = {}
def scan(label, pattern):
    s = 0
    while True:
        i = code.find(pattern, s)
        if i < 0:
            break
        a = CODE_LO + i
        hits.setdefault(label, []).append((hex(a), owner(a)))
        s = i + 1

# mov dword [reg+7], r32  : 89 /r with mod=01 rm in {0,1,2,3,6(ebp),7} reg=src
BASES = {0:"eax",1:"ecx",2:"edx",3:"ebx",6:"esi",7:"edi"}
SRCREGS = (0,1,2,3,6,7)
for rm, name in BASES.items():
    for src in SRCREGS:
        scan(f"mov dword [ {name}+7 ]", bytes([0x89, 0x40 | (src << 3) | rm]))
        scan(f"mov dword [ {name}+0xf ]", bytes([0x89, 0x40 | (src << 3) | 0x0f]))
        scan(f"mov word [ {name}+5 ]", bytes([0x66, 0x89, 0x40 | (src << 3) | 0x05]))
    scan(f"mov byte [ {name}+0 ]", bytes([0xc6, 0x40 | rm]))  # c6 /0 ib
    # disp32 forms
    for src in SRCREGS:
        scan(f"mov dword [ {name}+7 ]d32", bytes([0x89, 0x80 | (src << 3) | rm]) + b"\x07\x00\x00\x00")
        scan(f"mov dword [ {name}+0xf ]d32", bytes([0x89, 0x80 | (src << 3) | rm]) + b"\x0f\x00\x00\x00")

for k in sorted(hits):
    v = hits[k]
    print(f"{k:24s} {len(v):4d}  {v[:6]}")
print()
print("== functions with BOTH a [reg+7] dword store and a [reg+0xf] store")
def fset(prefix):
    out=set()
    for k,v in hits.items():
        if k.startswith(prefix):
            out |= {o for _,o in v}
    return out
sevens = fset("mov dword [ ") & set() or fset("mov dword [ ")
sevens = {o for k,v in hits.items() if k.startswith("mov dword [ ") and k.endswith("+7 ]") or k.endswith("+7 ]d32") for _,o in v}
fives  = {o for k,v in hits.items() if k.startswith("mov word [ ") for _,o in v}
fif    = {o for k,v in hits.items() if "+0xf ]" in k for _,o in v}
both = (sevens & fif) | (sevens & fives)
for f in sorted(both, key=lambda x: 0 if x == "dark" else int(x[3:], 16)):
    print("  ", f)
