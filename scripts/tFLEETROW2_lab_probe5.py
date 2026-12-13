#!/usr/bin/env python3
"""Probe 5: order the Laboratory on a cell adjacent to the home colony base.

PROBE 3/4 FAILURE CAUSE (measured, not guessed): probes 3 and 4 clicked the
PLANLIST row (which OPENS the project list, kProjectListRect 120,120-520,420)
and then clicked "a tile" at x 220..420 y 180..340 — INSIDE that overlay. The
list ate the clicks, so every attempt reported the SAME cell ("cell 32" on all
96 sweep clicks) and the popup never offered BUILD (ids=51 = Cancel only).

THE WORKING ORDER IS tPLACE1's, which clicks the TILE FIRST: tile click opens
the cell popup ("ui planet tile N selected (… ids=54)" when some item passes
the checker) -> click the BUILD bar (227,353, left quarter of 162..477 at y
339..367) -> the PLANLIST opens -> click the item's row -> "ui planet project
<planet> <item> (ordered … cell N class C)". The cell must touch an ACTIVE
cell (planetview.cpp:381-387 4-way neighbour test); at turn 0 the only active
cell is the home colony base, "ui planet home-cb cell 30 size 3 surf 45".
Tile centres come from tPLACE1_witness.sh's tables (x = 410+col*34-row*34,
y = 127+col*17+row*17 over the per-size buildable rectangle), and the walk
STOPS at the first ids=54 instead of sweeping on into an open popup.
"""
import os, os.path as op, re, subprocess, sys, time
ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
XSEND = op.join(ROOT, "tools", "xsend")
OUT = "/tmp/tfr2_lab5"
os.makedirs(OUT, exist_ok=True)
LOG = OUT + "/app.log"
ENV = dict(os.environ, DISPLAY=os.environ.get("DISPLAY") or ":97",
           SDL_AUDIODRIVER="dummy")
_T1_B = [0,0,0,0,4,4,5,0,0,0,0,0,0,0,0,
         0,0,0,4,3,4,5,6,0,0,0,0,0,0,0,
         0,0,0,3,2,3,3,4,5,7,0,0,0,0,0,
         0,1,1,2,2,3,4,5,7,0,0,0,0,0,0,
         1,0,0,0,1,1,2,3,4,5,7,0,0,0,0]
_T1_C = [0,0,0,0,2,3,2,0,0,0,0,0,0,0,0,
         0,0,0,1,3,3,3,1,0,0,0,0,0,0,0,
         0,0,0,1,4,4,5,4,4,1,0,0,0,0,0,
         0,0,2,5,6,6,7,6,6,5,2,0,0,0,0,
         3,6,7,8,8,9,8,8,7,6,3,0,0,0,0]


def tile_centres(size):
    out = []
    for row in range(15):
        b, c = _T1_B[size * 15 + row], _T1_C[size * 15 + row]
        for col in range(b, b + c):
            out.append((410 + col * 34 - row * 34, 127 + col * 17 + row * 17))
    return out


app = subprocess.Popen([ROOT + "/rewrite/build/ascendancy", "--ui", "--resume",
                        "--seed", "5", "--species", "19", "--campaign", "40000"],
                       stdout=open(LOG, "w"), stderr=subprocess.STDOUT,
                       env=ENV, cwd=ROOT)
lines = []
def rescan():
    try:
        with open(LOG, errors="replace") as fh: lines[:] = fh.read().splitlines()
    except FileNotFoundError: pass
def click(xy, pause=0.4):
    subprocess.run([XSEND, "Ascendancy", str(xy[0]), str(xy[1])], env=ENV,
                   capture_output=True); time.sleep(pause)
def key(name, pause=0.4):
    subprocess.run([XSEND, "Ascendancy", "key", name], env=ENV,
                   capture_output=True); time.sleep(pause)
def last(pat):
    m = None
    for l in lines:
        if re.search(pat, l): m = l
    return m
try:
    time.sleep(6); rescan()
    click((318, 335), 1.5); click((553, 145), 1.0); click((300, 100), 1.0)
    rescan()
    m = re.search(r"ui planet home-cb cell (\d+) size (\d+) surf (\d+)",
                  last(r"ui planet home-cb") or "")
    cb, size, surf = (int(m.group(1)), int(m.group(2)), int(m.group(3)))
    print(f"home-cb cell {cb} size {size} surf {surf}")
    hit = None
    for pt in tile_centres(size):
        click(pt, 0.3); rescan()
        ln = last(r"ui planet tile \d+ selected")
        if ln and "ids=54" in ln:
            hit = pt
            print(f"BUILD-eligible tile at {pt}: {ln[-60:]}")
            break
    if not hit:
        seen = {}
        for l in lines:
            mm = re.match(r"ui planet tile (\d+) selected \(([^)]*)\)", l)
            if mm: seen[mm.group(2)] = seen.get(mm.group(2), 0) + 1
        print("NO ids=54 tile found; popup labels seen:", seen)
        sys.exit(1)
    click(hit, 0.4)                       # re-open the popup on that tile
    click((227, 353), 0.6)                # BUILD bar
    rescan()
    m = None
    for l in lines:
        mm = re.search(r"ui planlist opts n=(\d+) \[([\d,]*)\]", l)
        if mm: m = mm
    ids = [int(v) for v in m.group(2).split(",") if v]
    row_y = 158 + ids.index(2) * 72
    print(f"planlist {ids} -> Laboratory row y={row_y}")
    click((300, row_y), 0.7); rescan()
    ln = last(r"ui planet project ")
    print("ORDER LINE: " + (ln or "NONE"))
    ok = bool(ln and "ordered" in ln)
    print("VERDICT", "PASS" if ok else "FAIL")
finally:
    subprocess.run(["kill", str(app.pid)], capture_output=True); time.sleep(0.5)
