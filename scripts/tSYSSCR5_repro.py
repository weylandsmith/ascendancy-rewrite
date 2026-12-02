#!/usr/bin/env python3
"""tSYSSCR5 REPRODUCE — offline: given a debugger hit record (shape ptr + the
MEMDUMPBIN dumps banked by scripts/tSYSSCR5_session.py), reproduce the
header-disc blit OFFLINE and score it against the t338 measured 14x14 disc
(x482..496 y15..28, palette law (v<<2)|(v>>4)).

Inputs (from the run dir):
  hits.json                    the banked stops
  MEM_EMBL1*_SHAPE_*.BIN       shape struct (0x40 B)
  MEM_EMBL1*_REC0_*.BIN        record-0 header (rect L,T,R,B at +0)
  MEM_EMBL1*_TABLE8308_*.BIN   the ACTIVE translation table at the stop
  + the lib data: shape struct's lib ptr chain is opaque offline, so the
    SOURCE RECORD is taken from the .shp file named by the mgr slot table
    (mgr_precheck.json + the slot word in the hit) via the golden walkRows
    decoder (scripts/tSYSSCR3_fit_v2.py law).

Usage: tSYSSCR5_repro.py RUNDIR [--hit N] [--lib smrace00.shp] [--rec K]
Prints the measured-vs-reproduced grids and exact/pair scores.
"""
import collections
import glob
import json
import os
import struct
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()


def rgb(i):
    r, g, b = pal[3 * i], pal[3 * i + 1], pal[3 * i + 2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)


rgb2idx = {rgb(i): i for i in range(256)}


def walk_rows_FIX(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    for r in range(rows):
        p = 0
        while True:
            if i >= len(buf):
                return out, False
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1; continue
            n = C >> 1
            if C & 1:
                if p < W:
                    out[r, p:min(W, p + n)] = \
                        np.frombuffer(buf[i:i + n], np.uint8)[:max(0, W - p)]
                p += n; i += n
            else:
                v = buf[i]; i += 1
                if p < W:
                    out[r, p:min(W, p + n)] = v
                p += n
    return out, True


def load_lib(lib):
    d = open(f'{DATA}/{lib}', 'rb').read()
    count, tsz = struct.unpack('<II', d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10 + (j - 1) * 8:0x14 + (j - 1) * 8])[0])
    starts.append(len(d))
    out = {}
    for k in range(count):
        s = starts[k]
        sp = s + 8 if k == 0 else s + 0x18
        L, T, R, B = struct.unpack('<4i', d[sp - 0x10:sp])
        W, H = R - L + 1, B - T + 1
        if not (1 <= W <= 300 and 1 <= H <= 300):
            continue
        idx, ok = walk_rows_FIX(d, sp, W, H)
        out[k] = (idx, W, H, ok)
    return out


def measured_disc():
    from PIL import Image
    im = np.array(Image.open(
        "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
    ).convert("RGB"), np.int16)
    t = np.zeros((14, 14), np.int16)
    m = np.zeros((14, 14), bool)
    for y in range(14):
        for x in range(14):
            c = tuple(im[15 + y, 482 + x])
            i = rgb2idx.get(c, -2)
            t[y, x] = i
            m[y, x] = i != -2 and i not in {200, 196}
    return t, m


def score(rec, tgt, msk, table=None, cx=None, cy=None):
    """Score record `rec` (idx grid) against the measured disc, translated
    through `table` (256B, source->dest) if given. Reports:
      exact  = dest == table[src] == measured
      pair   = per source index, measured value within the top-2 values that
               src maps to (tSYSSCR4 F7 pair model; nsrc = complexity)."""
    H, W = rec.shape
    h, w = tgt.shape
    cx = cx if cx is not None else W // 2
    cy = cy if cy is not None else H // 2
    cmap = {}
    tot = 0
    exact = 0
    for ty in range(h):
        for tx in range(w):
            if not msk[ty, tx]:
                continue
            sx, sy = tx + cx - w // 2, ty + cy - h // 2
            if not (0 <= sx < W and 0 <= sy < H):
                continue
            sv = rec[sy, sx]
            if sv < 0:
                continue
            dv = table[sv] if table is not None else int(sv)
            mv = int(tgt[ty, tx])
            cmap.setdefault(int(sv), []).append(mv)
            tot += 1
            if dv == mv:
                exact += 1
    pairhit = 0
    for vs in cmap.values():
        cnt = collections.Counter(vs)
        top2 = {v for v, _ in cnt.most_common(2)}
        pairhit += sum(1 for v in vs if v in top2)
    return exact, pairhit, len(cmap), tot


def main():
    run = sys.argv[1]
    hits = json.load(open(os.path.join(run, 'hits.json')))
    print(f"{len(hits)} hits")
    tgt, msk = measured_disc()
    print("measured disc opaque px:", int(msk.sum()))
    for i, h in enumerate(hits):
        print(f"-- hit {i}: leg={h.get('leg')} eip_file={h.get('eip_file_off')} "
              f"args={h.get('args')}")
        if h.get('rec0'):
            print("   shape rec0:", h['rec0'])
        if h.get('table8308'):
            tb = bytes.fromhex(h['table8308'])
            print(f"   table8308 distinct={len(set(tb))} head={tb[:16].hex()}")
        if h.get('win'):
            print("   win:", h['win'])
        if h.get('child'):
            print("   child:", h['child'])
        if h.get('vtable'):
            print("   vtable:", h['vtable'])
    # offline fit if lib+rec given
    if '--lib' in sys.argv:
        lib = sys.argv[sys.argv.index('--lib') + 1]
        rec_k = int(sys.argv[sys.argv.index('--rec') + 1]) if '--rec' in sys.argv else 0
        recs = load_lib(lib)
        if rec_k not in recs:
            print(f"lib {lib} has no record {rec_k} (keys {sorted(recs)[:60]})")
            return 1
        idx, W, H, ok = recs[rec_k]
        print(f"fit {lib} rec {rec_k}: {W}x{H} walk_ok={ok}")
        tb = None
        tbs = glob.glob(os.path.join(run, 'MEM_EMBL1*_TABLE8308_*.BIN'))
        if tbs:
            tb = open(tbs[0], 'rb').read()[:256]
        exact, pairhit, tot = score(idx, tgt, msk, table=tb)
        print(f"score: exact {exact}/{tot} pair {pairhit}/{tot}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
