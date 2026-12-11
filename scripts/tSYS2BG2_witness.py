#!/usr/bin/env python3
"""tSYS2-BG2 witness: does the SHIPPED BUILD actually paint the nebula ring
where and as the measured law says?

PREDICTIVE, NON-MUTATING check (extracted/ is never touched — the gate
checksums the vendor corpus, so a witness must not move files around):

 1. re-derive the ring from the seed with the port's law as DOCUMENTED in
    docs/re/_wip_tSYS2BG2.md F1..F14 (n=9, r=1000, integer azimuth degrees
    drawn without replacement, integer height in the observed band (0..597 per
    the 40-table census of docs/re/_wip_tSYSVIEWBANK1.md F8; F3's two tables
    gave 52..588), sorted DESCENDING,
    record index == row index; port gauge f = B*s0, Hc = H + f*tan30, axis map
    (x=slot0, y=slot2, z=-slot1), depth cull, yaw 0);
 2. decode nebulae.shp record i with the port's bbox-diff decoder law;
 3. in the screenshot, count pixels inside the record's bbox at the predicted
    anchor whose RGB is EXACTLY one of that record's palette colours, and
    compare against a CONTROL band at the same size shifted 120 px away from
    every predicted anchor (the field's own noise floor: black background plus
    the star dots / grid lines that also live there).

PASS = the anchors carry strictly more record-colour pixels than the control
band, for at least one visible ring record, AND the total is nonzero.
"""
import math
import struct
import sys

import numpy as np
from PIL import Image

SHP = "extracted/ascend01/data/nebulae.shp"
PAL = "extracted/ascend01/data/game.pal"
# port camera constants (rewrite/src/ui/sysview.h SysFieldCam defaults)
H_HORIZON = -4.50
B = 15831.7
S0 = 0.04843
CX = 238
TAN30 = math.tan(math.radians(30.0))
COS30 = math.cos(math.radians(30.0))
SIN30 = 0.5
FIELD = (1, 7, 465, 472)   # kBatModeWnd
R = 1000.0
N = 9
HMIN, HMAX = 0, 597   # measured band, 40 vendor tables / 360 records
                      # (docs/re/_wip_tSYSVIEWBANK1.md F8; F3's 52..588 was
                      # the span of two tables only)


def ring(seed, yaw=0.0):
    """The port's systemNebulae(), re-derived from the documented law."""
    # Mirrors systemNebulae() exactly: per SLOT, redraw the azimuth until it
    # is distinct from the earlier slots, THEN draw that slot's height. (A
    # while-loop that draws a height per azimuth attempt diverges from the
    # C++ stream on the first duplicate azimuth -- it did, at seed 202.)
    s = (seed ^ 0x4348D) & 0xFFFFFFFF
    az, hs = [], []
    while len(az) < N:
        while True:
            s = (s * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
            v = ((s >> 16) & 0x7FFF) % 360
            if v not in az:
                break
        az.append(v)
        s = (s * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
        hs.append(HMIN + ((s >> 16) & 0x7FFF) % (HMAX - HMIN + 1))
    order = sorted(range(N), key=lambda i: -az[i])
    f = B * S0
    hc = H_HORIZON + f * TAN30
    ca, sa = math.cos(yaw), math.sin(yaw)
    out = []
    for row, i in enumerate(order):
        a = math.radians(az[i])
        x, y, z = R * math.cos(a), R * math.sin(a), -float(hs[i])
        Xp = x * ca - y * sa
        Yp = x * sa + y * ca
        depth = Yp * COS30 - z * SIN30
        if depth <= 1e-9:
            continue
        up = Yp * SIN30 + z * COS30
        px, py = CX + f * Xp / depth, hc - f * up / depth
        out.append((row, az[i], hs[i], int(round(px)), int(round(py)), depth))
    return f, hc, out


def decode(path, k):
    raw = open(path, "rb").read()
    n = struct.unpack_from("<I", raw, 4)[0]
    tsz = struct.unpack_from("<I", raw, 8)[0]
    starts = [0x10 + tsz] + [struct.unpack_from("<Q", raw, 0x10 + 8 * j)[0]
                             for j in range(n - 1)]
    off = starts[k]
    stream = off + (0x08 if k == 0 else 0x18)
    L, T, RR, Bt = struct.unpack_from("<4i", raw, stream - 0x10)
    W, Hh = RR - L + 1, Bt - T + 1
    p, rows, written = stream, [], []
    for _ in range(Hh):
        pos = 0
        row = []
        while p < len(raw):
            c = raw[p]
            p += 1
            if c == 0:
                break
            if c == 1:
                pos += raw[p] + 1
                p += 1
                continue
            if c & 1:
                cnt = c >> 1
                for j in range(cnt):
                    row.append((pos + j, int(raw[p + j])))
                p += cnt
                pos += cnt
            else:
                cnt = c >> 1
                v = int(raw[p])
                p += 1
                for j in range(cnt):
                    row.append((pos + j, v))
                pos += cnt
        rows.append(row)
    written = {v for r in rows for _, v in r}
    return W, Hh, L, T, rows, written


def main(png, seed):
    img = np.asarray(Image.open(png).convert("RGB")).astype(np.int16)
    pal = np.zeros((256, 3), dtype=np.int16)
    praw = open(PAL, "rb").read()
    for i in range(256):
        pal[i] = (praw[3 * i] * 255 // 63, praw[3 * i + 1] * 255 // 63,
                  praw[3 * i + 2] * 255 // 63)
    f, hc, r = ring(seed)
    print(f"port ring for seed {seed}: f={f:.1f} Hc={hc:.1f} "
          f"visible {len(r)}/9")
    for row, az, h, px, py, d in r:
        print(f"  row {row} az {az:3d} h {h:3d} -> screen ({px:4d},{py:4d}) "
              f"depth {d:8.1f}")
    x0, y0, x1, y1 = FIELD
    field = img[y0:y1 + 1, x0:x1 + 1]

    def match(rec_row, bx, by):
        """# of the record's WRITTEN px whose screenshot RGB is exactly that
        record's palette colour, at bbox top-left (bx,by) in field coords."""
        W, Hh, _L, _T, rows, written = decode(SHP, rec_row)
        if bx < 0 or by < 0 or bx + W > field.shape[1] or by + Hh > field.shape[0]:
            return 0, 0
        win = field[by:by + Hh, bx:bx + W]
        hit = 0
        for ry, cells in enumerate(rows):
            for cx, v in cells:
                if cx < W and np.array_equal(win[ry, cx], pal[v]):
                    hit += 1
        return hit, sum(len(c) for c in rows)

    tot_hit = 0
    tot_px = 0
    detail = []
    ctrl_hit = 0
    ctrl_px = 0
    for row, az, h, px, py, d in r:
        W, Hh, L, T, rows, _w = decode(SHP, row)
        ax, ay = px - x0, py - y0          # anchor in field coords
        bx, by = ax + L, ay + T            # bbox top-left in field coords
        hit, nw = match(row, bx, by)
        # CONTROL: the SAME record at the SAME size shifted 140 px right (a
        # band that cannot contain this nebula), giving the field's own noise
        # floor — the star dots/grid/chrome that coincidentally carry a
        # nebula-palette colour.
        chit, cnw = match(row, bx + 140, by)
        tot_hit += hit
        tot_px += nw
        ctrl_hit += chit
        ctrl_px += cnw
        detail.append((row, az, f"({px},{py})", hit, nw, chit))
    print("\nper-record colour match at the PREDICTED anchor "
          "(ctrl = same record shifted +140 px):")
    for row, az, where, hit, nw, chit in detail:
        print(f"  rec {row} az {az:3d} {where:>12}: {hit:5d}/{nw:5d} px exact "
              f"match, control {chit:5d}")
    print(f"TOTAL predicted {tot_hit} of {tot_px} written px; control band "
          f"{ctrl_hit} of {ctrl_px}")
    ok = tot_hit > ctrl_hit and tot_hit > 0
    print("WITNESS", "PASS" if ok else "FAIL",
          "— nebula art is present AT THE PREDICTED ANCHORS above the "
          "field's noise floor" if ok
          else "— nebula pixels do not exceed the control band")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 5))
