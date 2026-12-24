# tQ11-NEBULA-4-RIG — the two rig legs NEBULA-3 left open (W1 yaw hold+rate,
# W2 BG2-C gate-OFF pair with the corrected write form).

Task: docs/STATE.md NEXT ACTION tQ11-NEBULA-3-RIG (run legs 1+2 of
_wip_tQ11NEBULA2.md "WHAT THE NEXT SESSION MUST DO"). Session script:
scripts/tQ11NEB4_rig.py, run dir work/r1/tQ11NEB4-<ts>/, private Xvfb :94,
MCP port 55994, scratch game dir work/r1/game-wp (RESUME.GAM re-seeded from
the md5-verified Oct-29 backup by launch()), ring base gate 0x1BF4D8.

## STATIC PREP (this iteration, from work/r331_disasm.txt — all file offsets)
- Pump arm VERIFIED verbatim: 0x1b513 `mov bl,[ebp+0x4f2f]`; bit0 set + bit1
  clear -> edx=0xfffffffe (-2) -> 0x1b531 `call 0x1ca00` with eax=ebp=window;
  bits 2|3 are the zoom pair (+10/-10 -> 0x1ce68); tail `test BYTE
  [ebp+0x4f2f],0x5; je 0x1af7c` else `call 0x1d7dc` (repaint). 0x1b56a is the
  ONLY call of 0x1d7dc from the pump arm.
- 0x1ca00 VERIFIED: `fild [esp+4]; fmul DWORD ds:0x9f108; add eax,0x4e46;
  call 0x206a0`. 0x206a0 = `call 0x5324c` on (win+0x4e46) + `call 0x53584` on
  the same base — the two matrix ops (rotate-in-place pair).
  ds:0x9f108 is NOT in the payload FILE image (payload is 0x8cc83 bytes) — it
  is a data-segment constant; the rig dumps it LIVE at a rot-leg stop
  (float read of linear 0x9f108; the dump path is linear==physical).
- Button msg arm 0x1b3cc (msg 0x32=50=SENDMESSAGE of BATROTLEFT): bit0 clear
  -> SET bit0 and CLEAR bit1 (0x1b3ff..0x1b409); bit0 set & bit1 clear ->
  CLEAR bit0 + `call 0x1d7dc` (stop-repaint, 0x1b3f8). So TOGGLES on the
  message, and the message fires per button event — whether press-only or
  press+release is exactly what the W1 clickdn discriminator measures.
- 0x1d7dc has 20 callers (dispatch arms + pump tail); arming a BP at 0x1d7dc
  would fire on ALL window repaints — instead the rig arms the PUMP (0x1b513)
  and the ROTATOR (0x1ca00). 0x1ca00 has exactly ONE caller (0x1b531), so a
  rot-leg fire proves a pump yaw pass happened.
- BG2-C gate word win+0x504a: PREDICATE 0x1a87f `cmp DWORD [eax+0x504a],0;
  je skip` guards kind-4 (nebula) items in the item-cull loop (0x1a876 `cmp
  BYTE [esi],4`) — gate==0 SKIPS kind-4 items. Initialised 0xffffffff at
  0x1ad9b; stored from a settings blob at 0x1ef52; saved back at 0x1f50c.
  This is the draw-gate law the pair must confirm live.

## W1 METHOD (rig)
Entry = the proven NEBULA-2 F4 route (fleet rail 553,184 -> sg_lst 0x32664 row
scan -> direct scroll-word reads at breaks -> click row at 200,y -> first
q11_item 0x1c290 fire = entered). Then arm {pump 0x1b513, rot 0x1ca00,
q11_item}, xsend `clickdn 486 418` (BATROTLEFT press-only; NEBULA-2 F6 used
`click` = press+release and got zero spin samples), then per-fire cold-leg
bank (eip leg id, hold byte win+0x4f2f, mat win+0x4e46 9 floats, focal,
ds:0x9f108 float). `clickup` to release; direct hold read at a break must be
bit0-clear; rot leg must go quiet. Per-fire wall timestamps + yaw deltas from
atan2(m02,m00) give the RATE; the delta/const9f108 pair gives the per-pass
degrees (predicted -2 deg/pass if edx=-2 * ds:0x9f108 deg->rad law holds —
0x9f108 IS expected to hold pi/180 or the degrees scalar; dump decides).

## W2 METHOD (rig, same session, after the spin settles — NO view input
between the two shots)
break -> read gate win+0x504a -> `SM CS:lin D:0` + read-back VERIFY 0 -> RUN
8s -> shot OFF -> break -> write ON through ladder [SM D:-1, SMV d:-1,
SMV d:0xffffffff, SMV b:ff ff ff ff] until read-back == 0xffffffff -> RUN 8s
-> shot ON -> OFF again (reversibility) -> restore ON verified. diff(OFF,ON)
with the camera frozen (no input between shots) is the gate witness; the NEB-2
79770-px pair was confounded by the yaw clicks, NOT evidence.

## STATUS
- RUN 1 (tQ11NEB4-20261223-221519): FAILED AT ENTRY — the scroll loop broke on
  a SINGLE equal read (scroll 2->2) so the row click hit row 5 (state 5), never
  entered. FIX APPLIED: per-step triple-read retry + out-of-range read
  rejection (the NEBULA-2 run itself saw 7->29295->7 garbage) + a visible-
  state-4-row fallback before clicking.
- RUN 2 (tQ11NEB4-20261223-222147): ENTRY SUCCEEDED (scroll 0->10 clean, row
  13 state-4 clicked, q11_item fired) then CRASHED in bank_cold: the Q11
  (NEBULA-1) record dump is 0x18 bytes and the +0x14 triple unpack needs 0x24
  — the exact latent bug tQ11NEB2_session.py:33-37 documents and fixes. FIX:
  Q114 now subclasses Q112 (0x24 dump), duplicate bank_rows/dump_chunked
  removed. The scroll fix is proven by this run (10 clean steps).
## F1 (MEASURED, rig run tQ11NEB4-20261223-222734) — PRESS-ONLY DOES NOT ARM
## THE YAW HOLD; THE MSG FIRES ON A DIFFERENT EDGE.
Entry re-confirmed (scroll 0->10, row 13 state-4 click, q11_item fired, win
0xfdc89c, entry mat0 0.848048 = the yaw-32 matrix again). With the rot leg
(0x1ca00, single caller 0x1b531 — reachable ONLY when hold bit0|bit1 set)
armed, xsend `clickdn 486 418` (ButtonPress ONLY) then 240 s of waiting +
direct hold-byte reads at breaks: win+0x4f2f == 0x00, ZERO rot fires. So the
BATROTLEFT SENDMESSAGE 50 does NOT fire on the ButtonPress edge — hypothesis
(a) from NEBULA-2 F6 in its press form is REFUTED: the vendor button fires on
RELEASE (xsend clickup semantics), and a full `click` = press+release =
EXACTLY ONE msg 50 (set bit0). Run 4 therefore: arm rot leg, send FULL click,
read hold at a break (expect bit0 SET), bank rot fires while held, second
full click toggles off, verify hold clears + rot goes quiet.

## F2 (MEASURED, SAME RUN) — DBG WRITE-FORM LAW: SM/SMV D: LITERALS >= 0x80000000
## AND NEGATIVE LITERALS WRITE ZERO; ONLY THE b: BYTE FORM LANDS.
Gate win+0x504a at 0xfdc89c+0x504a, each write followed by a dump_mem
read-back (run 3 transcript):
  `SM 0160:00FE18E6 D:0`          hdr OK read-back 0x0        (lands)
  `SM 0160:00FE18E6 D:-1`         hdr OK read-back 0x0        (WRONG VALUE)
  `SMV 00FE18E6 d:-1`             hdr OK read-back 0x0        (WRONG VALUE)
  `SMV 00FE18E6 d:0xffffffff`     hdr OK read-back 0x0        (WRONG VALUE)
  `SMV 00FE18E6 b:ff ff ff ff`    hdr OK read-back 0xffffffff (LANDS)
So NEBULA-2 F7's "D:0xffffffff rejected" was right about the SYMPTOM and the
ladder found the working form: THE b: BYTE FORM IS THE ONLY RELIABLE 32-BIT
WRITE OVER MCP; the D:/d: expression parser yields 0 for -1 and 0xffffffff.
Every future D:-1-style write MUST read back and use b: — this is a harness law,
not a game fact. (Hdr OK even when the write lands 0 — hdr is NEVER proof.)

## F3 (MEASURED, SAME RUN) — THE GATE PAIR IS STILL INVALID: THE SYSTEM VIEW
## DOES NOT REPAINT WHILE IDLE, SO A WRITE-ONLY PAIR MEASURES NOTHING.
Sequence run: gate before=0xffffffff -> write 0 (read-back 0x0 OK) -> RUN 8 s
-> shot OFF -> write ON via b: (read-back 0xffffffff OK) -> RUN 8 s -> shot ON
-> OFF again (read-back 0x0) -> shot OFF2 -> restore ON (0xffffffff verified).
RESULT diff(OFF,ON)=0, diff(OFF,OFF2)=0, and diff(quiesce1 shot taken BEFORE
any gate write, OFF)=0 — FOUR BIT-IDENTICAL FRAMES across ~30 s, with the
nebula picture PRESENT IN ALL OF THEM (588 non-black px in the spiral-pixel
region x250..350 y150..240 in every frame; canvas tan-pixel count 922 in all
four vs 20119 in the fleet-list shot 10). The camera was provably at rest
(quiescence diff 0 with NO view input, so this is NOT the NEBULA-2 F7
yaw confound). CONCLUSION: with no repaint trigger between write and shot the
framebuffer never re-rendered, so diff==0 does NOT refute the 0x1a87f
`cmp [eax+0x504a],0 / je skip` kind-4 cull — it shows the cull never RAN.
RUN 4 FIX: keep the q11_item paint leg ARMED across both gate windows and
COUNT fires per window (a paint that ran is proven by leg fires), and force a
repaint before each shot (the tP9SHIPGONE law: paint legs need a real button
press — use a full click on an EMPTY canvas spot, and diff ONLY the canvas
region x<466 so any right-rail selection change cannot confound).

## F4 (harness notes, same run)
- Entry route is now proven TWICE end-to-end (runs 2 and 3): scroll loop with
  per-step triple-reads reached 10/10 clean; row 13 (ship rec 0x27ee37, state
  WORD +0x58==4) click y=415 enters the Crell-system view every time.
- Shot 10 "system_view_entered" is actually STILL THE FLEET LIST (the leg fires
  on the first system-view paint but the grab happens a moment before the
  screen flips; shot 11 shows the tactical view). Name the entry shot AFTER a
  2 s settle next time.
- The rot leg 0x1ca00 arm cost ZERO false fires over 240 s of idle view (the
  single-caller law held empirically: no pump yaw pass without the hold byte).
## F5 (RUN 4 PROTOCOL, applied after F1-F3) — scripts/tQ11NEB4_rig.py v2:
- W1: FULL click (release-edge law) -> rot-leg first fire banks yaw0 + live
  ds:0x9f108 -> BPDEL, free-run 2 s and 10 s warp-pulsed intervals, break and
  read mat win+0x4e46 at each -> dyaw/T1 vs dyaw/T2 resolves the mod-360 wrap
  (rate < 90 deg/s guaranteed by the 2 s/10 s pair); second FULL click stops
  (arm 0x1b3cc bit0-set path), verify hold byte clears + rot leg quiet 12 s.
- W2: per-window PROOF OF PAINT — the q11_item leg armed inside each gate
  window counts per-kind item fires (kind-4 count is the direct cull witness
  at the DRAW arm 0x1c290; the 0x1a87f gate sits in the visibility predicate
  0x1a4f8 called by the frame painter 0x1d893/0x1d8a7/0x1d92f, so gate==0
  should remove kind-4 fires AND their pixels); identical repaint-pulse input
  (click 236,240) in both windows; canvas-only diff (x<466); write ON ONLY via
  `SMV <lin> b:ff ff ff ff` (F2 law), read-back verified every write.
- RUN 4 (tQ11NEB4-20261223-231345) FAILED AT ENTRY: fleet rail opened (diff
  122420) but the sg_lst row-walker never fired in 3 hover-warp attempts
  (runs 2/3 fired on attempt 0 — stochastic hover dependency, unchanged code;
  the NEBULA-2 run-1 note records the same flake). RUN 5 relaunched.
- RUN 5 (tQ11NEB4-20261223-231959) + RUN 6 (tQ11NEB4-20261223-232543) BOTH
  DIED AT THE FIRST BREAK (REQ 2, the settling BREAK 45 s after MCP connect):
  the pty log ends "[ControlClient] mcp command REQ 2 BREAK" then
  "corrupted double-linked list" (glibc heap-abort in the dbg build's BREAK
  path, right after an autosave line). Runs 2/3/4 won the same BREAK on the
  first try — PROBABILISTIC dbg-build crash, not a script change (entry code
  untouched between runs 3 and 5). RUN 7 relaunched; if the crash rate keeps
  climbing, the settle-BREAK timing is the knob to move (45 s lands mid-
  autosave-slot churn; the run-3 winner's BREAK also followed a save line, so
  timing is not obviously causal — treat as flake, relaunch, do not re-arch).
## F6 (MEASURED, run tQ11NEB4-20261223-233211) — W2 BG2-C GATE PAIR IS VALID
## AND THE GATE CULLS THE NEBULA PIXELS: BG2-C CLOSES AS "GATE OFF HIDES
## NEBULAE" (draw-gate confirmed at the pixel level, redraw-rect caveat named).
Same-session pair with VERIFIED writes (OFF `SM CS:lin D:0` read-back 0x0; ON
`SMV lin b:ff ff ff ff` read-back 0xffffffff — the F2 write-form law), the
q11_item paint leg armed inside each window with an identical repaint-pulse
click (236,240), and NO other view input between shots:
  gateoff shot 13: nebula core BLACK;  gateon shot 14: nebula core DRAWN.
  diff(off,on) = 1010 px, bbox x205..264 y162..234 (59x72 — one nebula item's
  72x63 record footprint at its projected position), ALL 1010 px BRIGHTER in
  the ON shot (0 px brighter in OFF — the gate never ADDS pixels).
  Nebula-region nonblack px: off 612 -> on 983.
CAVEAT (honest, and itself a new law): the diff covers only the click's
DIRTY RECTANGLE — nebula pixels outside x 205..264 / y 162..234 kept stale ON
pixels in the OFF shot (the left wedge of the spiral is identical in both),
i.e. the vendor repaints the clicked item's rectangle, not the whole canvas.
The per-item FIRE-COUNT witness was weak this window (1 fire per window, kind
0 only — the click pulse repaints the clicked item's rect, not all 30 items),
so the PIXEL witness carries the verdict, and it is unambiguous: gate==0
removes nebula pixels where they are redrawn, exactly the static predicate
0x1a87f (`cmp BYTE [esi],4 / cmp DWORD [eax+0x504a],0 / je skip` inside the
visibility predicate 0x1a4f8, called by the frame painter 0x1d893/0x1d8a7/
0x1d92f). RESTORED to 0xffffffff and verified at teardown.
BG2-C VERDICT: the draw gate is REAL and its OFF state hides nebulae; the
saved default 0xffffffff (786/786 saves) means the vendor draws them, so the
port's unconditional draw MATCHES the shipped default; the seam's question
("what does OFF look like") is ANSWERED: nebula pixels absent at repaint.
No port change needed (the port exposes no such display option).

## F7 (MEASURED, runs 3+7) — W1 YAW HOLD: SYNTHETIC CLICKS AT THE
## BATROTLEFT RECT NEVER SET win+0x4f2f — THE TRIGGER IS NOT A RAW BUTTON
## CLICK AT THOSE COORDINATES. HONEST NEGATIVE, ROW STAYS OPEN.
Run 3: xsend `clickdn` (press-only) at (486,418) -> hold byte 0x00, rot leg
(0x1ca00, single caller 0x1b531, reachable ONLY with hold bit0|bit1) fired
ZERO times in 240 s. Run 7: xsend `click` (press+release) at (486,418) ->
hold byte STILL 0x00 ("HOLD during spin = 0"), rot leg ZERO fires in 60 s,
stop-click loop confirm hold stays 0. So BOTH edges fail to arm the hold byte
independently of the pump — the refuted hypothesis is "the msg-50 arm fires
on the press edge" AND "on the release edge" for a synthetic click at the
windows.txt BATROTLEFT rect (X0 479 Y0 403 X1 493 Y1 433). Canvas clicks at
(236,240) DO repaint (the W2 windows prove input reaches the window), so
xsend works; the rotate button's SENDMESSAGE 50 does not follow from a raw
click at its recorded rect. Candidates for the next session (STATIC first,
cheap): the handler prologue at 0x1b3ab gates on [ebp+0x39] != -1 (a help-mode
check that swallows the message into a 0x2a428 call with ebx=0x2e5 =
HELPINDEX batspin — the rect may be owned by a BUTTON WINDOW whose state
"1 16" must match the parent state before the send fires), and the NEBULA-1
F1 record says STATE 1 16 for BATROTLEFT. Read the window-manager button
hit-test/dispatch (who converts a mouse release into SENDMESSAGE 50 and under
what state test) BEFORE another rig attempt. YAW RATE stays UNMEASURED; the
entry-matrix witness re-confirmed yaw 32.00 deg exactly (mat0 0.848048, run
7 enter stop, third independent sighting).

## F8 (HARNESS, this iteration)
- dbg-build BREAK CRASH: runs 5 and 6 both aborted at the FIRST settle BREAK
  with glibc "corrupted double-linked list" in the pty log (runs 2,3,4,7 won
  the same BREAK). Probabilistic dbg-build fault; relaunch is the mitigation,
  do not re-arch the settle timing.
- diff_px (r293_move_session) indexes a FIXED 640x480 grid — cropping before
  diff_px raises IndexError (run 7 crashed post-measurement, after all data
  was banked; the offline numpy re-diff stands). Diff crops manually or diff
  full frames.
- Entry route works but is STOCHASTIC: the sg_lst row-walker hover re-fire
  missed 3/3 attempts in run 4 (fleet rail opened, walker silent) while runs
  2/3/7 fired on attempt 0. Relaunch is the mitigation.
