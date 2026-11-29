#!/usr/bin/env bash
# tEVENTS-1: reproduce gate 4c-b (title RESUME + NEXT TURN) against the
# rebuilt binary; proves the watermark-hang fix. Self-cleaning.
set -u
cd "$(dirname "$0")/.."
rm -f /tmp/.X77-lock /tmp/.X11-unix/X77
Xvfb :77 -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=:77 timeout 30 ./rewrite/build/ascendancy --ui --campaign 1 --seed 5 > /tmp/repro_ui.log 2>&1 &
APP=$!
sleep 2
DISPLAY=:77 ./tools/xsend "Ascendancy" 318 335
sleep 1
DISPLAY=:77 ./tools/xsend "Ascendancy" 510 66
# the app self-exits on the turn cap? --campaign 1 caps at 1 played turn.
for i in $(seq 1 20); do kill -0 $APP 2>/dev/null || break; sleep 1; done
kill $APP 2>/dev/null; kill $XV 2>/dev/null
wait 2>/dev/null
grep -E "RESUME|next-turn|ui ok|notice|cause" /tmp/repro_ui.log
