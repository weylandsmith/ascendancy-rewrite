#!/usr/bin/env python3
"""tSYSSCR-9K P3 — locate the DESIGN RECORD behind [ship+0xa7] low-24.

Hypotheses: (a) the low-24 pointer is a guest-linear design-record pointer
(read at member = value + 0x88 per the pointer-value law); (b) it is an
offset into a design arena; (c) the design record is the stride-0x1ee table
(t17 law, count at +0xd86). Probe: deref rec33's low-24 both ways and dump
candidate regions; look for the design NAME ('Escutcheon B' is the SHIP
name; the design name may equal it) and for a hull byte == 3.
"""
import re
import struct
import sys
import zipfile

path = sys.argv[1] if len(sys.argv) > 1 else \
    "work/r1/bank-t1086-preplay/60.sav"
mem = zipfile.ZipFile(path).read("Memory")
B = {mo.start() - (0x82bb0 + 0x73e40 + 8)
     for mo in re.finditer(b"\x1e\x00Factory", mem)}.pop()
g = lambda X: B + 0x82bb0 + X
print(f"B={B:#x} mem={len(mem):#x}")

base = g(0x3a095)
recs = {}
for k in range(107):
    r = base + k * 0x162
    own = struct.unpack_from("<I", mem, r + 0x54)[0] >> 16
    if own >= 20:
        continue
    a7 = struct.unpack_from("<I", mem, r + 0xa7)[0]
    recs[k] = (own, mem[r + 0x58], a7,
               mem[r + 0x34:r + 0x34 + 30].split(b"\x00")[0].decode(
                   "latin1", "replace"))

# distinct low-24 pointers
ptrs = {}
for k, (own, kind, a7, nm) in recs.items():
    ptrs.setdefault(a7 & 0xffffff, []).append((k, own, a7 >> 24, nm))
print(f"distinct low24 design ptrs: {len(ptrs)}")
for p, lst in sorted(ptrs.items()):
    print(f"  ptr {p:#08x}: " + ", ".join(f"rec{k} own{o} hull{h} {nm!r}"
                                          for k, o, h, nm in lst))

# H(a): guest-linear -> member = value + 0x88? (pointer-value law)
# but these low-24 values (0x14..0x3c range) are NOT full linear addrs
# (linear data seg ~0x242000+). Try: value is an OFFSET into some arena.
# H(b): design table stride 0x1ee: value/0x1ee = index?
print("\n-- low24 / 0x1ee, /0x800 --")
for p in sorted(ptrs):
    print(f"  {p:#08x} /0x1ee={p/0x1ee:.3f} /0x800={p/0x800} rem={p%0x800}")

# Search the save for a design table: stride 0x1ee records whose +0xd holds
# a pointer to a string, count at +0xd86 hi16.
print("\n-- stride-0x1ee table hunt (count@+0xd86 hi16 1..60, name ptrs) --")
found = []
for p in range(0, len(mem) - 0xda8, 4):
    v = struct.unpack_from("<I", mem, p + 0xd86)[0]
    n = v >> 16
    if not (1 <= n <= 60):
        continue
    ok = 0
    for k in range(min(n, 4)):
        q = struct.unpack_from("<I", mem, p + k * 0x1ee + 0xd)[0]
        if 0x240000 <= q <= 0x400000:
            ok += 1
    if ok >= min(n, 3):
        found.append((p, n))
for p, n in found[:10]:
    names = []
    for k in range(min(n, 6)):
        q = struct.unpack_from("<I", mem, p + k * 0x1ee + 0xd)[0]
        s = b""
        if 0 < q + 0x88 < len(mem):
            s = mem[q + 0x88:q + 0x88 + 24].split(b"\x00")[0]
        names.append(s[:20])
    print(f"  table@{p:#x} n={n}: {names}")
