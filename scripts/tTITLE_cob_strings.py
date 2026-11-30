#!/usr/bin/env python3
"""tTITLE-SAVE/LOAD-ART: locate the vendor's backdrop-name strings inside the
overlay banks (game/ascend0*.cob) and print the surrounding printable context
plus the raw byte neighbourhood, so the NAME TABLE structure (if any) can be
read. Read-only; never modifies game/.

Usage: python3 scripts/tTITLE_cob_strings.py [path ...]
Defaults to the three .cob banks.
"""
import re
import sys

PATS = [rb"4loadgam", rb"2savegam", rb"0opening\.shp", rb"0opening\.gif",
        rb"10status", rb"14intel", rb"17np", rb"SHAPEFILE"]


def dump(path):
    data = open(path, "rb").read()
    print(f"== {path}  size={len(data)} (0x{len(data):x})")
    for pat in PATS:
        hits = list(re.finditer(pat, data, re.IGNORECASE))
        print(f"  {pat.decode()} : {len(hits)} hit(s) "
              f"{[hex(m.start()) for m in hits][:12]}")
        for m in hits:
            s = max(0, m.start() - 200)
            e = min(len(data), m.end() + 200)
            ctx = data[s:e]
            printable = "".join(chr(c) if 32 <= c < 127 else "." for c in ctx)
            print(f"    @{hex(m.start())} ctx[{hex(s)}..{hex(e)}]:")
            print(f"      {printable}")


def main(argv):
    paths = argv[1:] or ["game/ascend00.cob", "game/ascend01.cob",
                         "game/ascend02.cob"]
    for p in paths:
        try:
            dump(p)
        except OSError as exc:
            print(f"== {p}: ERROR {exc}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
