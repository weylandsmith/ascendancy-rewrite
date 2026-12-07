#!/usr/bin/env python3
"""tABIL-USE W3: find every site that touches the dialog record array
(obj+0xc95 .. obj+0xda3, stride 0x1b) or the string-pool keywords the dialog
block loader parses. Base-0 restored image (work/ascend_restored.bin).

Read-only. Prints offsets only; nothing is modified.
"""
import re
import struct
import sys

IMG = "work/ascend_restored.bin"
data = open(IMG, "rb").read()
print("image", len(data), hex(len(data)))

# 1) every disp32 that would READ/WRITE any byte of the record array fields the
#    loader + 0x37b6c use: 0xc95..0xda3 (record base, count) plus the per-record
#    field offsets reached via 0xc95+27k. A disp32 read of record field f at
#    offset D touches bytes D..D+3, so D in 0xc92..0xda3 can touch 0xccb..0xcce.
hits = {}
for d in range(0xc92, 0xda4):
    pat = struct.pack("<I", d)
    for m in re.finditer(re.escape(pat), data):
        hits.setdefault(d, []).append(m.start())
print("\n== disp32 sites in 0xc92..0xda3 ==")
for d in sorted(hits):
    print(f"  disp {hex(d)}: {len(hits[d])} sites {[hex(o) for o in hits[d]][:14]}")

# 2) string pool: dump the keyword strings the loader compares against.
pool = [0x197b, 0x1985, 0x19b8, 0x1a0d, 0x1a22, 0x1a36, 0x1a65, 0x1ab5,
        0x1acd, 0x1c8f, 0x1ca1, 0x1cab, 0x84523, 0x84574, 0x84592]
print("\n== string pool dumps ==")
for a in pool:
    end = data.find(b"\0", a)
    s = data[a:end if 0 < end < a + 80 else a + 64]
    try:
        txt = s.decode("latin-1")
    except Exception:
        txt = s.hex(" ")
    print(f"  {hex(a)}: {txt!r}")

# 3) pointer table PTR_LAB_00070003_1_00001acd (the multi-keyword list that
#    sets record flag bits) - dump the pointer array that follows.
a = 0x1acd
print("\n== table at 0x1acd (entries until a null/unreasonable ptr) ==")
for k in range(12):
    off = a + 4 * k
    v = struct.unpack_from("<I", data, off)[0]
    if v == 0 or v > len(data):
        print(f"  [{k}] {hex(off)}: {hex(v)} (end)")
        break
    end = data.find(b"\0", v)
    s = data[v:end if 0 < end < v + 60 else v + 40]
    print(f"  [{k}] {hex(off)}: -> {hex(v)} {s.decode('latin-1')!r}")
