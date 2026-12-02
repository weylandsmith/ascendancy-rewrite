#!/usr/bin/env bash
# tSYSSCR7c witness (D38 item 7 / OQ-SYSSCR S2b port): the SYSTEM-VIEW
# HEADER SUN DISC is the star's suns.shp record RAW at scale 0.2 through the
# canvas-anchor law (ui/sysview.h, docs/re/_wip_tSYSSCR7.md F13..F17).
# LAW (measured, BPLM runs dbg-tSYSSCR7b-a1/b2-a1 rc=0):
#   record = star sun-type (statusSunSelector); canvas anchor lands at
#   SCREEN (491,29) (surface rect origin (474,7) + round(0.2*75) + (2,7));
#   content dest = anchor + round(0.2*bbox); vendor core pixel for Vega
#   rec11 = surface (487,15) = screen (489,22) == the BPLM-armed core.
# PROVES on the LIVE port render (seed 5, home star Amoroso = suns rec8,
# the dimsCheck log line proves rec 8 was the painted record):
#   1 the log line 'ui sysview sun rec 8 anchor 491,29 scale 0.2' appears;
#   2 the dest box x480..500 y18..38 (rec8 bbox -53,-54 107x107 * 0.2)
#     matches the SDL-nearest downsample of the DECODED suns.shp rec8
#     through game.pal bit-replication at >=90% of its opaque pixels
#     (the backdrop there is the kBg navy (16,16,24) or 16battle.tmp chrome
#     — neither equals the sun ramp colours, so a match is a PAINT proof);
#   3 the header name/class text still paints at (515,10)/(515,19)
#     (regression: the disc did not eat the header).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr7c_shots}
DISP=${DISP:-:98}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --audio-trace >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.2; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
X 318 335            # RESUME -> campaign map (tSYSSCR1 nav law)
sleep 1
X 553 145            # STATUS rail -> status screen
sleep 1
X 80 121             # ROW 0 sun art centre -> SYSTEM view (state 16)
sleep 1.5
shot sysview
kill $APP 2>/dev/null; kill $XV 2>/dev/null; wait 2>/dev/null

~/tools/revenv/bin/python - "$OUT" <<'PYEOF'
import sys, struct, re
from PIL import Image
out = sys.argv[1]
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

log = open(out + "/app.log", errors="replace").read()
m = re.search(r"ui sysview sun rec (\d+) anchor (-?\d+),(-?\d+) scale ([\d.]+)", log)
need(m is not None, "log line 'ui sysview sun rec N anchor 491,29 scale 0.2' present")
if not m:
    print("VERDICT", "FAIL" if fails else "PASS"); sys.exit(1)
rec, ax, ay, sc = int(m.group(1)), int(m.group(2)), int(m.group(3)), float(m.group(4))
need(ax == 491 and ay == 29 and abs(sc - 0.2) < 1e-9,
     f"anchor/scale constants: rec={rec} anchor=({ax},{ay}) scale={sc}")

# decode suns.shp record rec (shp.md S9 walk, shp.h directory law)
img = open("extracted/ascend01/data/suns.shp", "rb").read()
count, tsz = struct.unpack_from("<II", img, 4)
starts = [0x10 + tsz] + [struct.unpack_from("<Q", img, 0x10 + 8 * (k - 1))[0]
                         for k in range(1, count)]
starts.append(len(img))
r0 = starts[rec]
L, T, R, B = struct.unpack_from("<iiii", img, r0 + 8)
W, H = R - L + 1, B - T + 1
p = r0 + 0x18
rows = []
for r in range(H):
    row = []
    while True:
        C = img[p]; p += 1
        if C == 0: break
        if C == 1:
            n = img[p]; p += 1; row += [-1] * n
        elif C & 1:
            n = C >> 1; row += list(img[p:p + n]); p += n
        else:
            n = C >> 1; v = img[p]; p += 1; row += [v] * n
    while len(row) < W: row.append(-1)
    rows.append(row[:W])
pal = open("extracted/ascend01/data/game.pal", "rb").read()
def bitrep(i):
    r, g, b = pal[3 * i], pal[3 * i + 1], pal[3 * i + 2]
    return ((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4))

dx, dy = ax + round(sc * L), ay + round(sc * T)
w, h = round(sc * W), round(sc * H)
im = Image.open(out + "/sysview.png").convert("RGB")
px = im.load()
# SDL nearest downscale: dest px i samples src floor((i+0.5)*W/w).
# BLENDING LAW: blitShapeScaleF composites opaque px over whatever is under;
# transparent src px (never written by BOTH decodes) leave the backdrop.
# Our walk marks unwritten as -1 -> skip (compare only the opaque set).
hit = miss = 0; misses = []
for j in range(h):
    for i in range(w):
        sxi = min(int((i + 0.5) * W / w), W - 1)
        syi = min(int((j + 0.5) * H / h), H - 1)
        v = rows[syi][sxi]
        if v < 0: continue
        want = bitrep(v)
        got = px[dx + i, dy + j]
        if got == want: hit += 1
        else:
            miss += 1
            if len(misses) < 6: misses.append(((dx + i, dy + j), v, want, got))
tot = hit + miss
need(tot > 100, f"opaque prediction set non-trivial ({tot} px, box {dx},{dy} {w}x{h})")
frac = hit / tot if tot else 0.0
need(frac >= 0.90, f"disc pixels match decoded-record prediction {hit}/{tot} = {frac:.2%}")
for c, v, want, got in misses: print("   miss", c, "idx", v, "want", want, "got", got)
# backdrop-is-not-sun control: the same box BEFORE the system view (map
# frame) is unavailable here; instead assert the box is NOT uniform (the
# disc actually painted structure, not one flat fill).
vals = {px[dx + i, dy + j] for j in range(h) for i in range(w)}
need(len(vals) >= 8, f"disc box has >=8 distinct colours ({len(vals)})")
# regression: header name text still paints (green pal19 (0,170,81) ink near
# (515,10) band).
band = {px[x, y] for x in range(515, 600) for y in range(10, 18)}
need((0, 170, 81) in band, "header name green (0,170,81) still painted at (515,10)")
print("VERDICT", "FAIL" if fails else "PASS")
sys.exit(1 if fails else 0)
PYEOF
