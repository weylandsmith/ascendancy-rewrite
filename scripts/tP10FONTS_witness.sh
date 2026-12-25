#!/usr/bin/env bash
# tP10-FONTS PORT-SIDE PIXEL WITNESS (2026-12-25).
# Law docs/re/_wip_tP10FONTS.md F6/F10/F12: the popup family draws the BIG
# face (bigfont h=11, caps 10 rows) — vendor witness: title/body ink bands
# 11 rows, button-label bands 10 rows (t728 composite + banked t298
# scale-1.0 notice witness). The port must now match at the SAME screen.
# Route = tP10PLANETESC L3 (RESUME -> STATUS rail -> row 0 -> PLRES panel ->
# square popup "White squares are ordinary habitable surface squares.").
# Measurement = scripts/tP10FONTS_portmeasure.py (ink-row census + .fnt
# template IoU). Exit 0 = PASS.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tp10fonts_shots}
DISP=${DISP:-:96}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X96-lock /tmp/.X11-unix/X96 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP "$BIN" --ui --campaign 1 --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
kill -0 $APP 2>/dev/null || { echo "HARNESS FAIL: app died at boot"; tail -5 "$OUT/app.log"; kill $XV; exit 2; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
pass=1

# nav to the square popup (tP10PLANETESC L1+L3)
X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail
X 300 175            # row 0 -> planet view (state 17)
shot l1-planet-view
X 60 56              # PLRES panel -> square popup
shot l2-popup-open
grep -q "ui planet popup " "$OUT/app.log" \
  && echo "ok popup opened" || { echo "FAIL popup never opened"; pass=0; }
kill $APP 2>/dev/null; kill $XV 2>/dev/null

# --- pixel measurement -----------------------------------------------------
~/tools/revenv/bin/python scripts/tP10FONTS_portmeasure.py "$OUT/l2-popup-open.png" || pass=0
[ $pass = 1 ] && echo VERDICT PASS || echo VERDICT FAIL
[ $pass = 1 ]
