#!/usr/bin/env python3
"""tSYS2LANES6 G3c step 2: identify the two star-grid slots the 5 unresolved
lane endpoints point at.

Measured in step 1 (scripts/tSYS2LANES6_key.py): the endpoint key law is
    star NAME read address == lane_endpoint_pointer - 0x1c      (111/116)
The 5 misses are just TWO pointers, both stride-96-aligned BELOW the first
name find_star_names() accepts:
    0x255ba9 = first_named(0x255c69) - 0xc0   (grid slot -2)  lanes 0A, 25B, 41B
    0x255c09 = first_named(0x255c69) - 0x60   (grid slot -1)  lanes 1A, 34B
Star record fields (r1_star_table.py, name-relative): -0x18 idx, -0x14 f32 xyz,
-0x20 sentinel, +0x2A u32[5] planet pointers.
"""
import os, sys, struct, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names, STRIDE_S, SNAME_RE

RUN = "work/r1/dbg-t338-20261107-224027"
POOL, CNT, STARCNT = 0x16147, 0x177d3, 0x16145

fname, mem, H = [s for s in load_slots(RUN, idx=None) if s[0] == "56.sav"][0]
DS = 0x242000 + H
names = find_star_names(mem, H)
first = names[0][0] + H
print(f"{fname} H={H:#x}; first named star read-addr {first:#x} = {names[0][1]!r}")

def dump(name_addr, tag):
    p = name_addr
    print(f"\n=== {tag}: name-addr {p:#x} (grid slot {(p-first)//96:+d}) ===")
    raw = mem[p - 0x20:p + 0x60]
    for off in range(0, len(raw), 16):
        c = raw[off:off+16]
        print(f"  {p-0x20+off:08x}  " + " ".join(f"{b:02x}" for b in c) + "  "
              + "".join(chr(b) if 32 <= b < 127 else "." for b in c))
    nm = mem[p:p+20]; z = nm.find(b"\x00")
    print(f"  name bytes: {nm[:min(z if z>=0 else 20,20)]!r}")
    idx = struct.unpack_from("<I", mem, p - 0x18)[0]
    x, y, zz = struct.unpack_from("<3f", mem, p - 0x14)
    sent = struct.unpack_from("<I", mem, p - 0x20)[0]
    print(f"  idx(name-0x18)={idx:#x} xyz(name-0x14)=({x:.3f},{y:.3f},{zz:.3f}) "
          f"sentinel(name-0x20)={sent:#x}")
    pals = struct.unpack_from("<5I", mem, p + 0x2A)
    print(f"  planet ptrs(name+0x2A)= " + " ".join(f"{q:#x}" for q in pals))
    for q in pals[:5]:
        t = q - 0x24
        if 0 < t < len(mem):
            pn = mem[t:t+30]; zz2 = pn.find(b"\x00")
            if 2 <= zz2 <= 25:
                print(f"    -> {q:#x} target {t:#x} name {pn[:zz2].decode(errors='replace')!r}")

dump(first, "slot 0 (first NAMED, control)")
dump(first - 96, "slot -1  (lane1 A / lane34 B)")
dump(first - 192, "slot -2 (lane0 A / lane25 B / lane41 B)")
dump(first + 96*50, "slot 50 (first slot AFTER the 50 named stars)")
dump(first + 96*51, "slot 51")

# how wide is the grid really? walk both directions, print raw name bytes
print("\n=== walk grid: raw 18 bytes at name addr, slots -4..+53 ===")
for k in range(-4, 54):
    p = first + k*96
    raw = mem[p:p+18]
    ok = bool(re.match(SNAME_RE, raw))
    idx = struct.unpack_from("<I", mem, p-0x18)[0] if 0 <= p-0x18 < len(mem) else None
    if k < 0 or k >= 50 or not ok:
        print(f"  slot {k:+3d} {p:#x} {'NAME' if ok else '----'} {raw!r} idx={idx if idx is None else hex(idx)}")
print(f"\ncount ds:0x16145 = {struct.unpack_from('<H', mem, STARCNT+DS)[0]}")
