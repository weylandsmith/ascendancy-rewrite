#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 2: disassemble the *5 candidate sites and hunt the strip painter.

Sites of interest from tP19d_frame_producer.py A:
  0x1d4cf 0x2acdd 0x2ad59 0x2add5 0x2ae35 0x2b257 0x2b291  (imul r, [r+0x16], 5)
  0x32028 imul ebx, ebx, 5
Also hunts: lea r,[r+r*4] (x5), and every code site with immediate 20..50 step 5
whose surrounding +-0x120 bytes reference 0x12e16/0x12e18 or the msg-62 handler
region 0x278xx.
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


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError("BDA shift not unique")
    return mem, hs[0]


def dump(code, md, lo, hi, label):
    print(f"\n=== {label}  {lo:#07x}..{hi:#07x}")
    for ins in md.disasm(code[lo - CODE_LO: hi - CODE_LO], lo):
        print(f"   {ins.address:#07x}  {ins.mnemonic} {ins.op_str}")


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True

    # x5 via lea, and *5 immediates of any mnemonic
    x5 = []
    imm5_step = []
    for ins in md.disasm(code, CODE_LO):
        s = ins.mnemonic + " " + ins.op_str
        if "*5" in s or s.endswith(", 5"):
            x5.append((ins.address, s))
        for op in ins.operands:
            if op.type == 3 and 20 <= op.imm <= 50 and op.imm % 5 == 0:
                imm5_step.append((ins.address, s))
    print(f"\nlea/x5 or ',5' sites: {len(x5)}")
    for a, s in x5:
        print(f"   {a:#07x}  {s}")
    print(f"\nimmediate in {{20,25,...,50}} sites: {len(imm5_step)}")
    for a, s in imm5_step[:60]:
        print(f"   {a:#07x}  {s}")

    for lo, hi, label in ((0x31fa0, 0x32070, "imul ebx,ebx,5 site"),
                          (0x1d470, 0x1d510, "0x1d4cf site"),
                          (0x2ac90, 0x2ad00, "0x2acdd site")):
        dump(code, md, lo, hi, label)
    return 0


if __name__ == "__main__":
    sys.exit(main())
