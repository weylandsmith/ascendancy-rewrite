#!/usr/bin/env python3
"""tSYS2-BG2 F11: FIT nebulae.shp RECORDS to the vendor's painted nebula in
the t338 system-view capture (work/r1/dbg-t338-20261107-224027/
10_state16_screen.png).

Why a fit is needed: the placement TABLE is measured (ds:0x4348d, 9 records,
radius exactly 1000, integer-degree azimuth, descending order -- F3) but the
vendor's camera YAW for this capture is not, so projected positions cannot be
predicted. What IS camera-independent and therefore testable here:
  (a) WHICH RECORD is painted (identity),
  (b) the SCALE (F4: item+0xf := 0x10000 = 1.0 on every frame => 1:1 record
      size, no depth scaling),
  (c) the ANCHOR convention (library metadata hotspot i32x2 = (-29,-35)).

Method: decode each record with the port's decoder law (shp.md S9 row-RLE;
dims per S16/S17: k==0 u32 pair at rec+0x00 stream +0x08, k>=1 u32 pair at
rec+0x10 stream +0x18). Map the capture to palette indices, then slide the
record's WRITTEN-pixel mask over the field and score
    score = #(record-written px that land on a painted px whose index is in
             the record's written-index set)
    clash = #(record-written px that land on a painted px whose index is NOT
             in that set)
The vendor kind-4 blit passes flags=0 (plain blit, no palette op -- F5), so a
true placement must have clash == 0 and score == written px.

Usage: tSYS2BG2_nebfit.py [png ...]
"""
import struct
import sys
from collections import Counter

import numpy as np
from PIL import Image

SHP = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/nebulae.shp"
PAL = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/game.pal"
# BatModeWnd field (windows.txt verbatim, as used across tSYS2-*).
FIELD = (1, 7, 466, 473)


def load_pal(path):
    raw = open(path, "rb").read()
    n = min(len(raw) // 3, 256)
    pal = np.zeros((256, 3), dtype=np.int16)
    for i in range(n):
        pal[i] = (raw[3 * i] * 255 // 63, raw[3 * i + 1] * 255 // 63,
                  raw[3 * i + 2] * 255 // 63)
    return pal


def decode_record(img, k, starts):
    """PORT decoder law (rewrite/src/formats/shp.cpp tA1 BBOX-DIFF law,
    decompile FUN_00061058: dims = (short)[hdr+0x10]-[hdr+8]+1,
    (short)[hdr+0x14]-[hdr+0xc]+1; stream at rec+0x08 for k==0 and rec+0x18
    for k>=1, bbox quad at stream-0x10; placement offset = (L,T)).
    Returns dict or None."""
    off = starts[k]
    stream = off + (0x08 if k == 0 else 0x18)
    b = stream - 0x10
    L, T, R, B = struct.unpack_from("<4i", img, b)
    W, Hh = R - L + 1, B - T + 1
    if not (2 <= W <= 4096 and 2 <= Hh <= 4096):
        return None
    rows, stride = int(Hh), int(W)
    buf = np.full(rows * stride, 0xFF, dtype=np.uint8)
    wr = np.zeros(rows * stride, dtype=bool)
    written = Counter()
    p = stream
    ok = True
    for r in range(rows):
        pos = 0
        while p < len(img):
            c = img[p]
            p += 1
            if c == 0:
                break
            if c == 1:
                pos += img[p] + 1
                p += 1
                continue
            if c & 1:
                n = c >> 1
                for j in range(n):
                    v = int(img[p + j])
                    if 0 <= pos + j < stride:
                        buf[r * stride + pos + j] = v
                        wr[r * stride + pos + j] = True
                        written[v] += 1
                p += n
                pos += n
            else:
                n = c >> 1
                v = int(img[p])
                p += 1
                for j in range(n):
                    if 0 <= pos + j < stride:
                        buf[r * stride + pos + j] = v
                        wr[r * stride + pos + j] = True
                        written[v] += 1
                pos += n
        if pos > stride + 64:
            ok = False
            break
    if not ok:
        return None
    return {"W": int(W), "H": int(Hh), "L": int(L), "T": int(T), "rows": rows,
            "stride": stride,
            "buf": buf.reshape(rows, stride),
            "wr": wr.reshape(rows, stride), "idx": written}


def slide(field_idx, wmask, imask):
    """Slide wmask (rows x W bool) over the field's index image. For each
    placement (ay,ax): score = #written px landing on a painted px whose
    palette index is IN the record's written-index set; clash = #written px
    landing on a painted px of an INCOMPATIBLE index. A TRUE placement needs
    clash == 0 and score == written px.
    Cross-correlation done with per-row run decomposition + column prefix sums
    (no scipy on this host): score(ay,ax) = sum over mask rows i and runs
    [a,b] of Pc[ay+i, b+1] - Pc[ay+i, a] where Pc is compat's column prefix."""
    fh, fw = field_idx.shape
    rows, W = wmask.shape
    if rows > fh or W > fw:
        return 0, []
    valid = field_idx >= 0
    compat = np.zeros_like(valid)
    compat[valid] = imask[field_idx[valid]]
    AH, AW = fh - rows + 1, fw - W + 1

    def colprefix(m):
        p = np.zeros((fh, fw + 1), dtype=np.int32)
        np.cumsum(m.astype(np.int32), axis=1, out=p[:, 1:])
        return p

    Pg, Pb = colprefix(compat), colprefix(~compat & valid)
    G = np.zeros((AH, AW), dtype=np.int32)
    Bs = np.zeros((AH, AW), dtype=np.int32)
    for i in range(rows):
        row = wmask[i]
        # decompose the mask row into runs of ones
        d = np.diff(np.concatenate(([0], row.view(np.int8), [0])))
        starts = np.flatnonzero(d == 1)
        ends = np.flatnonzero(d == -1)      # exclusive
        for a, b in zip(starts.tolist(), ends.tolist()):
            # run is [a,b) ; prefix p[:,j] = sum of cols 0..j-1
            G += Pg[i:i + AH, b:b + AW] - Pg[i:i + AH, a:a + AW]
            Bs += Pb[i:i + AH, b:b + AW] - Pb[i:i + AH, a:a + AW]
    tot = int(wmask.sum())
    flat = [(-int(G[ay, ax]), int(Bs[ay, ax]), ay, ax)
            for ay in range(AH) for ax in range(AW)]
    flat.sort()
    return tot, [(-s, c, ay, ax) for s, c, ay, ax in flat]


def main(pngs):
    im = Image.open(pngs[0]).convert("RGB")
    img = np.array(im).astype(np.int16)
    H_img, W_img, _ = img.shape
    pal = load_pal(PAL)
    # palette index map: exact match, else -1 (NO nearest-colour fudge: a
    # nearest-neighbour map would manufacture false compatibility).
    lut = {}
    for i in range(256):
        lut.setdefault(tuple(int(v) for v in pal[i]), i)
    flat = img.reshape(-1, 3)
    uniq, inv = np.unique(flat, axis=0, return_inverse=True)
    uidx = np.array([lut.get(tuple(int(v) for v in u), -1) for u in uniq],
                    dtype=np.int16)
    idx = uidx[inv].reshape(H_img, W_img)
    n_unmapped = int((idx < 0).sum())
    print(f"capture {pngs[0]}")
    print(f"  {W_img}x{H_img}; exact palette-index map: {n_unmapped} px "
          f"unmapped of {H_img*W_img} ({100.0*n_unmapped/(H_img*W_img):.2f}%)")

    raw = open(SHP, "rb").read()
    N = struct.unpack_from("<I", raw, 4)[0]
    tsz = struct.unpack_from("<I", raw, 8)[0]
    starts = [0x10 + tsz] + [struct.unpack_from("<Q", raw, 0x10 + 8 * k)[0]
                             for k in range(N - 1)]
    meta = struct.unpack_from("<4H2i", raw, 0x10 + 8 * (N - 1))
    print(f"nebulae.shp N={N} tsz={tsz} file={len(raw)} "
          f"metadata_slots={meta}")
    recs = []
    for k in range(N):
        d = decode_record(raw, k, starts)
        recs.append(d)
        if d is None:
            print(f"  rec {k}: DECODE FAIL (dims gate)")
            continue
        print(f"  rec {k}: dims {d['W']}x{d['H']} walk {d['rows']} rows "
              f"stride {d['stride']} written {int(d['wr'].sum())} px, "
              f"{len(d['idx'])} distinct idx, top "
              f"{d['idx'].most_common(5)}")

    x0, y0, x1, y1 = FIELD
    field = idx[y0:y1 + 1, x0:x1 + 1]
    print(f"\nSLIDE FIT over field x{x0}..{x1} y{y0}..{y1}")
    print("  (score = written px on index-compatible painted px; "
          "clash = written px on incompatible painted px; a TRUE placement "
          "needs clash 0 and score == written)")
    rows_out = []
    for k, d in enumerate(recs):
        if d is None or not d["idx"]:
            continue
        imask = np.zeros(256, dtype=bool)
        for v in d["idx"]:
            imask[v] = True
        tot, res = slide(field, d["wr"], imask)
        if not res:
            continue
        best = res[0]
        clean = [r for r in res if r[1] == 0][:3]
        rows_out.append((best[0], k, best[1], best[2], tot, len(clean)))
        print(f"  rec {k} {d['W']}x{d['H']}: best score {best[0]}/{tot} "
              f"clash {best[1]} at field (x={best[3]+x0}, y={best[2]+y0}); "
              f"clash-free placements: {len(clean)}"
              + (f" best clean {clean[0][0]}/{tot} at "
                 f"(x={clean[0][3]+x0}, y={clean[0][2]+y0})" if clean else ""))
    rows_out.sort(reverse=True)
    print("\nRANKING by score:")
    for s, k, ay, ax, tot, nc in rows_out:
        print(f"  rec {k}: {s}/{tot} written px, clash-free placements {nc}, "
              f"top-left ({ax+x0},{ay+y0})")


if __name__ == "__main__":
    main(sys.argv[1:] or [
        "/home/hrethric/projects/ascendancy/work/r1/dbg-t338-20261107-224027/"
        "10_state16_screen.png"])
