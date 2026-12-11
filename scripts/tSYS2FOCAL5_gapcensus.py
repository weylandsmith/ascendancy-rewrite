#!/usr/bin/env python3
"""tSYS2FOCAL-5 — WHERE are the ~2450 vendor px the record render misses?

The FOCAL-5 assignment premise says they are the 0x5bf71 AA ramp rows between
ladder lines. F1 (docs/re/_wip_tSYS2FOCAL5.md) refutes the ramp statically.
This script measures the residual's SHAPE: row histogram vs the 27 ladder
rows, colour census, and column structure. If the residual is a ramp it
hugs the ladder rows in every column; if it is other geometry (lanes, stalks,
minors, rim) it clusters elsewhere.
"""
import math, sys, importlib.util
import numpy as np
from PIL import Image

spec = importlib.util.spec_from_file_location("fid", "scripts/tSYSSCR2_fidelity.py")
fid = importlib.util.module_from_spec(spec); spec.loader.exec_module(fid)

CAP = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
MEAS = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315, 321,
        328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]

vend = fid.BAND  # rows 240..459, cols 9..464 bool mask of "is_blue"
im = Image.open(CAP).convert("RGB")
p = im.load()

# record render (same law as scripts/tSYS2FOCAL3_score.py render())
import struct, zipfile
DS = 0x242000; CAP_OFF = 0x1D2E; NAME_OFF = 0x20
def load(path):
    with zipfile.ZipFile(path) as z:
        for n in z.namelist():
            if n == "Memory": return z.read(n)
            if n.lower().endswith(".dat"): return z.read(n)
def record(mem):
    base = None; i = mem.find(b"BatModeWnd")
    while i >= 0:
        cand = i - NAME_OFF
        if struct.unpack_from("<I", mem, cand + CAP_OFF)[0] == 0x80:
            base = cand; break
        i = mem.find(b"BatModeWnd", i + 1)
    f = lambda o: struct.unpack_from("<f", mem, base + o)[0]
    w = lambda o: struct.unpack_from("<H", mem, base + o)[0]
    return dict(rect=(w(8), w(0xc), w(0x10), w(0x14)),
                cx=w(0x4F22), cy=w(0x4F24), focal=f(0x4E6E),
                m=[f(0x4E86 + 16*r + 4*c) for r in range(3) for c in range(4)],
                zoom=f(0x4F16), R=f(0x4F2A))

rec = record(load("work/r1/playcap/save/41.sav"))
m = rec["m"]; f = rec["focal"]
oy = rec["zoom"] * 0.125
cx = rec["cx"] + rec["rect"][0]; cy = rec["cy"] + rec["rect"][1]
half = rec["R"] / 2.0
n = int(round(rec["R"] * 0.03125)) + 2
start = min(32 * ((int(round(rec["R"]*0.03125))+2) >> 1) + 16,
            ((int(round(rec["R"]*0.00625))+2)//2)*160 + 16)
def proj(x, y, z):
    cxm = m[0]*x + m[1]*y + m[2]*z + m[3]
    cym = m[4]*x + m[5]*y + m[6]*z + m[7]
    czm = m[8]*x + m[9]*y + m[10]*z + m[11]
    if czm <= 0: return None
    return math.floor(f*cxm/czm + 0.5) + cx, math.floor(f*cym/czm + 0.5) + cy

img = np.zeros((480, 640), bool)
def line(pt, pq):
    if pt is None or pq is None: return
    x0, y0 = pt; x1, y1 = pq
    dx, dy = abs(x1-x0), -abs(y1-y0)
    sx = 1 if x0 < x1 else -1; sy = 1 if y0 < y1 else -1
    err = dx + dy
    while True:
        if 240 <= y0 < 460 and 9 <= x0 < 464: img[y0, x0] = True
        if x0 == x1 and y0 == y1: break
        e2 = 2*err
        if e2 >= dy: err += dy; x0 += sx
        if e2 <= dx: err += dx; y0 += sy
majors = [k for k in range(n) if k % 5 == 0]
for k in majors:
    x = start - 32.0*k
    d2 = half*half - x*x
    if d2 > 0:
        z = math.sqrt(d2); line(proj(x, oy, z), proj(x, oy, -z))
for k in majors:
    z = start - 32.0*k
    d2 = half*half - z*z
    if d2 > 0:
        x = math.sqrt(d2); line(proj(x, oy, z), proj(-x, oy, z))
B = img[240:460, 9:464]
inter = int((B & vend).sum())
print("record render F1 = %.4f (drawn %d vendor %d inter %d)"
      % (2*inter/(B.sum()+vend.sum()), B.sum(), vend.sum(), inter))

miss = vend & ~B
print("missed vendor px:", int(miss.sum()))

# 1. row histogram of missed px vs distance to nearest ladder row
rows = miss.sum(axis=1)
near = 0; far = 0
for y in range(220):
    if rows[y] == 0: continue
    d = min(abs((y+240) - r) for r in MEAS)
    if d <= 1: near += int(rows[y])
    else: far += int(rows[y])
print("missed px ON/adjacent ladder rows (d<=1): %d ; elsewhere: %d" % (near, far))
top = sorted(range(220), key=lambda y: -rows[y])[:14]
print("top missed rows (abs y : count):", [(y+240, int(rows[y])) for y in top])

# 2. colour census of missed px
from collections import Counter
c = Counter()
for y in range(240, 460):
    for x in range(9, 464):
        if miss[y-240, x-9]:
            c[p[x, y]] += 1
print("missed colour census top12:", c.most_common(12))

# 3. column structure of missed px: per-row run stats (ramp = many short runs
# spread across the chord width; geometry = few long runs / diagonal bands)
runhist = Counter()
for y in range(220):
    run = 0
    for x in range(455):
        if miss[y, x]: run += 1
        else:
            if run: runhist[run] += 1
            run = 0
    if run: runhist[run] += 1
print("missed run-length histogram (len:count) top12:",
      sorted(runhist.items())[:12], "... max run", max(runhist) if runhist else 0)
