#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SYSROW-CONSUMER: whole-code-span census of every site that can WRITE a
handler into the msg-route table slots, and every direct call to the two
setter fns. Answers the F10/F11 seam question "is slot +0x30f0 filled only at
boot?" statically, so the live rig arms the right legs.

Route table (measured F10): entry = mgr + id*142 + 0x3064, stride 142.
  +0x30ec handler A (dispatcher fn 0x56fdb)
  +0x30f0 handler B (dispatcher fn 0x56e10)
Setters measured at boot: fn 0x57464 (writes +0x30ec), fn 0x57484 (+0x30f0).

Usage (revenv python):
  tP10SYSROW3_slots.py writers          # generic disp32-slot store census
  tP10SYSROW3_slots.py callers ADDR     # E8/E9 sites calling ADDR
  tP10SYSROW3_slots.py reads ADDR       # insns referencing DS imm ADDR
Run under /home/hrethric/tools/revenv/bin/python.
"""
import re
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SYSROW_decode as D  # noqa: E402

CODE_LO, CODE_HI = D.CODE_LO, D.CODE_HI


def sweep():
    """Yield (addr, mnemonic, op_str, bytes) over the whole code span,
    restarting at addr+1 on any decode gap (CAPSTONE WHOLE-PAYLOAD SWEEP LAW,
    tSYSSCR-9E)."""
    m = Cs(CS_ARCH_X86, CS_MODE_32)
    data = D.MEM[D.P0 + D.H + CODE_LO: D.P0 + D.H + CODE_HI]
    n = len(data)
    a = 0
    while a < n:
        got = False
        for ins in m.disasm(data[a:a + 15], CODE_LO + a):
            yield ins.address, ins.mnemonic, ins.op_str, ins.bytes
            a = ins.address - CODE_LO + ins.size
            got = True
            break
        if not got:
            a += 1


def writers():
    pat = re.compile(r"0x30e c|0x30f0", re.I)
    hits = []
    for addr, mn, ops, by in sweep():
        if not ops:
            continue
        # any memory operand mentioning +0x30ec / +0x30f0
        m = re.search(r"\+ 0x30e c?\b", ops) or re.search(r"\+ 0x30f0\b", ops)
        if not m:
            continue
        store = mn.startswith("mov") or mn.startswith("mov") or "mov" in mn
        hits.append((addr, mn, ops, "STORE" if store and ops.split(",")[0].strip().startswith(("word", "dword", "byte", "e", "r")) or ("ptr" in ops.split(",")[0] and "ptr" in ops) else "read?"))
    return hits


def callers(target):
    out = []
    for addr, mn, ops, by in sweep():
        if mn in ("call", "jmp") and ops.startswith("0x"):
            try:
                if int(ops, 16) == target:
                    out.append((addr, mn, ops))
            except ValueError:
                pass
    return out


if __name__ == "__main__":
    mode = sys.argv[1]
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x} code {CODE_LO:#x}..{CODE_HI:#x}")
    if mode == "writers":
        rows = writers()
        for addr, mn, ops, kind in rows:
            print(f"  {addr:05x}  {mn:<8} {ops:<38} {kind}")
        print(f"# {len(rows)} sites touching +0x30ec/+0x30f0 in the code span")
    elif mode == "callers":
        t = int(sys.argv[2], 16)
        rows = callers(t)
        for addr, mn, ops in rows:
            print(f"  {addr:05x}  {mn} {ops}")
        print(f"# {len(rows)} direct call/jmp sites to {t:#x}")
    elif mode == "reads":
        t = int(sys.argv[2], 16)
        rows = []
        for addr, mn, ops, by in sweep():
            if hex(t) in ops:
                rows.append((addr, mn, ops))
        for addr, mn, ops in rows:
            print(f"  {addr:05x}  {mn:<8} {ops}")
        print(f"# {len(rows)} insns referencing {t:#x}")
