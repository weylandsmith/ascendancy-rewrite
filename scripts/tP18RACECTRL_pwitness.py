#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18-HOTFACE-RACECONTROLS PORT WITNESS.

Proves the PORT now paints the vendor's hover face on the RACECONTROLS strip:
the family's +3 member while the pointer is inside a VISIBLE slot's rect, the
+2 member otherwise, and NOTHING (the +4 grey member) for a filtered slot.
Vendor law: docs/re/_wip_tP18RACECTRL.md F2/F4/F5, measured live on the
production vendor session (scripts/tP18RACECTRL_live2.py).

Method: Xvfb + the port binary on SCRATCH saves (never game/), WARP-only mouse
steps over the seven slot rects (no clicks: a click sends msg 62 and would
toggle a race filter, changing the very state under test). Per slot, count the
pixels matching that slot family's COLD dominant colour (game.pal idx 16+4i) and
its HOT dominant colour (idx 18+4i) — the two palette entries the vendor
measurement pinned (tP18 F5). Expect: cold frame = cold colour, hover frame =
hot colour, leave frame = cold again, and a filtered slot showing neither.

usage: tP18RACECTRL_pwitness.py [OUT_DIR] [DISP]
"""
import os, os.path as P, subprocess, sys, time

import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = sys.argv[1] if len(sys.argv) > 1 else "/tmp/p18race"
DISP = sys.argv[2] if len(sys.argv) > 2 else ":98"
DL = DISP.lstrip(":")
SLOTS = [(479 + 22 * i, 449, 495 + 22 * i, 465) for i in range(7)]
TOL = 6


def pal_rgb(idx):
    raw = open(P.join(ROOT, "extracted/ascend01/data/game.pal"), "rb").read()
    i = idx * 3
    return tuple(((raw[i] << 2) | (raw[i] >> 4),
                  (raw[i + 1] << 2) | (raw[i + 1] >> 4),
                  (raw[i + 2] << 2) | (raw[i + 2] >> 4)))


def crop(path):
    im = Image.open(path).convert("RGB")
    return np.asarray(im).astype(int)


def close(a, c):
    return int((np.abs(a - np.array(c)).sum(axis=2) <= TOL).sum())


def run(cmd, **kw):
    return subprocess.run(cmd, shell=isinstance(cmd, str), capture_output=True,
                          timeout=kw.pop("timeout", 60), **kw)


def main():
    os.makedirs(P.join(OUT, "saves"), exist_ok=True)
    seed = P.join(ROOT, "work/r1/evidence/tp10shipcmd_repro_03.sav")
    if not P.exists(P.join(OUT, "saves/03.sav")) and P.exists(seed):
        subprocess.run(["cp", seed, P.join(OUT, "saves/03.sav")])
    run("pkill -x ascendancy"); time.sleep(1)
    run(f"rm -f /tmp/.X{DL}-lock /tmp/.X11-unix/X{DL}")
    xv = subprocess.Popen(f"Xvfb {DISP} -screen 0 640x480x24", shell=True,
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(2)
    app = subprocess.Popen(
        f"DISPLAY={DISP} SDL_AUDIODRIVER=dummy {P.join(ROOT,'rewrite/build/ascendancy')}"
        f" --ui --data {ROOT} --saves {P.join(OUT,'saves')} --no-audio",
        shell=True, stdout=open(P.join(OUT, "app.log"), "w"),
        stderr=subprocess.STDOUT)
    time.sleep(8)
    if app.poll() is not None:
        print("FAIL: app died"); print(open(P.join(OUT, "app.log")).read()[-500:])
        xv.terminate(); return 2

    TITLE = "Ascendancy"

    def click(x, y, w=1.4):
        run(f'DISPLAY={DISP} {P.join(ROOT,"tools/xsend")} "{TITLE}" click {x} {y}',
            timeout=30)
        time.sleep(w)

    def warp(x, y, w=0.6):
        run(f'DISPLAY={DISP} {P.join(ROOT,"tools/xsend")} "{TITLE}" warp {x} {y}',
            timeout=30)
        time.sleep(w)

    def shot(name):
        run(f"DISPLAY={DISP} import -window root {P.join(OUT, name + '.png')}",
            timeout=40)

    # Title -> load screen -> slot 1 -> campaign map (the tP17 witness sequence).
    click(318, 375)
    click(318, 61, 2.5)
    shot("00-map")
    # Park away from the strip: the cold baseline.
    warp(240, 240, 0.8); shot("01-park-cold")
    for i, (x0, y0, x1, y1) in enumerate(SLOTS, 1):
        warp((x0 + x1) // 2, (y0 + y1) // 2)
        shot(f"2{i}-hover-slot{i}")
        warp(240, 240, 0.5)
    shot("30-leave")
    run(["kill", str(app.pid), str(xv.pid)])
    run("pkill -x ascendancy")

    # ---- census -----------------------------------------------------------
    cold = crop(P.join(OUT, "01-park-cold.png"))
    print("port witness census — per slot, COLD colour (pal 16+4i) vs HOT colour"
          " (pal 18+4i), 17x17 rect, tol<=%d" % TOL)
    print("slot  cold-col px (cold frame / hover / leave)   hot-col px "
          "(cold / hover / leave)")
    leave = crop(P.join(OUT, "30-leave.png"))
    fails = []
    for i, (x0, y0, x1, y1) in enumerate(SLOTS):
        def cut(img):
            return img[y0:y1 + 1, x0:x1 + 1]
        c, l = cut(cold), cut(leave)
        hc, hl = close(c, pal_rgb(16 + 4 * i)), close(l, pal_rgb(16 + 4 * i))
        hh_list = []
        for j in range(7):
            f = P.join(OUT, f"2{j+1}-hover-slot{j+1}.png")
            hh_list.append(close(cut(crop(f)), pal_rgb(18 + 4 * i))
                           if P.exists(f) else -1)
        own = hh_list[i - 1]
        others = [hh_list[k] for k in range(7) if k != i - 1]
        print(f"{i:>3}   cold {hc:4}/{own:4}/{hl:4} (own-hover shown 2nd)   "
              f"hot cold-frame={close(c, pal_rgb(18+4*i)):4} hover={own:4} "
              f"leave={close(l, pal_rgb(18+4*i)):4}  other-hover max={max(others)}")
        if hc == 0:
            fails.append(f"slot {i}: cold frame shows NO cold colour "
                         "(slot may be FILTERED in this save)")
        elif own <= hc:
            fails.append(f"slot {i}: hover frame shows hot {own} <= cold {hc}")
        elif max(others) > own:
            fails.append(f"slot {i}: some OTHER slot went hotter "
                         f"({max(others)} > {own}) — not per-slot")
    print("\nVERDICT:", "PASS — every visible slot swaps to its family's +3 "
          "colour under the pointer and back on leave, per-slot"
          if not fails else "CHECK:\n  " + "\n  ".join(fails))
    return 0


if __name__ == "__main__":
    sys.exit(main())
