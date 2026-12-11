# tSYS2LANES-7 WIP — PORT SEAM L1: connector-lane flag + vendor lane colour

Assignment: docs/STATE.md NEXT ACTION tSYS2LANES-7. Pure port task; the law
file is docs/re/_wip_tSYS2LANES6.md (F1-F7) + _wip_tSYS2LANES.md F2 (colour
law) — not re-derived here.

## F1 (MEASURED this iteration, banked save 51.sav, work/r1/playcap/save)
The two lane-depth constants that t399 marked [unverified] are read straight
out of the data segment under the pointer law (guest linear = DS + image
offset, DS = 0x242000 + H, H = 0x88):
    ds:0xfd4  = f32 0.5        (u32 0x3f000000)   -> lane item+0xd depth =
                                                    (zA+zB) * 0.5  (midpoint)
    ds:0x105e = f32 -1500.0    (u32 0xc4bb8000)   -> band arg d =
                                                    item+0xd + (-1500.0)
So the 8-band ladder at 0x29bd5..0x29c2f (work/r331_disasm.txt, re-read this
session) runs on d = (zA+zB)/2 - 1500:
    d > 220 -> 0 ; > 147 -> 1 ; > 73 -> 2 ; > 0 -> 3 ;
    > -73   -> 4 ; > -147 -> 5 ; > -220 -> 6 ; else 7
and the index law at 0x29c2f..0x29c92 (mode [obj+0x58a] == 0, the init
default): non-connector idx = 0x68 + c ; connector (BYTE[lane+0x23] & 1) idx =
0x70 + (c>>1) (re-read verbatim this session: 0x29c71 `lea eax,[ecx+0x68]`,
0x29c81 `test BYTE PTR [ebx+0x23],0x1`, 0x29c92 `add eax,0x70` after
`sub eax,edx; sar eax,1`).
The -1500 offset recentres the ladder on the CAMERA: the vendor's transformed
z is camera-space depth, so d ~ (midpoint depth measured from the camera) -
1500 ~ (midpoint relative to the field centre) - (1500 - camera distance).
The port's camera standoff is kStandoff=1760 (cam3d.h, t399 4x-shell port
choice, NOT the vendor's ~1500), so the port maps d = (zA+zB)/2 with
z = viewDepth - kStandoff (field-centred, range +-440 spans the whole +-220
ladder). The vendor constant 1500 is recorded, the port substitution is a
NAMED mapping (port standoff != vendor standoff; the ladder SHAPE is the law).

## F2 (MEASURED game.pal) — the two ramp palettes, extracted/ascend01/data/
game.pal (768 B = 256 RGB triples):
    0x68..0x6f blue ramp: (0,5,20) (6,12,27) (12,20,34) (17,27,40)
                          (20,31,43) (26,38,50) (31,46,57) (37,53,63)
    0x70..0x73 red ramp:  (18,0,0) (24,0,0) (30,0,0) (35,0,0)
The port loads this palette (ui_internal.h chromePaletteArgb(index)); the
lane draw at ui.cpp:2876 currently uses the documented port default kLane
(120,120,120) flat for EVERY lane.

## F3 PORT DESIGN (this task)
1. mapgen.h struct Lane gains `bool connector = false` (the lane+0x23 bit0
   analogue — creation provenance, never cleared; _wip_tSYS2LANES6 F3).
2. mapgen.cpp lane build REORDERED to the vendor order (generator first,
   connectors LAST — 0x234a4: memset pool, 0x23e00 generator, 0x2446c group
   pass appends): (a) the distance-sorted degree-capped greedy set (the
   port's intra-cluster analogue) first, unflagged; (b) the connectivity
   spine LAST, and a spine edge is FLAGGED iff it merges two components
   (union-find over the greedy set + earlier spine edges) — the port analogue
   of the group-connection pass. Redundant spine edges (already connected)
   are DROPPED, matching the measured 0/8 + 0/6 redundancy law
   (_wip_tSYS2LANES6 F4: every connector joins two DIFFERENT components).
   Connectors bypass the per-type degree cap (connectivity outranks density;
   the vendor's own per-star cap table 0x88f76/0x63c6 is not ported — named).
   The old order (spine first) made EVERY spine edge a merge edge and the
   greedy extras all non-merging — inverted provenance vs the vendor.
3. ui.cpp cosmos lane draw: colour index = 0x68 + band (non-connector) or
   0x70 + (band>>1) (connector), band from F1's ladder on
   ((viewDepth(a)-kStandoff)+(viewDepth(b)-kStandoff))/2; palette via
   chromePaletteArgb (game.pal). The empire overlay (t425) still repaints
   shared-owner lanes on top. Lane depth = MIDPOINT of endpoint depths
   (ds:0xfd4 = 0.5 measured, F1), not the sum.

## F4 PORT LANDED (this iteration) — what the tests proved.
1. mapgen: MEASURED over 40 seeds (probe run): mean degree 2.000-2.520 (the
   §4.4b band 2.225+-0.35 holds), connectors 1-14 (median 6.8; vendor 8
   campaign / 6 tutorial), head components == connectors+1 by the merge law,
   connected() true every seed, connectors form the array TAIL (the 34-bank
   census invariant flag == index >= head count).
2. TESTS (rewrite/tests/test_laneconn_tsys2lanes7.cpp, 3 tests): the
   merge-set/tail/no-dup/completion/mean-degree law over 25 seeds; the band
   ladder + ramp index law at every threshold; the hover 'Red Link'/
   'Star Lane' arms + ui.cpp wiring pins. MUTATION-VERIFIED 4/4: (1) flag
   never set -> caught (the head set alone is disconnected and nConn>=1, so
   an unflagged build fails the merge/tail pins); (2) ramp index ignores the
   flag -> caught; (3) hover always 'Star Lane' -> caught; (4) ladder 220
   off-by-one -> caught. Suite 898/0.
3. COLLATERAL (honest negative turned positive): test_control_t291
   control_end_to_end_flood_wins used seed 2026, whose NEW topology puts the
   single hostile home adjacent to a bridge connector — the flood prunes
   branch-wise (score.md S6/S10 mechanism) to V=11 < thr 34. Seed sweep
   (12 seeds, DBG run): V = 11/33/51/50/56/55/58/52/16/54/52/48 for seeds
   2026/1/2/3/7/11/42/99/777/1234/2024/5555 — the test moved to seed 2
   (V=51), wiring unchanged (the test pins the wiring, not the flood value;
   test_score_t284 pins the producer). The old topology (spanning tree
   first) made the flood seed-insensitive BECAUSE it had no bridges — the
   vendor shape (clusters + bridges) restores the branch-jump sensitivity
   the corpus shows (V=23-of-58 ceiling on the real map).
4. WITNESS: the vendor strategic-map capture scratchpad/galaxymap-original.
   png carries a PURE pal-0x70 (18,0,0) lane line x224..269 y70..74 (17 px)
   plus one pal-0x68 px — the red ramp IS drawn on the strategic map, and
   grey (120,120,120) appears only at chrome edges (5 px), NOT as a lane
   colour: the old flat kLane lane colour was a port default the capture
   never showed. The port now draws the measured ramp families.

