#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-ESCPLANET (2026-12-25) — arbitrates the queue runner's dispatch-table
base and disassembles the case arms, from SAVE RUNTIME bytes.

WHY THIS EXISTS. The 2026-12-24 pass (docs/re/_wip_tP10PLANETESC.md F10) read
the core queue runner's jump table at file 0x55dd4 and concluded that case 3 is
0x55fcb (a message-string builder with no pop call), which produced the port's
"Escape is inert on an idle planet screen" behaviour — a user-reported
game-breaker. The table was read ONE SLOT (4 bytes) too far right.

THE ARBITRATION (this script): the dispatch is
    0x55e77  cmp  WORD [eax+ebp+0x436c], 8      ; 9 cases, 0..8
    0x55e86  jmp  dword cs:[eax*4 + 0x215220]
A correct base+conversion pair puts ALL NINE entries on instruction boundaries
of a linear disassembly of the runner body; the wrong pair does not, and its
last entry lands outside the code span. Two candidate conversions are tested:
guest-P0 (correct) and guest-P0-H (tP10SYSROW_decode.py's guest_to_file, which
is off by H for THIS table — the tNOTATION-1 two-notation problem reaching
jump-table disp32s, so NEVER trust one convention: arbitrate by boundaries).

Run under /home/hrethric/tools/revenv/bin/python.
"""
import importlib.util
import struct
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
spec = importlib.util.spec_from_file_location(
    "tP10SYSROW_decode", f"{ROOT}/scripts/tP10SYSROW_decode.py")
D = importlib.util.module_from_spec(spec)
sys.argv = ["x", "words", "0"]  # the loader only needs argv[1] to exist
spec.loader.exec_module(D)

DISP = 0x215220          # the jmp table's disp32 at code 0x55e86 (guest linear)
NCASE = 9                # 0x55e77 cmp dx,8 / ja  -> cases 0..8
RUN_LO, RUN_HI = 0x55df0, 0x56380   # the runner body (linear-decodes cleanly)


def boundaries(lo, hi):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return {i.address for i in md.disasm(D.rt(lo, hi - lo), lo)}


def arm(md, lo, hi):
    out = []
    for ins in md.disasm(D.rt(lo, hi - lo), lo):
        note = []
        for op in ins.operands:
            if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
                d = op.mem.disp & 0xFFFFFFFF
                if d >= D.DS:
                    note.append(f"[DS {d - D.DS:#x}]")
                elif d >= D.DS_LIMIT:
                    note.append(f"[DS {d - D.DS_LIMIT:#x}*(img)]")
            elif op.type == 2:
                v = op.imm & 0xFFFFFFFF
                if D.DS <= v < D.DS + 0x200000:
                    note.append(f"imm->DS {v - D.DS:#x}")
                elif D.DS_LIMIT <= v < D.DS_LIMIT + 0x200000:
                    note.append(f"imm->DS {v - D.DS_LIMIT:#x}*(img)")
        out.append(f"    {ins.address:05x}  {ins.bytes.hex():<11} "
                   f"{ins.mnemonic} {ins.op_str}"
                   + (f"   ; {' '.join(note)}" if note else ""))
        if ins.mnemonic in ("ret", "retf") or ins.mnemonic == "jmp":
            break
    return out


def main():
    print(f"# save={D.SAVE} H={D.H:#x} P0={D.P0:#x}")
    bnds = boundaries(RUN_LO, RUN_HI)
    print(f"# runner body {RUN_LO:#x}..{RUN_HI:#x}: {len(bnds)} instruction "
          f"boundaries (linear walk)")
    best = None
    for name, conv in (("guest-P0", D.P0), ("guest-P0-H", D.P0 + D.H)):
        base = DISP - conv
        targets = [struct.unpack_from("<I", D.rt(base + 4 * i, 4))[0] - conv
                   for i in range(NCASE)]
        on = [i for i, t in enumerate(targets) if t in bnds]
        print(f"  base {base:#07x} ({name}): "
              f"{' '.join(f'{t:#x}' for t in targets)}")
        print(f"      {len(on)}/{NCASE} on instruction boundary"
              + ("" if len(on) == NCASE else "  <-- REJECTED"))
        if len(on) == NCASE:
            best = (base, targets)
    if best is None:
        print("ARBITRATION FAILED")
        return 1
    base, targets = best
    print(f"\n# VERDICT: table base {base:#x} (guest-P0); "
          f"the 2026-12-24 base {base + 4:#x} shifted the table one slot LEFT")
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    print(f"\n# case arms under the correct base:")
    for i, t in enumerate(targets):
        tag = ""
        body = arm(md, t, RUN_HI)
        has_pop = any("0x57020" in ln for ln in body)
        if has_pop:
            tag = "   <<< CALLS THE SCREEN POP 0x57020"
        print(f"  case {i} -> {t:#x}{tag}")
        if has_pop:
            print("\n".join(body))
    print("\n# F10's mis-shifted reading put case 3 at 0x55fcb (the message-"
          "string builder, no pop); the REAL case 3 is 0x55ead.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
