#!/usr/bin/env python3
"""tP17-HOTFACE-INTEL PORT CENSUS — the Intelligence row's hover face on the
species menu (screen 7), measured on the PORT's own render.

Frames come from scripts/tP17INTEL_witness.sh (Xvfb 640x480, game fills root).
Law under test (docs/re/_wip_tP17INTEL.md F2/F3, live VENDOR witness): the
Intelligence rect 474,303-632,333 paints pal242 navy (12,32,48) cold and
pal150 teal (16,69,77) while the pointer is inside it on screen 7; leaving
restores navy. The rect overlaps RACES (286-316) by 14 rows, so the census
splits it: RACES-only y286-302, overlap y303-316, INTEL-only y317-333. The
witness pokes only the INTEL-only band, so the census cannot be measuring
another row.

Expectations:
  00-map            Intel rect draws NO fill on the map (railActive law) —
                    assert neither navy nor teal dominates the INTEL-only band
                    (the map's chrome texture lives there; assert only that it
                    is NOT teal-dominant).
  01-scr7-open      screen 7 open: Intel rect navy-dominant (cold).
  02-scr7-cold      parked: navy-dominant.
  03/04-hover       pointer in the INTEL-only band: teal-dominant there.
  05-scr7-leave     parked again: navy-dominant (leave clears).
  06-map-back       back on map: INTEL-only band not teal-dominant.
Exit 0 iff every expectation holds.
"""
import os, sys
import numpy as np
from PIL import Image

NAVY = np.array((12, 32, 48))
TEAL = np.array((16, 69, 77))
BANDS = {"RACES_ONLY": (474, 286, 632, 302), "OVERLAP": (474, 303, 632, 316),
         "INTEL_ONLY": (474, 317, 632, 333), "INTEL_FULL": (474, 303, 632, 333)}


def counts(a, name):
    x0, y0, x1, y1 = BANDS[name]
    z = a[y0:y1 + 1, x0:x1 + 1].astype(int)
    return (int((np.abs(z - NAVY).sum(axis=2) <= 6).sum()),
            int((np.abs(z - TEAL).sum(axis=2) <= 6).sum()))


def main(outdir):
    fails = 0
    def expect(cond, msg):
        nonlocal fails
        if not cond:
            fails += 1
            print(f"  FAIL {msg}")
    def load(stem):
        p = os.path.join(outdir, stem + ".png")
        if not os.path.exists(p):
            print(f"{stem}: MISSING"); sys.exit(2)
        return np.asarray(Image.open(p).convert("RGB"))
    # 00 map: Intel band must NOT be teal (no fill there on the map)
    a = load("00-map")
    n, t = counts(a, "INTEL_ONLY")
    print(f"00-map        INTEL_ONLY n={n} t={t}")
    expect(t < 300, "map frame shows teal in the Intel band")
    # 01/02 screen 7 cold: navy-dominant in the Intel rect
    for stem in ("01-scr7-open", "02-scr7-cold"):
        a = load(stem)
        n, t = counts(a, "INTEL_FULL")
        print(f"{stem:14s} INTEL_FULL n={n} t={t}")
        expect(n > 3000 and t < 300, f"{stem}: Intel rect not cold navy")
    # 03/04 hover: teal-dominant in the INTEL-ONLY band (cannot be RACES)
    for stem in ("03-scr7-hover-a", "04-scr7-hover-b"):
        a = load(stem)
        n, t = counts(a, "INTEL_ONLY")
        no, to = counts(a, "OVERLAP")
        print(f"{stem:14s} INTEL_ONLY n={n} t={t}   OVERLAP n={no} t={to}")
        expect(t > 1500, f"{stem}: Intel-exclusive band not teal-dominant")
        expect(to > 1500, f"{stem}: overlap band not teal (whole-rect swap?)")
    # 05 leave: cleared
    a = load("05-scr7-leave")
    n, t = counts(a, "INTEL_FULL")
    print(f"{'05-scr7-leave':14s} INTEL_FULL n={n} t={t}")
    expect(n > 3000 and t < 300, "hover did not clear on leave")
    # 06 back on map
    a = load("06-map-back")
    n, t = counts(a, "INTEL_ONLY")
    print(f"{'06-map-back':14s} INTEL_ONLY n={n} t={t}")
    expect(t < 300, "post-Escape map frame shows teal in the Intel band")
    print("CENSUS", "OK" if fails == 0 else f"{fails} FAILS")
    return 0 if fails == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "/tmp/p17intel"))
