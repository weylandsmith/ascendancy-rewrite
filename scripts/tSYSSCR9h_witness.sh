#!/usr/bin/env bash
# tSYSSCR-9h witness (D38 item 7 / OQ-SYSSCR S3b port): the SYSTEM-VIEW
# LIST-ROW SHIP ARM. Law ui/sysview.h + docs/re/_wip_tSYSSCR8.md F20/F25/
# F46/F50..F55 (BPLM witnesses dbg-tSYSSCR9gA/B-a1 2/2: CRELL entry, ship
# arm 0x14d07 fired esi=rec33; geometry witness scripts/tSYSSCR9h_rowfit.py:
# smship19 rec3 145x65 blob LEFT EDGE x471 EXACT at the law dest row 2).
# PROVES on the LIVE port render (seed 5 + --dbg-fleet-home witness hook:
# one player ship AT home — the transit-only fleet model has no live at-star
# ship until OQ-019):
#   1 the log line 'ui sysview row0 ship art smship19 rec 3 dest 471,152
#     145x65' appears (LOOP A ships-first: ship row idx0, planet pushed to
#     row 1 — the t9G CRELL list shape);
#   2 the smship19 rec3 decoded art matches the render at the law dest
#     (525+off(145), 166+84*0+off(65)) = (471,152) on >=95% of opaque px
#     (PORT DRAWS RAW — the vendor team-block translation is the named
#     S3b-colour seam, [0x48c33] runtime heap, tPF3);
#   3 the planet row shifted: row-1 name band y=147+84=231 has green text
#     (regression: the t8 sphere law still paints, at row 1).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr9h_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --dbg-fleet-home --audio-trace >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.2; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
X 318 335            # RESUME -> campaign map (tSYSSCR1 nav law)
sleep 1
X 553 145            # STATUS rail -> status screen
sleep 1
X 80 121             # ROW 0 sun art centre -> SYSTEM view (home system)
sleep 1.5
shot sysview
kill $APP 2>/dev/null; kill $XV 2>/dev/null; wait 2>/dev/null

~/tools/revenv/bin/python - "$OUT" <<'PYEOF'
import sys, struct, re
from PIL import Image
import numpy as np
out = sys.argv[1]
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

log = open(out + "/app.log", errors="replace").read()
m = re.search(r"ui sysview row(\d+) ship art smship(\d+) rec (\d+) dest (-?\d+),(-?\d+) (\d+)x(\d+)", log)
need(m is not None, "log line 'ui sysview rowN ship art smshipNN rec 3 dest ... WxH' present")
if not m:
    print("VERDICT", "FAIL" if fails else "PASS"); sys.exit(1)
rowi, libn, rec, dx, dy, W, H = (int(m.group(i)) for i in range(1, 8))
need(rowi == 0, f"ship row is idx 0 (LOOP A ships-first), got {rowi}")
need(libn == 19 and rec == 3, f"art = smship19 rec 3 (T17[race0]=19, [rec+0xa7] byte3=3 witness), got smship{libn:02d} rec {rec}")
def off(dim):
    dd = 37 - dim
    return (dd - (dd >> 31)) >> 1
need(dx == 525 + off(W) and dy == 166 + 84*rowi + off(H),
     f"law dest ({dx},{dy}) == ({525+off(W)},{166+84*rowi+off(H)})")

lib = open("extracted/ascend01/data/smship19.shp", "rb").read()
count, tsz = struct.unpack_from("<II", lib, 4)
starts = [0x10 + tsz] + [struct.unpack_from("<I", lib, 0x10 + (j-1)*8)[0] for j in range(1, count)] + [len(lib)]
r0 = starts[rec]
b_off, s_off = r0 + 8, r0 + 0x18
L, T, R, B = struct.unpack_from("<4i", lib, b_off)
RW, RH = R - L + 1, B - T + 1
need((RW, RH) == (W, H), f"record {rec} file dims {RW}x{RH} == logged {W}x{H}")
def walk(buf, i, W, rows):
    grid = []
    for r in range(rows):
        row = []; p = 0
        while True:
            C = buf[i]; i += 1
            if C == 0: break
            if C == 1:
                p += buf[i]; i += 1
                row += [None]*buf[i-1]
                continue
            n = C >> 1
            if C & 1:
                row += list(buf[i:i+n]); i += n; p += n
            else:
                v = buf[i]; i += 1
                row += [v]*n; p += n
        grid.append(row[:W])
    return grid
grid = walk(lib, s_off, RW, RH)
pal = open("extracted/ascend01/data/game.pal", "rb").read()
lut = np.array([[(v << 2) | (v >> 4) for v in pal[i*3:i*3+3]] for i in range(256)], dtype=np.int32)
shot = np.array(Image.open(out + "/sysview.png").convert("RGB"), dtype=np.int32)
tot = okm = 0
for r_ in range(RH):
    sy = dy + r_
    if 146 <= sy <= 162:  # name-text band mask (t8 precedent)
        continue
    for c_ in range(RW):
        v = grid[r_][c_] if c_ < len(grid[r_]) else None
        if v is None: continue
        sx = dx + c_
        if not (0 <= sx < 640 and 0 <= sy < 480): continue
        tot += 1
        if tuple(shot[sy, sx]) == tuple(lut[v]): okm += 1
frac = okm / tot if tot else 0
need(tot > 3000 and frac >= 0.95,
     f"raw smship19 rec3 at ({dx},{dy}) matches render {okm}/{tot} = {frac:.3f} opaque px (RAW port draw; vendor team-block = named seam)")

# planet row shifted to row 1: green name pixels in band y231..243 x477..520
band = shot[231:244, 477:521]
green = int(((band[:,:,1] > 120) & (band[:,:,0] < 100) & (band[:,:,2] < 140)).sum())
need(green > 20, f"row-1 planet name band y231 has green text ({green} px) — t8 law at row 1")
# row-0 name band: ship rows have NO name in the port (no name datum, seam) —
# only a planet would paint there; assert it stayed empty (ship row present).
band0 = shot[147:160, 477:521]
green0 = int(((band0[:,:,1] > 120) & (band0[:,:,0] < 100) & (band0[:,:,2] < 140)).sum())
need(green0 < 5, f"row-0 name band EMPTY (ship row, name seam) got {green0} green px")
print("VERDICT", "FAIL" if fails else "PASS")
sys.exit(1 if fails else 0)
PYEOF
