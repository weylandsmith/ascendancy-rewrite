#!/usr/bin/env python3
"""tSYSSCR-7 F1: does the data-seg GIF87a (0x48c44, tSYSSCR-5) contain ANY
14x14 window matching the measured header-disc ramp signature (tSYSSCR-4 F2)?
Also: palette RGB of ramp indices vs the GIF's disc-rect indices {248,251,
252,253}."""
import glob, struct, zipfile, io
from PIL import Image

D = 0x242000


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def main():
    sav = sorted(glob.glob("work/r1/bank-t1086-preplay/4*.sav"))[0]
    mem = zipfile.ZipFile(sav).read("Memory")
    H = bda_h(mem)[0]
    off = D + 0x48C44 + H
    im = Image.open(io.BytesIO(mem[off:off + 102790]))
    im.load()
    px = im.convert("P")
    pal = im.getpalette()[:768]
    W, Hh = px.size
    grid = [list(px.crop((0, y, W, y + 1)).getdata()) for y in range(Hh)]
    # measured ramp index families from tSYSSCR-4 F2 (r0..r7.5 sets)
    ramp = {82, 83, 84, 85, 86, 87, 113, 114, 115, 116, 117, 118, 119,
            228, 229, 230, 231, 232, 233, 15, 79, 122, 126, 128, 215, 216,
            40, 65}
    core = {15, 87}
    best = []
    for y in range(0, Hh - 14):
        for x in range(0, W - 14):
            s = set()
            ok = True
            for yy in range(y, y + 14):
                rr = grid[yy]
                for xx in range(x, x + 14):
                    v = rr[xx]
                    if v not in ramp:
                        ok = False
                        break
                    s.add(v)
                if not ok:
                    break
            if ok and len(s) >= 5 and (s & core):
                best.append((len(s), x, y))
    best.sort(reverse=True)
    print("candidate 14x14 all-ramp+core windows:", len(best), best[:10])
    # looser: any 14x14 window containing >=30 ramp-family px
    from collections import Counter
    cnt = Counter()
    for y in range(0, Hh - 14, 2):
        for x in range(0, W - 14, 2):
            n = sum(1 for yy in range(y, y + 14, 2) for xx in range(x, x + 14, 2)
                    if grid[yy][xx] in ramp)
            cnt[n] += 1
    print("ramp-px count histogram (stride2 sampling) top:", cnt.most_common(6))
    mx = max(cnt)
    print("max ramp-px in any 14x14 (stride2):", mx)
    for i in (15, 87, 85, 228, 82, 232, 113, 248, 251, 252, 253):
        print("pal", i, pal[i * 3:i * 3 + 3])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
