# tQ11-NEBULA-3 (part 1, offline) — D44 PLANET FIELD-POSITION LAW CLOSED;
# F2's "sign contradiction" was an OFFSET ERROR in F1.

Task: docs/STATE.md NEXT ACTION tQ11-NEBULA-3, W3 leg (the D44 same-instant
kind-3 witness). The rig leg was NOT needed: the banked tP9SHIPGONE W3+W4
pair (work/r1/tP9SHIPGONE-20261222-145312, same paint instant, items +
window block) is ALREADY a same-instant witness — F2 failed only because F1
read the item projected words at the wrong offsets. All addresses payload-file
offsets == runtime addresses in work/r331_disasm.txt (verified this iteration:
the pattern `8a 46 33 24 01` for 0x1c607 sits at file offset 0x1c607, base 0).

## F1-CORRECTION (MEASURED, static + dump) — THE ITEM-ARRAY FIELD OFFSETS.
The painter stores the projected outputs at (work/r331_disasm.txt):
  0x1c571 `mov WORD PTR [esi+0x27],ax`   projected X
  0x1c57c `mov WORD PTR [esi+0x29],ax`   projected Y
  0x1c587 `mov DWORD PTR [esi+0x2f],eax` depth (float)
so the item stride-0x35 layout is: kind BYTE +0, record-ptr DWORD +1,
x WORD +0x27, y WORD +0x29, depth f32 +0x2f, flags BYTE +0x33.
F1 (_wip_tQ11NEBULA2.md) read x/y at +0x29/+0x2b (one word late — +0x2b is the
HIGH HALF OF THE DEPTH FLOAT), which is why its projected pairs (376,94) and
(65,326) looked swapped/garbage and F2's fit "sign-disagreed". Correct reads
of the W3 dump (array base = dump base, stride 0x35, dump
MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN):
  item i=6 kind=3 rec=0x258195 flags33=0x01 x=98   y=377 depth=7731.97
  item i=7 kind=3 rec=0x2589f6 flags33=0x00 x=335  y=65  depth=8219.71
  item i=2 kind=0 rec=0x255c85 (star)     x=229  y=232 depth=7453.49
(the star at EXACTLY the pinhole centre 229,232 = win+0x4f20>>16 /
win+0x4f22>>16, depth EXACTLY win+0x4f1a — the viewed star sits at the system
origin, see F3.)

## F2-CLOSED (MEASURED, offline, same instant) — THE D44 PLANET FIELD LAW.
ARM SELECTOR (disasm, PRESENTED role): 0x1c607 `mov al,[esi+0x33]; and al,0x1;
je 0x1c63c` — BIT 0 of the item flags byte (NOT bit 0x10 as F1 claimed; the
0x10 test at 0x1c37a is a different branch):
  bit0 SET   -> 0x1c613 triple = [rec+0x08, +0x0c, +0x10]
  bit0 CLEAR -> 0x1c63c triple = [rec+0x14, +0x18, +0x1c]
The two triples in every planet record measured so far are EXACT NEGATIONS of
each other (F1's observation stands) — the bit picks the sign, that is all.
TRANSFORM CHAIN (disasm): triple -> 0x1c3c5 copy -> 0x53324 (3x4 matrix,
rows edx+0/4/8 + trans +0xc, +0x10..+0x1c, +0x20..+0x2c) -> 0x1c43d..0x1c468
subtract [esp+0x144] (the camera target — (0,0,0) in the system view, see F3)
-> 0x53374 pinhole `sx = f*x/z + cx, sy = f*y/z + cy` (f = [ecx+0x4e6e],
centres [ecx+0x4f20]>>16 = X, [ecx+0x4f22]>>16 = Y) -> stores at +0x27/+0x29,
depth float at +0x2f = z + [win+0x4f1a].
FIT INPUTS (all same instant, banked):
  camera win+0x4e46 row-major 3x3 = [1,0,0 | 0,0.9486833,-0.3162278 |
    0,0.31622776,0.94868326]  f = 726.2952270507812  D = 7453.49169921875
    centre = (229,232)
  record triples from work/r1/playcap/save/46.sav (B=0x1bf4d8 P0=0x1bf450,
    the turn-1086 autosave of the same scenario):
    rec 0x258195 +0x08 = (-1406.8553466796875, 1550.8624267578125,
                          -223.41424560546875)  +0x14 = exact negation
    rec 0x2589f6 +0x14 = (1200.0164794921875, -1557.35107421875,
                          1326.7857666015625)  +0x08 = exact negation
RESULT (M*v, z' = (M*v).z + D, screen = f*(Mv).xy/z' + centre):
  rec 0x258195 via +0x08 arm (flags33 bit0 SET):  pred (96.848, 376.839,
      z 7731.968) vs observed (98, 377, 7731.97)  err (-1.2, +0.2) px,
      depth EXACT to the printed digits.
  rec 0x2589f6 via +0x14 arm (flags33 bit0 CLEAR): pred (335.034, 64.381,
      z 8219.714) vs observed (335, 65, 8219.71)  err (+0.0, -0.6) px,
      depth EXACT.
No star-subtract, no scale, no sign flip beyond the flag-selected triple.
The <=1.2 px x-residual on the first planet is the W3-items vs W4-window dump
instant skew (two debugger stops), not the law.
CONCLUSION (cited measurement, STRICT-CLOSE GRADE): THE VENDOR'S PLANET
FIELD POSITION IS THE PLANET RECORD'S OWN WORLD TRIPLE — +0x08 when the item's
flags33 bit0 is set, +0x14 when clear — straight through the view matrix and
pinhole. The port's golden-angle spiral is REFUTED as the vendor law (the port
change is a separate task). D44's "per-planet field-position law stays an OPEN
SEAM" is CLOSED at the RENDER level; the POPULATION law (what writes +0x08/
+0x14 into the planet record each turn, and what sets flags33 bit0) stays open.
NOTE the mirrored pair means the vendor stores BOTH the position and its
negation — the bit0 selector is therefore ALSO a data fact worth a future
probe (which planets set bit0; is it orbit side?).

## F3 (MEASURED) — THE SYSTEM-VIEW CAMERA TARGET IS THE SYSTEM ORIGIN.
The star item (kind 0, rec 0x255c85) paints at EXACTLY (229,232) with depth
EXACTLY win+0x4f1a = 7453.4917, i.e. its transformed vector is (0,0,0): the
camera target subtracted at 0x1c43d is the viewed star itself, so the planet
triples are ALREADY system-relative (they are magnitudes ~2100 — the same
space as the star-lane endpoint pair, tSYS2LANES' "+-1845 space").

## F4 (HONEST NEGATIVES, this iteration)
- kind-2 (ship) items: the +0x9e arm read (0x1c6a9 triple) MISSES all 13
  ships in the W3 dump (best ~29 px). Ship records hold a waypoint/state
  triple, not the painted position — ships MOVE and their painted position is
  interpolated elsewhere. Ship field position stays OPEN.
- kind-0 (star) arm: the 0x1c681 `rec+0/+4/+8` read gave (0,0,155.0) as
  floats for the star record; the star projects at the centre exactly, so the
  star arm's actual source is either a different member or the target
  subtract zeroes it. Not needed for D44; left open.
- kind-4 (nebula) items in the W3 dump have GARBAGE projected words (x up to
  64606) — expected: the kind-4 arm (0x1c299) writes a display-list entry, and
  the W3 dump caught those item slots pre-paint/unused for projection. No
  contradiction with tSYS2-BG2's nebula law (which is a different producer).
- The 0x7414 kind jump table's bytes at file offset 0x7414 are NOT the table
  (no 8-dword code-range table exists anywhere in the payload — the cs-override
  segment base for it is not the flat payload base). The per-kind arms were
  instead identified by disasm reachability from 0x1c290/0x1c37a/0x1c607 and
  CONFIRMED by the fit. Do not re-try decoding 0x7414 as flat bytes.

## WHAT REMAINS OF tQ11-NEBULA-3 (the rig legs, unchanged from NEBULA-2):
1. W1 YAW HOLD (F6 of _wip_tQ11NEBULA2): clickdn (486,418) -> break -> read
   win+0x4f2f bit0; then bank win+0x4e46 per pump pass at 0x1d7dc for the live
   yaw RATE.
2. W2 BG2-C gate pair with the corrected D:-1 write form and verified
   restore (F7 of _wip_tQ11NEBULA2).
Neither is needed for D44 any more; both are independent witnesses.
