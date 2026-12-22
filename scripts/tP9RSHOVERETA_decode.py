#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-RSHOVERETA: decode the vendor research DAYS-line leg from LIVE SAVE
BYTES (notation law tNOTATION-1: never read a data immediate out of
work/ascend_restored.bin).

Targets (all from docs/re/_wip_t631RSART.md F4 step 6, live-byte cites):
  0x488f4..0x489b5  the pane's days-line leg (calls 0x46de0 then 0x47010,
                    selects static #123 '(No Progress)' vs #124 '(%d day%s)')
  0x46de0           progress getter (0x2b6744, race)
  0x47010           DAYS fn: (studied row, cost word[row+0x3e]) -> days or
                    0xffff   <-- THE UNMEASURED RATE LAW
Derivation of H and P0 is verbatim from scripts/tP9MUSICPORT_decode.py (BDA
scan; window-class vtable anchor DS 0x5af0 entry0 == P0 + 0x2b3cc).

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
"""
import glob
import os
import struct
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    import zipfile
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
    if not fs:
        print("NO SAVES")
        return
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    def annotate(ins):
        """Print each absolute operand with its TRUE DS offset."""
        out = []
        for op in ins.operands:
            if op.type == 3:  # memory
                d = op.mem
                if d.base == 0 and d.index == 0 and d.disp != 0:
                    disp = d.disp & 0xFFFFFFFF
                    if CODE_LO <= disp < DS:
                        out.append(f"[{disp:#x}=P0+{disp:#x}]")
                    elif disp >= DS:
                        out.append(f"[DS+{disp - DS:#x}]")
                    else:
                        out.append(f"[{disp:#x}]")
                else:
                    out.append(str(ins.reg_name(d.base) if d.base else "?"))
            elif op.type == 2:
                v = op.imm & 0xFFFFFFFF
                out.append(f"0x{v:x}")
            else:
                out.append(ins.op_str)
        return " ".join(out)

    def dump(lo, hi, label):
        print(f"\n===== {label}  {lo:#x}..{hi:#x} =====")
        for ins in md.disasm(code[lo - CODE_LO: hi - CODE_LO], lo):
            ann = annotate(ins)
            print(f"{ins.address:#07x}  {ins.bytes.hex():<20} "
                  f"{ins.mnemonic} {ins.op_str}"
                  + (f"    ; {ann}" if ann != ins.op_str else ""))

    for lo, hi, label in (
        (0x488f4, 0x489c0, "PANE DAYS-LINE LEG"),
        (0x47010, 0x470f0, "DAYS FN 0x47010"),
        (0x46de0, 0x46e60, "PROGRESS GETTER 0x46de0"),
    ):
        try:
            dump(lo, hi, label)
        except Exception as e:  # noqa: BLE001
            print(f"{label}: DECODE FAILED {e}")


if __name__ == "__main__":
    main()
    sys.exit(0)
