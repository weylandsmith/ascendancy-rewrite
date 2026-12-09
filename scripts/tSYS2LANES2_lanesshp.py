#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2: measure lanes.shp — the system-view STAR-LANE item sprite.

Law basis (docs/re/_wip_tSYS2LANES.md F17): the renderer fn 0x1a4f8 shape arm
0x1a6d8 draws EVERY display-list item whose WORD[item+5] shape slot != 0xffff;
the lane (kind-3) producer 0x1d60c..0x1d638 calls the item builder 0x1ce1c with
ebx=2 (the batfx.txt named-shape TABLE INDEX, resolved to a cache slot at
0x1ce4d) and ecx = lane+0x23 bit0 + bit1 (0x1d612..0x1d627). batfx.txt line 3
is the count 81 and table index 2 = "data\\lanes.shp".

Answers, by measurement:
  1. record count (the frame law yields 0..3) and each record's TRUE dims
     under the port's dims law (docs/re/_wip_tA1.md F2: bbox-diff at rec+8,
     NOT the canvas pair) + its bbox, which is the RECT the vendor's hover
     hit-test 0x1a3b8 RECT arm (scale*bbox + the projected point) uses;
  2. whether the row-RLE walk completes EXACTLY at the directory span under
     each dims reading (the exact-span test that decides the dims law);
  3. what each frame looks like (ascii) and its palette classes: which frames
     are the plain lane and which are the flagged variants.
"""
import struct
import sys

PATH = "extracted/ascend01/data/lanes.shp"
PAL = "extracted/ascend01/data/game.pal"


def load_lib(path):
    d = open(path, "rb").read()
    assert d[:4] == b"1.10", "magic"
    n, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for k in range(1, n):
        starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * (k - 1))[0])
    starts.append(len(d))
    return d, n, starts


def walk(d, s, e, W, H, hs):
    """Row-RLE grammar per docs/re/shp.md S9. Returns (rows, consumed) or
    (None, consumed) when the stream runs past the span."""
    p = s + hs
    rows = []
    for _ in range(H):
        row = []
        while True:
            if p >= e:
                return None, p - s
            c = d[p]
            p += 1
            if c == 0:
                break
            if c == 1:
                ln = d[p]
                p += 1
                row.extend([None] * ln)
                continue
            if c & 1:
                ln = c >> 1
                row.extend(d[p:p + ln])
                p += ln
                continue
            v = d[p]
            p += 1
            row.extend([v] * (c >> 1))
        rows.append(row)
    return rows, p - s


def main():
    d, n, starts = load_lib(PATH)
    pal = open(PAL, "rb").read()

    def col(i):
        r, g, b = pal[3 * i], pal[3 * i + 1], pal[3 * i + 2]
        return (r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (b >> 4))

    print(f"lanes.shp: {n} records (the frame law lane+0x23 bits0-1 yields "
          f"0..3 -> every frame has a use)")
    for k in range(n):
        s, e = starts[k], starts[k + 1]
        span = e - s
        canvas = struct.unpack_from("<HH", d, s)
        bbox = struct.unpack_from("<iiii", d, s + 8)
        cands = []
        if k == 0:
            cands.append(("rec0 u32-pair@0",
                          struct.unpack_from("<II", d, s), 8, (0, 0, 0, 0)))
        else:
            cands.append(("bbox-diff@rec+8",
                          (bbox[2] - bbox[0] + 1, bbox[3] - bbox[1] + 1),
                          0x18, bbox))
            cands.append(("canvas-pair@rec+0", canvas, 0x18, bbox))
        print(f"\nrec{k}: span {s}..{e} ({span} B)  canvas u16 pair "
              f"{canvas}  bbox i32 {bbox}")
        chosen = None
        for label, (W, H), hs, bb in cands:
            rows, used = walk(d, s, e, W, H, hs)
            exact = rows is not None and used == span
            print(f"   {label:20s} dims {W}x{H}: walk "
                  f"{'COMPLETE' if rows is not None else 'OVERRUN'}"
                  f" consumed {used} B of {span}"
                  f"{'  == EXACT SPAN' if exact else ''}")
            if chosen is None and rows is not None:
                chosen = (label, W, H, rows, bb)
        if chosen is None:
            continue
        label, W, H, rows, bb = chosen
        hist = {}
        for row in rows:
            for v in row:
                if v is not None:
                    hist[v] = hist.get(v, 0) + 1
        print(f"   CHOSEN {label} dims {W}x{H} bbox {bb}; painted px "
              f"{sum(hist.values())}")
        top = sorted(hist.items(), key=lambda kv: -kv[1])[:6]
        print("   top palette: " + ", ".join(
            f"pal{i}={c} rgb{col(i)}" for i, c in top))
        lines = []
        for y in range(0, H, 3):
            ln = []
            for x in range(0, W, 2):
                blk = [rows[yy][xx]
                       for yy in range(y, min(y + 3, len(rows)))
                       for xx in range(x, min(x + 2, len(rows[yy])))]
                ln.append("." if all(v is None for v in blk) else "#")
            lines.append("".join(ln))
        print("   ascii (rows/3 x cols/2, '#' = painted):")
        for ln in lines:
            print("   " + ln)
    return 0


if __name__ == "__main__":
    sys.exit(main())
