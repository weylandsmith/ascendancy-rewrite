#!/usr/bin/env python3
"""tALTCHORD-G: resolve the Alt-G object base and the dump-surface predicate.

Reads (a) the static object at the address the gizmo accessor is called with
(0x2e110c), (b) every code/data reference to that address and to
0x2e110c-0x24db0 (the dispatcher's object base implied by `lea ebx,[ecx+0x24db0]`),
and (c) any reference to the runtime address of the gizmo allocator 0x1f8cb
(jumptable/vtable targets are DATA references, so an E8 scan misses them).
"""
import glob
import os
import re
import struct
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS_RT = 0x242000

p = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)[-1]
MEM = zipfile.ZipFile(p).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
CODE = bytes(MEM[P0 + H + CODE_LO: P0 + H + CODE_HI])
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
print(f"save={os.path.basename(p)} H={H:#x} P0={P0:#x} memlen={len(MEM):#x}")
print("self-test DS+0x1ca1=" + repr(MEM[DS_RT + 0x1ca1 + H: DS_RT + 0x1ca1 + H + 9]))


def lin(guest_linear, n):
    s = guest_linear + H
    return MEM[s:s + n]


print("\n-- static object at guest-linear 0x2e110c (gizmo accessor's eax) --")
for off in (0x2edc, 0x2ee0, 0x2ee2, 0x2ee4, 0x2ee8, 0x2eec, 0x2ede, 0x2ef0):
    b = lin(0x2E110C + off, 4)
    if len(b) < 4:
        print(f"  +{off:#x}: OOR")
        continue
    u = struct.unpack("<I", b)[0]
    print(f"  +{off:#x} (lin {0x2E110C + off:#x}): u32={u:#x} ({u}) u16lo={u & 0xffff} u16hi={u >> 16}")

print("\n-- predicate: [obj+0x2ee8] vs 0x9a6e8 --")
b = lin(0x2E110C + 0x2EE8, 4)
sz = struct.unpack("<I", b)[0] if len(b) == 4 else None
print(f"  size={sz} ({sz and hex(sz)}) >= 0x9a6e8: {sz is not None and sz >= 0x9a6e8}")

print("\n-- references to candidate immediates (code span, decoded) --")
TARGETS = {0x2E110C: "gizmo obj", 0x2BC35C: "gizmo obj - 0x24db0 (implied ecx)",
           P0 + 0x1F8CB: "allocator fn runtime", P0 + 0x1F8A4: "release fn runtime",
           P0 + 0x1F084: "accessor fn runtime", P0 + 0x1FC34: "accessor payload head"}
for tgt, label in TARGETS.items():
    hits = []
    for m in re.finditer(re.escape(struct.pack("<I", tgt)), CODE):
        i = m.start()
        decoded = None
        for back in range(1, 13):
            st = i - back
            if st < 0:
                continue
            try:
                ins = next(md.disasm(CODE[st:st + 16], P0 + st))
            except StopIteration:
                continue
            if ins.bytes != CODE[st:st + len(ins.bytes)]:
                continue
            if not (st <= i and i + 4 <= st + len(ins.bytes)):
                continue
            decoded = f"{ins.mnemonic} {ins.op_str}"
            break
        hits.append((hex(CODE_LO + i), decoded))
    print(f"  {label} {tgt:#x}: {len(hits)} code hits {hits[:8]}")

print("\n-- DATA-region references (vtable/jumptable) to those immediates --")
DATA_LO, DATA_HI = CODE_HI, min(len(MEM) - H, 0x180000)
for tgt, label in TARGETS.items():
    pat = re.compile(re.escape(struct.pack("<I", tgt)))
    hits = [m.start() + DATA_LO - (DS_RT - P0) for m in pat.finditer(MEM[H + DATA_LO:H + DATA_HI])]
    print(f"  {label} {tgt:#x}: {len(hits)} data hits (DS+offsets) {[hex(h) for h in hits[:10]]}")
