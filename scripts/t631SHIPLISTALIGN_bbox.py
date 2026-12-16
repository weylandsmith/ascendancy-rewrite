import struct
from pathlib import Path
import numpy as np
from PIL import Image

root = Path("/home/hrethric/projects/ascendancy/extracted/ascend01/data")

def recs(path):
    b = path.read_bytes()
    magic, count, tsz = struct.unpack_from("<4sII", b, 0)
    out = []
    for k in range(count):
        off = (0x10 + tsz) if k == 0 else struct.unpack_from("<Q", b, 0x10 + 8*(k-1))[0]
        hdr = 0x00 if k == 0 else 0x10
        w, h = struct.unpack_from("<II", b, off + hdr)
        bbox = struct.unpack_from("<4i", b, off + 0x08)
        out.append((k, off, w, h, bbox))
    return magic, count, tsz, out

def walk_stream(b, off, W, H):
    """Decode the row-RLE stream (docs/re/shp.md S9) returning ink bbox."""
    p = off
    minx = miny = 10**9; maxx = maxy = -1
    for y in range(H):
        x = 0
        while p < len(b):
            c = b[p]; p += 1
            if c == 0:
                break
            if c == 1:
                x += b[p]; p += 1
            elif c & 1:
                n = c >> 1
                if x < W:
                    minx = min(minx, x); maxx = max(maxx, min(x+n-1, W-1))
                    miny = min(miny, y); maxy = max(maxy, y)
                x += n
                p += n
            else:
                n = c >> 1; p += 1
                if x < W:
                    minx = min(minx, x); maxx = max(maxx, min(x+n-1, W-1))
                    miny = min(miny, y); maxy = max(maxy, y)
                x += n
        if maxx < 0:
            return None
    return (minx, miny, maxx, maxy)

m, c, t, rs = recs(root / "planitem.shp")
print(f"planitem.shp magic={m!r} count={c} tsz={t}")
for k, off, w, h, bbox in rs:
    if k > 30:
        break
    ink = walk_stream(root.joinpath("planitem.shp").read_bytes(),
                      off + (0x08 if k == 0 else 0x18), w, h) if w and h and w < 400 and h < 400 else None
    print(f"  rec{k:2d} off={off:#07x} W={w:4d} H={h:4d} signed_bbox(L,T,R,B)={bbox} ink={ink}")

sm = sorted(root.glob("smship*.shp"))
print(f"\nsmship libs: {len(sm)} files; first {sm[0].name}")
for p in sm[:3]:
    m, c, t, rs = recs(p)
    print(f"  {p.name}: count={c}")
    for k, off, w, h, bbox in rs:
        ink = walk_stream(p.read_bytes(), off + (0x08 if k == 0 else 0x18), w, h) if w and h and w < 400 and h < 400 else None
        print(f"    rec{k} W={w} H={h} bbox={bbox} ink={ink}")
