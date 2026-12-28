#!/usr/bin/env bash
# tP17-HOTFACE-INTEL PORT WITNESS (task tP17-HOTFACE-INTEL, 2026-12-28).
# Proves the PORT's Intelligence-row hover face on the SPECIES MENU against
# the vendor law measured in docs/re/_wip_tP17INTEL.md F2 (live vendor session
# via RFB->XTEST: cold navy n=4756 -> hover teal t=4691 over rect
# 474,303-632,333; leave clears; vision-verified).
#
# Protocol mirrors the vendor run: map -> click RACES (553,295, the RACES-only
# band, never the overlap) -> park (cold baseline on screen 7) -> warp onto the
# Intel-exclusive band y317-333 at (553,325) and (500,320) -> park (clear) ->
# Escape back to the map. Headless Xvfb, scratch saves; NEVER mounts game/.
set -u
cd /home/hrethric/projects/ascendancy
OUT=${OUT:-/tmp/p17intel}
DISP=${DISP:-:97}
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
shot 00-map
X 553 295; sleep 1.0            # RACES rail -> species menu (screen 7)
shot 01-scr7-open
WARP 240 240; sleep 0.6; shot 02-scr7-cold          # parked: Intel rect cold
WARP 553 325; sleep 0.6; shot 03-scr7-hover-a       # Intel-exclusive band
WARP 500 320; sleep 0.6; shot 04-scr7-hover-b       # second point, same band
WARP 240 240; sleep 0.6; shot 05-scr7-leave         # leave clears
# Escape ONLY back to the map (t252 law: Escape returns to the opener). Never
# click inside the species menu — a stray click could hit a diplomacy row.
DISPLAY=$DISP ./tools/xsend "Ascendancy" key Escape >>"$OUT/xsend.log" 2>&1; sleep 0.8
shot 06-map-back
kill $APP $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
/home/hrethric/tools/revenv/bin/python scripts/tP17INTEL_pcensus.py "$OUT"
echo "CENSUS_EXIT=$?"
