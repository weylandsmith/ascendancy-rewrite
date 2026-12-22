#!/usr/bin/env bash
# tP9-RSHOVERETA repro v2: does the PORT draw a research-time line when the
# cursor HOVERS a research-tree circle?
#
# Instrument: tools/xsend `warp` mode (pointer-only, xsend.c is_warp — a real
# XWarpPointer, no button events; SDL re-reads the pointer after the warp,
# since synthetic MotionNotify is rejected). The app logs "ui research hover N"
# on every hover-word change (ui.cpp motion leg), so parks are identified from
# app.log, not guessed geometry.
#
# v1 lesson (banked): the LEGACY positional form `xsend title x y` is a CLICK,
# and bottom-left 40,460 is the t419 "Exit <ESC>" popup — v1 quit the app at
# its first park. Parks here avoid the corners and never click except where a
# click is the point (queueing a project).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/rshovereta3}
DISP=${DISP:-:97}
rm -rf "$OUT"; mkdir -p "$OUT" /tmp/rshovereta3_saves
pkill -x ascendancy 2>/dev/null || true
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --campaign 1 --seed 5 \
  --saves /tmp/rshovereta3_saves >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; }
X()    { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/app.log" 2>&1; sleep "${WAIT:-1}"; }
WARP() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/app.log" 2>&1; sleep "${WAIT:-0.6}"; }
mark() { echo "== $1 ==" >>"$OUT/app.log"; }

X 320 60                 # neutral first-click (t385b first-click-dropped law)
X 318 295                # FRESHGAME  (159,280)-(477,310)
X 566 422                # BEGIN NEW GAME
WAIT=3 X 320 450         # dismiss race intro -> map
mark "MAP"
X 553 223                # rail RESEARCH (474,208)-(632,238)
mark "RESEARCH OPEN"
shot 01_research_open

# --- hover sweep with WARPS ONLY; screenshot every park that logs a positive
# hover word. app.log is grepped live between parks.
prev=$(grep -c "ui research hover [0-9]" "$OUT/app.log")
idx=0
for y in 120 150 180 210 240 270 300 330 360 390; do
  for x in 120 160 200 240 280 320 360 400 440; do
    mark "WARP x=$x y=$y"
    WARP "$x" "$y"
    now=$(grep -c "ui research hover [0-9]" "$OUT/app.log")
    if [ "$now" != "$prev" ]; then
      idx=$((idx+1))
      hv=$(grep "ui research hover [0-9]" "$OUT/app.log" | tail -1 | awk '{print $NF}')
      mark "HIT row=$hv at x=$x y=$y -> shot hit_$idx"
      shot "hit_${idx}_row${hv}_at_${x}_${y}"
      prev=$now
    fi
  done
done
mark "SWEEP DONE hits=$idx"

# --- queue a project by CLICKING the last hovered disk, then re-hover it ---
LASTXY=$(grep "HIT row=" "$OUT/app.log" | tail -1 | sed 's/.*at x=\([0-9]*\) y=\([0-9]*\).*/\1 \2/')
if [ -n "$LASTXY" ]; then
  set -- $LASTXY
  mark "CLICK to queue at $1 $2"
  X "$1" "$2"
  mark "after queue click"
  shot 02_queued
  mark "PARK on the studied disk $1 $2"
  WARP "$1" "$2"; sleep 1; shot 03_hover_studied
  mark "PARK off-disk 300 100"
  WARP 300 100; sleep 1; shot 04_hover_offdisk
fi
kill $APP 2>/dev/null; kill $XV 2>/dev/null
echo "--- log tail ---"
grep -n "ui research\|^== HIT\|^== SWEEP\|ui quit" "$OUT/app.log" | tail -40
echo DONE
