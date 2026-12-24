# tQ11-SHIPARM-PORT WIP — put the system view's ship sprites on the MEASURED
# record triple (rec+0x9e/+0xa2/+0xa6) instead of the labelled golden-angle
# scatter (ui/sysview.h sysShipLayout, kSysShipRadiusMin/Max/LiftRatio).
#
# UPSTREAM (do NOT re-derive): docs/re/_wip_tQ11SHIPARM.md W1/W1b — the triple
# IS the authoritative position (36 writers, ZERO in the paint region; 7 reads
# inside it; 13/13 banked triples exact multiples of 32 on all three axes; the
# yaw-32 capture's post-paint save is byte-identical to the never-painted live
# save 26/26 slots). docs/re/_wip_tQ11BODYLIFT.md W2 — the kind-2 arm fits
# 13/13 through the pinned field affine, identity permutation, Yw NOT negated.

## W0 (MEASURED THIS ITERATION, arithmetic on banked values, no new capture)
## — THE BANKED FIT REPRODUCES EXACTLY, AND IT FIXES A UNIT ERROR IN ANY
## REPRODUCTION THAT SUBSTITUTES THE PORT'S ZOOM CONSTANT FOR THE CAPTURE'S D.
Reproducing BODYLIFT W2's three documented witnesses from the record triples
through the pinned affine (f=726.2952271, sin/cos tilt, T=6.65e-05, centres
229/232) REQUIRES the capture's own depth constant D = [win+0x4f1a] =
7453.49169921875, NOT the port's record-zoom constant
kSysZoomDistanceRecord = 7051.628906:

    (1152,-1536,1280) -> pred (331, 67) d=8182.08   obs (331, 68) d=8182.08
    (1280,-1760,1504) -> pred (341, 45) d=8323.75   obs (341, 46) d=8323.75
     (-960,  960,  64) -> pred (140,315) d=7817.79   obs (141,315) d=7817.79

    max |dx| = 1 px, max |dy| = 1 px, max |depth delta| = 0.00 (3/3)

Using 7051.628906 in the zoom slot instead gives a CONSTANT depth delta of
-401.86 on every sample (= 7453.4917 - 7051.6289) and 5..11 px row errors.
That is a reproduction-unit error, not a refutation: the port's zs is the
magnification INVERSE (sysview.h:409 sysZoomScalar(zs) =
kSysZoomDistanceRecord/zs), so the capture camera is zs =
7051.628906/7453.4917 = 0.9461, and any witness check must go through
sysZoomScalar, never by substituting D into the zoom slot.
PIN NOTE: SysFieldCam{zs = kSysZoomDistanceRecord/7453.4917} IS the capture
camera; test_shipfield_triple_tq11shiparmport P1 uses exactly that.

## W1 (MEASURED) — THE TRIPLE'S y MEMBER IS THE AFFINE'S Yw DIRECTLY, SO THE
## SCATTER'S lift = 1.4 x r LAW IS REFUTED AS A LAW.
The affine consumes Yw (sysview.cpp fieldProject: Yw = 0.125*zoom - z*160, so
passing z = (0.125*zoom - Yw_world)/160 feeds Yw through unchanged). The ship
triple's y IS that Yw: the W0 fit above used y with NO height transform and
got depth exact to 0.00 on 3/3. Consequences, computed over all 13 banked
triples (height above the plane = (0.125*7453.4917 - y)/160 cells):

    height above the plane: 5.11 .. 16.51 cells, and ONE ship at -0.49 cells
      (the single f1f == 0 plane-level ship BODYLIFT W2 counted — the dropline
      colour gate falls out of the position, it is not a separate law)
    radius hypot(x,z)/160:  3.61 .. 12.34 cells
    height / radius:        1.262 .. 1.777, mean 1.4996

The retired scatter used lift = kSysShipLiftRatio * r with ratio 1.4, fitted
from foot inversion to a mean of 1.407 over "12 lifted" ships. The ratio is NOT
constant (1.262..1.777 spread, and the 13 radii reach BELOW the fitted band
4.888..13.431 down to 3.61), which is exactly why no lift/r law can reproduce
the 13 painted rows and the triple reproduces them to <=1 px. THE SCATTER IS
REMOVED, NOT RETUNED.

## W2 (MEASURED, runtime bytes, scripts/tQ11SHIPARMPORT_jittersign.py) — THE
## ARRIVAL JITTER IS NON-NEGATIVE. [0x242aee] = -200.0 CONFIRMED.
Decoded from the SAVE's runtime code bytes (save 60.sav, H=0x88,
P0=0x1bf450; tNOTATION-1 discipline — the same span decoded from
work/ascend_restored.bin at the naive B+(addr-DS) offset is garbage, which is
pitfall tNOTATION-1 biting again; obj0 CODE maps at P0+H+addr, obj1 DATA at
B+0x82bb0+(addr-DS). The two mappings differ by 0x88 and mixing them yields
`add byte ptr [eax],al` filler, which is how this trap announces itself):

    0x21fdd fld  dword [esp+4]
    0x21fe1 fadd dword [0x242aee]        ; = -200.0 (read back: -200.0 EXACT)
    0x21fe7 fstp dword [esp+4]           ; Y += -200
    0x21feb call 0x7824f                 ; LCG draw
    0x21ff0 mov  edx, eax
    0x21ff2 mov  ebx, 0xc8               ; 200
    0x21ff7 sar  edx, 0x1f               ; sign fill
    0x21ffa idiv ebx                     ; edx = remainder (sign of dividend)
    0x21ffc mov  [esp+0xc], edx
    0x22000 fild dword [esp+0xc] ; fadd [esp+8] ; fstp [esp+8]   ; Z += rem
    0x2200c call 0x7824f ; mov edx,eax ; sar edx,0x1f ; idiv ebx
    0x2201c mov  eax, esi
    0x2201e fild [esp+0xc] ; fadd [esp] ; fstp [esp]             ; X += rem
    0x2202a call 0x49aa8                 ; quantizing store, g = 32
    0x2202f mov  byte [esi+0x58], 4      ; state := 4 (in system)

FUN_0007824f (0x7824f..0x78272, same decode): state = state*0x41C64E6D +
0x3039; return (state >> 16) & 0x7fff — NON-NEGATIVE by construction. So
`sar edx,0x1f` fills 0, the idiv is a NON-NEGATIVE dividend, and the remainder
is NON-NEGATIVE: the jitter is [0,199] on X and Z, NOT +-(200,200). Through the
32-quantizer that is {0,32,...,192}; Y = -200 snaps to -192. THE PORT SEEDS
x,z IN [0,192] AND y = -192, ALL SNAPPED — a one-quadrant scatter off the
endpoint, not a symmetric one.

## W3 (MEASURED, the frame question the port needed) — THE SHIP TRIPLE LIVES IN
## THE SAME STAR-LOCAL FIELD FRAME AS THE PLANET TRIPLES.
The affine applies NO camera-target subtract to the kind-2 arm (the subtract at
0x1c43d belongs to the other path), and the viewed star projects at EXACTLY the
pinhole centre with depth EXACTLY win+0x4f1a (tQ11PLANETPOS W1/W5). So the
frame's origin IS the viewed star, for planets AND ships. Supporting evidence
from the witness save (44.sav): all 13 kind-2 item parents resolve to the SAME
record (blob 0x255d0d — one parent, one system, the admission predicate's own
claim), the 13 triples span radii 3.61..12.34 CELLS (577..1975 units) about
that origin, and the planets of the same system measured 4.2..~14 cells in the
same units. The ship triple's magnitude scale matches the PLANET triple's, not
the star table's galactic triple (the star records' own name-0x14 triple spans
+-440 in the strategic space, r1_star_table OQ-012(c)) — so the ship triple is
a FIELD-frame triple like the planets', and the port projects it with the same
fieldProject call systemOrbits uses, no second camera, no per-system offset.
HONEST LIMIT: the parent record read at parent+0x00 is (0.0, 0.0, 155.0) for
all 13 parents, i.e. NOT a position field at that offset (tQ11SHIPARM_place.py
read it as one and its "deltas outside the band" conclusion measured the wrong
field — see W5). What W3 rests on is the PAINT evidence (same affine, no
subtract, depth exact 3/3), not on that read.

## W4 (NOT MEASURED — NAMED SEAM, do not fill with a guess) — THE ARRIVAL
## ENDPOINT TRIPLE'S FRAME AND THE IN-SYSTEM WALK.
Two things the port cannot derive from what is banked:
 (a) THE ENDPOINT TRIPLE'S FRAME. The arrival law seeds from [lane+0x08] /
     [lane+0x14]. Those lane endpoint pairs are known to be EXACT NEGATIONS in
     a "+-1845 space" (docs/re/_wip_tSYS2LANES.md), while the ship triples span
     3.6..12.3 CELLS (577..1975 units) about the star. Whether the endpoint
     triple is star-local (so the port seeds star origin + jitter) or
     lane-midpoint-origin (so it seeds an offset origin) is UNMEASURED: this
     iteration's attempt to read the lane pool at ds:0x16147 with the obj1
     data mapping read count WORD = 641 and non-negation pairs, i.e. THE POOL
     OFFSET/STRIDE COMBINATION IS WRONG, not the law (the doc's own census says
     58 lane records, stride 0x27, 58/58 exact negations, reached through each
     star's name+0x10 sub-struct pointers — resolve them that way next time,
     NOT through a flat ds:0x16147 walk). THE PORT THEREFORE SEEDS AT THE STAR
     ORIGIN, which IS measured (W3: the star is the frame origin), and names
     the endpoint-frame question as the residue.
 (b) THE IN-SYSTEM WALK. The 13 witnesses sit 3.6..12.3 cells out with y from
     -1760 to +960 — far outside the arrival band (x,z in [0,192], y = -192),
     because the WALK COMMIT 0x4a89c/0x4a8af moves +0x9e every turn (S68/T1,
     already ported inside ShipSim::walkLaw for the per-ship engine). The
     campaign's aggregate fleet model has NO per-turn in-system motion, so a
     seeded arrival position never walks. THE PORT SEEDS AND HOLDS; the
     in-system walk of the aggregate fleet is NOT modelled and is NOT claimed.
     (D46: the walk TRIGGER is known and already ported in shipsim.cpp walkLaw;
     what is missing is the aggregate model driving it, which is OQ-019 per-ship
     state territory, not this port.)

## W5 (PORT DESIGN, this iteration) — WHAT GETS WIRED, AND THE TWO HONEST
## FALLBACKS. Measured law: the record triple IS the position (W0/W1,
## tQ11SHIPARM W1b); the vendor seeds it at the ARRIVAL placement tail
## 0x21f58 (W2, jittersign decode: x = q(lcg%200), y = q(-200) = -192,
## z = q(lcg%200), q = snapGrid ties-away-from-zero, S68); the WALK moves it
## every turn (0x4a89c/0x4a8af, already ported for ShipSim::walkLaw); a BUILT
## ship's triple is NEVER seeded (birth goes straight to kind 3 at 0x49cd6,
## no placement tail — tSHIP-ORBIT W1 kind-4 writer census), so a built ship
## sits at (0,0,0) = THE STAR ORIGIN until its first lane arrival.
PORT SHAPE:
 - ShipInTransit carries posX/posY/posZ (field-frame world units, the +0x9e
   analog; GAP ROW 16 is about invented AI/order state — the triple is a
   MEASURED vendor field, 36 writers / zero in the paint region, 13/13 exact
   multiples of 32). Default (0,0,0) = the built-ship vendor state.
 - Campaign::shipPosLcg_ (cfg.seed ^ 0x9e51 salt, named non-port per the
   colonLcg_ precedent) + seedShipFieldPos() pure fn (testable without a
   Campaign): the W2 arrival law at the STAR ORIGIN (W4(a): the lane-endpoint
   triple's frame is unmeasured; the star origin IS measured as the frame
   origin). Called ONLY at the march arrival (target == orderTarget after the
   hop) — the 0x21f58 analog. Leave-orbit does NOT re-seed (0x22127 re-points
   the parent; no +0x9e writer is cited there; the built ship's (0,0,0) rides
   along, matching the vendor's never-seeded built ship).
 - systemShipObjects projects (posX,posY,posZ): Xw = yaw-rotated x, Zw =
   yaw-rotated z, Yw = posY DIRECTLY (z-arg = (0.125*zoom - posY)/160; the
   W0 fit proves y IS Yw, depth exact 0.00 on the 3 witness ships).
   sysShipLayout + kSysShipRadiusMin/Max/LiftRatio DELETED (no consumer).
 - Save: writeShip/readShip carry the triple; kSaveVersion 2 -> 3 (the
   tP9-NOBUILDPOPUP precedent: the reader refuses a mismatched version).
 - RESIDUES (documented, not filled): the aggregate model has NO in-system
   walk, so seeded ships hold at the arrival seed (the 13 witnesses sit
   3.6..12.3 cells out because the WALK moved them; W4(b)); the lane-endpoint
   frame (W4(a)) stays open.
