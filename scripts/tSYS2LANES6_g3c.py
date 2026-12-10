#!/usr/bin/env python3
"""tSYS2LANES6 G3c: resolve the lane endpoints that DO NOT land on the
stride-96 star-name grid, from t338 56.sav.

Laws used (all banked):
  pointer law: guest linear = DS + image offset, DS = 0x242000 + H.
  lane pool = DS + 0x16147, count WORD DS+0x177d3, stride 0x27.
  lane+0 / lane+4 = star-record pointers (record start = star NAME addr - 0x1c).
  star record: stride 96, name anchored; name-0x18 = system index (0-based),
  name-0x14 = f32 x,y,z.
"""
import os, sys, struct, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names, STRIDE_S

ROOT = "work/r1"
RUN = os.path.join(ROOT, "dbg-t338-20261107-224027")
POOL, CNT, GAME = 0x16147, 0x177d3, 0x12e10
STRIDE = 0x27

slots = load_slots(RUN, idx=None)
fname, mem, H = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + H
print(f"save={fname} H={H:#x} DS={DS:#x}")

names = find_star_names(mem, H)
print(f"find_star_names -> {len(names)} names")
star_base = {p + H - 0x1c: (k, nm) for k, (p, nm) in enumerate(names)}

n = struct.unpack_from("<H", mem, CNT + DS)[0]
print(f"lane count ds:0x177d3 = {n}; star count ds:0x16145 = "
      f"{struct.unpack_from('<H', mem, 0x16145 + DS)[0]}")

unresolved = []
rows = []
for i in range(n):
    base = POOL + DS + i * STRIDE
    a = struct.unpack_from("<I", mem, base)[0]
    b_ = struct.unpack_from("<I", mem, base + 4)[0]
    ra = star_base.get(a - H)
    rb = star_base.get(b_ - H)
    rows.append((i, a, b_, ra, rb))
    if ra is None:
        unresolved.append((i, "A", a))
    if rb is None:
        unresolved.append((i, "B", b_))

print(f"\nlanes with an endpoint OFF the star grid: "
      f"{sorted({r[0] for r in rows if r[3] is None or r[4] is None})}")
print(f"flagged (bit0 of +0x23): "
      f"{[i for i in range(n) if mem[POOL+DS+i*STRIDE+0x23] & 1]}")

print(f"\n{len(unresolved)} unresolved endpoint pointers:")
seen = {}
for lane, endp, ptr in unresolved:
    tag = f"{lane}/{endp}"
    if ptr in seen:
        print(f"  lane{tag}: ptr {ptr:#x} == same pointer as {seen[ptr]}")
        continue
    seen[ptr] = tag
    img = ptr - H
    print(f"\n  lane{tag} ptr={ptr:#x} (image {img:#x}, DS-rel {ptr-DS:#x})")
    raw = mem[ptr:ptr+0x40]
    # hexdump
    for off in range(0, 0x40, 16):
        chunk = raw[off:off+16]
        hx = " ".join(f"{b:02x}" for b in chunk)
        asc = "".join(chr(b) if 32 <= b < 127 else "." for b in chunk)
        print(f"    {ptr+off:08x}  {hx}  {asc}")
    # ascii name at ptr+0x1c (star-record convention: record start + 0x1c = name)
    for delta in (0x1c, 0x00, -0x1c):
        s = mem[ptr+delta:ptr+delta+20]
        z = s.find(b"\x00")
        if 2 <= z <= 18 and re.fullmatch(rb"[A-Za-z][A-Za-z ]*", s[:z]):
            print(f"    ASCII at ptr{delta:+#x}: {s[:z].decode()!r}")
    # delta to nearest star-grid record
    ds_ = [ (img - (p + H - 0x1c)) for p, _ in names ]
    near = min(ds_, key=abs)
    print(f"    nearest star-grid record delta: {near:+#x} "
          f"({near/96:+.2f} * 96)")

print("\n--- full lane table (endpoint names) ---")
for i, a, b_, ra, rb in rows:
    base = POOL + DS + i * STRIDE
    na = f"{ra[1]}#{ra[0]}" if ra else f"RAW{a-H:#x}"
    nb = f"{rb[1]}#{rb[0]}" if rb else f"RAW{b_-H:#x}"
    print(f"lane{i:2d} flag={mem[base+0x23]&1} +20={mem[base+0x20]:3d} "
          f"+21={mem[base+0x21]:3d} +22={mem[base+0x22]} {na:<18} <-> {nb}")
