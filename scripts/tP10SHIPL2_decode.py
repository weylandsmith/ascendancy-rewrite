#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPCMD-L2: bounded runtime-byte decode of the BatModeWnd SHIP-detail
mode-2 arm (file 0x168c6) and its row painter fn 0x15218, from the SAVE's
runtime code bytes.

WHY A NEW INSTRUMENT. The restored image (work/ascend_restored.bin) is
corrupted across 0x16000..0x17000 (BLOCKED.md tNOTATION-1 defect (a): the
restore pass rewrites aligned u32s inside instruction bodies — 140 differing
bytes in this page alone), so a linear walk of the image at 0x168c6 decodes to
garbage. scripts/tP10SYSROW_decode.py decodes the code span correctly but its
jump_table() applies a SECOND +H to the entry values; docs/re/_wip_tP10SYSROW.md
F4 measured that a table ENTRY converts as `v - P0` (NOT v - P0 - H) while the
table BLOB is read at index guest+H. This script encodes that corrected rule.

Bias law (measured, _wip_tP10SYSROW.md F1/F4):
  code address v (linear == file offset for the code span)
      -> save member index  P0 + H + v
  jump-table blob at GUEST address g
      -> save member index  g + H
  table ENTRY value v (a guest address)
      -> code/file offset    v - P0

Usage (under /home/hrethric/tools/revenv/bin/python):
  tP10SHIPL2_decode.py dump START END [grep-regex]
  tP10SHIPL2_decode.py table GUEST_ADDR [N]
  tP10SHIPL2_decode.py bytes ADDR N
EXIT 0 always.
"""
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DS_LIMIT = 0x82BB0


def load():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"BDA header shift not unique ({hs})")
    H = hs[0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0, os.path.basename(fs[-1])


MEM, H, P0, SAVE = load()


def rt(addr, n):
    return MEM[P0 + H + addr: P0 + H + addr + n]


def annotate(ins):
    out = []
    for op in ins.operands:
        if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
            d = op.mem.disp & 0xFFFFFFFF
            if d >= DS:
                out.append(f"[DS {d - DS:#x}]")
            elif d >= DS_LIMIT:
                out.append(f"[DS {d - DS_LIMIT:#x}*(img)]")
            else:
                out.append(f"[{d:#x}?]")
        elif op.type == 2:
            v = op.imm & 0xFFFFFFFF
            if DS <= v < DS + 0x200000:
                out.append(f"imm->DS {v - DS:#x}")
            elif DS_LIMIT <= v < DS_LIMIT + 0x200000:
                out.append(f"imm->DS {v - DS_LIMIT:#x}*(img)")
            elif P0 <= v < P0 + 0x400000:
                out.append(f"imm->code {v - P0:#x}")
    return " ".join(out)


def table(guest, n=8):
    idx = guest + H
    out = []
    for i in range(n):
        v = struct.unpack_from("<I", MEM, idx + 4 * i)[0]
        f = v - P0 if P0 <= v < P0 + 0x400000 else None
        out.append((i, v, f))
    return out


def main():
    mode = sys.argv[1]
    print(f"# save={SAVE} H={H:#x} P0={P0:#x}")
    if mode == "dump":
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        pat = sys.argv[4] if len(sys.argv) > 4 else None
        n = 0
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        md.detail = True
        for ins in md.disasm(rt(lo, hi - lo), lo):
            line = (f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                    f"{ins.mnemonic} {ins.op_str}"
                    + (f"   ; {annotate(ins)}" if annotate(ins) else ""))
            if pat is None or re.search(pat, line):
                print(line)
                n += 1
        print(f"# {n} lines shown ({lo:#x}..{hi:#x})")
    elif mode == "table":
        for i, guest, f in table(int(sys.argv[2], 16),
                                 int(sys.argv[3]) if len(sys.argv) > 3 else 8):
            print(f"  [{i}] guest={guest:#08x} file={'-' if f is None else hex(f)}")
    elif mode == "bytes":
        a, n = int(sys.argv[2], 16), int(sys.argv[3])
        print(rt(a, n).hex())


if __name__ == "__main__":
    main()
