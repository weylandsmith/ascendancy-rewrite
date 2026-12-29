#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: read +0xd8 (and neighbours) for EVERY window record in a save, with
its class pointer, so the filter-mask owner can be identified by NAME rather
than assumed.  The mask-toggle handler 0x26b34 belongs to class 0x247a1c, whose
records are RACE_1..RACE_7 -- NOT COSMOSWnd -- so F21's "mask = 0xff in
140/140 saves" needs re-reading against the right record.

usage: tP19f_winmask.py [sav ...]     (default: newest ring save)
"""
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def printable(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b).strip(".")


def records(mem):
    pat = struct.pack("<I", 0x12345678)
    start = 0
    while True:
        i = mem.find(pat, start)
        if i < 0:
            break
        start = i + 1
        name = printable(mem[i + 0x20:i + 0x40])
        if name and len(name) >= 3:
            yield i, name.split(".")[0], struct.unpack_from("<I", mem, i + 0xa7)[0]


def main():
    savs = sys.argv[1:]
    if not savs:
        d = f"{ROOT}/work/r1/playcap/save"
        savs = sorted((os.path.join(d, f) for f in os.listdir(d)
                       if f.endswith(".sav")), key=os.path.getmtime)[-3:]
    want = ("RACE_1", "RACE_2", "RACE_3", "RACE_4", "RACE_5", "RACE_6", "RACE_7",
            "RACECONTROLS", "COSMOSWnd", "COSMOS", "MAPW", "STRATEGIC")
    for sav in savs:
        mem, H, p0 = save_mem(sav)
        print(f"\n=== {os.path.basename(sav)} P0={p0:#x}")
        classes = {}
        for i, name, cls in records(mem):
            classes.setdefault(cls, []).append((i, name))
            if any(w.lower() in name.lower() for w in want):
                d = mem[i + 0xd8:i + 0xdc]
                print(f"  {name:<14} member {i:#x} class {cls:#x} "
                      f"+0xd8={d[0]:#04x} +0xd9={d[1]:#04x} "
                      f"+0xda={struct.unpack_from('<H', mem, i+0xda)[0]:#x} "
                      f"+0xb1={struct.unpack_from('<H', mem, i+0xb1)[0]:#x}")
        # class census: which class has the most records
        top = sorted(classes.items(), key=lambda kv: -len(kv[1]))[:6]
        print("  classes by record count: " + ", ".join(
            f"{c:#x}x{len(v)}({v[0][1]})" for c, v in top))


if __name__ == "__main__":
    main()
