#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-3 F6: replays the vendor's hull-grid PICK 0x4d748 instruction by
instruction against the vendor's own PAINT mapping 0x4e7cd/0x4e864, over every
valid cell of every hull class, using the tables measured in F4
(scripts/tSHIPYARD3_grid.py: LEFT/WIDTH from the restored image, MASK from
4141 banked saves).

THE PICK (work/ascend_restored.bin, capstone recursive descent; args per the
msg-8 caller 0x4deb8: ebx = hull class, [esp] = x, [esp+4] = y):

  esi = x - 0x94  (dx)            ecx = y - 0x16f (dy)        0x4d75b/0x4d761
  if dx <= 0: return -1                                        0x4d767
  h    = (dy - (dy>>31)) >> 1                                  0x4d76f..0x4d778
  row  = ((dx - h + 18) - s>>31)>>1) idiv 18                   0x4d77a..0x4d7a2
  col  = ((dx + h - 18) - s>>31)>>1) idiv 18                   0x4d7a8..0x4d7d2
  if row >= 14: -1                                             0x4d7e2
  if col < LEFT[row]: -1                                       0x4d7f3
  if col >= LEFT[row]+WIDTH[row]: -1                           0x4d807
  if !(MASK[class + 4*row] >> (col-LEFT[row])) & 1: -1         0x4d823..0x4d834
  ebx = -1
        + SUM_{r=0}^{row-1} popcount(MASK[class+4r] & (2^WIDTH[r]-1))  0x4d840..
        + popcount(MASK[class+4*row] & ((2 << (col-LEFT[row])) - 1))   0x4d88c..
  return ebx                                                   0x4d8c1

THE PAINT (0x4e6f8 repaint; row loop 0..13 at 0x4e7c4, column advance
`add edi,0x12` / `add esi,0x24` at 0x4e872/0x4e876, row origin 0x4e7e4/0x4e7ed):
  x(r,c) = 0xa6 + 18*(LEFT[r] + r + c)
  y(r,c) = 0x193 + 36*(LEFT[r] - r + c)
and its slot counter ([ebp+0x4e], incremented ONLY on the drawn path at
0x4e934) is the row-major ordinal over the SAME mask bits -> the paint's slot
index must equal the pick's return value at that cell.

WHAT PASSING MEANS: the pick and the paint are the same lattice, so the cell
the user clicks is the cell that was drawn, and the slot the click writes
(design + 0xab + 7*ordinal, 0x496a3 `lea edx,[ebx*8]; sub edx,ebx` = 7*idx) is
the slot the repaint reads. Exit 0 = all 55 valid cells (5+10+15+25) agree.
"""
import struct, os, zipfile, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMG = os.path.join(ROOT, "work/ascend_restored.bin")
BASE = os.path.join(ROOT, "work/r1")
ROWS, CAP = 14, [5, 10, 15, 25]


def sdiv2(v):                     # (v - (v>>31)) >> 1  == trunc(v/2)
    v &= 0xffffffff
    if v >= 1 << 31:
        v -= 1 << 32
    return (v - (v >> 31)) >> 1


def sdiv(v, d):                  # idiv: truncating toward zero
    v &= 0xffffffff
    if v >= 1 << 32 - 1:
        v -= 1 << 32
    q = abs(v) // d
    return -q if v < 0 else q


def pick(x, y, cls, LEFT, WIDTH, MASK):
    dx, dy = x - 0x94, y - 0x16f
    if dx <= 0:
        return -1
    h = sdiv2(dy)
    row = sdiv(sdiv2(dx - h + 18), 18)
    col = sdiv(sdiv2(dx + h - 18), 18)
    if row >= ROWS:
        return -1
    if col < LEFT[row] or col >= LEFT[row] + WIDTH[row]:
        return -1
    bit = col - LEFT[row]
    if not (MASK[cls][row] >> bit) & 1:
        return -1
    n = -1
    for r in range(row):
        n += bin(MASK[cls][r] & ((1 << WIDTH[r]) - 1)).count("1")
    n += bin(MASK[cls][row] & ((2 << bit) - 1)).count("1")
    return n


def main():
    img = open(IMG, "rb").read()
    LEFT = list(img[0x893fc:0x893fc + ROWS])
    WIDTH = list(img[0x8940c:0x8940c + ROWS])
    # MASK: obj1 BSS (0x82bb0+0x764cc) -- read from the banked saves (F4).
    masks = {}
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) not in ("save", "ck"):
            continue
        for f in sorted(fn):
            if not f.endswith(".sav"):
                continue
            try:
                m = zipfile.ZipFile(os.path.join(dp, f)).read("Memory")
            except Exception:
                continue
            hits = {mo.start() - (0x82bb0 + 0x73e40 + 8)
                    for mo in re.finditer(rb"\x1e\x00Factory", m)}
            if len(hits) != 1:
                continue
            B = hits.pop()
            g = B + 0x82bb0 + 0x764cc
            try:
                raw = m[g:g + 56]
            except Exception:
                continue
            key = tuple(raw)
            masks[key] = masks.get(key, 0) + 1
    if not masks:
        print("harness-error: no readable saves")
        return 2
    raw, n = max(masks.items(), key=lambda kv: kv[1])
    MASK = [[raw[r * 4 + c] for r in range(ROWS)] for c in range(4)]
    print(f"MASK from {n} saves ({len(masks)} distinct triples)")
    print("LEFT ", LEFT)
    print("WIDTH", WIDTH)

    fails, tot = 0, 0
    for cls in range(4):
        ordinal = 0
        for r in range(ROWS):
            for c in range(WIDTH[r]):
                if not (MASK[cls][r] >> c) & 1:
                    continue
                # THE PAINT'S ORIGIN for this cell (0x4e7e4/0x4e7ed + the
                # 0x12/0x24 per-column advance at 0x4e872/0x4e876).
                x = 0xa6 + 18 * (LEFT[r] + r + c)
                y = 0x193 + 36 * (LEFT[r] - r + c)
                got = pick(x, y, cls, LEFT, WIDTH, MASK)
                tot += 1
                if got != ordinal:
                    fails += 1
                    if fails <= 12:
                        print(f"  MISMATCH cls{cls} row{r:2d} bit{c} "
                              f"paint({x},{y}) ordinal {ordinal} pick -> {got}")
                ordinal += 1
        print(f"class {cls}: {ordinal} valid cells (cap law says {CAP[cls]}) "
              f"{'OK' if ordinal == CAP[cls] else 'MISMATCH'}")

    # Hit-region shape: the region of (x,y) that maps to a given cell is the
    # intersection of two 36-px bands -> a DIAMOND (rotated square) of width
    # 36 in x and 36 in y, centred on the cell's paint origin. Verify by
    # sampling the four neighbours of a cell's origin.
    cls, r, c = 3, 0, 0
    while not (MASK[cls][r] >> c) & 1:
        c += 1
    x = 0xa6 + 18 * (LEFT[r] + r + c)
    y = 0x193 + 36 * (LEFT[r] - r + c)
    tgt = pick(x, y, cls, LEFT, WIDTH, MASK)
    probe = {}
    for ddx, ddy in ((0, 0), (17, 0), (18, 0), (-18, 0), (0, 17), (0, 18),
                     (9, 9), (-9, -9), (18, 18), (-18, -18)):
        probe[(ddx, ddy)] = pick(x + ddx, y + ddy, cls, LEFT, WIDTH, MASK)
    print(f"probe around cls3 row{r} bit{c} origin (target ordinal {tgt}):")
    for k, v in probe.items():
        print(f"   d={k}: {v}")
    print(f"\n{tot - fails}/{tot} valid cells: paint origin -> pick -> the same"
          f" slot ordinal. {'PASS' if fails == 0 else 'FAIL'}")
    return 0 if fails == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
