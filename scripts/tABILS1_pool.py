#!/usr/bin/env python3
"""tABILS1: dump the help-block keyword pool strings and locate every use of
the button-position keywords in extracted/ascend00/help.txt.

Pool base 0x82bb0 (pointer law OQ-011): an immediate like 0x1a3c in the loader
maps to payload file offset 0x1a3c + 0x82bb0 = 0x845ec.
"""
import re

P = "work/ascend_payload.bin"
D = open(P, "rb").read()
POOL = 0x82BB0


def dump(lo, hi):
    out = []
    start = lo
    buf = bytearray()
    for i in range(lo, hi):
        if D[i] == 0:
            out.append((start, buf.decode("latin1")))
            buf = bytearray()
            start = i + 1
        else:
            buf.append(D[i])
    return out


print("=== pool strings 0x84570..0x84640 (immediates 0x19c0..0x1a90) ===")
for off, s in dump(0x84570, 0x84640):
    print("  imm %#-8x file %#07x  %r" % (off - POOL, off, s))

print("\n=== help.txt token census (word-boundary, any position) ===")
txt = open("extracted/ascend00/help.txt", "rb").read().decode("latin1")
lines = txt.splitlines()
for tok in ("BPOS", "BL", "BR", "SHAPE", "PANE", "button", "title", "msg", "pos"):
    hits = [i + 1 for i, ln in enumerate(lines)
            if re.search(r"(?<![A-Za-z0-9_])" + tok + r"(?![A-Za-z0-9_])", ln)]
    print("  %-8s %5d hits   first: %s" % (tok, len(hits), hits[:12]))
