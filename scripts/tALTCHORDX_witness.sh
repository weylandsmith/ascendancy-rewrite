#!/usr/bin/env bash
# tALTCHORD-X runtime witness — Alt-X on the CAMPAIGN RAIL ENDS THE PROCESS,
# and Escape does NOT (it ejects to the title with the campaign alive).
#
# The vendor law this proves (docs/re/_wip_tALTCHORDX.md F1-F5, every link
# measured from SAVE runtime bytes):
#   TRIGGER   Gate B 0x54939 (ALT held) is upstream of the whole chord tree, so
#             the chord is live on EVERY screen; dispatcher fn 0x54d18 -> the
#             second-level dispatcher 0x54f7b `cmp ax,0x2d / je 0x214217`.
#   RESOLVER  arm 0x54dc7 clears the pump loop guard [0x24860c]; the guard at
#             0x217d5 then FALLS THROUGH to the exit tail: ascend.cfg save
#             (0x59810@0x217e3) -> resume.gam write (0x53fe8@0x217ef) -> file
#             close (0x20778@0x217fb) -> ret.
#   TERMINUS  caller 0x7b817 -> 0x780ba -> table DS+0x9724/+0x9728 -> tail-jump
#             0x785d8 -> `mov ah,0x4c / int 0x21` at 0x785eb — the ONLY DOS
#             terminate in the code span (census: 74 int-21 sites, 1 with a 0x4C
#             loader). So the vendor's Alt-X QUITS; Escape (arm 0x54e96, pop
#             only, no exit syscall) EJECTS. That distinction is what this
#             script asserts on the port.
#
# ASSERTS
#  A1 Alt-X on the campaign map makes the PROCESS EXIT (the vendor's
#     int 21/AH=4C equivalent: the port returns from main()).
#  A2 it names its cause: the tPF-1d line reads cause=alt-x-quit.
#  A3 it does NOT eject: no "ui to title" line, and no
#     "main: campaign -> title" re-entry line (that pair is Escape's).
#  A4 ascend.cfg IS written on this exit path (tALTCHORD-M F1: the vendor
#     writes it on the exit tail, never on the keypress).
#  A5 the CONTROL: Escape at the bare map still ejects to the title and the
#     process SURVIVES — the two exits are observably different.
#
# Exit 0 = all asserts held. Usage: scripts/tALTCHORDX_witness.sh
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
X=:89
L=/tmp/taltchordx_witness
LOGX=/tmp/taltchordx_x.log
LOGE=/tmp/taltchordx_e.log
rm -rf "$L" && mkdir -p "$L"
rm -f /tmp/.X89-lock /tmp/.X11-unix/X89
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
fail() { echo "FAIL: $1"; tail -25 "$2" 2>/dev/null; kill $APP $XV 2>/dev/null; wait 2>/dev/null; exit 1; }
cleanup() { kill $XV 2>/dev/null; wait 2>/dev/null; }

# ---- A1..A4: Alt-X quits the process -------------------------------------
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >"$LOGX" 2>&1 &
APP=$!
sleep 6
# Enter the campaign via the title's RESUME row (same click tP10LOAD_witness
# uses), so Alt-X is pressed ON THE CAMPAIGN RAIL, not on the title screen.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume" "$LOGX"
sleep 2
grep -q "ui title click RESUME -> campaign" "$LOGX" || fail "RESUME never routed" "$LOGX"
# The chord itself (tools/xsend keyalt x, the same channel tALTCHORD-M used).
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt x || fail "xsend keyalt x" "$LOGX"
# The process must EXIT on its own within the timeout.
wait $APP; RC=$?
APP=""
[ "$RC" -ne 124 ] || fail "Alt-X did NOT exit the process (timeout kill)" "$LOGX"
grep -q "ui quit cause=alt-x-quit" "$LOGX" || fail "A2 cause not alt-x-quit" "$LOGX"
grep -q "ui to title" "$LOGX" && fail "A3 Alt-X EJECTED instead of exiting" "$LOGX"
grep -q "main: campaign -> title" "$LOGX" && fail "A3 re-entered the title loop" "$LOGX"
[ -s "$L/ascend.cfg" ] || fail "A4 ascend.cfg not written on the Alt-X exit" "$LOGX"
echo "A1 ok: Alt-X exited the process (rc=$RC)"
echo "A2 ok: cause line = alt-x-quit"
echo "A3 ok: no eject leg taken (no 'ui to title', no title re-entry)"
echo "A4 ok: ascend.cfg written on exit ($(wc -c <"$L/ascend.cfg") bytes)"

# ---- A5: the control — Escape still ejects and the process survives ------
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >"$LOGE" 2>&1 &
APP=$!
sleep 6
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume (E)" "$LOGE"
sleep 2
grep -q "ui title click RESUME -> campaign" "$LOGE" || fail "RESUME never routed (E)" "$LOGE"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" key Escape || fail "xsend Escape" "$LOGE"
sleep 2
kill -0 $APP 2>/dev/null || fail "A5 Escape killed the process (should eject)" "$LOGE"
grep -q "ui to title" "$LOGE" || fail "A5 Escape did not eject to title" "$LOGE"
# Now Alt-X from the TITLE (the other side of Gate B) also exits: boot.cpp
# 'letter == x' -> BootState::Quit, the same vendor chord.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt x || fail "xsend keyalt x (title)" "$LOGE"
wait $APP; RC2=$?
APP=""
[ "$RC2" -ne 124 ] || fail "A5 Alt-X on the TITLE did not exit" "$LOGE"
echo "A5 ok: Escape ejects (process alive), Alt-X exits from both sides of Gate B"
cleanup
echo "TALTCHORDX_WITNESS_OK"
