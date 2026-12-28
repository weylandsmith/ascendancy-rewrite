#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d: find the PRODUCER of the race-filter strip's face-frame index.

Static premise (docs/re/_wip_t425.md F2/F3):
  0x29967  mov  dl,[esp+0x54]      ; running bit 1<<i
  0x29976  mov  cl,[eax+0xd8]      ; COSMOSWnd race-visible mask
  0x2997c  test edx,ecx ; je skip  ; bit i clear -> skip race i's records
  0x29980  mov  al,[ebp+0x12e18]   ; RACE RECORD byte +2 (row 0x12e16+0x1ee*i)
  0x29986  shl  al,2
  0x2998b  add  al,0x13            ; colour index 0x13 + 4*byte(+2)  (star paint)

That is the STAR-PAINT colour consumer. The STRIP face producer has to convert
the same byte(+2) into a 1starmap frame number; windows.txt gives the
RACE<N>CONTROL SHAPEFRAME column 20/25/30/35/40/45/50 = 20 + 5*i, so the
candidate producer is a `*5` (lea/imm 5) over byte(+2), or a table of the seven
frame numbers.

Method (tNOTATION-1 notation law): decode from the SAVE's runtime code bytes,
never from work/ascend_restored.bin. H from the BDA scan, P0 from the
window-class vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc).

Searches:
  A. all `imul r, r, 5` / `imul r, [mem], 5` / `* 5` forms in the code span
  B. every code-site whose immediate equals 20..50 step 5 AND is near a
     0x12e16/0x12e18 reference (within +-0x200 bytes)
  C. disassembly of the 0x29900..0x29a40 window (the known mask consumer) with
     absolute DS operands annotated
  D. data scan: a 7*dword or 7*word table whose values are 20,25,...,50 in the
     DS data span, and any 7-entry table indexed by byte(+2).
"""
import glob
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    # ---- A: every *5 form in the code span -------------------------------
    mul5 = []
    refs = []           # code sites referencing 0x12e16..0x12e20
    for ins in md.disasm(code, CODE_LO):
        s = ins.mnemonic + " " + ins.op_str
        if "0x5," in s + "," or s.endswith(", 5") or ", 5" in s:
            if ins.mnemonic.startswith("imul") or ins.mnemonic.startswith("mul"):
                mul5.append((ins.address, s))
        for op in ins.operands:
            if op.type == ins.operands[0].type and "0x12e1" in s:
                refs.append((ins.address, s))
                break
    print(f"\nA. imul-by-5 sites in code: {len(mul5)}")
    for a, s in mul5[:80]:
        print(f"   {a:#07x}  {s}")
    print(f"\nB. sites referencing 0x12e1x: {len(refs)}")
    for a, s in refs[:120]:
        print(f"   {a:#07x}  {s}")

    # ---- C: the known mask consumer window -------------------------------
    print("\nC. disasm 0x29900..0x29a60")
    for ins in md.disasm(code[0x29900 - CODE_LO: 0x29a60 - CODE_LO], 0x29900):
        print(f"   {ins.address:#07x}  {ins.mnemonic} {ins.op_str}")

    # ---- D: data tables of 7 values 20,25,...,50 -------------------------
    data = mem[p0 + H + 0x82BB0: p0 + H + DS + 0x40000]
    base_off = p0 + H + 0x82BB0
    pat_w = struct.pack("<7H", *range(20, 55, 5))
    pat_d = struct.pack("<7I", *range(20, 55, 5))
    pat_b = bytes(range(20, 55, 5))
    for name, pat in (("word7", pat_w), ("dword7", pat_d), ("byte7", pat_b)):
        idxs = []
        start = 0
        while True:
            k = data.find(pat, start)
            if k < 0:
                break
            idxs.append(base_off + k)
            start = k + 1
        print(f"\nD. {name} table 20,25,..,50: {[hex(x) for x in idxs]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
