#!/usr/bin/env python3
"""tSYS2LANES6 G3c step 1: measure the ACTUAL offset between a lane endpoint
pointer and the star NAME address it points near (census2's keying used
p+H-0x1c as key but looked up a-H -> a 2H mismatch; verify empirically).
"""
import os, sys, struct, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names, STRIDE_S

RUN = "work/r1/dbg-t338-20261107-224027"
POOL, CNT = 0x16147, 0x177d3
STRIDE = 0x27

fname, mem, H = [s for s in load_slots(RUN, idx=None) if s[0] == "56.sav"][0]
DS = 0x242000 + H
names = find_star_names(mem, H)          # (p, name); read address is p+H
print(f"H={H:#x} DS={DS:#x} names={len(names)} "
      f"read-addr range {names[0][0]+H:#x}..{names[-1][0]+H:#x}")

n = struct.unpack_from("<H", mem, CNT + DS)[0]
ptrs = []
for i in range(n):
    b = POOL + DS + i * STRIDE
    ptrs.append((i, "A", struct.unpack_from("<I", mem, b)[0]))
    ptrs.append((i, "B", struct.unpack_from("<I", mem, b + 4)[0]))

# delta histogram: ptr - (name read address)
hist = collections.Counter()
for lane, e, p in ptrs:
    d = min(((p - (q + H), nm) for q, nm in names), key=lambda t: abs(t[0]))
    hist[d[0]] += 1
print("\nptr - star_name_read_addr  histogram (top 8):")
for d, c in hist.most_common(8):
    print(f"  {d:+#x} ({d:+d})  x{c}")

MODE = hist.most_common(1)[0][0]
print(f"\nMODE delta = {MODE:+#x} covers {hist[MODE]}/{2*n} endpoints")

name_at = {q + H: nm for q, nm in names}
print("\n--- lane table keyed at MODE delta ---")
unres = []
flagged = [i for i in range(n) if mem[POOL + DS + i * STRIDE + 0x23] & 1]
for i in range(n):
    b = POOL + DS + i * STRIDE
    a = struct.unpack_from("<I", mem, b)[0]
    bb = struct.unpack_from("<I", mem, b + 4)[0]
    na = name_at.get(a - MODE)
    nb = name_at.get(bb - MODE)
    if na is None or nb is None:
        unres.append((i, a - MODE if na is None else None, bb - MODE if nb is None else None))
    print(f"lane{i:2d} flag={mem[b+0x23]&1} +20={mem[b+0x20]:3d} "
          f"{na or f'RAW{a-MODE:#x}':<16} <-> {nb or f'RAW{bb-MODE:#x}'}")
print(f"\nflagged lanes: {flagged}")
print(f"unresolved lanes ({len(unres)}): {[u[0] for u in unres]}")
for i, ua, ub in unres:
    print(f"  lane{i}: unresolved key(s) {[hex(x) for x in (ua, ub) if x is not None]}")
