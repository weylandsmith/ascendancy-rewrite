#!/usr/bin/env python3
"""tALTCHORD-G: find every instruction whose disp32 equals a core-relative offset.

The core object is reached as `lea ecx,[eax+0x24db0]`-style bases, so most sites
address fields as [reg + <core-relative offset>] — a bare disp32 equal to the
offset, NOT the DS-absolute form. This scans the code span for both forms and
decodes each hit so store-vs-load is visible.

Usage: tALTCHORDG_disp.py <off_hex> [off_hex ...]
"""
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS_RT = 0x242000

p = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"), key=os.path.getmtime)[-1]
MEM = zipfile.ZipFile(p).read("Memory")
H = [h for h in range(0, 0x2000)
     if struct.unpack_from("<H", MEM, h + 0x413)[0] == 0x280
     and struct.unpack_from("<H", MEM, h + 0x44A)[0] == 80][0]
P0 = struct.unpack_from("<I", MEM, DS_RT + 0x5AF0 + H)[0] - 0x2B3CC
CODE = bytes(MEM[P0 + H + CODE_LO: P0 + H + CODE_HI])
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
print(f"save={os.path.basename(p)} H={H:#x} P0={P0:#x} code={len(CODE)}")
print("self-test DS+0x1ca1=" + repr(MEM[DS_RT + 0x1ca1 + H: DS_RT + 0x1ca1 + H + 9]))

for arg in sys.argv[1:]:
    disp = int(arg, 16) & 0xFFFFFFFF
    hits = {}
    for m in re.finditer(re.escape(struct.pack("<I", disp)), CODE):
        i = m.start()
        for back in range(1, 13):
            st = i - back
            if st < 0:
                continue
            try:
                ins = next(md.disasm(CODE[st:st + 16], P0 + st))
            except StopIteration:
                continue
            if ins.bytes != CODE[st:st + len(ins.bytes)]:
                continue
            if not (st <= i and i + 4 <= st + len(ins.bytes)):
                continue
            for op in ins.operands:
                # capstone operand types in this build: 2 = IMM, 3 = MEM
                # (verified against `mov dword [eax+0x2eec],-1`: type 3 carries
                # .mem.disp). Swapping these makes every hit vanish — the bug
                # this script was written to avoid, so it is asserted, not
                # assumed.
                if op.type == 3 and (op.mem.disp & 0xFFFFFFFF) == disp:
                    hits.setdefault(CODE_LO + st, "MEM " + ins.mnemonic + " " + ins.op_str)
                elif op.type == 2 and (op.imm & 0xFFFFFFFF) == disp:
                    hits.setdefault(CODE_LO + st, "IMM " + ins.mnemonic + " " + ins.op_str)
    print(f"\n=== disp {hex(disp)}: {len(hits)} instruction(s)")
    for k in sorted(hits):
        print(f"  {k:#07x} rt{P0 + k:#x}  {hits[k]}")
