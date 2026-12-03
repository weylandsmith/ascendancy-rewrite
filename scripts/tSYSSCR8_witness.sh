#!/usr/bin/env bash
# tSYSSCR8 witness (D38 item 7 / OQ-SYSSCR S3 port): the SYSTEM-VIEW LIST-ROW
# PLANET SPHERE is planets.shp record 5*terrain+size drawn UNSCALED, content
# top-left = (525+off(W), 166+84*i+off(H)), off = trunc-toward-zero half of
# (37 - dim) (ui/sysview.h, docs/re/_wip_tSYSSCR8.md F7..F13; BPLM run
# dbg-tSYSSCR8-a4 + t338 offline witness row0 rec11 0/1175, row2 0/1119).
# PROVES on the LIVE port render (seed 5, home system row 0):
#   1 the log line 'ui sysview row0 sphere rec N dest 525+off,166+off WxH'
#     appears with the law-computed dest/size for the seed's record;
#   2 the dest box matches the SDL-nearest 1:1 sample of the DECODED
#     planets.shp record through game.pal bit-replication at >=95% of its
#     opaque pixels (backdrop there is BatList BLACK 0 + name text band —
#     neither equals planet ramp colours except black, so mask text rows);
#   3 the row name text still paints at (494,147) (t9j: owner flag
#     glyph now occupies x477..491 green ramp; name first column is 494;
#     regression: sphere did
#     not eat the row).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr8_shots}
DISP=${DISP:-:99}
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
import numpy as np
out = sys.argv[1]
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

log = open(out + "/app.log", errors="replace").read()
m = re.search(r"ui sysview row0 sphere rec (\d+) dest (-?\d+),(-?\d+) size (\d+)x(\d+)", log)
need(m is not None, "log line 'ui sysview row0 sphere rec N dest ... size WxH' present")
if not m:
    print("VERDICT", "FAIL" if fails else "PASS"); sys.exit(1)
rec, dx, dy, W, H = (int(m.group(i)) for i in range(1, 6))
def off(dim):
    dd = 37 - dim
    return (dd - (dd >> 31)) >> 1
need(dx == 525 + off(W) and dy == 166 + off(H),
     f"law dest: rec={rec} dest=({dx},{dy}) size=({W},{H}) expect ({525+off(W)},{166+off(H)})")

# decoded record through game.pal
lib = open("extracted/ascend01/data/planets.shp", "rb").read()
count, tsz = struct.unpack_from("<II", lib, 4)
starts = [0x10 + tsz] + [struct.unpack_from("<I", lib, 0x10 + (j-1)*8)[0] for j in range(1, count)] + [len(lib)]
r0 = starts[rec]
b_off = (r0 - 8) if rec == 0 else (r0 + 8)
s_off = (r0 + 8) if rec == 0 else (r0 + 0x18)
L, T, R, B = struct.unpack_from("<4i", lib, b_off)
RW, RH = R - L + 1, B - T + 1
need((RW, RH) == (W, H), f"record {rec} file dims {RW}x{RH} == logged {W}x{H}")
# walk rows (S9 grammar)
def walk(buf, i, W, rows):
    out = [None]*0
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
# dest box screen (dx,dy) size WxH; mask name text band rows (screen y 147..160
# intersects a tall record's TOP rows only for off<0; mask y 146..162 fully).
tot = 0; okm = 0
for r_ in range(RH):
    sy = dy + r_
    if 146 <= sy <= 162:  # name-text band (494.. x t9j, y147..160): x>=525 rows
        continue
    for c_ in range(RW):
        v = grid[r_][c_] if c_ < len(grid[r_]) else None
        if v is None: continue
        sx = dx + c_
        if not (0 <= sx < 640 and 0 <= sy < 480): continue
        tot += 1
        if tuple(shot[sy, sx]) == tuple(lut[v]): okm += 1
frac = okm / tot if tot else 0
need(tot > 300 and frac >= 0.95,
     f"row-0 sphere pixels: {okm}/{tot} = {frac:.3f} match decoded rec {rec} @ ({dx},{dy})")
# regression: name text still paints at (494,147) band (green pixels;
# x>=494 t9j — owner flag 477..491 is legitimately green now)
band = shot[147:161, 494:600]
green = int(((band[:,:,1] > 120) & (band[:,:,0] < 90) & (band[:,:,2] < 120)).sum())
need(green > 40, f"row name text still paints (green px {green})")
print("VERDICT", "FAIL" if fails else "PASS")
sys.exit(1 if fails else 0)
PYEOF
