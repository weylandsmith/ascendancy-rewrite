#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-YAWTRIG: read the widget-class vtable at payload file offset 0x5c40
from a SAVE's runtime code bytes (notation law tNOTATION-1: never decode data
immediates from work/ascend_restored.bin; runtime bytes are ground truth).

Derivation (same as scripts/tNOTATION1_field.py):
  Memory zip member; BDA header shift H found by magic (0x280 @ +0x413,
  80 @ +0x44A); P0 = u32@DS+0x5AF0+H - 0x2B3CC (window-class vtable anchor);
  runtime linear of payload file offset X = P0 + X.

Usage: tQ11YAWTRIG_vtbl.py [hex_off ...]   (default 0x5c40)
EXIT 0 always.
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
# known code-span bounds for labeling entries
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    offs = [int(x, 16) for x in sys.argv[1:]] or [0x5C40]
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    for off in offs:
        lin = p0 + off + H
        print(f"--- vtable @ file-off {off:#x} (runtime lin {lin:#x}) ---")
        for i in range(8):
            v = struct.unpack_from("<I", mem, lin + 4 * i)[0]
            payload = v - p0
            tag = ""
            if CODE_LO <= payload < CODE_HI:
                tag = f"CODE payload-off {payload:#x}"
            elif 0 <= payload < CODE_LO:
                tag = "below code span (low image/DS?)"
            else:
                tag = "outside obj0 code span"
            print(f"  slot {i} (+{4*i:#x}): {v:#010x}  {tag}")


if __name__ == "__main__":
    main()
