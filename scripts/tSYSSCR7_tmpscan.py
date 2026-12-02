#!/usr/bin/env python3
"""tSYSSCR-7 F7: decode winmgr .tmp backdrop frames ('1.10' magic, dims
u16(w-1,h-1) at +0x10, row-RLE payload from 0x28 — same grammar as shp rows:
C==0 row-end, C==1 skip buf[i] px, odd C>1 literal n=C>>1, even C fill n=C>>1
with next byte; golden law shp.cpp:52-57) and test the MEASURED header-disc
signature (tSYSSCR-4 F2: 14x14 at x482..496 y15..28, centre {15,87}, radial
adjacent-pair ramp {82..87,113..119,228..233}).

HYPOTHESIS: msg-1 handler 0x26bac backdrop blit 0x26f10 draws lib[0x9f10c]
frame [0x6fd52+2*[0x89325]] (live slots race/screen 0..7 = 7..14 = the eight
.tmp files; [0x89325]==0 in map state) -> 1starmap.tmp IS the star-map header
backdrop, and the sun disc is BACKDROP ART, not a runtime blit."""
import struct, sys
import numpy as np

RAMP = {82, 83, 84, 85, 86, 87, 113, 114, 115, 116, 117, 118, 119,
        228, 229, 230, 231, 232, 233, 15, 79, 122, 126, 128, 215, 216}
CORE = {15, 87}


def walk_rows(buf, i, W, rows):
    out = np.full((rows, W), -1, np.int16)
    n = len(buf)
    for r in range(rows):
        p = 0
        while True:
            if i >= n:
                return out, False, i
            C = buf[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += buf[i]; i += 1
                continue
            k = C >> 1
            if C & 1:
                k = min(k, n - i, W - p)
                if k > 0 and p < W:
                    out[r, p:p + k] = np.frombuffer(bytes(buf[i:i + k]), dtype=np.uint8)
                i += C >> 1
                p += C >> 1
            else:
                v = buf[i]; i += 1
                k = min(k, W - p)
                if k > 0:
                    out[r, p:p + k] = v
                p += k
    return out, True, i


def main():
    for path in sys.argv[1:]:
        d = open(path, "rb").read()
        magic = d[:4]
        H, W = struct.unpack_from("<HH", d, 0x10)
        W, H = W + 1, H + 1
        grid, ok, end = walk_rows(d, 0x28, W, H)
        filled = int((grid >= 0).sum())
        print(f"{path}: magic={magic} {W}x{H} ok={ok} consumed={end:#x}/{len(d):#x} filled={filled}/{W*H}")
        sub = grid[15:29, 482:497]
        vals = sorted(set(int(v) for v in sub.flatten() if v >= 0))
        nramp = sum(1 for v in sub.flatten() if v in RAMP)
        ncore = sum(1 for v in sub.flatten() if v in CORE)
        print(f"  disc-rect x482..496 y15..28: distinct={vals} ramp_px={nramp}/225 core={ncore}")
        for y in range(13, 31):
            print("   y%02d" % y, " ".join("%3d" % v for v in grid[y, 480:500]))
        m = np.zeros(256, bool)
        m[sorted(RAMP)] = True
        mask = np.where(grid >= 0, m[np.clip(grid, 0, 255)], False)
        best = (0, 0, 0)
        for y in range(0, H - 13):
            col = mask[y:y + 14]
            for x in range(0, W - 13):
                s = int(col[:, x:x + 14].sum())
                if s > best[0]:
                    best = (s, x, y)
        print(f"  best 14x14 ramp-density window: {best} (225=all-ramp)")


if __name__ == "__main__":
    main()
