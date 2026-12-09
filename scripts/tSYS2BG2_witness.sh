#!/usr/bin/env bash
# tSYS2-BG2 witness (D44 item 7) — DOES THE PORT NOW PAINT THE BACKGROUND
# GALAXY/NEBULA PICTURES IN THE SYSTEM VIEW?
#
# LAW witnessed (docs/re/_wip_tSYS2BG2.md F1..F14, cited from
# work/r331_disasm.txt): the vendor emits ONE kind-4 item per record of a
# 9-record world table (producer 0x1d730 `mov BYTE [esi],4`, class 3 at
# 0x1d74a = TABLE[3] = data\nebulae.shp, cache slot 54 measured 20/20 saves),
# projects the RAW triple through the camera rotation 0x530b4 + the same
# pinhole 0x53374/focal the star field uses, APPENDS TO DISPLAY LIST A which
# the frame painter 0x1d85d draws FIRST (0x1d893, BEFORE the star pass 0x1e698
# at 0x1d89a), and writes scale 0x10000 = 1:1 every frame (0x1c349).
#
# The check is PREDICTIVE and NON-MUTATING (extracted/ is never touched — the
# gate checksums the vendor corpus and a killed script must not be able to
# leave it modified): scripts/tSYS2BG2_witness.py re-derives the ring from the
# seed + the port's own camera constants, decodes the nebulae.shp record the
# law picks, and counts pixels in the screenshot that match the record's
# palette indices at the predicted anchor. A control band elsewhere in the
# field gives the noise floor.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tbg2}
DISP=${DISP:-:99}
SEED=${SEED:-5}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed "$SEED" >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.0; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }

X 318 335            # RESUME -> campaign map
sleep 1
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; kill $APP 2>/dev/null; kill $XV 2>/dev/null; exit 2; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # STAR CLICK -> system view (state 16)
sleep 1.5
shot sysview
kill $APP 2>/dev/null; sleep 0.5
kill $XV 2>/dev/null
/home/hrethric/tools/revenv/bin/python scripts/tSYS2BG2_witness.py "$OUT/sysview.png" "$SEED"
