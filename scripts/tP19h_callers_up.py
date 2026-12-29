#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19h: walk the caller chain UP from the day-incrementer's caller.

tP19h F3 found the incrementer (fn 0x24f24, `inc` at 0x252d7 through ebp=&day)
and F5 found its single call site 0x55f06. D46 needs the TRIGGER, so this walks
upward: enclosing function of a given address, then every `call` to that entry,
recursively, printing each level's entry bytes so a message-handler shape
(msg id in edx/stack, window-record argument) is visible in the output.

usage: tP19h_callers_up.py [entry_hex] [depth]
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def annot(x, p0):
    out = []
    for tok in x.op_str.replace("[", " [").split():
        t = tok.strip("[]")
        try:
            v = int(t, 16)
        except ValueError:
            out.append(tok)
            continue
        out.append(f"{t}(DS+{v - DS:#x})" if DS <= v < DS + 0x200000 else tok)
    return f"{x.mnemonic} " + " ".join(out)


def main():
    target = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x55f06
    depth = int(sys.argv[2]) if len(sys.argv) > 2 else 4
    sav = sorted([f"{ROOT}/work/r1/playcap/save/{f}" for f in
                  os.listdir(f"{ROOT}/work/r1/playcap/save")
                  if f.endswith(".sav")], key=os.path.getmtime)[-1]
    mem, H, p0 = save_mem(sav)
    code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    ins, a = [], CODE_LO
    while a < CODE_HI:
        got = False
        for x in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
            got = True
            ins.append(x)
            a = x.address + x.size
        if not got:
            a += 1
    addrs = [x.address for x in ins]
    idx = {x.address: n for n, x in enumerate(ins)}
    print(f"save={os.path.basename(sav)} P0={p0:#x} decoded={len(ins)} "
          f"start={target:#x} depth={depth}")

    def enclosing(addr):
        """Function entry = instruction after the nearest preceding ret."""
        if addr not in idx:
            return None
        n = idx[addr]
        for j in range(n - 1, max(0, n - 4000), -1):
            if ins[j].mnemonic in ("ret", "retf", "iret") and j < n - 1:
                return addrs[j + 1]
        return addrs[0]

    def callers(entry):
        return [x.address for x in ins
                if x.mnemonic in ("call", "jmp") and x.operands and
                x.operands[0].type == X86_OP_IMM and x.operands[0].imm == entry]

    cur = enclosing(target)
    seen = set()
    for lvl in range(depth):
        print(f"\n=== LEVEL {lvl}: fn {cur:#x} (enclosing fn of the level-{lvl-1} "
              f"call site) ===")
        n = idx[cur]
        print("  entry bytes:")
        for x in ins[n:n + 14]:
            print(f"    {x.address:#08x}  {annot(x, p0)}")
        cs = callers(cur)
        print(f"  {len(cs)} direct call/jmp sites -> "
              + ", ".join(f"{c:#x}" for c in cs[:20]))
        if cur in seen:
            print("  (already visited: recursion cycle, stopping)")
            break
        seen.add(cur)
        if not cs:
            print("  NO DIRECT CALLERS. If this is a window-class handler it is "
                  "reached through a vtable/jump table: search DATA for the "
                  f"literal {cur + p0:#x} (runtime form) as a pointer.")
            pat = struct.pack("<I", cur + p0)
            hits, s = [], 0
            while True:
                i = mem.find(pat, s)
                if i < 0:
                    break
                rt = i - H
                hits.append(rt)
                s = i + 1
            data_hits = [h for h in hits
                         if not (p0 + CODE_LO <= h < p0 + CODE_HI)]
            print(f"    data occurrences of {cur + p0:#x}: {len(data_hits)} -> "
                  + ", ".join((f"DS+{h - DS:#x}" if DS <= h < DS + 0x200000
                               else f"runtime {h:#x}") for h in data_hits[:20]))
            break
        cur = enclosing(cs[0])
        if cur is None:
            break


if __name__ == "__main__":
    main()
