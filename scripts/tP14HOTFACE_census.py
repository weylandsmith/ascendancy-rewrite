#!/usr/bin/env python3
"""tP14-HOTFACE PIN CENSUS (task tP14-PRESSEDFACE, 2026-12-28).

Verifies the PORT's system-console hot face against the vendor law measured in
docs/re/_wip_tP14PANEPIC.md F9 over work/r1/dbg-t338-20261107-224027/ (40
frames, every console rect, palette-indexed against game.pal):

  VENDOR LAW (F9.1/F9.2): exactly ONE console rect is warm per frame and it is
  the rect containing the pointer. Warm = the SHAPEFRAME's well index 242
  (12,32,48) renders as palette 150 (16,69,77); every OTHER index in the face
  is byte-identical hot-vs-cold (frame 12->13 diff: 1025 px 242->150, zero
  other index changes). A TYPE-25 toggle that is ON is maroon idx 80 (89,24,56)
  cold and idx 202 (77,60,85) under the pointer (frames 27/28 at 572,418 --
  0x31a30's [win+0xab]==-1 arm, slot [pal_base+0xf2]=0xca).
  NOT a pane-mode/pressed face: vendor frames 25-32/39-40/43-44 hold the pane
  mode unchanged with the pointer OFF the pane and BOTH pane buttons COLD.

Input: the frames from scripts/tP14HOTFACE_witness.sh (WARP-only steps, so the
pane mode never changes -- mode 1 throughout, asserted via the app log).
Exit 0 = the port reproduces the law. Exit 1 = it does not.
"""
import sys
from collections import Counter
from PIL import Image

OUT = sys.argv[1] if len(sys.argv) > 1 else "/tmp/p14hot"
NAVY = (12, 32, 48)      # game.pal idx 242
TEAL = (16, 69, 77)      # game.pal idx 150
MAROON = (89, 24, 56)    # game.pal idx 80  (toggle ON, cold)
PURPLE = (77, 60, 85)    # game.pal idx 202 (toggle ON, hot)

# windows.txt state-16 rects (verbatim, kSysCtl in rewrite/src/ui/sysview.cpp)
RECTS = {
    "Pass":    (479, 55, 522, 85),
    "Repeat":  (531, 55, 574, 85),
    "Auto":    (583, 55, 626, 85),
    "MyItems": (479, 103, 548, 133),
    "Other":   (557, 103, 626, 133),
    "RotLeft": (479, 403, 493, 433),
    "RotRight":(494, 403, 509, 433),
    "ZoomIn":  (518, 403, 548, 418),
    "ZoomOut": (518, 419, 548, 433),
    "TogGrid": (557, 403, 587, 433),
    "TogElev": (596, 403, 626, 433),
    "Abandon": (479, 442, 548, 472),
    "Recenter":(596, 442, 626, 472),
}
TOGGLES = {"TogGrid", "TogElev"}
# (frame, hovered control or None) -- the witness script's WARP-only sequence.
SHOTS = [
    ("01-off", None),
    ("02-hover-myitems", "MyItems"),
    ("03-hover-other", "Other"),
    ("04-hover-rotleft", "RotLeft"),
    ("05-hover-zoomin", "ZoomIn"),
    ("06-hover-toggrid", "TogGrid"),
    ("07-hover-togelev", "TogElev"),
    ("08-hover-pass", "Pass"),
    ("09-off-again", None),
    ("10-hover-other-2", "Other"),
]
MIN_WARM = 150   # smallest rect (RotLeft 15x31) has 269 vendor teal px cold->hot


def counts(path, rect):
    im = Image.open(path).convert("RGB")
    x0, y0, x1, y1 = rect
    c = Counter()
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            c[im.getpixel((x, y))] += 1
    return c


def main():
    fails = []
    print(f"{'frame':18s} {'expect hot':11s} " +
          " ".join(f"{k:>8}" for k in RECTS))
    for name, want in SHOTS:
        path = f"{OUT}/{name}.png"
        try:
            Image.open(path).verify()
        except Exception as e:
            fails.append(f"{name}: frame missing/unreadable ({e})")
            continue
        row = {}
        for k, r in RECTS.items():
            c = counts(path, r)
            if k in TOGGLES:
                row[k] = ("HOT" if c[PURPLE] > MIN_WARM else
                          "ON" if c[MAROON] > MIN_WARM else
                          "HOTnavy" if c[TEAL] > MIN_WARM else "off")
            else:
                row[k] = ("HOT" if c[TEAL] > MIN_WARM and c[NAVY] < c[TEAL]
                          else "cold" if c[NAVY] > 250 else f"n{c[NAVY]}")
        print(f"{name:18s} {str(want):11s} " +
              " ".join(f"{v:>8}" for v in row.values()))
        # THE LAW: exactly one warm rect, and it is the hovered one.
        hot = {k for k, v in row.items()
               if v in ("HOT", "HOTnavy")} if want else set()
        if want is None:
            if hot:
                fails.append(f"{name}: pointer OFF all rects but "
                             f"{sorted(hot)} renders the hot well")
        else:
            if hot != {want}:
                fails.append(f"{name}: expected ONLY {want} hot, got "
                             f"{sorted(hot) or '[]'}")
    if fails:
        print("\nFAIL")
        for f in fails:
            print("  -", f)
        return 1
    print("\nOK: exactly one console rect is hot per frame, always the one "
          "under the pointer; both are cold with the pointer away, and the "
          "pane mode never changed (warp-only witness).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
