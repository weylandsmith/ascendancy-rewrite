#!/usr/bin/env bash
# S5 isolation probe: does the app survive the fleet-row click, or did the
# X server / xsend die? App-alive check after EVERY click.
set -u
cd /home/hrethric/projects/ascendancy
OUT=/tmp/tp10sc2
rm -rf "$OUT"; mkdir -p "$OUT/saves"
cp work/r1/evidence/tp10shipcmd_repro_03.sav "$OUT/saves/03.sav"
pkill -x ascendancy 2>/dev/null || true
rm -f /tmp/.X96-lock /tmp/.X11-unix/X96
Xvfb :96 -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 2
DISPLAY=:96 SDL_AUDIODRIVER=dummy timeout 150 ./rewrite/build/ascendancy --ui --data "$PWD" --saves "$OUT/saves" --seed 5 --no-audio >"$OUT/a.log" 2>&1 &
APP=$!
sleep 7
X() { DISPLAY=:96 ./tools/xsend "Ascendancy" click "$@" >>"$OUT/x.log" 2>&1; echo "  xsend rc=$? at $*"; sleep 1.2;
      kill -0 $APP 2>/dev/null || echo "  >>> APP DIED after click $*"; }
shot() { DISPLAY=:96 import -window root "$OUT/$1.png" 2>>"$OUT/x.log"; echo "  shot $1 rc=$?"; }
X 318 375
X 318 61
grep -c "load restore" "$OUT/a.log"
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/a.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
X "${HS%,*}" "${HS#*,}"
shot 02-sysview
X 236 239
shot 03-shipclick
grep -oE "ui system select ship [0-9]+" "$OUT/a.log" | tail -1
X 553 200
shot 05-rowclick
grep -oE "ui sysview row [0-9]+ select (ship|planet)" "$OUT/a.log" | tail -1
echo "--- log tail ---"; tail -8 "$OUT/a.log"
kill $APP $XV 2>/dev/null
