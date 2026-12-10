#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSHIPYARD-4b (F3): the TYPE-10 LIST window's RUNTIME row geometry and the
GIZLIST's icon-lib slot, measured from banked saves (no capture).

WHY THIS IS MEASURABLE: the TYPE-10 list class table is a STATIC image object
at restored-image address 0x88820 (the ctor 0x324f4 installs `mov [eax+0xa7],
0x5c70` = the pool-relative immediate for 0x88820; the class-table array runs
0x88400 stride 0x18, verified by a full-image dword scan). By the CLOSED
pointer law (OQ-011) its RUNTIME value is P0 + 0x88820 with P0 = B - 0x88, so
every live window of that class is findable in a save's Memory member by
scanning for that u32 at [win+0xa7].

WHAT IT READS PER FOUND WINDOW (offsets measured this iteration from the
TYPE-10 class's own ctor 0x32546 / paint 0x32950 / setup 0x32c5c):
  +0x08/+0x0c/+0x10/+0x14  the window rect x0,y0,x1,y1 (windows.txt values
                           identify WHICH list it is)
  +0x18  WORD the window's shape-lib cache slot (ctor 0x3262f `mov ax,[0x6fd8c]`)
  +0x1c  the lib record dims pair (ctor 0x32640 -> 0x32c5c reads [win+0x1c]>>16)
  +0x8c7 WORD item count          (0x325b5 zeroed, 0x32eb6 appended)
  +0x8c9 WORD ROW HEIGHT          (ctor 0x32617: a string metric + 3)
  +0x8cb WORD content height      (0x32d5b accumulator)
  +0x8cd WORD top visible row     (0x32a48, the scroll position)
  +0x8cf WORD SELECTED row        (0x32a81; 0xffff = none, 0x32f8f)
  +0xc5  BYTE background colour   (ctor 0x32596 = 0xf2; the paint's 4 edge
                                  fills use it, 0x3295c)
  +0x8fa the ROW PAINTER pointer  (0x33458 installer; generic = P0+0x1d8e8,
                                  the design screen's GIZLIST override =
                                  P0+0x4d6c4 from 0x4df8a)
  +0xc7+8*i  the entry array: [0] name-string pointer (or 0xffffffff when the
             caller passes -1: 0x32db1 keeps the previous entry), [+4] the
             caller's user value (the gizmo id for the gizlist).
AND the shape-cache slot globals: the u16 table 0x6fd44..0x6fd9d, including
[0x6fd7c] = THE GIZLIST ROW-ICON LIB (row painter 0x4d6dc fetches
0x1fc34(cache 0x9f10c, slot WORD[0x6fd7c]) and blits RECORD = THE GIZMO ID) and
[0x6fd8c] = the generic list frame lib slot. The slot->file law is t254's
(gwshare.txt NON-BLANK line index: u16[0x6fd9c] == 44 == the 45th non-blank
line == data\\17np.shp, verified live in t254).

EXIT 0 = census produced; 2 = no readable saves.
"""
import os
import re
import struct
import sys
import zipfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work", "r1")
OBJ1 = 0x82BB0
ANCHOR_INTRA = 0x73E40 + 8          # r1_t101 locator '\x1e\x00Factory'
CLASS_TABLE = 0x88820               # TYPE-10 list class (ctor 0x324f4)
PAINT_GENERIC = 0x1D8E8
PAINT_GIZLIST = 0x4D6C4
SLOT_TABLE = 0x6FD44
SLOT_ICON = 0x6FD7C                 # the gizlist row-icon lib (0x4d6e3)
SLOT_FRAME = 0x6FD8C                # the TYPE-10 ctor's frame lib (0x3262f)
GWSHARE = os.path.join(ROOT, "extracted", "ascend00", "gwshare.txt")


def gwshare_lines():
    raw = open(GWSHARE, encoding="cp437", errors="replace").read()
    lines = [l.strip() for l in raw.replace("\r", "\n").split("\n")]
    return [l for l in lines if l and l != "\x1a"]


def saves(limit=None):
    out = []
    for dp, _dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            out += [os.path.join(dp, f) for f in sorted(fn) if f.endswith(".sav")]
    return out[:limit] if limit else out


def main():
    limit = int(sys.argv[1]) if len(sys.argv) > 1 else None
    libs = gwshare_lines()
    stats = Counter()
    rows = Counter()          # (rect, rowheight) -> count
    painters = Counter()
    slots = Counter()
    icon_slots = Counter()
    frame_slots = Counter()
    selvals = Counter()
    counts = Counter()
    entries = []
    n = 0
    for p in saves(limit):
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        p0 = B - 0x88
        n += 1
        for X, c in ((SLOT_ICON, icon_slots), (SLOT_FRAME, frame_slots)):
            try:
                c[struct.unpack_from("<H", m, B + OBJ1 + X)[0]] += 1
            except Exception:
                pass
        try:
            tbl = struct.unpack_from("<45H", m, B + OBJ1 + SLOT_TABLE)
            slots[tuple(tbl)] += 1
        except Exception:
            pass
        want = struct.pack("<I", p0 + CLASS_TABLE)
        start = 0
        while True:
            i = m.find(want, start)
            if i < 0:
                break
            start = i + 1
            # the class pointer sits at [win+0xa7]
            w = i - 0xA7
            if w < 0 or w + 0x8FF + 8 > len(m):
                continue
            try:
                x0, y0, x1, y1 = struct.unpack_from("<4i", m, w + 0x08)
                lib = struct.unpack_from("<H", m, w + 0x18)[0]
                dims = struct.unpack_from("<I", m, w + 0x1c)[0]
                cnt = struct.unpack_from("<H", m, w + 0x8C7)[0]
                rh = struct.unpack_from("<H", m, w + 0x8C9)[0]
                ch = struct.unpack_from("<H", m, w + 0x8CB)[0]
                top = struct.unpack_from("<H", m, w + 0x8CD)[0]
                sel = struct.unpack_from("<H", m, w + 0x8CF)[0]
                bg = m[w + 0xC5]
                painter = struct.unpack_from("<I", m, w + 0x8FA)[0]
            except Exception:
                continue
            painters[painter - p0 if 0 <= painter - p0 < 0x90000 else painter
                     ] += 1
            rows[(x0, y0, x1, y1, rh)] += 1
            counts[cnt] += 1
            selvals[sel] += 1
            if 0 <= cnt <= 255:
                for k in range(min(cnt, 8)):
                    try:
                        sp, val = struct.unpack_from("<2I", m, w + 0xC7 + 8 * k)
                        nm = b""
                        if 0 < sp - p0 < len(m):
                            nm = m[sp - p0: sp - p0 + 40].split(b"\0")[0]
                        entries.append((os.path.basename(p), (x0, y0), k, val,
                                        nm.decode("cp437", "replace")))
                    except Exception:
                        pass
    print(f"saves read: {n}")
    print(f"lib slot table 0x6fd44..0x6fd9d distinct values: {len(slots)}")
    for tbl, c in slots.most_common(2):
        print(f"  x{c}: " + " ".join(f"{v}" for v in tbl))
        bad = [(i, v) for i, v in enumerate(tbl) if v >= len(libs)]
        print(f"   out-of-range indices: {bad}")
        print(f"   identity mapping (slot==index): {all(v == i for i, v in enumerate(tbl))}")
        print(f"   [0x6fd7c] icon slot = {tbl[(SLOT_ICON - SLOT_TABLE) // 2]} -> "
              f"{libs[tbl[(SLOT_ICON - SLOT_TABLE) // 2]] if tbl[(SLOT_ICON-SLOT_TABLE)//2] < len(libs) else '??'}")
        print(f"   [0x6fd8c] frame slot = {tbl[(SLOT_FRAME - SLOT_TABLE) // 2]} -> "
              f"{libs[tbl[(SLOT_FRAME - SLOT_TABLE) // 2]] if tbl[(SLOT_FRAME-SLOT_TABLE)//2] < len(libs) else '??'}")
    print(f"row-painter targets (restored-image addr): "
          f"{ {hex(k): v for k, v in painters.items()} }")
    print(f"  generic {hex(PAINT_GENERIC)} / gizlist-override {hex(PAINT_GIZLIST)}")
    print("window rects + row height (x0,y0,x1,y1,rowheight) -> count:")
    for k, c in rows.most_common(20):
        print(f"  {k} x{c}")
    print(f"item counts seen: {dict(sorted(counts.items())[:20])}")
    print(f"selected-row values: {dict(selvals.most_common(6))}")
    print("sample entries (save, rect, idx, user value, name):")
    for e in entries[:25]:
        print("  ", e)
    return 0 if n else 2


if __name__ == "__main__":
    sys.exit(main())
