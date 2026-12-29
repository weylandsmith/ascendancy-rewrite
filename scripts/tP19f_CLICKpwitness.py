#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19f RACE-FILTER CLICK PORT WITNESS.

What it proves (law: docs/re/_wip_tP19FCLICK.md F1..F6):
  CLICKING a race-filter button must NOT grey it. The vendor's strip painter
  0x322f4 picks `shapeframe + J[control+0xa]` (jumptable code 0x1f1744:
  0->+4 grey, 1->+0, 3->+1, 5->+2, 7->+3) and NEVER reads the race-visible mask,
  so a filtered slot keeps its race's DARK tone and merely LOSES the 72-px
  game.pal idx103 white RING; grey (+4, idx0/idx6) belongs to a slot outside the
  race count, which no click can produce.

Method: Xvfb + the port binary on SCRATCH saves (never game/). Warp off the
strip, shoot the cold baseline, CLICK slot N, shoot again, then click again and
shoot. Per slot measure inside its 17x17 rect:
  cold px  = pixels matching game.pal idx 16+4i (the family's dark tone)
  ring px  = pixels matching game.pal idx103 (190,255,255) in the 19x19 band at
             rect +/-1
  grey px  = pixels matching idx0 (0,0,0) or idx6 (97,97,97) inside the rect
Expect after the click: cold px PRESERVED, ring px DROPPED, grey px NOT grown.
Expect after the second click: ring px back (the mask toggles back).
The app's own stdout logs "ui race filter slot N mask 0x.." so the mask toggle is
witnessed alongside the pixels.

usage: tP19f_CLICKpwitness.py [OUT_DIR] [DISP] [SLOT ...]
"""
import os, os.path as P, subprocess, sys, time

import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = sys.argv[1] if len(sys.argv) > 1 else "/tmp/p19fclick"
DISP = sys.argv[2] if len(sys.argv) > 2 else ":97"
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
    return np.asarray(Image.open(path).convert("RGB")).astype(int)


def close(img, c):
    return int((np.abs(img - np.array(c)).sum(axis=2) <= TOL).sum())


def run(cmd, **kw):
    return subprocess.run(cmd, shell=isinstance(cmd, str), capture_output=True,
                          timeout=kw.pop("timeout", 60))


def main():
    slots = [int(a) for a in sys.argv[3:]] or [1, 2]
    os.makedirs(P.join(OUT, "saves"), exist_ok=True)
    # SCRATCH copy of the port's own seed save (the tP18 witness's seed) — never
    # the pristine game dir, and not a vendor ring save (the port reads its own
    # save format).
    seed = P.join(ROOT, "work/r1/evidence/tp10shipcmd_repro_03.sav")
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
        print("FAIL: app died"); print(open(P.join(OUT, "app.log")).read()[-800:])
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

    # Title -> load screen -> slot 1 -> campaign map (the tP17/tP18 sequence).
    click(318, 375)
    click(318, 61, 2.5)
    shot("00-map")
    warp(240, 240, 0.8)
    shot("01-park")
    for n in slots:
        x0, y0, x1, y1 = SLOTS[n - 1]
        cx, cy = (x0 + x1) // 2, (y0 + y1) // 2
        warp(cx, cy, 0.4)
        shot(f"1{n}a-hover-before")
        warp(240, 240, 0.4)
        click(cx, cy)                 # click 1 -> filter OFF for that race
        warp(240, 240, 0.7)
        shot(f"1{n}b-after1")
        warp(cx, cy, 0.4)
        shot(f"1{n}c-after1-hover")
        warp(240, 240, 0.4)
        click(cx, cy)                 # click 2 -> back to shown
        warp(240, 240, 0.7)
        shot(f"1{n}d-after2")
    run(["kill", str(app.pid), str(xv.pid)])
    run("pkill -x ascendancy")

    # ---- census -----------------------------------------------------------
    print(f"seed save: {P.basename(seed)}   slots clicked: {slots}")
    print("per-slot counts inside the 17x17 rect (cold = pal idx 16+4i, grey = "
          "idx0/idx6) and in the 19x19 band at +/-1 (ring = idx103), tol<=%d" % TOL)
    fails = []
    for n in slots:
        x0, y0, x1, y1 = SLOTS[n - 1]
        ring, grey = pal_rgb(103), (pal_rgb(0), pal_rgb(6))

        def stats(name):
            """(dominant inner colour, its px count, ring px, grey px).

            The dominant colour is measured, NOT assumed: the slot's family is
            20 + 5*colour-byte (tP19d F12) and the colour byte is a per-game
            rand()%7 permutation, so index-by-slot would be wrong for any slot
            whose colour byte != its slot index. What the law predicts is that
            the DOMINANT COLOUR SURVIVES the click (and switches to its bright
            sibling under the pointer) while the ring drops and grey never grows.
            """
            p = P.join(OUT, name + ".png")
            if not P.exists(p):
                return None
            im = crop(p)
            inner = im[y0:y1 + 1, x0:x1 + 1]
            band = im[max(0, y0 - 1):y1 + 2, max(0, x0 - 1):x1 + 2]
            cols, cnts = np.unique(inner.reshape(-1, 3), axis=0,
                                   return_counts=True)
            k = int(cnts.argmax())
            dom = tuple(int(v) for v in cols[k])
            g = close(inner, grey[0]) + close(inner, grey[1])
            return (dom, int(cnts[k]), close(band, ring), g)

        before = stats("01-park")
        a1 = stats(f"1{n}b-after1")
        a1h = stats(f"1{n}c-after1-hover")
        a2 = stats(f"1{n}d-after2")
        print(f"  slot {n}: cold/ring/grey  before={before}  after-click1={a1}  "
              f"after1-hover={a1h}  after-click2={a2}")
        if before is None or a1 is None or a2 is None:
            fails.append(f"slot {n}: missing frame(s)")
            continue
        grey_rgb = {tuple(v) for v in grey}
        if before[0] in grey_rgb:
            fails.append(f"slot {n}: cold frame is already grey ({before[0]}) — "
                         "slot not dealt in this save, cannot witness")
            continue
        if before[2] == 0:
            fails.append(f"slot {n}: no ring in the cold frame — nothing to "
                         "witness dropping")
            continue
        if a1[2] >= before[2]:
            fails.append(f"slot {n}: the white ring did NOT drop after the click "
                         f"({before[2]} -> {a1[2]})")
        if a1[0] in grey_rgb or a1[1] < before[1] * 0.5:
            fails.append(f"slot {n}: the slot LOST ITS COLOUR on click "
                         f"({before[0]}x{before[1]} -> {a1[0]}x{a1[1]}) — that is "
                         "the grey-on-click defect tP19f says the vendor lacks")
        if a1[3] > before[3] + 20:
            fails.append(f"slot {n}: grey px GREW on click ({before[3]} -> "
                         f"{a1[3]}) — the button greyed")
        if a2 is not None and a2[2] < before[2] * 0.5:
            fails.append(f"slot {n}: the ring did not come back on the second "
                         f"click ({before[2]} -> {a2[2]})")
        if a1h is not None and a1h[0] not in grey_rgb and a1h[0] == before[0]:
            fails.append(f"slot {n}: hovering a FILTERED slot kept the same "
                         f"dominant colour {a1h[0]} — the vendor's flags 3 -> +1 "
                         "arm brightens it (fn 0x31f30 gates hover on bit0 only)")
    log = open(P.join(OUT, "app.log")).read()
    lines = [l for l in log.splitlines() if "race filter" in l]
    print("\napp log (mask toggles):")
    for l in lines[-8:]:
        print("  " + l)
    print("\nVERDICT:", "PASS — clicking a race button keeps its colour and drops/"
          "restores the white ring; no greying"
          if not fails else "CHECK:\n  " + "\n  ".join(fails))
    return 0


if __name__ == "__main__":
    sys.exit(main())
