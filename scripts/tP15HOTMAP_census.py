#!/usr/bin/env python3
"""tP15-HOTFACE-MAP census: does the PORT paint the strategic-map control row
hot under the pointer, exactly one rect at a time?

LAW (docs/re/_wip_tP14PANEPIC.md F9 + F13): the generic widget hot arm
(FUN_000317bc cold / FUN_00031a30 hot, dispatched by the mouse-over test at
0x317d4) repaints the hovered control's SHAPEFRAME through the palette
translation blitter so well idx 242 renders as idx 150 (teal 16,69,77); a
TYPE-25 toggle that is ON renders it as idx 202 (77,60,85). Witnessed for the
map row directly at work/r1/dbg-t434b-a1-20261120-034442 frame
10_ships_screen.png: pointer parked (572,418) inside TOGSHIPS, the layer just
toggled OFF (the frame's field diff vs 09_map_baseline shows the ship-marker
greens 35/33/24 px going to 0), and the face reads teal idx150 637 px with
maroon 0 — OFF+hover = 242->150, the else-arm, first direct witness.

Expectations for the port witness (scripts/tP15HOTMAP_witness.sh — WARP only,
so no toggle state changes from the windows.txt BUTTONSTATE defaults
TOGLANES 1 / TOGEMPIRE 0 / TOGSHIPS 1 / TOGCOLONIES 1):
  TOGLANES / TOGSHIPS / TOGCOLONIES hovered -> PURPLE (202), others cold
  TOGEMPIRE hovered (its default is OFF)        -> TEAL   (150)
  the seven TYPE-0 spin/zoom controls hovered   -> TEAL   (150)
  pointer parked off the row                    -> nothing hot
Cold faces: ON toggle = maroon idx80 (89,24,56), OFF toggle = navy idx242
(12,32,48) (t425c, 900/900 px exact on the refcap).
"""
import sys
from PIL import Image

OUT = sys.argv[1] if len(sys.argv) > 1 else "/tmp/p15hotmap"
NAVY = (12, 32, 48)     # idx 242 cold well
TEAL = (16, 69, 77)     # idx 150 hot (else-arm)
MAROON = (89, 24, 56)   # idx 80 toggle ON cold
PURPLE = (77, 60, 85)   # idx 202 toggle ON hot

# windows.txt ln223-400 verbatim (mapchrome.h kMapCtl).
RECTS = {
    "RotRight":    (495, 364, 509, 394),
    "RotLeft":     (479, 364, 494, 394),
    "RotUp":       (518, 364, 548, 379),
    "RotDown":     (518, 380, 548, 394),
    "ZoomOut":     (557, 380, 587, 394),
    "ZoomIn":      (557, 364, 587, 379),
    "CenterHolo":  (596, 364, 626, 394),
    "TogLanes":    (479, 403, 509, 433),
    "TogEmpire":   (518, 403, 548, 433),
    "TogShips":    (557, 403, 587, 433),
    "TogColonies": (596, 403, 626, 433),
}
# windows.txt BUTTONSTATE: 1 = the face's well renders maroon when cold.
TOGGLE_ON = {"TogLanes", "TogShips", "TogColonies"}
# (frame, hovered control or None) -- the witness script's warp-only sequence.
SHOTS = [
    ("01-off", None),
    ("02-hover-toglanes", "TogLanes"),
    ("03-hover-togempire", "TogEmpire"),
    ("04-hover-togships", "TogShips"),
    ("05-hover-togcolonies", "TogColonies"),
    ("06-hover-rotleft", "RotLeft"),
    ("07-hover-zoomin", "ZoomIn"),
    ("08-hover-centerholo", "CenterHolo"),
    ("09-off-again", None),
]
MIN_WARM = 150


def counts(path, rect):
    im = Image.open(path).convert("RGB")
    x0, y0, x1, y1 = rect
    out = {"TEAL": 0, "PURPLE": 0, "MAROON": 0, "NAVY": 0}
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            p = im.getpixel((x, y))
            if p == TEAL:
                out["TEAL"] += 1
            elif p == PURPLE:
                out["PURPLE"] += 1
            elif p == MAROON:
                out["MAROON"] += 1
            elif p == NAVY:
                out["NAVY"] += 1
    return out


def main():
    fails = []
    print(f"{'frame':22s} {'expect hot':13s} " +
          " ".join(f"{k:>11}" for k in RECTS))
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
            hot = c["PURPLE"] > MIN_WARM or c["TEAL"] > MIN_WARM
            row[k] = ("HOTp" if c["PURPLE"] > MIN_WARM else
                      "HOTt" if c["TEAL"] > MIN_WARM else
                      "ON" if c["MAROON"] > MIN_WARM else
                      "cold" if c["NAVY"] > MIN_WARM else "n/a")
            # a hovered ON toggle must be PURPLE not teal, and a hovered
            # OFF toggle / TYPE-0 must be TEAL not purple
            if want == k and hot:
                if k in TOGGLE_ON and c["PURPLE"] <= MIN_WARM:
                    fails.append(f"{name}: {k} is ON by BUTTONSTATE so hot "
                                 f"must be idx202 purple, got teal={c['TEAL']}")
                if k not in TOGGLE_ON and c["TEAL"] <= MIN_WARM:
                    fails.append(f"{name}: {k} is TYPE-0/OFF so hot must be "
                                 f"idx150 teal, got purple={c['PURPLE']}")
        print(f"{name:22s} {str(want):13s} " +
              " ".join(f"{v:>11}" for v in row.values()))
        hotset = {k for k, v in row.items() if v in ("HOTp", "HOTt")}
        if want is None:
            if hotset:
                fails.append(f"{name}: pointer OFF the row but {sorted(hotset)}"
                             " renders the hot well")
        elif hotset != {want}:
            fails.append(f"{name}: expected ONLY {want} hot, got "
                         f"{sorted(hotset) or '[]'}")
    if fails:
        print("\nFAIL")
        for f in fails:
            print("  -", f)
        return 1
    print("\nOK: exactly one map-row control is hot per frame, always the one "
          "under the pointer; ON toggles hot = idx202 purple, OFF toggle and "
          "TYPE-0 hot = idx150 teal; nothing is hot with the pointer parked.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
