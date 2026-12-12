#!/usr/bin/env python3
# tFLEETROW-2-CLIP F3b: per-class CLIP-BITE CENSUS over all 21 vendor
# smship libs. Composed origin law (tFLEETROW-1/t434b): x = 73 + L,
# y = 97 + T (+106*row); clip band row 0 = x [8,603], y [47,152] INCLUSIVE
# (banked dest struct MEM_ARTSSHIPS#1_002E8974.BIN + FUN_0005caac prologue,
# docs/re/_wip_tFLEETROW2.md F1/F3a). Prints, per hull class, the composed
# left/top span across the 21 libs and how many libs the x-clip (x0=8) and
# y-clip (y0=47) actually bite.
# Run: /home/hrethric/tools/revenv/bin/python scripts/tFLEETROW2_clipbite.py
import struct, glob, os, collections

ANCHOR_X, ANCHOR_Y = 73, 97          # 0x41+8, 0x32+47 (5caac.c:58-64)
CLIP_X0, CLIP_Y0, CLIP_X1, CLIP_Y1 = 8, 47, 603, 152  # banked dest struct

def parse(path):
    img = open(path, 'rb').read()
    count = struct.unpack_from('<I', img, 4)[0]
    tsz = struct.unpack_from('<I', img, 8)[0]
    te = 0x10 + tsz
    starts = [te]
    for k in range(count - 1):
        starts.append(struct.unpack_from('<Q', img, 0x10 + 8 * k)[0])
    out = []
    for k in range(count):
        rec = starts[k]
        s_off = rec + 8 if k == 0 else rec + 0x18
        L, T, R, B = struct.unpack_from('<iiii', img, s_off - 0x10)
        out.append((L, T, R, B))
    return out

percls = collections.defaultdict(list)
for p in sorted(glob.glob('extracted/ascend01/data/smship*.shp')):
    for k, (L, T, R, B) in enumerate(parse(p)):
        percls[k].append((ANCHOR_X + L, ANCHOR_Y + T, ANCHOR_X + R, ANCHOR_Y + B,
                          os.path.basename(p)))

nlibs = sum(len(v) for v in percls.values()) // 4
print(f"libs: {nlibs}   band row0: x [{CLIP_X0},{CLIP_X1}] y [{CLIP_Y0},{CLIP_Y1}] inclusive")
for k in sorted(percls):
    v = percls[k]
    lefts = [a for a, b, c, d, n in v]
    tops = [b for a, b, c, d, n in v]
    rights = [c for a, b, c, d, n in v]
    bots = [d for a, b, c, d, n in v]
    cx = sum(1 for a in lefts if a < CLIP_X0)
    cy = sum(1 for b in tops if b < CLIP_Y0)
    print(f"class {k}: composed left {min(lefts)}..{max(lefts)} "
          f"(x-clipped in {cx}/{len(v)} libs), top {min(tops)}..{max(tops)} "
          f"(y-clipped in {cy}/{len(v)}), right max {max(rights)} "
          f"(x1-clipped {sum(1 for c in rights if c > CLIP_X1)}), "
          f"bottom max {max(bots)} (y1-clipped {sum(1 for d in bots if d > CLIP_Y1)})")

# The witness lib, spelled out (race 19 = t434b's live lib).
for name, recs in [(os.path.basename(p), parse(p))
                   for p in sorted(glob.glob('extracted/ascend01/data/smship19.shp'))]:
    print(f"\n{name} (t434b witness lib):")
    for k, (L, T, R, B) in enumerate(recs):
        print(f"  rec {k}: composed x {ANCHOR_X+L}..{ANCHOR_X+R} y {ANCHOR_Y+T}..{ANCHOR_Y+B}"
              f"{'  <- x-clipped at 8' if ANCHOR_X+L < CLIP_X0 else ''}"
              f"{'  <- y-clipped at 47' if ANCHOR_Y+T < CLIP_Y0 else ''}")
