#!/usr/bin/env python3
"""tP16-HOTRAIL PORT CENSUS — counts the rail fill state per witness frame.

Frames come from scripts/tP16HOTRAIL_witness.sh (the PORT, Xvfb 640x480, game
fills the root). Law under test (docs/re/_wip_tP16HOTRAIL.md F6/F9): the row
under the pointer paints its whole rect pal150 teal (16,69,77); every other
active row paints pal242 navy (12,32,48); Intelligence NEVER goes teal on the
map; parked frames have ZERO teal rows.

Exit 0 iff every expectation holds. Exact-colour match (the port renders the
palette itself — no x11 drift on Xvfb root grabs at 640x480; tolerance kept at
L1<=6 anyway for safety).
"""
import sys, os
import numpy as np
from PIL import Image

RAIL = {  # windows.txt rects (t264), y-shift 0 on the port (no DOS mode switch)
    "STATUS": (474, 130, 632, 160),
    "FLEET": (474, 169, 632, 199),
    "RESEARCH": (474, 208, 632, 238),
    "SPECIALAB": (474, 247, 632, 277),
    "RACES": (474, 286, 632, 316),
    "INTEL": (474, 303, 632, 333),
}
NAVY = np.array((12, 32, 48))
TEAL = np.array((16, 69, 77))

# frame -> expected teal row (None = parked; "none-expected" = Intel row)
EXPECT = {
    "01-off": None, "02-hover-fleet": "FLEET", "03-hover-status": "STATUS",
    "04-off-again": None, "05-hover-research": "RESEARCH",
    "06-hover-specialab": "SPECIALAB", "07-hover-races": "RACES",
    "08-hover-intel": None, "09-off-final": None,
}

def counts(a, name):
    x0, y0, x1, y1 = RAIL[name]
    z = a[y0:y1 + 1, x0:x1 + 1].astype(int)
    d_n = np.abs(z - NAVY).sum(axis=2)
    d_t = np.abs(z - TEAL).sum(axis=2)
    return int((d_n <= 6).sum()), int((d_t <= 6).sum())

def main(outdir):
    fails = 0
    for stem, expect in EXPECT.items():
        p = os.path.join(outdir, stem + ".png")
        if not os.path.exists(p):
            print(f"{stem}: MISSING"); fails += 1; continue
        a = np.asarray(Image.open(p).convert("RGB"))
        row = {}
        for n in RAIL:
            n_navy, n_teal = counts(a, n)
            row[n] = (n_navy, n_teal)
        teals = sorted(n for n, (nv, tv) in row.items() if tv > 200 and n != "INTEL")
        # Intel overlaps RACES (303-316); only count its exclusive band.
        z = a.astype(int)
        intel_excl = z[317:334, 474:633]
        it = int((np.abs(intel_excl - TEAL).sum(axis=2) <= 6).sum())
        ok = (teals == ([expect] if expect else [])) and it <= 200
        print(f"{stem}: teal_rows={teals} intel_excl_teal={it} "
              + " ".join(f"{n}={row[n][0]}n/{row[n][1]}t" for n in RAIL)
              + ("  OK" if ok else f"  FAIL expect={expect}"))
        if not ok: fails += 1
    print("CENSUS", "PASS" if fails == 0 else f"FAIL ({fails})")
    return 0 if fails == 0 else 1

if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "/tmp/p16hotrail"))
