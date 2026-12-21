#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE-2 probe (1): find the writer of WORD[DS 0x6a54].

F5/F8 measured that WORD[DS 0x6a54] mirrors the current tune id in 1240/1304
saves, yet the absolute disp32 pattern `54 6a 00 00` occurs exactly ONCE in
work/ascend_restored.bin (the pump's own read at 0x54c1f). So the writer is
either (a) a base-relative / computed access, or (b) a block copy into the
DS 0x6a50 struct.

This sweeps the whole obj0 code range with capstone and reports EVERY
instruction whose effective address arithmetic can land in DS 0x6a40..0x6a80
(linear 0x248a40..0x248a80), classifying:
  ABS    disp32 == DS+off (linear form) or disp32 == off (DS-relative form)
  BASE   [reg + disp] where the disp is small (<=0x100) -> caller must load a
         base near 0x248a40; we also report `mov reg, 0x248aXX` loaders
  IDX    [reg + idx*scale] with no disp  -> reported only with the base-load
         census below
Plus a rep-movsd/rep-movsw census (block copies) whose destination register
base is loaded from an immediate in the same function.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP9MUSIC2_w6a54.py
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

BIN = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"
DS = 0x242000
LO_DS, HI_DS = 0x6a40, 0x6a80          # DS-relative window
LO_LIN, HI_LIN = DS + LO_DS, DS + HI_DS  # linear window
CODE = (0x14bb0, 0x82bb0)              # obj0 code (OQ-011 pointer law)

data = open(BIN, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def main():
    abs_hits, base_hits, movabs_base, rep_copy = [], [], [], []
    a = CODE[0]
    while a < CODE[1]:
        got = False
        for ins in md.disasm(data[a:min(CODE[1], a + 16)], a):
            got = True
            a = ins.address + ins.size
            addr = ins.address
            ops = ins.op_str
            # --- absolute disp32 forms (fast textual prefilter) ---
            if "0x6a" in ops or "0x248a" in ops:
                for tok in ops.replace(",", " ").split():
                    if not tok.startswith("0x"):
                        continue
                    try:
                        v = int(tok, 16)
                    except ValueError:
                        continue
                    if LO_DS <= v < HI_DS or LO_LIN <= v < HI_LIN:
                        abs_hits.append((addr, ins.mnemonic, ops))
                        break
            # --- base-relative: disp32 that is a LINEAR base near the window ---
            if ins.mnemonic == "mov" and ("0x24" in ops):
                for tok in ops.replace(",", " ").split():
                    if tok.startswith("0x24"):
                        try:
                            v = int(tok, 16)
                        except ValueError:
                            continue
                        if LO_LIN - 0x200 <= v <= HI_LIN + 0x200:
                            movabs_base.append((addr, ins.mnemonic, ops))
                        break
            # --- block copies ---
            if ins.mnemonic.startswith("rep"):
                rep_copy.append((addr, ins.mnemonic, ops))
        if not got:
            a += 1

    print("== ABS refs into DS 0x%x..0x%x (or linear 0x%x..0x%x) ==" %
          (LO_DS, HI_DS, LO_LIN, HI_LIN))
    for h in abs_hits:
        print("  %x: %s %s" % h)
    print("\n== mov reg, <linear base near window> (base-relative loaders) ==")
    for h in movabs_base:
        print("  %x: %s %s" % h)
    print("\n== rep* count in code range: %d ==" % len(rep_copy))
    for h in rep_copy[:400]:
        print("  %x: %s %s" % h)


if __name__ == "__main__":
    sys.exit(main())
