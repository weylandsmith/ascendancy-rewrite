#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-3 F4: runtime witness for the SHIP-DESIGN HULL GRID tables.

STATIC LAW MEASURED (docs/re/_wip_tSHIPYARD3.md F3, capstone recursive walk
of work/ascend_restored.bin, pick 0x4d748 + paint 0x4e7cd):

  14 grid rows (0x4e7c4 `cmp esi,0xe`; 0x4d7e2 `cmp edx,0xe`).
  LEFT[row]  = byte at obj1 intra 0x684c  (fixed-up linear 0x893fc; the pick
               reads the UNFIXED intra form, the painter reads the fixed form
               -- 0x893fc - 0x684c == 0x82bb0 == obj1 mem base, which is how
               the two sites are proven to be the SAME table).
  WIDTH[row] = byte at obj1 intra 0x685c  (fixed-up 0x8940c).
  MASK[class + row*4] = byte at obj1 intra 0x764cc -> 0x82bb0+0x764cc =
               0xf907c > file storage end 0x8cc83, i.e. obj1 BSS: the mask is
               RUNTIME-BUILT, so its values can only be witnessed in a save.

Runtime address law (r1_t101 anchor, reused verbatim from
scripts/tSHIPYARD2_hullgate.py): guest linear = B + 0x82bb0 + intra, with B
located by the unique b"\\x1e\\x00Factory" anchor.

WHAT THIS PROVES:
  (a) the mask table is non-zero in real play (a plausible default would be
      "all cells valid" -- if every mask byte were 0xff the grid would be a
      rectangle and the mask lookup superfluous);
  (b) popcount(mask bits 0..WIDTH[r]-1, rows 0..13) per hull class vs the
      CAP law {5,10,15,25} (docs/re/ships.md S18, 1234/1234 runtime). If the
      per-class popcount == cap, the mask IS the hull silhouette and the cell
      ordinal the pick returns is exactly the 0x49698 slot index domain.
Exit 0 = mask readable in >=5 saves AND at least one class popcount == cap;
2 = harness broken (too few readable saves).
"""
import struct, os, sys, zipfile, re, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(ROOT, "work/r1")
IMG = os.path.join(ROOT, "work/ascend_restored.bin")

INTRA_LEFT = 0x684c
INTRA_WIDTH = 0x685c
INTRA_MASK = 0x764cc
OBJ1 = 0x82bb0
CAP = [5, 10, 15, 25]          # ships.md S18 (1234/1234 runtime-verified)
ROWS = 14                      # 0x4e7c4 / 0x4d7e2


def saves():
    out = []
    for dp, dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            for f in sorted(fn):
                if f.endswith(".sav"):
                    out.append(os.path.join(dp, f))
    return out


def popcount(v, bits):
    return bin(v & ((1 << bits) - 1)).count("1")


def main():
    img = open(IMG, "rb").read()
    left = list(img[0x893fc:0x893fc + ROWS])
    width = list(img[0x8940c:0x8940c + ROWS])
    print("LEFT  (file 0x893fc):", left)
    print("WIDTH (file 0x8940c):", width)
    print("intra->file check: 0x893fc-0x684c ==", hex(0x893fc - 0x684c),
          " 0x8940c-0x685c ==", hex(0x8940c - 0x685c), "(both == obj1 base)")
    print("file bytes at intra 0x684c (CODE, proof the pick's immediates are",
          "UNFIXED):", list(img[INTRA_LEFT:INTRA_LEFT + 8]))
    print("file bytes at fixed 0x893fc (DATA):", left[:8])

    n_ok = 0
    mask_hist = collections.Counter()
    per_save = []
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + 0x73e40 + 8)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X
        try:
            rt_left = list(m[g(INTRA_LEFT):g(INTRA_LEFT) + ROWS])
            rt_width = list(m[g(INTRA_WIDTH):g(INTRA_WIDTH) + ROWS])
            mask = [m[g(INTRA_MASK) + c + r * 4] for r in range(ROWS) for c in range(4)]
        except Exception:
            continue
        key = (tuple(rt_left), tuple(rt_width), tuple(mask))
        mask_hist[key] += 1
        per_save.append((os.path.dirname(p).split("/")[-1] + "/" +
                         os.path.basename(p), rt_left == left,
                         rt_width == width, mask))
        n_ok += 1

    print(f"\nsaves readable: {n_ok}")
    if n_ok < 5:
        return 2
    print("distinct (LEFT,WIDTH,MASK) triples across corpus:", len(mask_hist))
    (bl, bw, bm), cnt = mask_hist.most_common(1)[0]
    bl, bw = list(bl), list(bw)
    print(f"majority triple in {cnt}/{n_ok} saves")
    # NOTE: compare list-to-list (a tuple==list compare is ALWAYS False and
    # produced a spurious "False" on the first run of this script).
    print("  runtime LEFT == file LEFT:  ", bl == left)
    print("  runtime WIDTH == file WIDTH:", bw == width)
    print("  MASK rows (class0..3, bit0 = LEFT[row] column):")
    tot = [0, 0, 0, 0]
    for r in range(ROWS):
        cells = [bm[r * 4 + c] for c in range(4)]
        pc = [popcount(cells[c], bw[r]) for c in range(4)]
        for c in range(4):
            tot[c] += pc[c]
        print(f"   row{r:2d} L={bw[r] and bl[r]} W={bw[r]:2d} "
              f"bytes={[hex(x) for x in cells]} popcount={pc}")
    print("PER-CLASS TOTAL VALID CELLS:", tot, " CAP law:", CAP,
          "== MATCH" if tot == CAP else "!= MISMATCH")
    nonzero = sum(1 for x in bm if x not in (0, 0xff))
    print(f"mask bytes neither 0x00 nor 0xff: {nonzero}/56 "
          f"({'NON-RECTANGULAR silhouette proven' if nonzero else 'all-0/all-1: rectangle'})")
    return 0 if tot == CAP and nonzero else 1


if __name__ == "__main__":
    sys.exit(main())
