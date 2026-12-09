#!/usr/bin/env python3
"""tSYS2-BG2 F13: FIND THE VENDOR'S OWN PROJECTED NEBULA ITEMS IN A LIVE SAVE.

The producer (work/r331_disasm.txt 0x1d730..0x1d759) stores, per nebula item,
`mov edx,0x4348d; add edx,i*13; mov [esi+1],edx` — i.e. the item's payload
DWORD is the LITERAL ds-relative table address 0x4348d + 13*i. That is a
1-in-2^32-needle pattern, so scanning save memory for the nine dwords
0x4348d, 0x4349a, ... 0x43534 finds the item array wherever it lives, with no
guessing about where the window object sits.

Item layout (stride 0x35, from the projection pass 0x1c248..0x1c350 and the
renderer 0x1a4f8):
    +0x00 u8   KIND (4 = nebula)
    +0x01 u32  payload = 0x4348d + 13*i   (the placement-table record)
    +0x05 u16  shape-cache slot (TABLE[class 3] = the nebulae.shp slot)
    +0x07 u8    shape RECORD index (= record byte 0)
    +0x0f u32   scale 16.16 (0x10000 = 1:1, written every frame at 0x1c349)
    +0x1b u32   0 when projected (0x1c32f), 0xffffffff before (0x1c289)
    +0x23 u32   visible flag (0 = draw; 0x1c336)
    +0x25 i32   (the blitter reads [item+0x25]>>16 as x — F5)
    +0x27 i32   screen X written by 0x1c319
    +0x29 i32   screen Y written by 0x1c324
    +0x2f u32   rotated depth (0x1c32f stores [esp+0xcc] = the rotated z used
                for the >0 cull)  <-- THE CAMERA-SPACE DEPTH, MEASURED

Given the table record (azimuth az, radius EXACTLY 1000 in the slot0/slot2
plane, slot1 = 52..588) and the vendor's own projected (x,y) + rotated depth,
the AXIS MAP (seam BG-3) and the camera yaw are determined by a 1-parameter
fit over the nine items — no guessing.

Usage: tSYS2BG2_nebitems.py [sav ...]
"""
import glob
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
TABLE_DS = 0x4348d
COUNT_DS = 0x43502
STRIDE = 0x35
PAYLOAD0 = TABLE_DS            # item+0x01 for i=0


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def neb_table(mem, b):
    n = struct.unpack_from("<H", mem, b + COUNT_DS)[0]
    out = []
    for i in range(min(n, 64)):
        r = mem[b + TABLE_DS + i * 13: b + TABLE_DS + i * 13 + 13]
        if len(r) < 13:
            break
        x, y, z = struct.unpack("<3f", r[1:13])
        out.append((r[0], x, y, z))
    return n, out


def find_items(mem):
    a = np.frombuffer(mem, dtype="<u4")
    n = len(a)
    hits = []
    for i in range(9):
        want = TABLE_DS + 13 * i
        idx = np.flatnonzero(a[:n - 20] == want)
        for j in idx.tolist():
            off = 4 * j - 1          # item start = payload offset - 1
            if off < 0:
                continue
            if mem[off] != 4:        # kind byte must be 4
                continue
            recs = []
            for k in range(9):
                p = off + k * STRIDE
                if p + STRIDE > len(mem):
                    break
                if mem[p] != 4:
                    break
                if struct.unpack_from("<I", mem, p + 1)[0] != TABLE_DS + 13 * k:
                    break
                recs.append((k, p))
            if recs:
                hits.append(off, ) if False else hits.append((off, recs))
        if hits:
            break
    return hits


def main(paths):
    savs = []
    for p in paths:
        if os.path.isdir(p):
            savs += sorted(glob.glob(os.path.join(p, "*.sav")))
        else:
            savs.append(p)
    found = 0
    for p in savs:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception as e:
            print(f"  SKIP {os.path.basename(p)} ({e})")
            continue
        H = find_H(mem)
        if H is None:
            continue
        b = DS + H
        n, recs = neb_table(mem, b)
        hits = find_items(mem)
        if not hits:
            continue
        found += 1
        print(f"\n{os.path.basename(p)} H=0x{H:x} table n={n}")
        for off, rr in hits[:1]:
            print(f"  ITEM ARRAY at linear 0x{off:x} ({len(rr)} kind-4 items)")
            for k, q in rr:
                rec = mem[q + 7]
                slot = struct.unpack_from("<H", mem, q + 5)[0]
                scale = struct.unpack_from("<I", mem, q + 0xf)[0]
                v1b = struct.unpack_from("<i", mem, q + 0x1b)[0]
                vis = struct.unpack_from("<I", mem, q + 0x23)[0]
                x25 = struct.unpack_from("<i", mem, q + 0x25)[0]
                x27 = struct.unpack_from("<i", mem, q + 0x27)[0]
                y29 = struct.unpack_from("<i", mem, q + 0x29)[0]
                d2f = struct.unpack_from("<f", mem, q + 0x2f)[0]
                t = recs[k] if k < len(recs) else None
                print(f"    i={k} rec={rec} slot={slot} scale=0x{scale:x} "
                      f"[+0x1b]={v1b} vis={vis} "
                      f"x27={x27:9d} (>>16 {x27 >> 16:6d}) "
                      f"y29={y29:9d} (>>16 {y29 >> 16:6d}) "
                      f"x25={x25:9d} (>>16 {x25 >> 16:6d}) "
                      f"f[+0x2f]={d2f:12.3f} table={t}")
        if found >= 2:
            break
    if not found:
        print("NO kind-4 item array (payload dword 0x4348d+13i with kind byte "
              "4) found in any scanned save.")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:] or
                  ["/home/hrethric/projects/ascendancy/work/r1/playcap/save"]))
