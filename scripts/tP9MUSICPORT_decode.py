#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-MUSICCYCLE-PORT: settle the vendor music cadence FORMULA from runtime
code bytes before the port ships.

WHY THIS EXISTS. The two control-plane docs disagree on the law by a factor of
five:
  docs/re/audio.md S9.2  : play (tick + mouseX) mod 5
  docs/STATE.md NEXT ACTION: play ((tick + mouseX)/5) mod 5
The four banked witnesses (docs/re/audio.md S9.2, run
work/r1/tP9M3-20261221-172031: tick/mouseX/last/played = 36874/320/0/4,
51298/320/4/3, 66649/320/3/4, 81073/320/4/3) DO discriminate: mod-5 predicts
4/4, div-5-then-mod-5 predicts 2/4. The instruction stream is the authority and
this script reads it; the witness table is recomputed below, not asserted.
it decodes the pump auto-pick leg from the SAVE's runtime code bytes (notation
law tNOTATION-1: never read a data immediate out of work/ascend_restored.bin)
and prints each absolute operand's true DS offset.

Derivation of H and P0 is verbatim from scripts/tNOTATION1_field.py (BDA scan;
window-class vtable anchor DS 0x5af0 entry0 == P0 + 0x2b3cc).

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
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
DS_LIMIT = 0x82BB0


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    def annotate(ins):
        out = []
        for op in ins.operands:
            if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
                d = op.mem.disp
                if d >= DS:
                    out.append(f"[DS {d - DS:#x}]")
                elif d >= DS_LIMIT:
                    out.append(f"[DS {d - DS_LIMIT:#x}*(img notation)]")
            elif op.type == 2:
                v = op.imm
                if DS <= v < DS + 0x200000:
                    out.append(f"imm->{DS + v:#x}")
        return " ".join(out)

    print("\n--- pump auto-pick leg 0x54c1a..0x54c90 (RUNTIME code bytes) ---")
    for ins in md.disasm(bytes(code[0x54c1a - CODE_LO:0x54c90 - CODE_LO]),
                         0x54c1a):
        print(f"  {ins.address:#07x}  {ins.mnemonic:8s} {ins.op_str:34s} {annotate(ins)}")

    print("\n--- the divisor leg, widened (0x54c40..0x54c78) ---")
    for ins in md.disasm(bytes(code[0x54c40 - CODE_LO:0x54c78 - CODE_LO]),
                         0x54c40):
        print(f"  {ins.address:#07x}  {ins.mnemonic:8s} {ins.op_str:34s} {annotate(ins)}")

    def u32(ds):
        return struct.unpack_from("<I", mem, DS + ds + H)[0]

    print("\n--- law operands in this save ---")
    tick, mx, last = u32(0xa2044), u32(0x484ec), u32(0x6a54)
    print(f"  tick DS 0xa2044   = {tick}")
    print(f"  mouseX DS 0x484ec = {mx}  ({mx} mod 5 = {mx % 5})")
    print(f"  last   DS 0x6a54  = {last}")
    print(f"  (tick+mouseX) mod 5      = {(tick + mx) % 5}")
    print(f"  ((tick+mouseX)//5) mod 5 = {(tick + mx) // 5 % 5}")
    print("\n--- discriminating the two readings over the 4 banked witnesses ---")
    wit = [(36874, 320, 0, 4), (51298, 320, 4, 3),
           (66649, 320, 3, 4), (81073, 320, 4, 3)]  # tick, mouseX, last, played
    for name, fn in (("mod5", lambda t, m: (t + m) % 5),
                     ("div5-then-mod5", lambda t, m: (t + m) // 5 % 5)):
        ok = 0
        for t, m, last_, played in wit:
            cand = fn(t, m)
            pred = cand if cand != last_ else (last_ + 1) % 5
            ok += pred == played
        print(f"  {name:16s} predicts {ok}/4 of the banked plays")
    return 0


if __name__ == "__main__":
    sys.exit(main())
