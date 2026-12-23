#!/usr/bin/env bash
# tP9-Q12b PORT-SIDE witness of the research pane's rate>0 "(N days)" line.
#
# The VENDOR side is closed (docs/re/_wip_tP9RSHOVERETA_Q12.md W1-W3: the
# original renders "(37 days)" at 0.00 mismatch/char). This script produces
# the matching PORT screenshot: --dbg-res-items N injects N Research Campuses
# (planitem row 8, RES field 3) on the home star so researchRateForDisplay
# (FUN_00046de0) is > 0, which is the ONLY state in which the pane's
# "(N days)" arm (0x47010 else-branch) can draw at all.
#
# The witness line the app prints ("dbg-res-items ... RESSUM= RATE= ...") is
# the INDEPENDENT arithmetic side; the screenshot is the presentation side;
# scripts/tP9RSHOVERETA_readline.py (vendor bigfont DP tiling) reads the line
# off the pixels. Discrimination comes from running TWO different N: the day
# count must differ, so a decode that merely matched "some digits" fails.
#
# Xvfb hygiene (tPF-5 law): export DISPLAY inside, clear stale locks, kill BY
# PID only, never touch :9. Hover-true input is xsend `warp` (tP9-RSHOVERETA).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/q12b}
DISP=${DISP:-:97}
N=${N:-6}
rm -rf "$OUT"; mkdir -p "$OUT/saves"
rm -f /tmp/.X97-lock /tmp/.X11-unix/X97 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
export DISPLAY=$DISP
"$BIN" --ui --resume --seed 5 --mute --saves "$OUT/saves" \
       --dbg-res-items "$N" >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
shot() {
  local g; g=$(./tools/winpos "Ascendancy") || { echo "winpos FAIL $1" >>"$OUT/app.log"; return 1; }
  local X=${g%% *} rest=${g#* }; local Y=${rest%% *} rest2=${rest#* }; local W=${rest2%% *} rest3=${rest2#* }; local H=${rest3%% *}
  [ "$W" = 640 ] && [ "$H" = 480 ] || { echo "shot FAIL $1 geometry $g" >>"$OUT/app.log"; return 1; }
  timeout 15 import -window root -crop "${W}x${H}+${X}+${Y}" +repage "$OUT/$1.png" 2>>"$OUT/app.log"
}
X()    { ./tools/xsend "Ascendancy" click "$@" >>"$OUT/app.log" 2>&1; sleep "${WAIT:-1}"; }
WARP() { ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/app.log" 2>&1; sleep "${WAIT:-0.6}"; }
mark() { echo "== $1 ==" >>"$OUT/app.log"; }

X 320 60                 # neutral first-click (t385b first-click-dropped law)
mark "MAP"
shot 01_map
X 553 223                # rail RESEARCH (windows.txt 474,208..632,238)
mark "RESEARCH OPEN"
sleep 1
shot 02_research_open

# Click a node to QUEUE a project (setStudy law: an Available disk queues on
# click, t268 witness). The sweep parks with WARPS only until the app logs a
# hover word, then clicks that park.
prev=$(grep -c "ui research hover [0-9]" "$OUT/app.log")
hit=""
for y in 240 210 270 180 300 150 330 120 360; do
  for x in 280 240 320 200 360 160 400 120 440; do
    mark "WARP x=$x y=$y"
    WARP "$x" "$y"
    now=$(grep -c "ui research hover [0-9]" "$OUT/app.log")
    if [ "$now" != "$prev" ]; then hit="$x $y"; prev=$now; break 2; fi
  done
done
if [ -n "$hit" ]; then
  mark "HOVER HIT at $hit"
  shot 03_hover
  X $hit
  mark "CLICK queued at $hit"
  sleep 1
  shot 04_queued
  WARP $hit; sleep 1
  shot 05_hover_queued
  WARP 553 400; sleep 1   # park off-field: pane row falls back to queued row
  shot 06_nothover
else
  mark "NO HOVER HIT IN SWEEP"
fi
kill $APP 2>/dev/null; kill $XV 2>/dev/null
echo "--- witness line ---"
grep -n "dbg-res-items" "$OUT/app.log" || echo "NO dbg-res-items LINE"
grep -n "ui research hover\|ui research study\|^== " "$OUT/app.log" | tail -30
echo DONE
