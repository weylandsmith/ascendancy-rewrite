#!/usr/bin/env bash
# t631-RSART witness: the research RIGHT PANE must show ART (restree disc +
# resring + allows-item art), not just text. Flow: new campaign -> rail
# RESEARCH -> click an AVAILABLE node (queues a project -> header+days+art)
# -> screenshot. The app prints "ui screen ... -> 3" style lines; we shoot
# after the research click and measure non-black pane pixels afterwards
# (scripts/t631RSART_witness2.py has the measurement code; this script only
# produces the screenshot).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/rsart_shots}
DISP=${DISP:-:97}
rm -rf "$OUT"; mkdir -p "$OUT" /tmp/rsart_saves
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP "$BIN" --ui --campaign 1 --seed 5 --saves /tmp/rsart_saves >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
X 318 245            # NEW CAMPAIGN (title)
sleep 2
X 553 223            # rail RESEARCH
sleep 1
shot research_open
# click a likely-available node: the tree centre-left area; the app logs
# "ui research hover N" on hover moves and setStudy on click.
X 200 240
sleep 1
shot research_click
kill $APP 2>/dev/null; kill $XV 2>/dev/null
echo DONE
