# tSYSVIEWBANK-1 — scan the WHOLE save tree for a system-view-OPEN save

Task: STATE.md NEXT ACTION tSYSVIEWBANK-1 (2026-12-11). Re-run the tSYS2-BG2
F14 detection over ALL 403 save dirs (not just the turn-1086 playcap bank),
because queue rows (1) BG2-A/B/C and (2) the per-planet field-position law are
both blocked on "a future save bank containing a system-view-open state".

Tool: scripts/tSYSVIEWBANK1_scan.py (reuses the F14 signature law from
scripts/tSYS2BG2_nebwin.py and the 403-dir walk from tSYS2LANES11_replay.py).

## F1 (MEASURED 2026-12-11) — F14'S NEGATIVE WAS AN OFF-BY-INDEX BUG IN THE
## SCAN, NOT AN ABSENCE. THE SYSTEM-VIEW WINDOW OBJECT *IS* RESIDENT IN EVERY
## BANKED SAVE, AND ITS FOCAL (seam BG-2) IS READABLE THERE.

docs/re/_wip_tSYS2BG2.md F14 states: "A wider signature scan (cap
[win+0x1d2e]==0x80 AND toggle [win+0x504a]==0xffffffff AND count [win+0x1d32]
<= 0x80) finds exactly ONE candidate block and its count is 0 with focal 0.0.
Conclusion: the system-view window object and its item array are NOT resident
in these turn-1086 saves".

The scan in scripts/tSYS2BG2_nebwin.py builds candidates from a u32 VIEW:

    cap = np.frombuffer(mem, dtype="<u4", offset=CAP_OFF, ...)   # nebwin.py:99
    cand = np.flatnonzero((cap[:m]==0x80) & (cnt[:m]<=0x80) & (tog[:m]==~0))

so `cand` holds ELEMENT INDICES of the view whose element i sits at BYTE offset
CAP_OFF + 4*i. The window base is therefore `CAP_OFF + 4*i - CAP_OFF` = `4*i`.
nebwin.py:124 instead computes `base = int(c) - CAP_OFF`, which is off by
`CAP_OFF + 3*i` = 0x1d2e + 3*i bytes — it reads an arbitrary unrelated site.
tSYSVIEWBANK1_scan.py:probe() fixes it (base = 4*int(c)).

Measured on the SAME saves F14 scanned (scripts/tSYSVIEWBANK1_scan.py,
corrected addressing; playcap/save/41.sav, playcap/save/60.sav,
playcap/save-bank-20261207/41.sav — all identical):

    window block  linear 0xfdc924  ds-relative 0xd9a89c  (one candidate per save)
    [win+0x1d2e] capacity        = 0x80              (signature)
    [win+0x1d32] item count      = 0
    [win+0x504a] nebula gate     = 0xffffffff        (signature; = F8 default ON)
    [win+0x4e6e] FOCAL           = 726.2952270507812   <-- NON-ZERO, MEASURED
    [win+0x4f20] yaw   (16.16)   = 15025418  = 229.2697 deg
    [win+0x4f22] elev  (16.16)   = 15204581  = 232.0035 deg
    [win+0x1d1e] curstar xyz     = (0.0, 0.0, 0.0)

So of F14's two claims: the ITEM ARRAY claim survives (count really is 0 — the
kind-4 items were never resident in these saves, and the needle scan for the
payload dword 0x4348d+13i independently found zero hits); the WINDOW OBJECT
claim is REFUTED. The object is resident at a stable ds-relative address in
every save scanned, and the field seam BG-2 named as unreachable ("the focal
has NO writer in the image, so it can only ever be measured from a LIVE SAVE")
is now measured: 726.2952270507812.

## F2 (MEASURED) — THE MEASURED FOCAL DOES NOT EQUAL THE PINNED BACKGROUND
GAUGE F16 PREDICTION. docs/re/_wip_tSYS2BG.md F16 (pinned, from BatModeWnd rows
7..473) gives f = B*s0 = 766.7 px with principal row Hc = H + f*tan30 = 438.2.
The live object's [win+0x4e6e] = 726.2952. Ratio 726.2952/766.7 = 0.94730.
This is NOT a rounding gap, so one of the two readings is about a different
quantity: F16's 766.7 is the value that reproduces the pinned VISIBLE BAND
(derived from the record rows), while 726.2952 is the value the renderer is
handed at 0x53374. Both could be true if the projection path scales f (e.g. a
window-height/aspect factor) — NOT yet measured, so this is a named seam, not a
correction of F16. What F2 kills is the "unmeasurable" part of BG-2.

## F3 (MEASURED) — yaw/elev are SAVED and non-zero while the item array is
EMPTY. yaw 229.2697 deg / elev 232.0035 deg at save time in a turn-1086
campaign save. This is the FIRST measurement of the system view's camera
orientation from a save. Caveat that limits how far this goes: elev 232.0035 is
OUTSIDE the visible elevation band the pin constrains (-32.5..-0.65 deg,
_wip_tSYS2BG.md F16), so [win+0x4f22] is NOT the raw depression angle fed to the
projector — it is an accumulator or a different fixed-point convention. Do NOT
port 232.0 as an elevation. yaw is likewise unvalidated against the t338
capture's visible nebula azimuth.

## F4 (MEASURED 2026-12-11, scripts/tSYSVIEWBANK1_pass2.py over the FULL tree)
— THE WINDOW OBJECT IS RESIDENT IN 786/786 READABLE SAVES, AT ONE FIXED ADDRESS.

Pass 2 locates the window by CLASS NAME rather than by the value signature: it
scans for capacity 0x80 at +0x1d2e and then requires the 10-byte literal
"BatModeWnd" at +0x20. Result over 403 dirs / 793 saves probed (2 per dir,
first+last; 7 saves unreadable = no H signature):

    saves with a named BatModeWnd block   786 / 786 readable  (100%)
    block ds-relative offset              0xd9a89c  in ALL 786 (zero spread)
    block magic [+0x00]                   0x12345678 in all 786
    [win+0x504a] nebula draw gate         0xffffffff in ALL 786 (never toggled)
    [win+0x4e6e] focal                    726.2952270507812 in 639, 0.0 in 147
    [win+0x4f22] elev                     15204581 (=232.0035) in ALL 786
    [win+0x4f20] yaw                      9 distinct values, 15007744..15050663
                                          (228.9994..229.6555 deg)
    [win+0x1d32] display-list-A count     0 in 682, else 17/18/19/20/21/22/27
    needle scan (F14's decisive test: kind byte 4 at p-1 with dword[p] ==
                                          0x4348d+13i)  ZERO RUNS in every one
                                          of the 786 blobs scanned.

So the answer to the assignment's question is a NEGATIVE with a much better
boundary than F14's: there is NO system-view-open save in the corpus (the
kind-4 item array is never resident anywhere in the tree, not just in the
turn-1086 bank), and F14's stated REASON was wrong. The window object is
resident everywhere at ds 0xd9a89c; what is never resident is its transient
per-frame projection state. Queue rows (1) BG2-A/B/C and (2) the per-planet
field-position law stay blocked, now on the correct blocker: no save in the
corpus has ever had the view's item array populated.

## F5 (MEASURED) — THE FOCAL IS A GAME-FILE CONSTANT, NOT A RUNTIME COMPUTATION.
The 147 focal==0 saves split cleanly: every one of them has yaw 0xe50000
(= 229.0000 exactly, the round default) while every focal!=0 save has a yaw in
15007744..15050663 (228.9994..229.6555). The zero-focal dirs are the early
automated r1ad-/r1deep-/r1sav-/playcap-20261013-* banks.

The constant is IN THE GAME FILE. float32 726.2952270507812 = bits 0x443592e5
occurs in game/ascend02.cob at offsets 0x529de, 0x54400, 0x5fed1, 0x618f3,
0x7c407, 0x7de29, 0x8ff0a, 0x9192c, 0xa3e3f, 0xa5861, 0xbb858, 0xbd27a,
0xc8d4b, 0xca76d — 14 occurrences, all in a repeating record whose float
neighbours are the SAME every time:

    ..., 0.0, 1.0, 35.0, 726.2952, 1.0, 100000.0, 0.0, ...

So the vendor's focal is a per-record field sitting next to the literals 35.0,
1.0 and 100000.0, copied into [win+0x4e6e] when the view initialises, and left
at 0.0 by saves taken before the view was ever initialised. Seam BG-2 ("the
focal has NO writer in the image, so it can only ever be measured from a LIVE
SAVE") is now closed as a VALUE: 726.2952270507812, game-file constant, 14
copies, no runtime derivation needed.

## F6 (MEASURED) — F16'S PINNED GAUGE f = 766.7 IS A DIFFERENT QUANTITY, NOT A
MIS-MEASUREMENT. 726.2952270507812 / 766.7 = 0.947300. No integer ratio, and
no hit for the constant in the extracted TSVs (the extracted/*.tsv hits are
coincidental text bytes — paired offsets ~6.7 KB apart in data tables). The
F16 value is derived from the pinned VISIBLE BAND (BatModeWnd rows 7..473);
the 726.2952 value is what the renderer is handed at 0x53374. Both can be
true only if the projection path scales f. That scaling is NOT measured, so it
stays a named seam — but the port should now use the MEASURED constant for the
projector input and keep 766.7 only where the band pin needs it.

## F7 (MEASURED) — [win+0x4f20]/[win+0x4f22] ARE NOT THE CAMERA ANGLES.
elev is 15204581 = 232.0035 deg in ALL 786 saves including the 147 where the
focal is 0.0 and the view was never opened — a value that cannot be a live
camera elevation, and which sits far outside the pinned visible band
(-32.5..-0.65 deg, _wip_tSYS2BG.md F16). yaw varies only across
15007744..15050663 (a 0.66 deg span) which is also not a free-rotation range.
These two fields are therefore NOT the yaw/elev the projection consumes, or
are in a convention other than 16.16 degrees. DO NOT PORT THEM. F1's focal
reading stands (it is corroborated by the game-file constant); F3's earlier
draft reading of these two fields as camera angles is WITHDRAWN.

## F8 (MEASURED, 40 TABLES — CORRECTS BG2-A'S HEIGHT BAND AND ITS "TWO
OBSERVED TABLES" PREMISE). The nebula placement table at ds 0x4348d (count u16
at ds 0x43502) is resident in EVERY save, so the corpus yields 40 DISTINCT
vendor ring tables (one per scenario/game), not the two BG2-A had. Census over
400 dirs (first save each):

    n == 9 in 400/400 dirs; radius hypot(x,z) == 1000.0000 in all 360 records
    azimuth = atan2(z,x) is an EXACT integer number of degrees in 360/360
    records; row byte == row index in all 40 tables
    azimuths strictly DESCENDING with wrap in 40/40 tables, no duplicates
    HEIGHT (slot1) RANGE ACROSS THE 40 TABLES: 0 .. 597  (270 distinct values)
      — BG2-A/_wip_tSYS2BG2 F3 stated the band as 52..588 from two tables.
        The true observed band is 0..597, so the port's clamp to 52..588 is
        too narrow and clips real vendor values at both ends.
    CIRCULAR GAP between consecutive azimuths: min 12, max 68 over 360 gaps.
      Per-table minimum gap ranges 12..33 (so the generator's spacing floor is
      <= 12 deg and is NOT respected as a >= 20 deg rule).
    The dominant table (309 of 403 dirs — the long-running campaign) has
      azimuths {-5,-29,-92,-118,-167,148,122,95,27} and heights
      {339,118,333,305,418,89,270,304,429}: band 89..429, NOT 52..588.

BG2-A's residue ("the per-scenario ring RNG is unpinnable from two observed
tables") is now measured against 40 tables: n=9, r=1000, integer degrees,
descending-with-wrap, row==index are all CONFIRMED as laws; the height band is
CORRECTED to 0..597; and the gap floor is <= 12 deg. The RNG itself is still
not pinned (that needs the generator, not more tables), but the port's ring
generator can now be constrained by 40 samples instead of 2.

## F9 (MEASURED) — WHAT IS AT [win+0x1d36] IS NOT THE KIND-4 ITEM ARRAY, AND
## THE NON-ZERO COUNTS ARE NOT EVIDENCE OF AN OPEN VIEW. 54 dirs hold a block
## whose [+0x1d32] count is non-zero (17/18/19/20/21/22/27). Reading the entries
## at [win+0x1d36] as the disassembly's inline stride-0x35 items fails: the
## entries are u32 POINTERS whose consecutive deltas are all multiples of 0x35
## (measured delta set {-0x3ef,-0x247,-0x212,-0x1dd,-0x173,-0x13e,-0x109,-0xd4,
## -0x9f,-0x6a,-0x35,0,+0x35,+0x6a}), and dereferencing them lands in a region
## holding shape-library NAME TEXT ("suns.shp\ndata\lanes.shp\ndata\nebulae.shp
## \ndata\s" at linear 0xfe199a..0xfe19da of
## work/r1/playcap-20261014-214407/save/41.sav). Reading the 54 non-zero-count
## arrays through those pointers yields ZERO plausible items (kind byte in 1..8
## with sane screen coords) — the bytes at the targets are text. So either
## +0x1d36 is not the item-array base or the array holds pointers into another
## segment; either way F14's CORE claim SURVIVES and is now far better
## evidenced: the needle test (kind byte 4 at p-1 AND dword[p] == 0x4348d+13*i,
## the producer's own literal store at 0x1d740+0x1d748) finds ZERO kind-4 item
## runs in ALL 786 readable blobs across 403 dirs. The window object is resident
## everywhere; its projected kind-4 item array is resident NOWHERE. Queue rows
## (1) BG2-A/B/C and (2) the per-planet field-position law therefore stay
## BLOCKED on a correct and now much better-evidenced blocker: no save in the
## tree has ever captured the view's item array. Unblocking either row needs a
## LIVE capture with the system view open, not another save scan.

## F10 (CORRECTION TO F1/F4 WORDING, banked so the headline is not over-read).
## F1's "the window object IS resident in every banked save" is about the WINDOW
## OBJECT (magic 0x12345678 at +0, class name "BatModeWnd" at +0x20, cap 0x80 at
## +0x1d2e, gate 0xffffffff at +0x504a, focal at +0x4e6e) — it is NOT a claim
## that the view was ever OPENED. F14's conclusion ("the system-view window
## object AND its item array are NOT resident") was half wrong and half right:
## wrong about the object (resident at ds 0xd9a89c in 786/786 readable saves —
## the scan that said otherwise indexed a u32 VIEW as if it were a byte view,
## base = 4*i not i - 0x1d2e), right about the item array (never resident, now
## shown over 786 blobs instead of one bank). What this iteration actually
## GAINS: F5 (the focal constant — seam BG-2 closed as a VALUE), F8 (the
## 40-table ring census, which CORRECTED a shipped port constant), and F9 (the
## blocker is real and no further save scan can clear it). F3's yaw/elev reading
## is WITHDRAWN — see F7.
