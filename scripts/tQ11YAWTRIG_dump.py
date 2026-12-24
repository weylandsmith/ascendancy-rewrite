#!/usr/bin/env python3
"""Dump address ranges from work/r331_disasm.txt (file-offset == guest file
addr; notation law: decoding immediates from this file is fine for CODE, only
DATA immediates must come from runtime bytes per tNOTATION-1)."""
import sys, re, bisect
P = "/home/hrethric/projects/ascendancy/work/r331_disasm.txt"
lines = open(P, errors="replace").read().splitlines()
addrs = []
for i, l in enumerate(lines):
    m = re.match(r"^   ([0-9a-f]+):", l)
    addrs.append(int(m.group(1), 16) if m else None)
starts = [a for a in addrs if a is not None]
def idx(a):
    j = bisect.bisect_left(starts, a)
    # map back: count non-None until j-th valid
    k = -1
    for i, x in enumerate(addrs):
        if x is not None:
            k += 1
            if k == j:
                return i
    return len(lines) - 1
def dump(lo, hi=None, n=None):
    i = idx(lo)
    if n:
        print("\n".join(lines[i:i+n]))
    else:
        j = idx(hi)
        print("\n".join(lines[i:j+1]))
if __name__ == "__main__":
    a = int(sys.argv[1], 16)
    if len(sys.argv) == 3 and sys.argv[2].startswith("n"):
        dump(a, n=int(sys.argv[2][1:]))
    else:
        dump(a, int(sys.argv[2], 16))
