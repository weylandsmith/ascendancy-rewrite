#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tALTCHORD-X step 2b: does the process EXIT after the pump returns?

Chain so far: pump 0x20fd4 -> ret -> caller 0x7b817 -> call 0x780ba -> indirect
through a function-pointer table (DS+0x9724 / +0x9728 / +0x972c) -> tail-jump
0x237a03. This script (a) reads the filename the tail region opens with
int 21 AH=3Dh, (b) disassembles the tail through 0x237a28, (c) finds the
callers of the pump's caller, (d) censuses DOS terminate syscalls
(int 21 with AX=4C00h / AH=4Ch) across the whole code span, since THAT is what
"return to DOS" must look like.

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
DS_RT = 0x242000

fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
MEM = zipfile.ZipFile(fs[-1]).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
CODE = MEM[P0 + H + CODE_LO: P0 + H + CODE_HI]
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={P0:#x}")


def ds(off, n):
    return MEM[DS_RT + off + H: DS_RT + off + H + n]


def dis(start, n, label):
    print(f"\n--- {label}  payload {start:#x} (runtime {P0 + start:#x}) ---")
    c = 0
    for ins in md.disasm(CODE[start - CODE_LO:], P0 + start):
        print(f"  {ins.address - P0:06x}  {ins.mnemonic:8s} {ins.op_str}")
        if (c := c + 1) >= n:
            break


def callers(target_payload):
    rel_target = P0 + target_payload
    hits = []
    for off in range(len(CODE) - 5):
        if CODE[off] != 0xE8:
            continue
        rel = struct.unpack_from("<i", CODE, off + 1)[0]
        if (P0 + CODE_LO + off + 5 + rel) == rel_target:
            hits.append(CODE_LO + off)
    print(f"\ncallers of payload {target_payload:#x}: {len(hits)} -> "
          + ", ".join(f"{h:#x}" for h in hits[:30]))


# (a) the filename the tail region opens. runtime 0x2377e8 is INSIDE the code
# span (0x2377e8 - P0 = 0x78398), so read it as code-segment bytes.
fn_rt = 0x2377E8
raw = CODE[fn_rt - P0 - CODE_LO: fn_rt - P0 - CODE_LO + 48]
print(f"\noperand at runtime {fn_rt:#x} (payload {fn_rt - P0:#x}): {raw.split(bytes([0]))[0]!r}")
print(f"raw bytes: {raw[:32].hex(' ')}")

# (b) the tail region
dis(0x785d8, 24, "runtime 0x237a28 (the tail-jump's real target)")

# (c) callers of the pump's caller (fn containing 0x7b817 starts at 0x7b7d7)
callers(0x7b7d7)

# (d) DOS terminate census: int 21 preceded within 8 bytes by an AX load of 0x4cNN
print("\n=== DOS terminate sites (int 0x21 with AX=0x4C00 / AH=0x4C) ===")
found = []
for off in range(len(CODE) - 2):
    if CODE[off] == 0xCD and CODE[off + 1] == 0x21:
        window = CODE[max(0, off - 12):off]
        # mov ax, imm16 = B8 lo hi
        for w in range(len(window) - 2):
            if window[w] == 0xB8:
                ax = window[w + 1] | (window[w + 2] << 8)
                if (ax >> 8) == 0x4C:
                    found.append((CODE_LO + off, f"mov ax,{ax:#06x}"))
                    break
        else:
            # mov ah, imm8 = B4 hh
            for w in range(len(window) - 1):
                if window[w] == 0xB4 and window[w + 1] == 0x4C:
                    found.append((CODE_LO + off, "mov ah,0x4c"))
                    break
for a, how in found[:30]:
    print(f"  payload {a:#x}  ({how})")
print(f"total terminate sites: {len(found)}")
sys.exit(0)
