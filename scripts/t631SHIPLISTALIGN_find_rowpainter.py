#!/usr/bin/env python3
"""t631-SHIPLISTALIGN: locate the TYPE-10 row-paint virtual's TARGET.

0x33456 is a 3-instruction setter (mov eax,eax; mov [eax+0x8fa],edx; ret)
with NO direct E8 caller, so it is reached indirectly — most likely its
address sits in a function-pointer table. Scan the whole restored image for
the little-endian dword 0x33456 and report every site, then disassemble the
neighbourhood of any table hit to see which setter slots sit beside it (the
widget class's method table), so the row painter at +0x8fa can be found.
"""
import struct
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

D = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
TARGETS = [0x33456]
md = Cs(CS_ARCH_X86, CS_MODE_32)

for t in TARGETS:
    pat = struct.pack("<I", t)
    hits = []
    start = 0
    while True:
        i = D.find(pat, start)
        if i < 0:
            break
        hits.append(i)
        start = i + 1
    print(f"0x{t:x} dword sites: {[hex(h) for h in hits]}")
    for h in hits:
        # if this site is code, is it an E8/E9 rel32 to it? else it's data.
        kind = "DATA(ptr)"
        if h >= 1 and D[h - 1] in (0xE8, 0xE9):
            rel = struct.unpack_from("<i", D, h)[0]
            if h + 4 + rel == t:
                kind = "CODE(rel32)"
        print(f"\n--- site {h:#x} ({kind}); surrounding dwords ---")
        base = h & ~0xF
        for k in range(base - 16, base + 32, 4):
            if 0 <= k < len(D) - 4:
                v = struct.unpack_from("<I", D, k)[0]
                mark = " <<<" if k == h else ""
                print(f"   {k:#08x}: {v:#010x}{mark}")
        # disassemble as code too
        print("   as code:")
        for ins in md.disasm(D[h - 12:h + 24], h - 12):
            print(f"     {ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")

# Also: who WRITES widget+0x8f6 (the row-measure/step callback) and who
# writes +0x8c7/+0x8cd (row count / first row) — those writers identify the
# list-type initialiser which will also install +0x8fa.
for off in (0x8f6, 0x8c7):
    pat = off.to_bytes(4, "little")
    sites = []
    start = 0
    while True:
        i = D.find(pat, start)
        if i < 0:
            break
        sites.append(i)
        start = i + 1
    print(f"\n=== dword sites of +0x{off:x}: {[hex(s) for s in sites][:12]}")
    for h in sites[:12]:
        for back in range(1, 9):
            s = h - back
            if s < 0:
                break
            got = False
            for ins in md.disasm(D[s:s + 16], s):
                if ins.address <= h < ins.address + ins.size:
                    if "0x%x" % off in ins.op_str:
                        print(f"   {h:#x}: {ins.address:#07x} {ins.mnemonic} {ins.op_str}")
                    got = True
                    break
            if got:
                break
