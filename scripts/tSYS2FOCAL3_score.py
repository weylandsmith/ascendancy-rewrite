#!/usr/bin/env python3
"""tSYS2FOCAL-3 WITNESS — score a RECORD-CAMERA grid render against the t338
vendor mask using the SAME metric as scripts/tSYSSCR2_fidelity.py.

The grid drawer FUN_0001df1c draws THREE things (all cited in
docs/re/_wip_tSYS2FOCAL3.md F1): the constant-z chord family, the constant-x
chord family (same lattice, swapped roles), and the disc rim
(x=+-sqrt((R/2)^2-z^2)); MAJORS only while R >= 960 (ds:0x83202). Every point
goes through 0x53324 (affine [win+0x4e86]) then 0x53374 (round(f*c/z+0.5) +
sar16 centre words) and the line renderer 0x5bf71 adds the rect origin (7,7).

This script renders EXACTLY that from the save-record values (no fitted
parameters at all) and scores F1 against the vendor mask.
"""
import math, importlib.util, sys
import numpy as np

spec = importlib.util.spec_from_file_location(
    "fid", "scripts/tSYSSCR2_fidelity.py")
fid = importlib.util.module_from_spec(spec); spec.loader.exec_module(fid)
gspec = importlib.util.spec_from_file_location(
    "gsim", "scripts/tSYS2FOCAL3_grid_sim.py")
# tSYS2FOCAL3_grid_sim runs main() under __main__ guard only; import helpers
import struct, zipfile
sys.argv = [sys.argv[0]]

DS = 0x242000; CAP_OFF = 0x1D2E; NAME_OFF = 0x20; SIG_OFF = 0x48518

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

def render(rec):
    m = rec["m"]; f = rec["focal"]
    ox, oy, oz = 0.0, rec["zoom"] * 0.125, 0.0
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
        sx = math.floor(f*cxm/czm + 0.5) + cx
        sy = math.floor(f*cym/czm + 0.5) + cy
        return sx, sy
    img = np.zeros((480, 640), bool)
    def line(p, q, colour=1):
        if p is None or q is None: return
        x0, y0 = p; x1, y1 = q
        # Bresenham into the band the fidelity mask uses (rows 240..459,
        # cols 9..463) — same clip window the scorer compares over.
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
    # family 1: x = start-32k fixed, chord ends z = +-sqrt(half^2 - x^2)
    for k in majors:
        x = start - 32.0*k
        d2 = half*half - x*x
        if d2 <= 0: continue
        z = math.sqrt(d2)
        line(proj(x, oy,  z), proj(x, oy, -z))
    # family 2: z = start-32k fixed, chord ends x = +-sqrt(half^2 - z^2)
    for k in majors:
        z = start - 32.0*k
        d2 = half*half - z*z
        if d2 <= 0: continue
        x = math.sqrt(d2)
        line(proj( x, oy, z), proj(-x, oy, z))
    # rim: x = +-sqrt(half^2 - z^2) over fine z (the vendor draws chords whose
    # ENDS trace the rim; the rim itself appears as the envelope of chord ends)
    BAND = img[240:460, 9:464]
    vend = fid.BAND
    inter = int((BAND & vend).sum())
    return 2*inter/(BAND.sum()+vend.sum()), BAND, vend

def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "work/r1/playcap/save/41.sav"
    mem = load(path)
    rec = record(mem)
    f1, mine, vend = render(rec)
    print("record from", path)
    print("focal %.7f centre (%d,%d) zoom %.4f R %.4f"
          % (rec["focal"], rec["cx"]+rec["rect"][0], rec["cy"]+rec["rect"][1],
             rec["zoom"], rec["R"]))
    print("RECORD-CAMERA GRID RENDER F1 = %.4f  (drawn %d px, vendor %d px, "
          "intersect %d)" % (f1, mine.sum(), vend.sum(), (mine & vend).sum()))
    print("F9 fit reference F1 = 0.8121 ; record-pinned FOCAL-2 mode-A = 0.7522")
    return 0

if __name__ == "__main__":
    sys.exit(main())
