#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e-RACECOUNT: what does word[state+0xd88] actually count?

STATE.md's assignment (tP19e step 2): word[state+0xd88] == 4 on saves that carry
FIVE live owner rows, so it is NOT the owner count. The candidate is "MAJOR
races". This script does not assume the candidate; it reads the word's WRITERS
out of the SAVE's runtime code bytes (tNOTATION-1 protocol: H from the BDA scan,
P0 from the DS 0x5af0 vtable anchor, capstone over [0x14bb0,0x82bb0)) and prints
each writer's surrounding basic block with absolute DS operands annotated, so
the quantity can be identified from the code that computes it.

Writers found by scripts/tNOTATION1_writes.py (46.sav, P0=0x1bf450):
  0x226c3  mov word ptr [ebp+0xd88], 0
  0x22d05  mov word ptr [eax+0xd88], dx
  0x26122  mov word ptr [edi+0xd88], ax
(the disp census keys on the small-disp form; absolute-notation writers to
DS 0x255b98 are additionally censused by scripts/tNOTATION1_field.py.)

usage: tP19e_d88_writers.py [sav] [--ctx 0x40]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
MEMBER = 0x82BB0
RACE_BASE = 0x12E16
RACE_STRIDE = 0x1EE
CNT_DS = 0x255B98          # state(0x12e10) + 0xd88
WRITERS = [0x226C3, 0x22D05, 0x26122]


def save_mem(path):
    """Returns (mem, H, p0, B). B (the MEMBER-index base used to address data in
    the Memory member) comes from scripts/r1_sav_scan.py's anchor vote, per the
    POINTER LAW — never hard-coded. p0 (guest-linear) is used only for the CODE
    span, matching scripts/tNOTATION1_writes.py."""
    mem = zipfile.ZipFile(path).read("Memory")
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    anch = build_anchors(pay)
    votes, _ = find_base(mem, anch)
    B = votes.most_common(1)[0][0]
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0, B


def annot(mn, ops, p0):
    """Annotate absolute DS operands with their DS-relative offset so the
    reader can see 0x255b98 as state+0xd88 and 0x254e18 as race row +2."""
    out = []
    for tok in ops.replace("[", " [").split():
        t = tok.strip("[]")
        try:
            v = int(t, 16)
        except ValueError:
            out.append(tok)
            continue
        if DS <= v < DS + 0x200000:
            out.append(f"{t}(DS+{v - DS:#x})")
        elif v >= p0 and (v - p0) >= MEMBER:
            out.append(f"{t}(DS+{v - p0 - MEMBER:#x})")
        else:
            out.append(tok)
    return f"{mn:<8} " + " ".join(out)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    ctx = 0x60
    for a in sys.argv[1:]:
        if a.startswith("--ctx"):
            ctx = int(a.split("=")[1], 16) if "=" in a else int(a.split("=")[-1])
    sav = args[0] if args else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0, B = save_mem(sav)
    print(f"save={os.path.basename(sav)} H={H:#x} P0={p0:#x} B={B:#x}")

    def mb(X):
        """Member-index of DS offset X (POINTER LAW: B + 0x82BB0 + X)."""
        return B + MEMBER + X

    cnt = struct.unpack_from("<H", mem, mb(CNT_DS - DS))[0]
    rows = [mem[mb(RACE_BASE) + RACE_STRIDE * i:
                mb(RACE_BASE) + RACE_STRIDE * (i + 1)] for i in range(7)]
    owner = [struct.unpack_from("<H", r, 0)[0] for r in rows]
    colour = [r[2] for r in rows]
    spec = [r[3] for r in rows]
    print(f"word[state+0xd88]={cnt}  owner={owner} colour+2={colour} spec+3={spec}")
    print(f"live owner rows (owner != 0xffff): {sum(1 for o in owner if o != 0xffff)}")

    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for w in WRITERS:
        print(f"\n=== writer {w:#x} — context {w - ctx:#x}..{w + ctx:#x} ===")
        start = w - ctx
        for ins in md.disasm(bytes(code[start - CODE_LO:start - CODE_LO + 2 * ctx]),
                             start):
            mark = "  <== WRITE" if ins.address == w else ""
            print(f"  {ins.address:#07x}  {annot(ins.mnemonic, ins.op_str, p0)}{mark}")
            if ins.address > w + ctx - 8:
                break


if __name__ == "__main__":
    main()
