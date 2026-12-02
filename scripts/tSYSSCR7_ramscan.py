#!/usr/bin/env python3
"""tSYSSCR-7 F5: (A) what is at data-seg 0x4850c (the 0x26f10 backdrop-blit
arg2) in live save RAM? (B) does the MEASURED header-disc ramp exist ANYWHERE
in in-game RAM as a raw 14x14 sprite block (the raw blit 0x5caac copies record
indices verbatim, so if the disc is a sprite its indices must sit contiguously
in RAM)? Signature from tSYSSCR-4 F2: 14x14 at x482..496 y15..28, centre
{15,87}, all px in the ramp family, ring structure."""
import glob, struct, zipfile
import numpy as np

D = 0x242000  # data seg base (obj1 payload file offset)
RAMP = np.array(sorted({82, 83, 84, 85, 86, 87, 113, 114, 115, 116, 117, 118,
                        119, 228, 229, 230, 231, 232, 233, 15, 79, 122, 126,
                        128, 215, 216, 40, 65}), dtype=np.uint8)


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def main():
    sav = sorted(glob.glob("work/r1/bank-t1086-preplay/4*.sav"))[0]
    mem = zipfile.ZipFile(sav).read("Memory")
    H = bda_h(mem)[0]
    print("sav", sav, "H", H, "len", len(mem))
    # (A) data-seg 0x4850c region
    off = D + 0x4850c + H
    print("at 0x4850c:", mem[off:off + 64].hex())
    print("ascii:", mem[off:off + 32])
    off2 = D + 0x48c44 + H
    print("at 0x48c44 head:", mem[off2:off2 + 13])
    # (B) sprite scan over the WHOLE Memory member
    a = np.frombuffer(mem, dtype=np.uint8)
    ok = np.zeros(256, dtype=bool)
    ok[RAMP] = True
    m = ok[a]
    n = len(a)
    # per-row integral over width windows is stride-dependent; loop strides
    hits = []
    for s in range(14, 33):
        h = (n // s) - 14
        if h <= 0:
            continue
        g = m[:h * s + 14 * s].reshape(h + 14, s)
        # 14x14 all-true windows: sliding
        from numpy import cumsum
        # column-wise running count
        cs = np.cumsum(m.reshape(-1)[: (h + 14) * s].reshape(h + 14, s), axis=0)
        # width-14 window via cumsum on rows is expensive for s<14+? use
        # simple loop over 14 row offsets with a width mask
        acc = np.ones((h, s - 13), dtype=np.int32)
        for r in range(14):
            row = g[r:r + h]
            # horizontal running sum of 14
            c = np.cumsum(row, axis=1)
            wsum = c[:, 13:] - np.hstack([np.zeros((h, 1), dtype=np.int64),
                                          c[:, :-14]])
            acc = np.minimum(acc, wsum)
        ys, xs = np.where(acc >= 14)
        for y, x in zip(ys[:200], xs[:200]):
            base = y * s + x
            blk = a[base:base + 13 * s + 13].reshape(14, s)[:, :14]
            c00 = blk[7, 6], blk[7, 7], blk[6, 6], blk[6, 7]
            if not any(v in (15, 87) for v in c00):
                continue
            # ring check: r~6..7 px mostly 113..119/215/216/40/82/83
            ring = [blk[0, x2] for x2 in range(14)] + [blk[13, x2] for x2 in range(14)]
            ring += [blk[y2, 0] for y2 in range(14)] + [blk[y2, 13] for y2 in range(14)]
            fr = sum(1 for v in ring if v in (113, 114, 115, 116, 117, 118, 119, 215, 216, 82, 83)) / len(ring)
            if fr >= 0.6:
                hits.append((s, base, hex(base), round(fr, 2), list(c00)))
        if hits:
            print("stride", s, "hits:", hits[:10])
    print("TOTAL candidate sprite hits:", len(hits))
    for hh in hits[:20]:
        print(hh)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
