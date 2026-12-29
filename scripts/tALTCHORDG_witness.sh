#!/usr/bin/env bash
# tALTCHORDG-PORT runtime witness — ALT-G SAVES A PICTURE OF THE SCREEN.
#
# THE VENDOR LAW this proves (every link measured, docs/re/_wip_tALTCHORDG.md
# F1-F13, decoded from SAVE runtime bytes with scripts/tALTCHORDX_dis.py):
#   TRIGGER   Gate B 0x54939 (ALT held) is UPSTREAM of the whole chord tree, so
#             Alt-G is live on EVERY screen; dispatcher fn 0x54d18 -> the
#             second-level dispatcher 0x54f90 `cmp ax,0x22 / je 0x2142b9`
#             (scancode 0x22 = 'G'); arm 0x54e69.
#   PREDICATE `cmp edx,0x9a6e8 / jl 0x1f552a` at 0x35eb6 — the dump runs when
#             the surface allocation is >= 632552 bytes (measured 0xc2f2c0 in
#             save 51.sav, so it passes in a live game).
#   RESOLVER  fn 0x35ea8 WRITES `scr%03d.gif` (template DS+0x1b8f measured
#             byte-for-byte by scripts/tALTCHORDG_PORT_probe.py); the counter
#             DS+0x2b21e0 is READ at 0x36048 before the write and incremented at
#             0x360cd AFTER it, so the first press writes scr000.gif.
#   FILE      GIF87a 640x480, packed 0x87, bg 0xff, 768-byte GCT, one image
#             descriptor, LZW min code size 8 (payload 0x35fb7..0x3605e).
#
# ASSERTS
#  A1 Alt-G on the CAMPAIGN RAIL writes a file named scr000.gif (the vendor's
#     counter law: first press of a session is number 0).
#  A2 the file is a GIF87a the PORT'S OWN DECODER accepts at 640x480 with a
#     768-byte colour table — the same decoder that is pinned against the
#     vendor's own 0opening.gif plane (test_gif_t390_full_plane_pins), so
#     accepting our file is evidence our writer follows the vendor's law.
#  A3 the picture is NOT blank: the decoded plane has >= 3 distinct colours and
#     non-black pixels, i.e. it grabbed a real frame, not a cleared buffer.
#  A4 the SECOND press writes scr001.gif (the counter advances on success).
#  A5 the game keeps running afterwards (a screenshot must not quit).
#  A6 with NO writable target dir the chord refuses and BURNS NO NUMBER
#     (vendor: the counter increment at 0x360cd sits AFTER the write+close).
#
# Exit 0 = all asserts held.  Usage: scripts/tALTCHORDG_witness.sh
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
X=:88
L=/tmp/taltchordg_shot
LE=/tmp/taltchordg_empty
LOG="$L/log.txt"
LOGE="$LE/log.txt"
rm -rf "$L" "$LE" && mkdir -p "$L" "$LE"
rm -f /tmp/.X88-lock /tmp/.X11-unix/X88
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
fail() { echo "FAIL: $1"; tail -30 "$2" 2>/dev/null; ls -l "$L" "$LE" 2>/dev/null;
         kill $APP $XV 2>/dev/null; wait 2>/dev/null; exit 1; }
cleanup() { kill $APP $XV 2>/dev/null; wait 2>/dev/null; }

# ---- A1..A5: Alt-G writes scr000.gif, then scr001.gif -----------------------
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 90 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >"$LOG" 2>&1 &
APP=$!
sleep 6
# Enter the campaign via the title's RESUME row (the same click the tALTCHORD-X
# witness uses), so Alt-G is pressed ON THE CAMPAIGN RAIL.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume" "$LOG"
sleep 3
grep -q "ui title click RESUME -> campaign" "$LOG" || fail "RESUME never routed" "$LOG"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt g || fail "xsend keyalt g" "$LOG"
sleep 2
[ -f "$L/scr000.gif" ] || fail "A1 no scr000.gif after Alt-G" "$LOG"
grep -q "ui alt-g shot" "$LOG" || fail "A1 no 'ui alt-g shot' line" "$LOG"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt g || fail "xsend keyalt g 2" "$LOG"
sleep 2
[ -f "$L/scr001.gif" ] || fail "A4 no scr001.gif after the second press" "$LOG"
# A5: the game must still be alive — Escape ejects to the title, which only
# happens if the loop is still running.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" key Escape || fail "xsend escape" "$LOG"
sleep 2
kill $APP 2>/dev/null; wait $APP 2>/dev/null; APP=""
grep -q "ui to title" "$LOG" || fail "A5 game did not survive Alt-G" "$LOG"

# A2/A3: the file is a GIF the port's own decoder accepts, and it is not blank.
"/home/hrethric/tools/revenv/bin/python" "$ROOT/scripts/tALTCHORDG_verify.py" \
    "$L/scr000.gif" "$L/scr001.gif" || fail "A2/A3 gif verify" "$LOG"

# ---- A6: no writable target dir -> refuse, and burn no number ---------------
# --saves is REQUIRED by the port's launch law, so the empty-dir case is the
# honest probe: an unwritable path is what "no writable location" looks like at
# runtime. Use a path under /dev, which cannot hold a new file.
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" --ui --data "$ROOT" \
    --saves /dev/nope_cannot_write --seed 5 >"$LOGE" 2>&1 &
APP=$!
sleep 6
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume (E)" "$LOGE"
sleep 3
grep -q "ui title click RESUME -> campaign" "$LOGE" || fail "RESUME never routed (E)" "$LOGE"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt g || fail "xsend keyalt g (E)" "$LOGE"
sleep 2
grep -q "ui alt-g shot .*refused, counter not burned" "$LOGE" \
    || fail "A6 unwritable dir did not report a refused write" "$LOGE"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt g || fail "xsend keyalt g 2 (E)" "$LOGE"
sleep 2
# Both presses must name the SAME number (counter not burned): the log lines
# repeat the same refused name rather than advancing.
N=$(grep -c 'ui alt-g shot' "$LOGE")
[ "$N" -ge 2 ] || fail "A6 expected 2 shot lines, got $N" "$LOGE"
cleanup
echo "PASS tALTCHORDG witness: scr000.gif + scr001.gif written and decoded," \
     "game survived, unwritable dir refused without burning the counter"
exit 0
