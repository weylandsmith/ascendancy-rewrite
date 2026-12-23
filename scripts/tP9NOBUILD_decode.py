#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-NOBUILDPOPUP: decode the vendor new-ship notice from RUNTIME code bytes.

NOTATION LAW tNOTATION-1: never read a data immediate out of
work/ascend_restored.bin — the file image carries UNRELOCATED values, so a
pointer table reads as garbage there (measured: the event-topic handler table
at 0x15eec reads 0xff25 / 0x24ff2e00 / 0xb0485 in the image — not addresses).
This script decodes from a SAVE's runtime code bytes with the pointer law
runtime_u32 = P0 + payload_file_offset (OQ-011), H from the BDA scan, P0 from
the window-class vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc) — the same
derivation as scripts/tP9MUSICPORT_decode.py.

What it prints:
  1. the event-topic handler table at 0x15eec (runtime absolute -> payload rel)
  2. the producer legs at 0x49c71..0x49cd3 (the ship build-completion notice)
  3. the 0x39117 event01 skip gate + the 0x390f7/0x39136 posts
  4. the topic handler for 0x11/0x12 as resolved from (1)
  5. the DSL format fn 0x76c79 prologue (how '@@' and %s/%d are consumed)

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
    if not fs:
        print("NO SAVES — cannot decode runtime bytes")
        return 0
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]

    def u32(addr):
        """u32 at payload-relative addr from RUNTIME code bytes."""
        return struct.unpack_from("<I", code, addr - CODE_LO)[0]

    def rel(absval):
        """runtime absolute -> payload-relative addr (None if not code)."""
        r = absval - p0
        return r if CODE_LO <= r < CODE_HI else None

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

    def disasm(lo, hi, label):
        print(f"\n--- {label} {lo:#x}..{hi:#x} (RUNTIME code bytes) ---")
        try:
            for ins in md.disasm(bytes(code[lo - CODE_LO:hi - CODE_LO]), lo):
                print(f"  {ins.address:#07x}  {ins.mnemonic:8s} "
                      f"{ins.op_str:36s} {annotate(ins)}")
        except Exception as e:  # noqa: BLE001
            print(f"  (decode stopped: {e})")

    # 1. the topic handler table -------------------------------------------------
    print("\n=== 1. EVENT-TOPIC HANDLER TABLE (jmp [edi+0x15eec] at 0x2ac1e) ===")
    print("    runtime absolute -> payload-relative handler; slot = topic id")
    tbl = []
    for t in range(0x1a):
        v = u32(0x15eec + t * 4)
        r = rel(v)
        tbl.append((t, v, r))
        print(f"  topic {t:#04x} ({t:2d}) -> abs {v:#010x} -> handler "
              f"{('#%07x' % r) if r else 'NOT-CODE'}")

    # 2. producer legs ----------------------------------------------------------
    disasm(0x49c71, 0x49d17, "2a ship build-completion notice legs (0x49c71)")
    disasm(0x390e0, 0x39150, "2b event01 skip gate + posts (0x390e0)")

    # 3. resolved handlers for the notice topics --------------------------------
    for t in (0x10, 0x11, 0x12, 0x01):
        r = tbl[t][2]
        if r:
            disasm(r, min(r + 0x120, CODE_HI), f"3 topic {t:#02x} handler")

    # 4. the DSL formatter ------------------------------------------------------
    disasm(0x76c79, 0x76d40, "4 DSL format fn 0x76c79 prologue")
    return 0


if __name__ == "__main__":
    sys.exit(main())
