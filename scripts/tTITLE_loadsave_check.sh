#!/usr/bin/env bash
# tTITLE dev check (NOT a gate stage): exercises the exact 4c-c sequence the
# gate now pins — LOAD opens with the named-seam backdrop line, Esc cancels,
# SAVE routes + opens state-2 window, a slot pick is REFUSED with the reason,
# Esc back, RESUME + NEXT TURN still reach the campaign.
set -u
cd "$(dirname "$0")/.."
rm -rf /tmp/gate_saves_t387 && mkdir -p /tmp/gate_saves_t387
printf '\x2a\x04\x00\x00' > /tmp/gate_saves_t387/01.sav   # day 1066
rm -f /tmp/.X80-lock /tmp/.X11-unix/X80
Xvfb :80 -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
if [ ! -e /tmp/.X11-unix/X80 ]; then echo "XVFB FAILED"; exit 2; fi
DISPLAY=:80 timeout 60 ./rewrite/build/ascendancy --ui --campaign 1 --seed 5 \
  --saves /tmp/gate_saves_t387 >/tmp/gate_ui_load.log 2>&1 &
APP=$!
sleep 2
DISPLAY=:80 ./tools/xsend "Ascendancy" 318 375; sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" key Escape; sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" 318 415; sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" 318 61;  sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" key Escape; sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" 318 335; sleep 1
DISPLAY=:80 ./tools/xsend "Ascendancy" 510 66;  sleep 2
wait $APP; RC=$?
kill $XV 2>/dev/null
echo "APP_RC=$RC"
grep -n "ui title click\|ui load \|ui save \|ui ok" /tmp/gate_ui_load.log
