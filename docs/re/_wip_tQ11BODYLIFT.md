# tQ11-BODYLIFT WIP — the planet body-lift contradiction, measured once.

Task: docs/STATE.md NEXT ACTION tQ11-BODYLIFT. Two claims cannot both hold:
  * W5 (docs/re/_wip_tQ11PLANETPOS.md W5): planet BODY projects at CAMERA
    HEIGHT (Yw=0, the 0x1c404 bit-0x10 arm), pred = obs + (7,7) with depth
    exact on the 3 W3 Atropos witnesses.
  * F7 (docs/re/_wip_tSYSZOOM.md F7): planets ride law (c), a FIXED 2.5-cell
    world lift (rewrite/src/ui/sysview.h:538 kBodyLiftCells), "because the
    planet witness row 284 is 45 px BELOW the camera-height row 239".

## W0 (MEASURED, before the witness run) — F7's 45 px premise is a category
## error in its own units, and its witness is not a vendor row.
Two independent reasons, both checkable from the docs already in the repo:

1. THE COMPARAND IS WRONG. Row 239 is the camera-height row only for a body at
   the WORLD ORIGIN (x=z=0 — that is F5's sun result: "The sun at world (0,0):
   row = 239 ... AT EVERY ZOOM"). A planet at nonzero radius moves off 239 by
   the perspective term alone. W1's own measured rows show both directions:
   Atropos I (x=322.9,z=589.3 units) obs y=216 — 23 px ABOVE 239 — Atropos II
   obs 258 (19 px below), Atropos III obs 234. A law that puts a planet 45 px
   below the principal row is therefore not evidence about height; it is the
   depth term. F7 compared a 3-cells-deep planet against the origin row.
2. THE WITNESS IS THE PORT'S OWN NUMBER. The "planet witness (287,284)" is not
   a vendor paint measurement. Its only occurrences are
   rewrite/tests/test_sysfield_tsysscr2.cpp:99-103 — "(284,285), where the
   RETIRED FIT GAUGE put (287,284)" — docs/re/_wip_tSYSSCR2.md:225 ("updated
   dot-0 click (287,284)") and _wip_tSYSZOOM.md:243 ("planet-0 witness
   (286,284) vs pin (287,284)+-1 PASS"). It is a CLICK coordinate for
   hitOrbitDot, chosen from the port's own projection under the fit gauge that
   t631-SYSZOOM then retired. F7 read the port's fit-gauge row and inferred
   vendor law from it. No vendor row was ever compared to 239.

## W1 (MEASURED 2026-12-23, scripts/tQ11BODYLIFT_rows.py) — THE CAMERA-HEIGHT
## LAW IS RIGHT, F7'S 2.5-CELL LIFT IS REFUTED. 3/3 PLANET ITEMS, <=1 PX.
Witness: the banked tP9SHIPGONE W3 paint item array (30 items, kinds
{0x0:1 star, 0x1:3 PLANET, 0x2:13 ship, 0x3:2 lane, 0x4:9 nebula, 0x6:1, 0xff:1})
+ the same-instant WIN block (f=726.2952270507812, D=7453.49169921875, centres
229/232, tilt basis [1,0,0 | 0,.948683,-.316228 | 0,.316228,.948683] read
straight out of win+0x4e46 — the yaw-0 form W2 claims, verified here).

    item  planet        rec x     rec z    obs row  CAMERA-HEIGHT row  2.5-LIFT row
    3     Atropos I      322.93   589.32      216              215          257
    4     Atropos II     649.00  -766.44      258              258          307
    5     Atropos III -1332.44    -57.70      234              234          279
    |obs - camera_row| max = 1 px (subpixel floor(+0.5) at a .5 boundary).
    |obs - lift_row|  max = 49 px.   DEPTH: czm == item+0x2f EXACT on 3/3
    (8012.57 / 6726.38 / 7398.75), so the divisor — and therefore the record
    triple and the addressing — are right, which is what makes the ROW a real
    discriminator and not an artefact of a mis-read record.

VERDICT: the planet BODY is a camera-height item (Yw = 0 in the affine, i.e.
z = sysSunHeightCells(fc.zs) in the port's parameterisation), exactly as W5
claimed and exactly what the port shipped in tQ11-PLANETPOS-PORT. The F7
law-(c) lift is wrong by 41..49 px per body at the record zoom.

WHY F7 GOT IT WRONG (both errors are checkable from repo text, W0 above):
(a) it compared a nonzero-radius planet's row against row 239, which is the
camera-height row ONLY at the world origin (F5's sun result); Atropos I draws
23 px ABOVE 239, so "45 px below the camera-height row" was never a height
measurement — it was the depth term; and (b) its witness (287,284) is the
PORT's own retired fit-gauge row, not a vendor row: the only occurrences of
that pair are rewrite/tests/test_sysfield_tsysscr2.cpp:99-103 ("(284,285),
where the RETIRED FIT GAUGE put (287,284)") and docs/re/_wip_tSYSSCR2.md:225
("updated dot-0 click (287,284)"). F7 inferred vendor law from the port's own
output under a gauge t631-SYSZOOM then retired.

## W2 (MEASURED INCIDENTAL, 1 capture / 13 ships — QUEUED, NOT PORTED) — THE
## KIND-2 (SHIP) ARM DOES NOT "MISS ALL 13 BANKED SHIPS"; IT FITS EXACTLY.
While pointing the fixed instrument at the other item kinds in the same dump,
the 13 kind-2 items reproduce their painted words from the ship record's
+0x9e triple with the SAME camera and ZERO free parameters:

    (Xw, Yw, Zw) = FLOAT[rec+0x9e], FLOAT[rec+0xa2], FLOAT[rec+0xa6] (identity
    permutation, Yw NOT negated); czm = sin*Yw + cos*Zw + D, screen =
    (cx + floor(f*Xw/czm+.5), cy + floor(f*(cos*Yw - sin*Zw + t)/czm + .5)):
      max |dx| = 1 px, max |dy| = 1 px, max |depth - item+0x2f| = 0.00, n = 13/13.
    Examples: rec 0x27c1f7 (1152,-1536,1280) -> pred (331,67) obs (331,68)
    depth 8182.08/8182.08; rec 0x27cd07 (-960,960,64) -> pred (140,315)
    obs (141,315) depth 7817.79/7817.79; rec 0x27c359 (1280,-1760,1504) ->
    pred (341,45) obs (341,46) depth 8323.75/8323.75.
    Monotone sanity: Yw is the HEIGHT axis (negative = above the plane) — the
    most-negative Yw ships draw at rows 45-46, the +960 ship at row 315.

WHY IT WAS MISSED: tQ11-NEBULA-3 recorded "the kind-2 ship arm (+0x9e read
MISSES all 13 banked ships, best ~29 px)". That read used the item's guest
LINEAR record pointer as a SAVE-FILE offset — the exact 0x88 off-by-one this
task's instrument note is about, which lands the read 136 bytes early inside
the PRECEDING record. The arm was never wrong; the addressing was. (The
NEBULA-2 F1 claim that the arm is chosen by item+0x33 bit 0x10 is a separate
question and is NOT re-opened here: all 13 ships carry flags33 = 0x0 and still
read their position from +0x9e, so whatever selects the source, +0x9e is the
source these 13 items painted from.)

OPEN, and deliberately NOT done this iteration (it is a second task):
 (a) is rec+0x9e the AUTHORITATIVE ship position or a projection CACHE the
     painter writes (the lane records' +0x08/+0x14 pair is a known cache of
     exact negations, so a cache is plausible)? Decidable by reading +0x9e in a
     save taken at a DIFFERENT camera yaw and checking whether it rotates with
     the view (cache) or not (authoritative).
 (b) the port's ship-in-transit field position (tP9-SHIPGONE-2/3) currently
     derives its own position; if (a) says authoritative, the port should read
     the record triple instead. Do NOT port on this note alone — measure (a)
     first, then port with a pin against these 13 words.
 (c) offsets +0x9a/+0xa2/+0xa6 were NOT individually disambiguated beyond the
     order that fits; a real port needs the field's stride/meaning, not just a
     fitting read.

## INSTRUMENT NOTE (the trap this script had to step around): the stride-123
planet table's names are stored "Name I\0" then BARE "II\0" "III\0"
continuations, so anchoring the table on the longest regex name-chain starts 6
records EARLY (0x26d103 = Vega I's *name* field, not its record base) and
mis-keys every row; the record base is name-0x24 and the blob offset of a guest
linear rec pointer is linear + B (B = the save's BDA image base, 0x88 in these
saves). The fixed anchor (name at rec+0x24 AND a finite rec+0x00 triple) finds
145/145 records in 20/20 capture saves and reproduces the three W1 triples
byte-exactly.
The two laws differ by ~41-45 px per body at the record zoom (lift term
f*cos*(0.125*zoom-2.5*160)/czm = 726.3*456.7/czm ~= 41 px at czm=8013), so any
planet item row decides it outright. Instrument:
scripts/tQ11BODYLIFT_rows.py — reads the banked tP9SHIPGONE W3 paint item dump
(kind-1 items, WORD y at +0x29, depth float at +0x2f, record ptr at item+1 ->
save file offset linear+0x88, planet name at rec+0x24, x@+0x00 z@+0x08 of the
stride-123 record) plus the camera words from the same-instant WIN dump
(f=+0x4e6e, D=+0x4f1a, centres +0x4f20/+0x4f22, tilt basis +0x4e46), and
predicts BOTH laws for every kind-1 item.
