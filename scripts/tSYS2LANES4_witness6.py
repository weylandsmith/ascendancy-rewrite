#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2-LANES-4 WITNESS 6 — the F21 three-parameter re-test of the lane sprite.

F19's negative ("no lanes.shp record painted the disc at the dropline top,
best 21.6%") rested on three parameters F20/F21 measured to be WRONG:
  P1 RECORD  witness5's loader dropped lanes.shp rec0 (its k==0 branch used the
             REFUTED raw-u32-pair dims law, so `p == e` failed and the record
             was discarded -> "3 decodable recs"). The shipped decoder law
             (rewrite/src/formats/shp.cpp:161-183) puts rec0's bbox quad at
             rec-0x08 = the spare final directory slot; under it rec0 walks
             10276/10276 EXACT at 118x118 (F22). And the producer's selector IS
             rec0 for lanes with lane+0x23 & 3 == 0 (producer 0x1d612..0x1d627).
  P2 SCALE   witness5 swept 3/16..10/16 = 0.1875..0.625 in steps of 1/16 and
             reported 0.250 as "the measured field scale". The real law
             (0x1c743..0x1c77d, tSYS2PLANETART F11) is scale16 =
             round(16384*zoom/z * item+0xb) with item+0xb == 1.0 for built
             items — a DISTANCE-DEPENDENT value, so sweep finely.
  P3 POSITION the blit anchors at WORD[item+0x25]>>16 / WORD[item+0x27]>>16 =
             the PROJECTED STUB POINT (F14/F20). probe5 solved the streak as
             stub-at-TOP (141,170) / plane-foot-at-BOTTOM (145,265) with a
             2.98 px fit error, but F21 says the anchor may be the other end.
             Test BOTH ends.

Method is witness5's, which is sound: the capture is a true palettised frame
(203/203 screen colours exactly in game.pal), so a blit's record must SUPPLY
every index the region shows. Test 1 is the scale/position-INDEPENDENT necessary
condition (index-set coverage). Test 2 is the per-pixel exact-index agreement
sweep over record x scale x anchor.
"""
import os
import struct
import sys
from collections import Counter

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

LIB = "extracted/ascend01/data/lanes.shp"
PAL = "extracted/ascend01/data/game.pal"
IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
RUN = "work/r1/dbg-t338-20261107-224027"
# probe5's solved streak ends (docs/re/_wip_tSYS2LANES.md F15)
STREAKS = {"left": {"top": (141.0, 170.0), "bot": (145.0, 265.0)},
           "right": {"top": (397.0, 219.0), "bot": (393.0, 278.0)}}
DISC = ((126, 144), (153, 172))          # witness2's disc bbox
DISC_WIDE = ((120, 138), (160, 178))     # padded window (robustness check)


def load_recs(path):
    """The SHIPPED header law (rewrite/src/formats/shp.cpp:161-183)."""
    d = open(path, "rb").read()
    n, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for k in range(1, n):
        starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * (k - 1))[0])
    starts.append(len(d))
    out = []
    for k in range(n):
        s, e = starts[k], starts[k + 1]
        s_off = s + 8 if k == 0 else s + 0x18
        b_off = s_off - 0x10
        L, T, R, B = struct.unpack_from("<iiii", d, b_off)
        W, H = R - L + 1, B - T + 1
        if not (0 < W <= 4096 and 0 < H <= 4096):
            continue
        rows, p, ok = [], s_off, True
        for _ in range(H):
            row = []
            while True:
                if p >= e:
                    ok = False
                    break
                c = d[p]
                p += 1
                if c == 0:
                    break
                if c == 1:
                    ln = d[p]; p += 1
                    row.extend([-1] * ln)
                    continue
                if c & 1:
                    ln = c >> 1
                    row.extend(d[p:p + ln]); p += ln
                    continue
                row.extend([d[p]] * (c >> 1))
                p += 1
            if not ok:
                break
            rows.append(row)
        arr = np.full((len(rows), max((len(r) for r in rows), default=0)), -1, np.int16)
        for y, r in enumerate(rows):
            arr[y, :len(r)] = r
        out.append({"k": k, "arr": arr, "L": L, "T": T, "W": W, "H": H,
                    "exact": bool(ok and p == e), "used": p - s, "span": e - s})
    return out


def main():
    # ---------- the live selector: lane+0x23 & 3 from the t338 save ----------
    print("== P1a: the live record selector lane+0x23 & 3 (56.sav, t338) ==")
    slots = load_slots(RUN, idx=None)
    fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
    DS = 0x242000 + Hh
    POOL = 0x16147 + DS
    n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
    mask = mem[0x6774 + DS]
    names = find_star_names(mem, Hh)
    bybase = {p - 0x1c: nm for p, nm in names}
    xyz = {nm: np.array(struct.unpack_from("<3f", mem, p + Hh - 0x14))
           for p, nm in names}
    sel_hist = Counter()
    icarus = []
    for i in range(n):
        rb = POOL + i * 39
        p0, p4 = struct.unpack_from("<2I", mem, rb)
        b23 = mem[rb + 0x23]
        sel_hist[b23 & 3] += 1
        if bybase.get(p0) == "Icarus" or bybase.get(p4) == "Icarus":
            far = bybase.get(p4) if bybase.get(p0) == "Icarus" else bybase.get(p0)
            icarus.append((i, far, mem[rb + 0x20], b23, b23 & 3))
    print(f"  lanes {n}, viewer mask 0x{mask:02x}; lane+0x23&3 histogram "
          f"{dict(sorted(sel_hist.items()))}")
    print("  Icarus lanes (the two visible streaks are Icarus lanes per F15):")
    for (i, far, mb, b23, sel) in icarus:
        print(f"    lane{i:2d} far={far:<12s} lane+0x20 0x{mb:02x} "
              f"admitted {int(bool(mb & mask))} lane+0x23 {b23:#04x} -> REC {sel}")

    # ---------- the screen in game.pal indices (witness5's sound method) ----
    scr = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    raw = open(PAL, "rb").read()[:768]
    pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (b >> 4))
                    for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])],
                   dtype=np.int16)
    flat = scr.reshape(-1, 3)
    dist = np.abs(flat[:, None, :] - pal[None, :, :]).sum(axis=2)
    exact_all = int((dist.min(axis=1) == 0).all())
    sidx = dist.argmin(axis=1).reshape(scr.shape[:2]).astype(np.int16)
    print(f"\n  capture is an exact palettised frame: {exact_all} (1 = every "
          f"screen colour is exactly a game.pal entry)")

    recs = load_recs(LIB)
    print(f"\n== P1b: lanes.shp under the shipped header law "
          f"(shp.cpp:161-183) ==")
    for r in recs:
        print(f"  rec{r['k']}: {r['W']}x{r['H']} bbox L{r['L']} T{r['T']} "
              f"R{r['L']+r['W']-1} B{r['T']+r['H']-1}  walk {r['used']}/{r['span']} "
              f"{'EXACT' if r['exact'] else 'PARTIAL'}  "
              f"{len(set(r['arr'][r['arr']>=0].tolist()))} distinct idx  "
              f"{int((r['arr']>=0).sum())} opaque")

    # ---------- TEST 1: index-set coverage (scale/position independent) -----
    print("\n== TEST 1: index-set coverage of the disc window (necessary "
          "condition; scale/position independent) ==")
    for tag, (x0, y0), (x1, y1) in (("tight", *DISC), ("wide", *DISC_WIDE)):
        reg = sidx[y0:y1 + 1, x0:x1 + 1]
        cnt = Counter(reg.reshape(-1).tolist())
        bg = [i for i, c in cnt.items() if c >= 20 and int(pal[i].sum()) < 90]
        fg = {i: c for i, c in cnt.items() if i not in bg}
        fgset = set(fg)
        drop144 = fgset - {144}
        print(f"\n  disc[{tag}] x{x0}..{x1} y{y0}..{y1}: {len(fgset)} fg indices "
              f"(bg {sorted(bg)}); top {sorted(fg.items(), key=lambda t:-t[1])[:10]}")
        for r in recs:
            rset = set(r["arr"][r["arr"] >= 0].tolist())
            cov = fgset <= rset
            cov2 = drop144 <= rset
            miss = sorted(fgset - rset)
            missc = [(i, fg[i]) for i in miss]
            print(f"    rec{r['k']}: covers ALL {len(fgset)}? {'YES' if cov else 'no'}"
                  f"  covers all-but-pal144(dropline)? {'YES' if cov2 else 'no'}"
                  f"  missing {len(miss)} {missc[:8]}")

    # ---------- TEST 2: exact-index agreement sweep -------------------------
    print("\n== TEST 2: exact-index agreement, record x scale x anchor ==")
    print("   (a blit copies indices verbatim, so the true record+scale+anchor "
          "scores ~1.0 on its own painted pixels)")
    Himg, Wimg = sidx.shape
    scales = [s / 1000.0 for s in range(100, 601, 10)]
    RAD = 20  # +-px anchor search around each streak end

    def best_placements(sm, m, ry0s, rx0s, ny, nx):
        """Vectorised: exact-index agreement of the record's painted pixels
        against every window whose bbox TOP-LEFT runs (ry0s,rx0s)..(+ny-1,+nx-1).
        Returns the 8 best (ratio, bbox_top_left_y, bbox_top_left_x, n_painted)."""
        dh, dw = sm.shape
        sel = sm[m]
        ntp = sel.size
        if ny <= 0 or nx <= 0 or ry0s < 0 or rx0s < 0 or \
                ry0s + ny - 1 + dh > Himg or rx0s + nx - 1 + dw > Wimg:
            return []
        strides = sidx.strides
        win = np.lib.stride_tricks.as_strided(
            sidx[ry0s, rx0s], shape=(ny, nx, dh, dw),
            strides=(strides[0], strides[1], strides[0], strides[1]))
        hit = (win[..., m] == sel).sum(axis=2)
        out = []
        flat = hit.reshape(-1)
        order = np.argsort(-flat, kind="stable")[:8]
        for f in order:
            a, b = divmod(int(f), nx)
            out.append((float(flat[int(f)]) / ntp, ry0s + a, rx0s + b, ntp))
        return out

    best = []
    for r in recs:
        arr = r["arr"]
        H, W = arr.shape
        rec_best = []
        for sc in scales:
            dh, dw = int(round(H * sc)), int(round(W * sc))
            if dh < 8 or dw < 8 or dh > Himg or dw > Wimg:
                continue
            ys = np.minimum((np.arange(dh) + 0.5) / sc, H - 1).astype(int)
            xs = np.minimum((np.arange(dw) + 0.5) / sc, W - 1).astype(int)
            sm = arr[np.ix_(ys, xs)]
            m = sm >= 0
            if int(m.sum()) < 60:
                continue
            dT, dL = int(round(r["T"] * sc)), int(round(r["L"] * sc))
            for sname, ends in STREAKS.items():
                for ename, (tx, ty) in ends.items():
                    # bbox top-left = anchor + (L,T)*sc ; search anchors in a
                    # +-RAD box around the streak end.
                    ry0s = int(ty) - RAD + dT
                    rx0s = int(tx) - RAD + dL
                    res = best_placements(sm, m, ry0s, rx0s,
                                          2 * RAD + 1, 2 * RAD + 1)
                    for (ratio, ry0, rx0, ntp) in res:
                        cx, cy = rx0 - dL, ry0 - dT
                        if cx < 0 or cy < 0 or cx + dw > Wimg or cy + dh > Himg:
                            continue
                        rec_best.append((ratio, sc, sname, ename, cx, cy,
                                         dw, dh, ntp))
        rec_best.sort(key=lambda t: -t[0])
        best.append((r, rec_best))
    for r, best in best:
        if best:
            res, sc, sname, ename, cx, cy, dw, dh, ntp = best[0]
            print(f"  rec{r['k']}: best {res*100:5.1f}% at scale {sc:.3f} "
                  f"{sname}/{ename} anchor ({cx},{cy}) {dw}x{dh} {ntp} painted")
            for (res2, sc2, sn2, en2, cx2, cy2, *_r) in best[1:4]:
                print(f"           next {res2*100:5.1f}% scale {sc2:.3f} "
                      f"{sn2}/{en2} ({cx2},{cy2})")
        else:
            print(f"  rec{r['k']}: no candidate met the 60-painted-pixel floor")
    return 0


if __name__ == "__main__":
    sys.exit(main())
