#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SHIPL6-FIRE: caller census for the charge-SPEND kick 0x16de8 (and the
AI spend caller 0x25569), plus u32 cross-reference of their addresses across
the whole save image (jump tables / msg-handler tables).

Bias law (docs/re/_wip_tP10SYSROW.md F1/F4, same as tP10SHIPL2_decode.py):
  code address v            -> save member index  P0 + H + v
  jump-table blob at guest g -> member index       g + H
  table ENTRY value v        -> code/file offset    v - P0

Usage (under /home/hrethric/tools/revenv/bin/python):
  tP10SHIPL6FIRE_scan.py xref GUEST_ADDR [GUEST_ADDR ...]
  tP10SHIPL6FIRE_scan.py dump START END [grep-regex]
  tP10SHIPL6FIRE_scan.py bytes ADDR N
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


def dump(lo, hi, pat=None):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    n = 0
    for ins in md.disasm(rt(lo, hi - lo), lo):
        line = (f"  {ins.address:05x}  {ins.bytes.hex():<10} "
                f"{ins.mnemonic} {ins.op_str}"
                + (f"   ; {annotate(ins)}" if annotate(ins) else ""))
        if pat is None or re.search(pat, line):
            print(line)
            n += 1
    print(f"# {n} lines shown ({lo:#x}..{hi:#x})")


def xref(target):
    """Find E8 call rel32 to `target` in the code span, and every u32 in the
    whole image whose value converts to `target` (table entries)."""
    want_guest = P0 + target
    code = rt(CODE_LO, CODE_HI - CODE_LO)
    print(f"## xref target code 0x{target:x} (guest u32 {want_guest:#x})")
    # 1. direct E8 rel32 calls
    calls = []
    for i in range(len(code) - 5):
        if code[i] == 0xE8:
            rel = struct.unpack_from("<i", code, i + 1)[0]
            tgt = CODE_LO + i + 5 + rel
            if tgt == target:
                calls.append(CODE_LO + i)
    print(f"### E8 call sites ({len(calls)}):")
    for c in calls:
        # decode the 8 bytes before to see the edx assignment
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        md.detail = True
        pre = rt(max(CODE_LO, c - 16), 16)
        prev = [f"{x.address:05x} {x.mnemonic} {x.annotate if hasattr(x,'annotate') else x.op_str}"
                for x in md.disasm(pre, max(CODE_LO, c - 16))]
        print(f"  call@0x{c:05x}"
              + ("  prev: " + " | ".join(prev[-3:]) if prev else ""))
    # 2. u32 table entries anywhere in the image equal to the guest address
    hits = []
    for off in range(0, len(MEM) - 4, 4):
        if struct.unpack_from("<I", MEM, off)[0] == want_guest:
            hits.append(off)
    print(f"### u32 occurrences in image ({len(hits)}):")
    for off in hits[:80]:
        # classify: member index -> guest address
        if off >= P0 + H:
            guest = off - P0 - H
            kind = "code-span" if CODE_LO <= guest < CODE_HI else "data?"
            print(f"  member {off:#x} -> code/file {guest:#x} ({kind})")
        elif off >= H:
            guest = off - H
            print(f"  member {off:#x} -> DS {guest - DS:#x} (DS blob)"
                  if guest >= DS else
                  f"  member {off:#x} -> img {guest:#x}")
        else:
            print(f"  member {off:#x} (header region)")


def main():
    mode = sys.argv[1]
    print(f"# save={SAVE} H={H:#x} P0={P0:#x}")
    if mode == "dump":
        dump(int(sys.argv[2], 16), int(sys.argv[3], 16),
             sys.argv[4] if len(sys.argv) > 4 else None)
    elif mode == "xref":
        for a in sys.argv[2:]:
            xref(int(a, 16))
    elif mode == "bytes":
        print(rt(int(sys.argv[2], 16), int(sys.argv[3])).hex())


if __name__ == "__main__":
    main()
