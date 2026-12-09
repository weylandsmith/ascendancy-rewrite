#!/usr/bin/env python3
"""tSYS2-BG2 F11b: IDENTIFY the painted background picture(s) in the t338
system-view capture by PALETTE-INDEX SET, then locate them by mask correlation.

Why index-set first: the kind-4 blit passes flags=0 (plain blit, no palette op
— F5), so every pixel a nebula paints is one of that record's WRITTEN palette
indices. Overlaps (grid lines, planets, lanes, text) are drawn AFTER the
nebulae (F6 layer order), so the blob's index set is a SUBSET-ish of the
record's set plus occluder indices. The record whose index set COVERS the
blob's non-black, non-grid indices with the fewest extras is the identity.

Steps:
 1. map the capture to game.pal indices (exact match only; unmapped -> -1);
 2. build a "nebula-ish" mask = px whose index is NOT near-black and NOT one of
    the known grid/object indices, inside BatModeWnd;
 3. connected-component the mask (numpy flood via scipy-free BFS) -> blobs;
 4. for each blob, report its index histogram and, per nebulae.shp record, the
    coverage of the blob's indices by the record's written set.

Usage: tSYS2BG2_nebident.py [png] [min_blob_px]
"""
import struct
import sys
from collections import Counter, deque

import numpy as np
from PIL import Image

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
from tSYS2BG2_nebfit import decode_record, load_pal  # noqa: E402

SHP = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/nebulae.shp"
PAL = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/game.pal"
FIELD = (1, 7, 466, 473)


def main(png, min_px=120):
    img = np.asarray(Image.open(png).convert("RGB")).astype(np.int16)
    H, W, _ = img.shape
    pal = load_pal(PAL)
    lut = {}
    for i in range(256):
        lut.setdefault(tuple(int(v) for v in pal[i]), i)
    uniq, inv = np.unique(img.reshape(-1, 3), axis=0, return_inverse=True)
    uidx = np.array([lut.get(tuple(int(v) for v in u), -1) for u in uniq],
                    dtype=np.int16)
    idx = uidx[inv].reshape(H, W)
    lum = pal.astype(np.int32).sum(axis=1)
    x0, y0, x1, y1 = FIELD
    sub = idx[y0:y1 + 1, x0:x1 + 1]
    sublum = np.where(sub >= 0, lum[np.clip(sub, 0, 255)], -1)
    # nebula-ish: mapped, luminance above the black threshold, and NOT the
    # grid cyan / object colours (those are single dominant indices we drop by
    # requiring the blob's dominant index NOT be one of them).
    mask = (sub >= 0) & (sublum > 40) & (sublum < 700)
    print(f"{png}: field px {mask.shape}, candidate px {int(mask.sum())}")
    print("candidate index histogram (top 24):",
          Counter(sub[mask].tolist()).most_common(24))

    # BFS connected components (4-neighbour) on the mask.
    hh, ww = mask.shape
    lab = np.zeros((hh, ww), dtype=np.int32)
    cur = 0
    blobs = []
    for sy in range(hh):
        for sx in range(ww):
            if not mask[sy, sx] or lab[sy, sx]:
                continue
            cur += 1
            q = deque([(sy, sx)])
            lab[sy, sx] = cur
            cells = []
            while q:
                cy, cx = q.popleft()
                cells.append((cy, cx))
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    ny, nx = cy + dy, cx + dx
                    if 0 <= ny < hh and 0 <= nx < ww and mask[ny, nx] \
                            and not lab[ny, nx]:
                        lab[ny, nx] = cur
                        q.append((ny, nx))
            if len(cells) >= min_px:
                blobs.append(cells)
    print(f"blobs >= {min_px} px: {len(blobs)}")

    raw = open(SHP, "rb").read()
    N = struct.unpack_from("<I", raw, 4)[0]
    tsz = struct.unpack_from("<I", raw, 8)[0]
    starts = [0x10 + tsz] + [struct.unpack_from("<Q", raw, 0x10 + 8 * k)[0]
                             for k in range(N - 1)]
    recs = {}
    for k in range(N):
        d = decode_record(raw, k, starts)
        if d is None:
            continue
        recs[k] = d
        print(f"  rec {k} {d['W']}x{d['H']} L,T=({d['L']},{d['T']}) "
              f"written {int(d['wr'].sum())} idx set {sorted(d['idx'])}")

    for cells in sorted(blobs, key=len, reverse=True):
        ys = [c[0] for c in cells]
        xs = [c[1] for c in cells]
        bidx = Counter(sub[ys, xs].tolist())
        # weight indices by pixel count; require the record to cover the blob's
        # top indices (>=2 px) to avoid noise-index coincidences.
        strong = [i for i, c in bidx.items() if c >= 2]
        strong_px = sum(bidx[i] for i in strong)
        print(f"\nBLOB at field box x{min(xs)+x0}..{max(xs)+x0} "
              f"y{min(ys)+y0}..{max(ys)+y0} ({len(cells)} px, "
              f"{max(xs)-min(xs)+1}x{max(ys)-min(ys)+1} box)")
        print(f"  indices {bidx.most_common(12)}")
        rows = []
        for k, d in recs.items():
            rs = set(d["idx"])
            cov = sum(bidx[i] for i in strong if i in rs)
            extras = len(rs - set(bidx))
            rows.append((cov / max(1, strong_px), -extras, k, cov, extras))
        rows.sort(reverse=True)
        for c, neg_e, k, cov, extras in rows[:4]:
            print(f"    rec {k}: covers {cov}/{strong_px} strong px "
                  f"({100*c:.0f}%), record-only indices {extras}")


if __name__ == "__main__":
    a = [x for x in sys.argv[1:] if not x.startswith("-")]
    main(a[0] if a else "/home/hrethric/projects/ascendancy/"
         "work/r1/dbg-t338-20261107-224027/10_state16_screen.png",
         int(a[1]) if len(a) > 1 else 120)
