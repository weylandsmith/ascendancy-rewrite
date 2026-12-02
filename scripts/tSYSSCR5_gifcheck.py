#!/usr/bin/env python3
"""tSYSSCR5: is the GIF at data-seg 0x48c44 (table slot, tSYSSCR-4 F8) the
header sun-disc?  Measure the 14x14 disc rect x482..496 y15..28 (tSYSSCR-4 F2:
dithered radial ramp, adjacent-index pairs {82..87}/{113..119}/{228..233},
core 15/87, centre (489.5,21.5))."""
import glob, struct, zipfile, io, sys
from PIL import Image

D = 0x242000


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def gif_walk(mem, off, cap=400000):
    """Return (w, h, ncolors, pal_bytes, pixels, total_len) for GIF at off."""
    assert mem[off:off + 6] in (b"GIF87a", b"GIF89a"), mem[off:off + 6]
    w, h = struct.unpack_from("<HH", mem, off + 6)
    packed = mem[off + 10]
    ncol = 2 << (packed & 7) if packed & 0x80 else 0
    p = off + 13
    pal = b""
    if packed & 0x80:
        pal = mem[p:p + 3 * ncol]
        p += 3 * ncol
    img_at = None
    while p < off + cap:
        b = mem[p]
        if b == 0x3B:
            break
        if b == 0x21:
            p += 2
            while mem[p]:
                p += 1 + mem[p]
            p += 1
        elif b == 0x2C:
            l, t, iw, ih = struct.unpack_from("<HHHH", mem, p + 3)
            lp = mem[p + 9]
            q = p + 10
            if lp & 0x80:
                q += 3 * ((lp & 7) + 1)
            q += 1
            img_at = (l, t, iw, ih, q, lp)
            while mem[q]:
                q += 1 + mem[q]
            q += 1
            p = q
        else:
            break
    return w, h, ncol, pal, img_at, p + 1 - off


def main():
    sav = sorted(glob.glob("work/r1/bank-t1086-preplay/4*.sav"))[0]
    mem = zipfile.ZipFile(sav).read("Memory")
    hs = bda_h(mem)
    if len(hs) != 1:
        print("H ambiguous", hs)
        return 1
    H = hs[0]
    off = D + 0x48C44 + H
    print("sav", sav, "H", H, "table lin", hex(off), "head", mem[off:off + 13].hex())
    w, h, ncol, pal, img_at, tlen = gif_walk(mem, off)
    print("GIF logical", w, "x", h, "ncolors", ncol, "img_desc", img_at[:4] if img_at else None, "total_len", tlen)
    if img_at:
        im = Image.open(io.BytesIO(mem[off:off + tlen]))
        im.load()
        px = im.convert("P")
        vals = sorted(set(px.crop((482, 15, 497, 29)).getdata()))
        print("disc-rect idx set:", vals)
        print("centre 4x3 (488,20):", list(px.crop((488, 20, 492, 23)).getdata()))
        # palette law check (tSYSSCR-4: (v<<2)|(v>>4))
        pv = list(pal[:3 * ncol])
        print("pal[0:6]", pv[:6], "pal[82*3]:", pv[82 * 3:82 * 3 + 3],
              "pal[15*3]:", pv[15 * 3:15 * 3 + 3],
              "pal[228*3]:", pv[228 * 3:228 * 3 + 3] if ncol > 228 else "n/a")
    # next GIFs behind it
    q = off + tlen
    for _ in range(4):
        k = mem.find(b"GIF8", q)
        if k < 0 or k - off > 0x300000:
            print("no more GIF")
            break
        gw, gh = struct.unpack_from("<HH", mem, k + 6)
        print("next GIF at +%d:" % (k - off), mem[k:k + 6].decode(), gw, "x", gh)
        q = k + 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
