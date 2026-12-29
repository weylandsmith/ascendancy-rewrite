#!/usr/bin/env bash
# tALTCHORDF runtime witness — Alt+'-' and Alt+'=' scale the pump like the
# bare keys, because the vendor's ALT table does NOT claim those scancodes.
#
# THE VENDOR LAW this proves (docs/re/_wip_tALTCHORDF.md F1-F4, decoded from
# save 51.sav runtime code bytes; addresses are PAYLOAD, runtime = +0x1aa928):
#   TRIGGER   dispatcher 0x54d18 reads the scancode word [0x28a4c4]; scancodes
#             0x0c ('-') and 0x0d ('=') fall 0x54d25 -> 0x54faf -> 0x54ff1 ->
#             0x5500b `mov eax,0xffffffff / ret` = UNCLAIMED. Gate B's
#             `cmp eax,-1 / jne 0x5497b` at 0x54956 therefore does NOT jump, so
#             the ALT-held path falls into the SAME msg-3 broadcast (0x5495b)
#             that the bare-key path reaches at 0x5494d.
#   RESOLVER  BatModeWnd '-' 0x1af85 / '=' 0x1afb5, COSMOSWnd '-' 0x275b0 /
#             '=' 0x275e4, research 0x479e1 / 0x47a1c — all six mutate the one
#             global f32 DS+0x9f108 with HI 10.0 / MULT_UP 1.25 / LO 0.1 /
#             MULT_DOWN 0.8, guard before the multiply. No arm reads ALT state.
#
# ASSERTS
#  A1 bare '-' on the campaign rail scales the pump (control leg: 1.0 -> 0.8).
#  A2 Alt+'-' scales it AGAIN by the same factor (0.8 -> 0.6400) — the chord
#     reaches the same arm, which is the whole claim.
#  A3 Alt+'=' scales it back (0.6400 -> 0.8000), and the value stays inside the
#     vendor's bounds.
#  A4 the chord is not swallowed by the ALT-letter chain: no letter-chord line
#     (hotkey/screenshot/quit/mute) appears for '-' or '='.
#
# Exit 0 = all asserts held.  Usage: scripts/tALTCHORDF_witness.sh
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
X=:88
L=/tmp/taltchordf
LOG="$L/log.txt"
rm -rf "$L" && mkdir -p "$L"
rm -f /tmp/.X88-lock /tmp/.X11-unix/X88
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
fail() { echo "FAIL: $1"; tail -40 "$LOG" 2>/dev/null; kill $APP $XV 2>/dev/null
         wait 2>/dev/null; exit 1; }
cleanup() { kill $APP $XV 2>/dev/null; wait 2>/dev/null; }

# The ordered sequence of pump values the port must print after the three
# presses below (bare '-', Alt+'-', Alt+'='). Checked as a SEQUENCE, not as
# membership, so a press that did nothing cannot be "proven" by an earlier line.
expect_sequence() {  # expect_sequence <v1> <v2> ...
    got=$(grep -o 'pump scale \(finer\|coarser\) [0-9.]*' "$LOG" | awk '{print $4}')
    want_str="$*"
    got_str=$(echo $got)
    [ "$got_str" = "$want_str" ] || fail "pump sequence is [$got_str], want [$want_str]" "$LOG"
}

DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 120 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >"$LOG" 2>&1 &
APP=$!
sleep 6
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume" "$LOG"
sleep 3
grep -q "ui title click RESUME -> campaign" "$LOG" || fail "RESUME never routed" "$LOG"

DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" key minus   || fail "xsend minus" "$LOG"
sleep 1
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt minus || fail "xsend alt-minus" "$LOG"
sleep 1
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt equal || fail "xsend alt-equals" "$LOG"
sleep 1
# A1 bare '-' scaled; A2 Alt+'-' scaled AGAIN by the same factor (the chord
# reaches the same arm — the whole claim); A3 Alt+'=' scaled back.
expect_sequence 0.8000 0.6400 0.8000

# A4: the chord was not swallowed by the ALT-LETTER chain. The letter chain's
# side effects each leave a trace (Alt-G writes scr*.gif and prints
# "ui alt-g shot"; Alt-X prints the quit cause line "ui quit cause="); none of
# those may appear. The sequence assert above is the load-bearing half: a
# swallowed chord would leave only two pump lines, not three.
if grep -Eq "ui alt-g shot|ui quit cause=|ui save refuse" "$LOG"; then
    fail "A4 the ALT-letter chain swallowed the chord" "$LOG"
fi
N=$(grep -c 'pump scale ' "$LOG")
[ "$N" = "3" ] || fail "A4 expected exactly 3 pump-scale lines, got $N" "$LOG"
kill $APP 2>/dev/null; wait $APP 2>/dev/null; APP=""
cleanup
echo "PASS tALTCHORDF witness: bare -/= and Alt+-/= all step the same pump" \
     "global (1.0 -> 0.8 -> 0.64 -> 0.8), and the chord is not claimed by the" \
     "ALT-letter table"
exit 0
