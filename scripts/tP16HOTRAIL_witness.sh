#!/usr/bin/env bash
# tP16-HOTFACE-RAIL PORT WITNESS (task tP16-HOTFACE-RAIL, 2026-12-28).
# Proves the PORT's rail-button hover face against the vendor law measured in
# docs/re/_wip_tP16HOTRAIL.md F6/F9 (live vendor session): moving the pointer
# onto a map rail row swaps its WHOLE-RECT fill pal242 navy (12,32,48) ->
# pal150 teal (16,69,77) with NO click; moving off restores navy; one row max;
# Intelligence has no hover face on the map.
# Steps mirror the VENDOR protocol (scripts/tP16HOTRAIL_live.py): park ->
# FLEET -> STATUS -> park -> RESEARCH -> SPECIALAB -> RACES -> INTEL -> park.
# WARP ONLY (no clicks — a click would switch screens). Headless Xvfb, scratch
# saves; NEVER mounts game/.
set -u
cd /home/hrethric/projects/ascendancy
OUT=${OUT:-/tmp/p16hotrail}
DISP=${DISP:-:98}
DL=${DISP#:}
rm -f "/tmp/.X${DL}-lock" "/tmp/.X11-unix/X${DL}" 2>/dev/null
mkdir -p "$OUT/saves"
[ -f "$OUT/saves/03.sav" ] || cp work/r1/evidence/tp10shipcmd_repro_03.sav \
    "$OUT/saves/03.sav" 2>/dev/null || true
pkill -x ascendancy 2>/dev/null; sleep 1
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!; sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 150 ./rewrite/build/ascendancy \
  --ui --data "$PWD" --saves "$OUT/saves" --no-audio >"$OUT/app.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL app died"; tail -5 "$OUT/app.log"; kill $XV; exit 2; }
X()    { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${W:-1.2}"; }
WARP() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/xsend.log" 2>&1; sleep 0.5; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }

X 318 375                       # title LOAD button
X 318 61;  sleep 2              # slot row 1 -> restore -> campaign map
WARP 240 240; sleep 0.6; shot 01-off
WARP 553 184;  sleep 0.6; shot 02-hover-fleet       # FLEET    474,169-632,199
WARP 553 145;  sleep 0.6; shot 03-hover-status      # STATUS   474,130-632,160
WARP 240 240;  sleep 0.6; shot 04-off-again
WARP 553 223;  sleep 0.6; shot 05-hover-research    # RESEARCH 474,208-632,238
WARP 553 262;  sleep 0.6; shot 06-hover-specialab   # SPECIAL  474,247-632,277
WARP 553 295;  sleep 0.6; shot 07-hover-races       # RACES    474,286-632,316
WARP 553 325;  sleep 0.6; shot 08-hover-intel       # INTEL row: NO face expected
WARP 240 240;  sleep 0.6; shot 09-off-final
kill $APP $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
/home/hrethric/tools/revenv/bin/python scripts/tP16HOTRAIL_census.py "$OUT"
echo "CENSUS_EXIT=$?"
