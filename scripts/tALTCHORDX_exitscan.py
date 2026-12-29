#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tALTCHORD-X step 3: two honesty probes for the Alt-X chain.

(a) HOW the Alt-X arm is reached: no jcc/jmp in the ALT tree targets runtime
    0x214217 (payload 0x54dc7), so it must be a JUMP-TABLE entry. Scan the whole
    code span for 32-bit LE == 0x214217 and print the table base + the index of
    each hit, then decode the dispatcher that indexes it.
(b) HOW MANY process-exit paths the image has. The exit leg ends in
    `mov ah,0x4c / int 0x21` at payload 0x785eb. Census EVERY int 0x21 and
    int 0x20 site and classify by the nearest preceding AX/AH loader, so the
    "sole DOS terminate" claim is bounded by a stated method rather than
    asserted.

Run under /home/hrethric/tools/revenv/bin/python. EXIT 0 always.
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS_RT = 0x242000

fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
MEM = zipfile.ZipFile(fs[-1]).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]
print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={P0:#x}")

TARGET_RT = 0x214217  # the Alt-X arm (payload 0x54dc7)
print(f"\n(a) table entries equal to runtime {TARGET_RT:#x} (Alt-X arm):")
hits = [CODE_LO + o for o in range(len(CODE) - 4)
        if struct.unpack_from("<I", CODE, o)[0] == TARGET_RT]
for h in hits:
    # print the surrounding u32 table so the index/base is visible
    base = h - (h % 4)
    vals = [struct.unpack_from("<I", CODE, base + 4 * k)[0] for k in range(8)]
    idx = [f"{v:#x}" for v in vals]
    print(f"  payload {h:#x} (runtime {P0 + h:#x}); table window "
          f"{base:#x}: {' '.join(idx)}")

print(f"\n(a2) sibling arm targets for scancodes near 0x2d: same table window")
for h in hits:
    base = h - (h % 4)
    for k in range(-6, 8):
        v = struct.unpack_from("<I", CODE, base + 4 * k)[0]
        if (P0 + CODE_LO) <= v < (P0 + CODE_HI):
            print(f"  table[{base:#x}{k:+d}] = {v:#x} -> payload {v - P0:#x}")

print("\n(b) DOS terminate census over the whole code span:")
int21 = []
for o in range(len(CODE) - 2):
    if CODE[o] == 0xCD and CODE[o + 1] == 0x21:
        int21.append(CODE_LO + o)
    elif CODE[o] == 0xCD and CODE[o + 1] == 0x20:
        print(f"  int 0x20 at payload {CODE_LO + o:#x}")
print(f"  total int 0x21 sites: {len(int21)}")
term = []
for a in int21:
    win = CODE[max(0, a - 16) - CODE_LO if a > CODE_LO else 0:a - CODE_LO]
    how = None
    for w in range(len(win) - 2, -1, -1):
        if win[w] == 0xB8:  # mov ax, imm16
            ax = win[w + 1] | (win[w + 2] << 8)
            how = f"mov ax,{ax:#06x}"
            break
        if win[w] == 0xB4:  # mov ah, imm8
            how = f"mov ah,{win[w + 1]:#04x}"
            break
    if how and (how.startswith("mov ah,0x4c") or how.startswith("mov ax,0x4c")):
        term.append((a, how))
print(f"  sites whose nearest preceding AX/AH loader is 0x4C (terminate): "
      f"{len(term)}")
for a, how in term:
    print(f"    payload {a:#x}  runtime {P0 + a:#x}  ({how})")
print("  (unclassified int 0x21 sites are other DOS services: file I/O, "
      "timer, etc.)")
sys.exit(0)
