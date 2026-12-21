#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE-2: writer census for the pump's fields, done on RUNTIME code.

WHY RUNTIME BYTES (see tP9MUSIC2_census_fixed.py's header): the restored
Ghidra image carries data immediates in two notations, so a disp32 scan of it
finds only some of the sites. The save state's code bytes are the loader's
output and are unambiguous. Decode rule used here (OQ-011 pointer law):
    v >= 0x242000 and v < 0x242000+0x200000  -> DS = v - 0x242000
    v <  0x82bb0                             -> DS = v            (link-time)
    v >=  P0 and v - P0 >= 0x82bb0           -> DS = v - P0 - 0x82bb0
Targets: the audio object's play-state fields (obj base 0x2ba638 == DS 0x78638)
    +0x223 (DS 0x7885b)  "device/stream open"  -1 when open
    +0x227 (DS 0x7885f)  "tune playing"        -1 while playing, 0 = re-arms pump
    +0x22b (DS 0x78863)  driver-ready           0 = ready
    DS 0x6a54            pump's last-tune word (sole writer 0x54c81)
    DS 0x6a52            pump's request word (>>16)
EXIT 0 always (descriptive census).
"""
import re
import struct
import sys
import zipfile
import glob
import os

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
DS_LIMIT = 0x82bb0
CODE = (0x14bb0, 0x82bb0)
TARGETS = {0x7885b: "obj+0x223 open",
           0x7885f: "obj+0x227 playing",
           0x78863: "obj+0x22b ready",
           0x78843: "obj+0x20b stream-svc guard",
           0x7886f: "obj+0x237",
           0x78d34: "obj+0x6fc CURRENT TUNE",
           0x6a54: "pump last-tune",
           0x6a52: "pump request",
           0x6a58: "pump volume ramp"}


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = bda_h(mem)[0]
    P0 = struct.unpack_from("<I", mem, DS + 0x5af0 + H)[0] - 0x2b3cc
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={P0:#x}")
    code = mem[P0 + H + CODE[0]: P0 + H + CODE[1]]
    md = Cs(CS_ARCH_X86, CS_MODE_32)

    def decode(v):
        if DS <= v < DS + 0x200000:
            return v - DS
        if v < DS_LIMIT:
            return v
        if v >= P0 and (v - P0) >= DS_LIMIT:
            return v - P0 - DS_LIMIT
        return None

    a = CODE[0]
    hits = []
    while a < CODE[1]:
        got = False
        for ins in md.disasm(bytes(code[a - CODE[0]:a - CODE[0] + 16]), a):
            got = True
            a = ins.address + ins.size
            m = re.search(r"0x([0-9a-f]{5,8})\]", ins.op_str)
            if not m:
                continue
            ds = decode(int(m.group(1), 16))
            if ds in TARGETS:
                first = ins.op_str.split(",")[0]
                kind = "STORE" if ("0x%x]" % int(m.group(1), 16)) in first \
                    else "load "
                hits.append((ins.address, kind, ins.mnemonic, ins.op_str, ds))
        if not got:
            a += 1
    for t in sorted(TARGETS):
        sub = [h for h in hits if h[4] == t]
        print(f"\n== DS {t:#x}  ({TARGETS[t]}) : {len(sub)} refs, "
              f"{sum(1 for h in sub if h[1]=='STORE')} stores ==")
        for h in sub:
            print(f"  {h[0]:#x} {h[1]} {h[2]:<9} {h[3]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
