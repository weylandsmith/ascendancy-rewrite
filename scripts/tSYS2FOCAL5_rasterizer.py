#!/usr/bin/env python3
"""tSYS2FOCAL-5 — WHICH RASTERIZER DOES 0x5bf71 USE? Score candidate integer
line laws against the t338 vendor grid mask.

F1 (docs/re/_wip_tSYS2FOCAL5.md) refutes the AA-ramp premise statically:
0x5bf71 mode 0 (the mode the grid calls use, 0x1e320 `push 0x0`) writes the
colour byte VERBATIM (0x5c4b8 `mov BYTE PTR [edi],al`) — no blend, no ramp
table, no neighbour pixel. So the 2310-px residual cannot be an AA ramp.

F2 measures what it IS: 1707/2310 missed px are palette colour 97 (the grid's
own colour) and 1695 of those are ADJACENT (<=1px) to a line the port already
draws. That is a +/-1 RASTERIZATION-CONVENTION difference, not a ramp.

This script tests the candidate conventions against the grid-colour-only mask:
  bresenham  the port's current err = dx+dy rule
  halffix    the vendor's own law transcribed from 0x5bf71: q =
             floor(2^32*minor/major) (0x5c08a `div ebx` with edx=minor,
             eax=0), start minor = round-half-up interpolation
             (0x5c1a2 `mul` + 0x5c1a5 `add eax,0x80000000 / adc edx,0`), then
             accumulate `add edx,ebx; adc edi,esi` per major step (0x5c4bc).
  halfup / floor / ceil : plain interpolation conventions, for contrast.
"""
import math, struct, zipfile, sys, os, importlib.util
import numpy as np
from PIL import Image

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
spec = importlib.util.spec_from_file_location("fid", "scripts/tSYSSCR2_fidelity.py")
fid = importlib.util.module_from_spec(spec); spec.loader.exec_module(fid)
vend_rgb = fid.BAND
im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
p = im.load()
PAL97 = (20, 93, 142)
# grid-colour-only mask: the port draws palette 97, so the honest denominator
# counts only vendor px that ARE palette 97 (the rest is scene art: stalks,
# planet discs, lane diagonals — see F2's colour census).
vend = np.zeros_like(vend_rgb)
for y in range(220):
    for x in range(455):
        if vend_rgb[y, x] and p[x + 9, y + 240] == PAL97:
            vend[y, x] = True

def load(path):
    with zipfile.ZipFile(path) as z:
        for n in z.namelist():
            if n == "Memory": return z.read(n)
            if n.lower().endswith(".dat"): return z.read(n)

def record(mem):
    base = None; i = mem.find(b"BatModeWnd")
    while i >= 0:
        c = i - 0x20
        if struct.unpack_from("<I", mem, c + 0x1D2E)[0] == 0x80: base = c; break
        i = mem.find(b"BatModeWnd", i + 1)
    f = lambda o: struct.unpack_from("<f", mem, base + o)[0]
    w = lambda o: struct.unpack_from("<H", mem, base + o)[0]
    return dict(rect=(w(8), w(0xc), w(0x10), w(0x14)),
                cx=w(0x4F22), cy=w(0x4F24), focal=f(0x4E6E),
                m=[f(0x4E86 + 16*r + 4*c) for r in range(3) for c in range(4)],
                zoom=f(0x4F16), R=f(0x4F2A))

rec = record(load("work/r1/playcap/save/41.sav"))
m = rec["m"]; f = rec["focal"]; oy = rec["zoom"] * 0.125
cx = rec["cx"] + rec["rect"][0]; cy = rec["cy"] + rec["rect"][1]
half = rec["R"] / 2.0
n = int(round(rec["R"] * 0.03125)) + 2
start = min(32 * ((int(round(rec["R"]*0.03125))+2) >> 1) + 16,
            ((int(round(rec["R"]*0.00625))+2)//2)*160 + 16)

def proj(x, y, z):
    a = m[0]*x + m[1]*y + m[2]*z + m[3]
    b = m[4]*x + m[5]*y + m[6]*z + m[7]
    c = m[8]*x + m[9]*y + m[10]*z + m[11]
    if c <= 0: return None
    # 0x53374: value + ds:0x2c50 (0.5) then 0x76e08 then fistp = round-half-up
    return math.floor(f*a/c + 0.5) + cx, math.floor(f*b/c + 0.5) + cy

X0, X1, Y0, Y1 = 9, 463, 240, 459   # the scorer's band == the clip rect proxy

def draw(img, x0, y0, x1, y1, law):
    """Dispatch kept simple: the caller picks draw_bres / draw_vendor /
    draw_interp directly."""
    raise NotImplementedError

def draw_bres(img, x0, y0, x1, y1):
    ex, ey = abs(x1-x0), abs(y1-y0)
    sx = 1 if x0 < x1 else -1; sy = 1 if y0 < y1 else -1
    err = ex - ey
    while True:
        if X0 <= x0 <= X1 and Y0 <= y0 <= Y1: img[y0, x0] = True
        if x0 == x1 and y0 == y1: break
        e2 = 2*err
        if e2 >= -ey: err += -ey; x0 += sx
        if e2 <= ex: err += ex; y0 += sy

def draw_vendor(img, x0, y0, x1, y1):
    """Transcription of 0x5bf71 mode 0 (0x5c006..0x5c959).

    q = 2^32 * minor/major (0x5c07b..0x5c08a: ebx = MAJOR extent, edx:eax =
    minor, `div ebx`; -1 when the extents are equal = 45 deg). The start point
    is CLIPPED to the rect and the minor coordinate re-derived as
    round(minor_steps * q) (0x5c199 `mul [ebp-0x20]` + 0x5c1a5 `add eax,
    0x80000000 / adc edx,0 / mov eax,edx`). The draw loop steps the MAJOR axis
    one pixel per iteration and advances the MINOR axis only when the
    accumulator carries (0x5c4bc `add edx,ebx; adc edi,esi` — the carry folds a
    +/-1 minor step into the stride add, since addr = y*stride + x)."""
    dx = x1 - x0; dy = y1 - y0
    sdx = -1 if dx < 0 else 1
    sdy = -1 if dy < 0 else 1
    adx, ady = abs(dx), abs(dy)
    cx0 = max(min(x0, X1), X0); cx1 = max(min(x1, X1), X0)
    cy0 = max(min(y0, Y1), Y0); cy1 = max(min(y1, Y1), Y0)
    if adx == 0 and ady == 0:
        if X0 <= x0 <= X1 and Y0 <= y0 <= Y1: img[y0, x0] = True
        return
    q = -1 if adx == ady else (0x100000000 * min(adx, ady)) // max(adx, ady)
    if adx >= ady:                      # x-major (0x5c5e9 family)
        x, y = cx0, y0
        acc = 0
        if q > 0 and cx0 != x0:
            t = abs(cx0 - x0) * q + (1 << 31)   # 0x5c1a5 add eax,0x80000000
            y += sdy * (t >> 32)
            acc = t & 0xFFFFFFFF
        for _ in range(abs(cx1 - cx0) + 1):
            if X0 <= x <= X1 and Y0 <= y <= Y1: img[y, x] = True
            if q < 0: y += sdy
            else:
                acc += q
                if acc >= 0x100000000:
                    acc -= 0x100000000
                    y += sdy
            x += sdx
    else:                               # y-major (0x5c481 family)
        x, y = x0, cy0
        acc = 0
        if q > 0 and cy0 != y0:
            t = abs(cy0 - y0) * q + (1 << 31)
            x += sdx * (t >> 32)
            acc = t & 0xFFFFFFFF
        for _ in range(abs(cy1 - cy0) + 1):
            if X0 <= x <= X1 and Y0 <= y <= Y1: img[y, x] = True
            if q < 0: x += sdx
            else:
                acc += q
                if acc >= 0x100000000:
                    acc -= 0x100000000
                    x += sdx
            y += sdy

def draw_interp(img, x0, y0, x1, y1, mode):
    """Plain interpolation conventions along the major axis."""
    dx = x1 - x0; dy = y1 - y0
    adx, ady = abs(dx), abs(dy)
    if adx == 0 and ady == 0:
        if X0 <= x0 <= X1 and Y0 <= y0 <= Y1: img[y0, x0] = True
        return
    major, minor = (adx, ady) if adx >= ady else (ady, adx)
    s_maj = (1 if dx > 0 else -1) if adx >= ady else (1 if dy > 0 else -1)
    s_min = (1 if dy > 0 else -1) if adx >= ady else (1 if dx > 0 else -1)
    for i in range(major + 1):
        t = i / major if major else 0.0
        v = (minor * i)
        if mode == "halfup": off = (v + major // 2) // major
        elif mode == "floor": off = v // major
        elif mode == "ceil": off = -((-v) // major)
        else: off = round(v / major)
        if adx >= ady: x, y = x0 + s_maj*i, y0 + s_min*off
        else: x, y = x0 + s_min*off, y0 + s_maj*i
        if X0 <= x <= X1 and Y0 <= y <= Y1: img[y, x] = True

def render(law):
    img = np.zeros((480, 640), bool)
    def line(pt, pq):
        if pt is None or pq is None: return
        if law == "bresenham": draw_bres(img, pt[0], pt[1], pq[0], pq[1])
        elif law == "vendor":  draw_vendor(img, pt[0], pt[1], pq[0], pq[1])
        else: draw_interp(img, pt[0], pt[1], pq[0], pq[1], law)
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
    return img[240:460, 9:464]

def score(B, mask=vend):
    i = int((B & mask).sum())
    return 2*i/(B.sum()+mask.sum()), int(B.sum()), i, int((mask & ~B).sum())

if __name__ == "__main__":
    print("mask: vendor px that ARE palette 97 = %d (full is_blue mask %d)"
          % (vend.sum(), vend_rgb.sum()))
    for law in ("bresenham", "vendor", "halfup", "floor", "ceil", "pyround"):
        B = render(law)
        print("%-10s F1=%.4f drawn=%d inter=%d miss=%d" % ((law,) + score(B)))
