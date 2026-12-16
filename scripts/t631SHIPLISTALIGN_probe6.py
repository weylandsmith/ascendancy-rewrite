#!/usr/bin/env python3
"""t631-SHIPLISTALIGN probe 6.

(A) Read the TYPE-10 list class table (immediate 0x5c70, cited in
    docs/re/_wip_t631POPUPFRAME.md W8b) and report the row-paint virtual slot
    +0x8fa / +0x8f6 targets, so the row painter function address is known
    rather than guessed.
(B) Report the planitem.shp / smship*.shp record W,H and the decoded INK bbox
    for the four witness rows (22 Shipyards, 23 Ship, 23 Orbital Shield? ->
    planitem row indices from planitem.txt) so the label-column law can be
    solved as anchor + f(record width) + gap.
"""
import struct
import sys

BIN = "/home/hrethric/projects/ascendancy/work/ascend_restored.bin"
D = open(BIN, "rb").read()

print("=== (A) class table @0x5c70: vtable slots ===")
base = 0x5c70
for off in (0x00, 0x04, 0x08, 0x0c, 0x8f6, 0x8fa, 0xa7, 0xb3, 0xbf, 0xc7,
            0xc4, 0xc5):
    v = struct.unpack_from("<I", D, base + off)[0]
    note = ""
    if 0x1000 < v < len(D) and (v & 3) == 0:
        note = "  <- plausible code/data ptr"
    print(f"  [0x5c70+0x{off:03x}] = {v:#010x}{note}")

print("\n=== (B) shape record dims ===")
from pathlib import Path

root = Path("/home/hrethric/projects/ascendancy/work/r1/game/extracted")
cands = list(root.glob("**/planitem.shp")) + list(root.glob("**/smship*.shp"))
if not cands:
    alt = Path("/home/hrethric/projects/ascendancy/work/r1")
    cands = list(alt.glob("**/planitem.shp")) + list(alt.glob("**/smship*.shp"))
for p in cands[:10]:
    b = p.read_bytes()
    magic = b[:4]
    count, tsz = struct.unpack_from("<II", b, 4)
    starts = [struct.unpack_from("<Q", b, 0x10 + 8 * k)[0]
              for k in range(min(count, 6))]
    dims = []
    for k in range(min(count, 6)):
        hdr = 0x00 if k == 0 else 0x10
        off = starts[k] if k < len(starts) else None
        if off is None:
            continue
        w, h = struct.unpack_from("<II", b, off + hdr)
        dims.append((k, w, h))
    print(f"{p.name}: magic={magic!r} count={count} tsz={tsz} dims={dims}")
