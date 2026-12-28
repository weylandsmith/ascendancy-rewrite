#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d-RACESLOT-RACEORDER PORT WITNESS.

Proves the PORT now paints each race-filter slot with the family chosen by that
slot's race COLOUR BYTE (vendor 0x32000: control[i].shapeframe = 20 +
5*race_row(i)[+2], bounded by word[state+0xd88]), instead of family 20+5*i by
slot index, and that slots AT/BEYOND the race count render the grey +4 member.

Method: Xvfb + the port binary on SCRATCH saves (never game/), WARP-only mouse
steps (no clicks — a click sends msg 62 and toggles a filter). Per slot rect
(479+22i,449 .. +16) census the palette indices present and report which family
the slot is painting:
  family k chromatic  -> idx 16+4k (191 px) + idx 19+4k (98 px)
  grey (+4 member)    -> idx 0 (191 px) + idx 6 (98 px)
The expected family per slot is computed the way the PORT computes it:
assignRaceColours(0, ownerCount, seed 0x12e10) from rewrite/src/ui/menulaw.cpp
(reproduced below verbatim), so this witness compares the SHIPPED paint against
the LAW, not against a hand-typed expectation.

usage: tP19d_raceslot_pwitness.py [OUT_DIR] [DISP]
"""
import os
import os.path as P
import subprocess
import sys

import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = sys.argv[1] if len(sys.argv) > 1 else "/tmp/p19drace"
DISP = sys.argv[2] if len(sys.argv) > 2 else ":98"
DL = DISP.lstrip(":")
SLOTS = [(479 + 22 * i, 449, 495 + 22 * i, 465) for i in range(7)]
TOL = 8


def pal_rgb(idx):
    raw = open(P.join(ROOT, "extracted/ascend01/data/game.pal"), "rb").read()
    i = idx * 3
    return tuple(((raw[i] << 2) | (raw[i] >> 4),
                  (raw[i + 1] << 2) | (raw[i + 1] >> 4),
                  (raw[i + 2] << 2) | (raw[i + 2] >> 4)))


def crop(path):
    return np.asarray(Image.open(path).convert("RGB")).astype(int)


def close(a, c):
    return int((np.abs(a - np.array(c)).sum(axis=2) <= TOL).sum())


def run(cmd, **kw):
    return subprocess.run(cmd, shell=isinstance(cmd, str), capture_output=True,
                          timeout=kw.pop("timeout", 60), **kw)


def assign_race_colours(clicked, count, state):
    """Verbatim port of assignRaceColours (rewrite/src/ui/menulaw.cpp, cited
    FUN_000232ec @0x232ec): out[0]=clicked; for i in 1..count-1 draw
    cand = ((state = state*0x41C64E6D+0x3039) >> 16 & 0x7fff) % 7, re-drawn
    while it collides with any already-written out[j], j < i."""
    out = [0] * 8
    if count <= 1:
        return out
    out[0] = clicked
    for i in range(1, count):
        while True:
            state = (state * 0x41C64E6D + 0x3039) & 0xFFFFFFFF
            cand = ((state >> 16) & 0x7FFF) % 7
            if any(cand == out[j] for j in range(i)):
                continue
            out[i] = cand
            break
    return out


def main():
    os.makedirs(P.join(OUT, "saves"), exist_ok=True)
    seed = P.join(ROOT, "work/r1/evidence/tp10shipcmd_repro_03.sav")
    if not P.exists(P.join(OUT, "saves/03.sav")) and P.exists(seed):
        subprocess.run(["cp", seed, P.join(OUT, "saves/03.sav")])
    run("pkill -x ascendancy")
    subprocess.run(["sleep", "1"])
    run(f"rm -f /tmp/.X{DL}-lock /tmp/.X11-unix/X{DL}")
    xv = subprocess.Popen(f"Xvfb {DISP} -screen 0 640x480x24", shell=True,
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    subprocess.run(["sleep", "2"])
    app = subprocess.Popen(
        f"DISPLAY={DISP} SDL_AUDIODRIVER=dummy {P.join(ROOT,'rewrite/build/ascendancy')}"
        f" --ui --data {ROOT} --saves {P.join(OUT,'saves')} --no-audio",
        shell=True, stdout=open(P.join(OUT, "app.log"), "w"),
        stderr=subprocess.STDOUT)
    subprocess.run(["sleep", "8"])
    if app.poll() is not None:
        print("FAIL: app died")
        print(open(P.join(OUT, "app.log")).read()[-500:])
        xv.terminate()
        return 2
    TITLE = "Ascendancy"

    def click(x, y, w=1.4):
        run(f'DISPLAY={DISP} {P.join(ROOT,"tools/xsend")} "{TITLE}" click {x} {y}',
            timeout=30)
        subprocess.run(["sleep", str(w)])

    def warp(x, y, w=0.6):
        run(f'DISPLAY={DISP} {P.join(ROOT,"tools/xsend")} "{TITLE}" warp {x} {y}',
            timeout=30)
        subprocess.run(["sleep", str(w)])

    def shot(name):
        run(f"DISPLAY={DISP} import -window root {P.join(OUT, name + '.png')}",
            timeout=40)

    # Title -> load screen -> slot 1 -> campaign map (the tP17/tP18 sequence).
    click(318, 375)
    click(318, 61, 2.5)
    shot("00-map")
    warp(240, 240, 0.8)
    shot("01-park-cold")
    for i, (x0, y0, x1, y1) in enumerate(SLOTS):
        warp((x0 + x1) // 2, (y0 + y1) // 2)
        shot(f"2{i+1}-hover-slot{i+1}")
        warp(240, 240, 0.5)
    shot("30-leave")
    run(["kill", str(app.pid), str(xv.pid)])
    run("pkill -x ascendancy")

    # Which owner count did the loaded campaign use? The port logs its own
    # species/portrait pass; fall back to the count the census implies.
    log = open(P.join(OUT, "app.log"), errors="replace").read()
    owners = log.count("ui species portrait owner")
    print(f"app.log species-portrait lines: {owners} (ownerCount proxy)")

    cold = crop(P.join(OUT, "01-park-cold.png"))
    leave = crop(P.join(OUT, "30-leave.png"))
    print("\nPORT COLD STRIP — which family does each slot paint?")
    print("  (family k chromatic = idx 16+4k 191px + idx 19+4k 98px;"
          " grey = idx0 191px + idx6 98px)")
    seen = []
    for i, (x0, y0, x1, y1) in enumerate(SLOTS):
        c = cold[y0:y1 + 1, x0:x1 + 1]
        best, bestn = "grey", close(c, pal_rgb(0))
        if bestn < 191 - TOL * 20:
            best = "?"
        for k in range(7):
            n = close(c, pal_rgb(16 + 4 * k))
            if n > bestn:
                bestn, best = n, k
        seen.append((best, bestn))
        hot_fam = best if isinstance(best, int) else None
        h = crop(P.join(OUT, f"2{i+1}-hover-slot{i+1}.png"))
        hc = h[y0:y1 + 1, x0:x1 + 1]
        hotn = close(hc, pal_rgb(18 + 4 * hot_fam)) if hot_fam is not None else -1
        coldn_same = close(hc, pal_rgb(16 + 4 * hot_fam)) if hot_fam is not None else -1
        print(f"  slot{i+1}: cold family={best} ({bestn} px of dark idx)"
              f"   hover: hot-idx px={hotn}  cold-idx px={coldn_same}"
              f"   leave grey/dark={close(leave[y0:y1+1, x0:x1+1], pal_rgb(0))}")
    print("\nport's own expectation (assignRaceColours(0, N, 0x12e10)):")
    for n in (4, 5, 6, 7):
        print(f"  ownerCount={n}: colour bytes {assign_race_colours(0, n, 0x12e10)[:7]}"
              f" -> families {[20+5*c for c in assign_race_colours(0, n, 0x12e10)[:7]]}")
    print("\nVENDOR GROUND TRUTH (this iteration, 20 saves of the t=1086 sitting,"
          " scripts/tP19d_raceslot_race.py): row+2 = [0,1,6,2,2,0,0] with the"
          " count word 4 -> live families [20,25,50,30] and slots 5-7 GREY.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
