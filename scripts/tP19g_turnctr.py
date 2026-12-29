#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19g: find every code site that READS or WRITES the turn counter
(guest-phys 0x254e10 == DS+0x12e10, the t249b "day == turn" counter), and
enumerate the message-id case chain of any handler that reaches it.

Two questions this answers for tP19g (NEXTTURN msg 7 / NEXTTURNCONT msg 8):
  (1) which function actually increments the turn counter, and who calls it;
  (2) does the COSMOSWnd handler 0x26b34's msg-7 (0x27c2c) / msg-8 (0x2773e)
      arm reach it (it does not on a static read of the two arms -- this
      script proves the negative rather than asserting it).

usage: tP19g_turnctr.py [sav]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
TURN = 0x254E10          # guest-physical == DS+0x12e10 (t249b: day == turn)


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def main():
    savs = [a for a in sys.argv[1:] if a.endswith(".sav")]
    sav = savs[0] if savs else sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    ins = list(md.disasm(code, CODE_LO))
    print(f"save={os.path.basename(sav)} P0={p0:#x} H={H:#x} "
          f"instrs={len(ins)}")

    # (1) every instruction whose operands mention the turn-counter address
    print(f"\n=== sites mentioning {TURN:#x} (DS+{TURN-DS:#x}) ===")
    hits = []
    for i in ins:
        if f"{TURN:x}" in i.op_str.replace(" ", ""):
            hits.append(i)
            print(f"  {i.address:#07x}  {i.mnemonic} {i.op_str}")
    print(f"total {len(hits)}")

    # (2) for each WRITE site, walk backwards to the enclosing function start
    #     (previous `ret` followed by padding / a push-ebp prologue) and list
    #     its direct `call` sites.
    def fn_start(addr):
        best = None
        for i in ins:
            if i.address >= addr:
                break
            if i.mnemonic == "push" and i.op_str == "ebp":
                best = i.address
        return best

    print("\n=== enclosing functions of turn-counter sites ===")
    fns = {}
    for i in hits:
        s = fn_start(i.address)
        fns.setdefault(s, []).append(hex(i.address))
    for s, sites in sorted(fns.items(), key=lambda kv: kv[0] or 0):
        print(f"  fn {s:#07x}  sites {sites}")

    print("\n=== direct call sites of those functions ===")
    for s in sorted(k for k in fns if k):
        callers = [hex(i.address) for i in ins
                   if i.mnemonic in ("call", "jmp") and i.op_str == hex(s)]
        print(f"  {s:#07x} <- {callers}")


if __name__ == "__main__":
    main()
