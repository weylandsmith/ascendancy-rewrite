# tQ11-NEBULA-2 — entering the system view on the dbg rig; D44 planet-record
# field position; BG2-C gate-OFF; the live yaw witness

Task: docs/STATE.md NEXT ACTION tQ11-NEBULA-2. Predecessor:
docs/re/_wip_tQ11NEBULA1.md (F1-F5 static map + the four dead entry routes).
All addresses are payload file offsets; runtime linear = P0 + off, P0 = B-0x88
(pointer law OQ-011 CLOSED). Window object = BatModeWnd.

## F1 (MEASURED, offline, no rig) — THE TWO kind-3 RECORDS AND THEIR TRIPLES.

Source: the ALREADY-BANKED tP9SHIPGONE W3 paint dump
(work/r1/tP9SHIPGONE-20261222-145312/MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN
= the live item array, stride 0x35, count win+0x1d32=30) re-decoded by
scripts/tQ11NEB2_records.py against the same scenario's autosave
(work/r1/playcap/save, B=0x1bf4d8 P0=0x1bf450, turn 1086).

Item-array census at that instant (30 items): kinds {6:1, 0xff:1, 0:1, 1:3,
3:2, 2:13, 4:9} — the 9 kind-4 nebula record pointers are the consecutive
0x28548d+0xd*i run (BG2-B producer law, live-confirmed in NEBULA-1).

THE TWO kind-3 (planet) ITEMS:
  item i=6  rec=0x258195  flags33=0x1  idx31=0xf1  projected (x,y)=(376,94) depth 7731.97
  item i=7  rec=0x2589f6  flags33=0x0  idx31=0x00  projected (x,y)=(65,326)  depth 8219.71
(the projected pair are the WORDS at item+0x29 / item+0x2b — the earlier
dword reads at +0x27/+0x29 in NEBULA-1's table were overlapping reads; the
star item kind 0 reads x=232 y=229 = the pinhole centre words win+0x4f22 /
+0x4f20 exactly, which is what confirms the WORD layout.)

FLAG LAW APPLIED (F4 of NEBULA-1, disasm 0x1c37a `and al,0x10`): NEITHER
kind-3 item has bit 0x10 set, so BOTH take the bit-CLEAR arm 0x1c63c, whose
position source is [record+0x14/+0x18/+0x1c] — NOT the win+0x4f80 table.
The win+0x4f80 table is all-zero rows 0..16 in the same live window dump
(re-confirmed this iteration over the reassembled 20560-byte window blob), so
the table arm was not in play for any of the 30 items. THE TABLE IS NOT THE
FIELD-POSITION SOURCE FOR PLANET ITEMS IN A LIVE PAINT.

THE RECORD TRIPLES (save-side, pointer law applied; both records read clean):
  rec 0x258195: +0x00 855c2500 455d2500 | +0x08 (-1406.86, 1550.86, -223.41)
                                 | +0x14 (+1406.86, -1550.86, +223.41)
  rec 0x2589f6: +0x00 45602500 855c2500 | +0x08 (-1200.02, 1557.35, -1326.79)
                                 | +0x14 (+1200.02, -1557.35, +1326.79)
i.e. each record carries a TRIPLE AND ITS EXACT NEGATION at +0x08 / +0x14 —
the same mirrored-pair shape the star-lane records show (tSYS2LANES: "cached
endpoint floats at +8/+0x14 are EXACT NEGATIONS in a +-1845 space"). Magnitudes
2098.4 and 2099.6 — the same order as the lane space, NOT the intra-system
scale (the nebula ring radius is 1000.0 world units and the viewed star
Atropos sits at (155.0, 18.1, -411.4) = magnitude 440).
The first 8 bytes of each record are POINTERS (0x255c85 = the viewed star
record, and 0x255d45 / 0x256045 = sibling records 0x8c apart), so the record
head is pointer-pair then the mirrored triple pair.

## F2 (MEASURED, offline) — HONEST NEGATIVE: THE +0x14 TRIPLE DOES NOT REPRODUCE
## THE PAINTER'S OWN PROJECTED OUTPUT.

Fit attempted against the same-instant projected outputs (F1). Model tried:
v = (record triple - star xyz) [the 0x1c43d star-subtract contrast], rotated by
the LIVE matrix win+0x4e46 = (1,0,0 | 0,.948683,-.316228 | 0,.316228,.948683)
via the 0x530b4 row-major law, then the pinhole 0x53374 out = f*x/z with
f = win+0x4e6e = 726.2952270507812 and centre (232,229); all sign combinations
of the triple, with/without the star subtract, and depth = zr / -zr / D+-zr
(D = the star's own depth 7453.49, which pins D = 7838.04 for the star):
  BEST residual 157 px (item i=6) / 485 px (item i=7) — NO combination lands
  within a pixel. Solving the pinhole INVERTED for the rotated vector the
  outputs imply (xr = dx*depth/f) gives (1532.9, -1437.2) for i=6 and
  (-1901.6, 1097.9) for i=7, while the records rotated give (1251.9,-1689.2)
  and (1045.0,-2044.3) — the SIGNS OF THE TWO ITEMS DISAGREE UNDER EVERY
  SINGLE CONVENTION, so no scale factor or constant offset can rescue it.
CONCLUSION (strict-close standard): the record's +0x08/+0x14 mirrored pair is
NOT the field position the painter consumes, or the non-nebula arm consumes a
TRANSFORMED copy of it that the +0x14 read alone cannot see. D44 STAYS OPEN.
The same-instant live witness (leg q11_item dumping the record, the projected
outputs, AND the camera block at one stop) is the route that can settle it,
because it removes the two-instant assumption. The rig leg therefore dumps
0x24 bytes of record (the NEBULA-1 leg dumped 0x18 and its +0x14 triple read
would have RAISED struct.error — a latent bug in tQ11NEB_session.bank_cold,
fixed in scripts/tQ11NEB2_session.py by widening the record dump).

## F3 (MEASURED, static, THIS iteration) — THE YAW TRIGGER IS THE ON-SCREEN
## ROTATE BUTTON PAIR, NOT A KEY. (The assignment's "an F7 yaw" wording came
## from the F7 FINDING LABEL in _wip_tSYSVIEWBANK1, not a keypress.)

TRIGGER (extracted/ascend00/windows.txt, verbatim records):
  NAME BATROTLEFT  PARENT BatModeWnd  STATE 1 16  X0 479 Y0 403 X1 493 Y1 433
                   SENDMESSAGE 50  SENDPARAM1 999  HELPINDEX batspin
  NAME BATROTRIGHT PARENT BatModeWnd  STATE 1 16  X0 494 Y0 403 X1 509 Y1 433
                   SENDMESSAGE 51  SENDPARAM1 999
  NAME BATZOOMIN   PARENT BatModeWnd  X0 518 Y0 403 X1 548 Y1 418  SENDMESSAGE 54
  NAME BATZOOMOUT  PARENT BatModeWnd  X0 518 Y0 419 X1 548 Y1 433  SENDMESSAGE 55
PREDICATE (work/r331_disasm.txt, BatModeWnd msg dispatch 0x1aef8 -> 0x1b3ab for
msg 0x32/0x33 and 0x1b3ab for 0x36/0x37): msg 0x32 (50) sets/clears bit0 of
the HOLD BYTE win+0x4f2f (and clears bit1 when it was set; when bit0 goes 1->0
it calls 0x1d7dc(win,0) = the stop/repaint), msg 0x33 (51) is the bit1
direction bit, msg 0x36 (54) bit2 and msg 0x37 (55) bit3 of the same byte.
0x1b3cc/0x1b417/0x1b466/0x1b4a7 are the four arms verbatim.
RESOLVER (the pump, msg 0x3a..0x4b arm 0x1b513): reads win+0x4f2f; bits 0|1 ->
edx = +2 (both set) or -2 (bit0 only) -> CALL 0x1ca00; bits 2|3 -> edx = +10 /
-10 -> call 0x1ce68 (zoom); then `test BYTE [win+0x4f2f],0x5; je ret` else
call 0x1d7dc(win,0) = repaint. 0x1ca00 is `fild edx; fmul ds:0x9f108;
add eax,0x4e46; call 0x206a0` -> 0x206a0 rotates the 3x3 AT win+0x4e46 (and the
companion at +0x4e7a) IN PLACE. So the yaw IS a mutation of the same matrix
BG2-B census found frozen at yaw 0 across 180 saves — the pump only runs while
the hold byte is non-zero, and the hold byte is set ONLY by the two button
messages, which is exactly why no banked save ever caught a non-zero yaw
(a save taken with the button released always shows yaw 0).
CONSEQUENCE FOR THE PORT (already shipped, unchanged by this): ui.cpp
sysHoldSpinDir/sysHoldZoomFactor + the kFireLoopMs pump implement this chain
(its comment cites 0x1b513/0x1ca00/0x1ce68); this iteration adds the missing
TRIGGER citation (the windows.txt button records + the 0x4f2f hold byte) and a
LIVE witness of win+0x4e46 changing mid-session.

## F4 (MEASURED, rig run 2 work/r1/tQ11NEB2-20261223-013650) — SYSTEM-VIEW
## ENTRY VIA THE SCROLLED KIND-4 FLEET ROW WORKS.
Run 1 failed because the list walker never re-fired after scrolling (hover
warp pulse, 0 fires in 3 attempts). Run 2 read the scroll word win+0x8cd by
DIRECT MEMORY READ at a BREAK (deterministic; the guest is stopped, no hover
dependency) and clicked the gutter arrow at (615,300) down / (615,150) up:
scroll stepped 0->10 cleanly (one transient garbage read 29295 at step 8,
self-recovered next read — a dbg console read race, retry-on-read-sane fixes
it). Target: fleet row 13 (ship record 0x27ee37, state WORD +0x58 == 4 =
in-transit), scroll 10 puts it at visible slot 3, click (200,415) inside the
STATSHIPLST row band -> ENTERED the system view (screenshot
10_system_view_entered.png shows the tactical field, right rail, console).
The q11_item leg at 0x1db6e0 fired: stop enter#1 kind=0 (star item)
rec=0x256945 proj=(26739,3440) — the run is the FIRST live system-view entry
from the fleet list on the dbg rig with the item leg armed.
Gutter geometry measured live: STATSHIPLST window is at screen x 183..623,
row band y 415 visible-slot-3 row centre (scroll 10, row 13). Scroll word
WORD win+0x8cd (0..count-visible).

## F5 (MEASURED, SAME RUN) — THE ENTRY CAMERA MATRIX IS YAWED 32.00 DEG.
The enter#1 stop banked win+0x4e46 =
  (0.848048, 0.0,      0.529919)
  (0.167575, 0.948683,-0.268176)
  (-0.502726,0.316228, 0.804529)
det = 1.0000, rows unit-length 1.0000 (verified numerically). Decomposition:
yaw atan2(m02,m00) = 32.0000 DEG EXACT (4 decimal places), and m21 = 0.316228
= sin(atan(1/3)) EXACT (pitch = atan(1/3) = 18.4349 deg, the classic 3-4-5-ish
elevation). m01 is EXACTLY 0.0. So the live system-view camera on ENTRY (no
player rotate yet — the stop fired before any BATROTLEFT click) is Rz(32 deg)
composed with an atan(1/3) pitch. THIS IS THE FIRST NON-IDENTITY win+0x4e46
EVER WITNESSED LIVE (BG2-B: identity across 786 banked saves). It refutes
"yaw is always 0 in practice" and REFINES it: saves catch the matrix after the
view has been left/re-entered at rest? No — the entry matrix itself is yawed,
so a save's BatModeWnd matrix being identity means the window object banked in
saves is a FRESH/never-entered window shell, not a used camera. The 32.00-deg
exactness says the entry yaw is computed from integer degrees (the 0x1ca00
pump multiplies edx by ds:0x9f108 = a degrees->radians constant; the entry
yaw likely comes from the same degree-quantised space).
CONSEQUENCE for BG2-B: the nebula ring is world-anchored and rotates with this
matrix (0x1c299 feeds the triple RAW to 0x530b4), so a live capture at entry
shows the ring rotated 32 deg from the table azimuths — the port's
yaw-0-at-load default matches the SAVE state, and the vendor's per-session
yaw is whatever the entry computation yields; the port's rotate control covers
the rest. The ring azimuth-vs-capture fit on the t338 capture (BG2-F12, not
unique) stays open, but the ENTRY-YAW-32.00-EXACT datum is new and citable.

## F6 (MEASURED, SAME RUN) — YAW-HOLD WITNESS: INCONCLUSIVE, INSTRUMENT BUG.
The BATROTLEFT click at (486,418) produced ZERO spin samples in 90 s of
polling (spin mats [], hold_4f2f read 0 at the enter stop). Two candidate
causes, not yet discriminated: (a) xsend "click" = press+release; if the
vendor button fires msg 50 on BOTH edges the click toggles hold bit0 ON then
OFF and the pump never spins — fix is xsend clickdn (press-only, exists in
tools/xsend.c tPF-7 verbs) then clickup later; (b) the pump's repaint path
0x1d7dc(win,0) bypasses the 0x1db6e0 item-paint leg so the BP never fires
during a spin (the leg only fired on the ENTER paint and one later stop).
Discriminator for next session: clickdn then read win+0x4f2f directly at a
break — if bit0 is SET after press-only, cause (a) is refuted and (b) holds.
NOTE the two clicks DID change the screen (shot 10 vs 11 diff large), so
input reached the window; shot 11 was taken after the second click though, so
it cannot prove mid-spin state.

## F7 (MEASURED, SAME RUN) — BG2-C GATE-OFF: WRITE WORKED, PAIR INVALID,
## RESTORE SYNTAX WRONG. EXEC SM ...:gate+0x504a D:0 landed (read-back 0x0).
But the OFF screenshot (12) vs ON screenshot (10) diff is 79770 px > 8 —
CONFOUNDED: shot 10 predates the yaw clicks (view rotated between them), so
the diff measures the spin, not the gate. 12 vs 13 (both gate=0) diff 0 —
the gate=0 state persisted, and shot 13 vs 10 is the same confound. Worse:
the RESTORE write D:0xffffffff read back 0x0 — the dbg EXEC SM D: form
apparently rejects/overflows the 32-bit -1 literal (needs D:-1 or W:0xffff
W:0xffff as two writes). THE SCRATCH COPY IS LEFT WITH GATE=0 (scratch dir
work/r1/tQ11NEB2-20261223-013650, no pristine-dir damage; gate=0 means
nebulae not drawn if the gate law is right — the next run must restore with
D:-1 and verify read-back == 0xffffffff before screenshotting the ON pair).
BG2-C STAYS OPEN: a valid pair is (enter view, settle, shot ON, break, SM
D:-1, RUN, repaint-pulse, shot OFF, restore D:0xffffffff... i.e. D:-1 vs
W-form, verify read-back BOTH ways, diff OFF vs ON with NO view input in
between). The 79770-px confounded diff is NOT evidence either way.

## F8 (MEASURED, offline, same run) — STAR ITEM +0x14 IS NOT A MIRRORED TRIPLE.
The enter stop's kind-0 star item (rec 0x256945) reads +0x08
(-200.2,-202.48,-228.36) and +0x14 (0.0, 0.0, 1.1e27) — the third float of
the +0x14 slot is garbage (1.1e27 = 0x5e8ba... a non-float), so the +0x14
mirrored-pair law found on the two kind-3 planet records (F1) does NOT extend
to the kind-0 star record: for the star, +0x14 is not a position at all.
Consistent with F2: +0x14 is a per-kind union member, not a universal field.

## WHAT THE NEXT SESSION MUST DO (tQ11-NEBULA-3)
1. Yaw-hold discriminator: clickdn (486,418) -> break -> read win+0x4f2f.
   bit0 SET => pump-repaint bypasses the 0x1db6e0 leg; then arm the leg at
   0x1d7dc (the repaint fn itself, cited 0x1b513 tail call) instead and bank
   win+0x4e46 there per pump pass -> THE live yaw-rate datum (edx=-2 * ds
   0x9f108 per pump pass). bit0 CLEAR => click toggles on both edges; use
   clickdn-only for the spin window.
2. Valid BG2-C pair per F7 (D:-1 write form, restore verified, no view input
   between shots). If diff==0 with the gate the ONLY delta, BG2-C closes as
   "gate OFF hides nebulae" or "gate has no draw effect" — whichever the pair
   shows. Restore state before teardown and verify.
3. D44 same-instant kind-3 witness: the entry stop caught kind 0 only. The
   leg fires per painted item; a row-click on a PLANET row (STATSHIPLST shows
   planets? no — object detail comes from the object click in the FIELD).
   Click a planet dot in the field after entry (the field dots ARE the kind-3
   items; the row list is ships) to fire the leg on a kind-3 stop, and bank
   rec +0x24 + projected words + the camera block in ONE stop. F2's sign
   contradiction dies or hardens on that single sample pair.
