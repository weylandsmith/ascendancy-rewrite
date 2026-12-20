# tP9SYSWITE-1 — the white discs in the system view (repro + root cause)

Task: STATE.md NEXT ACTION tP9SYSWITE-1 (playtest-9 defect cluster 1,
docs/DECISIONS.md:1698 ruling "System view" items 1+2; ledger OQ-P9RULING
P9-SYSWITE / P9-SHIPGONE). Steps assigned: (1) port-run repro naming WHICH
arm paints the white discs, (2) the vendor body-vs-body draw ORDER law,
(3) the ship-as-object half (P9-SHIPGONE). FIX ONLY AFTER (1)+(2).

## W1 — WITNESS PIXEL MEASUREMENT (the three screenshots, PIL cluster scan)

`scratchpad/t688-white-discs-...-system-{1,2,3}.png` are 512x384 (the playtest
capture is 512x384, NOT 640x480 — the port's own window is 640x480, so the
witness is scaled: 640*w/512 = 1.25).

Pure-white (>230,>230,>230) clusters inside the field (x<430), system-1:

    n=24 bbox=(245,195)-(249,200) 5x6   centre (247,197)
    n=22 bbox=(141,211)-(145,216) 5x6   centre (143,213)
    n=82 bbox=(222,222)-(232,232) 11x11 centre (227,227)
    n=26 bbox=(199,265)-(204,269) 6x5   centre (201,267)

system-2 (the same system rotated): FOUR clusters, same size family
(24/82/24/25 px, bboxes 5x6 / 10x11 / 5x6 / 5x6). system-3: the same four
plus a 134-px cluster at y5-21 which is the right-rail HEADER text, not a disc.

MEASURED FACTS THAT CONSTRAIN THE ARM:
  F1  Four white clusters, and their px counts are 24, 22, 26, 82.
      `filledCircle(rad)` (ui.cpp:80, dx*dx+dy*dy <= rad*rad) yields
      rad=2 -> 13 px, rad=3 -> 29 px, rad=4 -> 49 px, rad=5 -> 81 px,
      rad=7 -> 141 px. Only the 82-px cluster is a filledCircle shape
      (rad 5); 22/24/26 px in a 5x6 / 6x5 bbox is NOT any integer-radius
      filledCircle. So the three small clusters are NOT the owner-disc arm.
  F2  Each cluster sits INSIDE a ring of coloured art: sampling +-7 px about
      the cluster centre finds planet-art palette colours (tan 133,97,56 /
      135,109,74 ; blue 17,81,124 / 12,57,87 ; green-stalk 139,194,58) — i.e.
      the sprite IS drawn and the white sits on top of its CENTRE.
  F3  The FIFTH body (the large blue home-world sphere, ~27 px, img ~(190,152)
      in system-1) has NO white cluster. The sun's bright core is
      (255,255,243) warm-white (the port's sun glow, ui.cpp:6584-6588), and is
      NOT one of the four pure-white clusters.
  F4  Cluster sizes scale with the body's art size: the 11x11 cluster belongs
      to the largest small body, the 5x6 clusters to the smallest. Ratio
      cluster:body ~= 1:2 in every case.

CONSEQUENCE (testable, W2): the four clusters are the CENTRE PIXELS OF THE
PLANET SPRITE ITSELF going white, not an overlay arm. The overlay arms in the
port are (a) the build marker `filledCircle(..., d.radius)` with
d.radius = colonised?7:4 (ui.cpp:6693) — would be 9 px or 15 px wide and would
be WHITE for the player (kOwnerRgb[0] = {255,255,255}, layout.cpp:61) — and
(b) the selection marker, a 25x24 HOLLOW rect (ui.cpp:6624). Neither produces
22-26 px in a 5x6 bbox, and (a) would fire on the colonised home world, which
is exactly the body WITHOUT a cluster (F3). So both overlay arms are excluded
by F1+F3; the remaining candidate is the sprite blit itself.

## W2 — THE SPRITE ART CANNOT BE THE WHITE: planets.shp has NO white pixel.

MEASURED (scripts run: tools/shp_pngdump over all 55 records of
extracted/ascend01/data/planets.shp + a numpy pass over the index planes with
game.pal): ALL 55 RECORDS DECODE (55/55 ok; the t182 "residue" classes do not
include planets.shp) and ZERO of the 55 records contains a single pixel whose
game.pal RGB is >230 on all three channels. Record centre pixels are dark
(largest centre reading 32,17,35). Size ladder MEASURED: 11/12, 18/19, 25/26,
34/35, 47/48 px per size class — the 5 size classes of the 11x5 record grid.
=> H2a/H2b (sprite-core white) REFUTED. The white discs are a DRAW ARM, not
art content. (The port's own seed-5 system-view render under Xvfb
(scripts/tP9SYSWITE1_shot.sh -> /tmp/tp9sw1/sysview.png) shows the same
planets.shp art with NO white core — same g_chromePal composition — which
independently refutes a palette-composition cause.)

## W3 — WITNESS GEOMETRY MATCHES THE MARKER-ARM RADII, NOT ANYTHING ELSE.

The port's ONLY white fills in the system-field painter are (ui.cpp:6693)
the build-marker disc `filledCircle(d.pos, d.radius)` gated on
`camp.pendingItemFor(selected) >= 0`, (ui.cpp:6705) the no-art fallback disc,
the selection HOLLOW rect (25x24, not a disc), and the sun glow core
(255,255,243 — b=243>230, but only ~8 px at the witness scale, under the 9-px
cluster floor, and at the sun position, not on planets). kOwnerRgb[0] =
{255,255,255} (layout.cpp:61) = PURE WHITE for the player.
d.radius = colonised ? 7 : 4 (sysview.cpp:288). The witness (0.8 scale, rail
frame at x~372 vs the port's 466) clusters: ONE 82px/11x11 + THREE 22-26px/
5x6. A filledCircle(r7)=149px/15x15 and filledCircle(r4)=49px/9x9 downscaled
0.8 (nearest) give ~98px/11x11 and ~32px/7x7; measured 82 and 22-26 in 5x6 —
the r7/r4 family under a 0.8 downscale is the only radius law in the port that
lands in that neighbourhood (nothing else in the field painter draws radii 4/7
in white; the sun glow is r12/r6/r2 at warm colours).
The playtester's OWN testimony corroborates the gate: playtest-9 General-1 is
"no event popup when my FIRST SHIP BUILD was COMPLETED" — the player had a
BUILD IN PROGRESS (pendingItem>=0) on the photographed system at screenshot
time; the marker arm fires for EVERY dot of such a star, which is exactly the
complaint "white circles over everything — the planets".

## W4 — HEAD DOES NOT REPRODUCE AT SEED 5 WITHOUT A BUILD (measured).

scripts/tP9SYSWITE1_shot.sh (new): boots the port --ui --seed 5 under Xvfb,
clicks RESUME then the home star, screenshots the system view. Result
(/tmp/tp9sw1/sysview.png): THREE planet sprites drawn with art, NO white
clusters >= 9px except the 13px sun core (r2 glow, 255,255,243). pendingItem
is -1 (no build ordered) -> marker arm silent, art arm healthy. So the
repro REQUIRES a pending build; the arm-naming run must order a project first.

## W5 — THE HOME-SPHERE EXCEPTION (unexplained, tracked).

The witness has FOUR discs on FOUR bodies, and the LARGE blue sphere (the
home-orbit sprite — the right-hand detail panel shows the same blue marble as
the selected "Panacea III") has NO disc. Under the marker arm the gate is
STAR-UNIFORM (pendingItemFor(selected) reads the single PlanetState per star,
campaign.h:1077), so every dot should get a disc — the big sphere not having
one is NOT explained by HEAD's gate. Candidates: (a) the big sphere is a
background nebula record, not a dot (it has a yellow stalk in system-1, which
dots have and nebulae do not — weakly against); (b) the playtest build
(83771ca, NOT an object in this repo — `git merge-base --is-ancestor 83771ca
HEAD` fails, the push predates e809290d and the object is gone) had an
intermediate marker gate; (c) homeOrbit_ != 0 so the r7 disc rode a DIFFERENT
dot (the 11x11 disc sits on the tan body, consistent with index-0 = colonised
= r7 while the big sphere is the home-OVERRIDE art on another orbit — this
explains the r7 placement and the panel-vs-field art mismatch in ONE stroke,
but not the missing r4 on the big sphere). To be settled by the pending-build
repro (W6), which shows HEAD's disc pattern per dot.

## W6 — ARM NAMED: THE BUILD-MARKER ARM, REPRODUCED ON HEAD (the decisive run).

scripts/tP9SYSWITE1_shot.sh (new) boots the port `--ui --seed 5` under Xvfb and
screenshots the home-star system view. New witness hook `--dbg-pending-build`
(main.cpp, the --dbg-fleet-home precedent; orders item 0 via the REAL
orderProject gates, prints `dbg-pending-build star=13 pending=0`) puts a build
in progress on the home star — the state the playtester was in (General-1: a
first ship build was in progress when they screenshotted).

DIFFERENTIAL (scripts/tP9SYSWITE1_scan.py on the two runs):
  no build  (/tmp/tp9sw1): 1 white cluster >=9px = the sun core r2 glow
                            (13px, 255,255,243) — the tSYSSCR-2 F8 MEASURED
                            sun core, faithful, not a defect.
  build set (/tmp/tp9sw2): THREE clusters: 149px/15x15 = filledCircle r7 at
                            (284,285), 49px/9x9 = filledCircle r4 at (180,266),
                            sun core unchanged. Pixel diff run2-run1 =
                            EXACTLY those two discs, after-colour
                            (255,255,255) flat, art underneath overwritten.
  => THE ARM IS ui.cpp:6688-6694, the build-marker arm gated
     `camp.pendingItemFor(selected) >= 0` (the faithful port of vendor fn
     0x39a00 == -1 at 0x1a732, star-uniform because the port models ONE
     PlanetState per star). The witness cluster family (one 11x11 + three
     5x6-6x5 at the 0.8 playtest scale = r7/r4 family) is the same family
     reproduced at scale 1.0 (15x15 + 9x9). W1's "overlay arms excluded"
     inference was WRONG about the radius fit (filledCircle r7 = 149px/15x15,
     r4 = 49px/9x9 — the 0.8 nearest-downscale of 15 -> 11-12 and of 9 -> 7,
     bracketing the witness 11x11 / 5x6); F1+F3 excluded the SUN CORE and the
     SPRITE ART, not this arm, and W2 proved the art carries no white.
  => The big blue sphere WITHOUT a disc in the witness: in the HEAD repro the
     same-size blue sphere at (390,345) has NO stalk and no disc — it is a
     BACKGROUND NEBULA record (nebulae.shp, systemNebulae), not a dot; the
     witness sphere's "stalk" column is a lane dropline passing behind it
     (same pal144 211,255,8). W5 resolved without invoking an intermediate
     playtest build: 4 dots, 4 discs, star-uniform gate, consistent.

## W7 — ROOT CAUSE: THE MARKER COLOUR VIOLATES THE CITED INK LAW.

The arm's own comment cites the vendor ink law it does not implement:
0x1a756..0x1a778 = colour 0x13 + 4*T18[owner] (game.pal index; census
race-0 T18=0 -> pal 0x13 = RGB(0,42,20) dark green, tSYSSCR-9M CLOSED
census 622/622). The port instead paints `kOwnerRgb[d.owner % 7]`
(layout.cpp:61 — the CVD-safe UI palette whose entry 0 is {255,255,255}
PURE WHITE). The vendor draws this marker OVER the planet art too (disc arm
0x1a70a follows the art blit 0x1a6d8, gate kind==1 && 0x39a00==-1) — but in
dark green, so it reads as a subtle build marker; the port's white reads as
"strange white circles over everything". THE FIX = the cited ink.

RADIUS LAW (also violated, same call site): vendor 0x1a737..0x1a749 pushes
radius = WORD[item+0x17] * scale_float + ds:0x82f69 (rounding const) —
item+0x17 is the record's bbox RIGHT half-extent (third of the four half-
extent words 0x1a2f8/0x1a300/0x1a308/0x1a310 written from 0x5e14d's bbox4,
tSYS2PLANETART F4) and scale_float is the SAME item+0xf 16.16 scale the art
blit uses (= the port's artScale, 0.25 at default zoom). So the marker
scales WITH the body's art; the port's fixed d.radius = colonised?7:4 is an
invention. Witness geometry corroborates the vendor law at least as well:
rec-47 class half-extent ~24 x 0.25 = r6 (bbox 13 -> 11 at 0.8 = the 82px
cluster), rec-25 class ~12 x 0.25 = r3 (bbox 7 -> 5-6 = the 22-26px
clusters). 0x5efb8 with r!=0 takes the ellipse branch (0x5f002); r==0 takes
the degenerate point branch (0x5efd1).

UNOWNED PLANETS: the vendor indexes T18 with the RAW owner byte
(BYTE[[item+1]+0x57], 0x1a759) — garbage for an unowned planet, but no
unowned planet can pass the 0x39a00 build gate (build slots belong to the
owner), so the branch never runs in the vendor. The port keeps the
hover-text convention (0xf3) for owner<0 as a NAMED non-law default.

## W8 — FIX + WITNESS.

## W8 — FIX LANDED + WITNESSED (this iteration).

The marker arm (ui.cpp, the tSYS2-PLANETART build-marker block) now draws
per the CITED vendor law instead of kOwnerRgb/fixed radius:
  INK    chromePaletteArgb(owner>=0 ? 0x13 : 0xf3) — game.pal 0x13+4*T18
         (0x1a756..0x1a778 re-read from work/r331_disasm.txt THIS iteration:
         al=BYTE[[item+1]+0x57], imul 0x1ee stride, T18 byte at +0x12e18,
         shl 2, add 0x13; census T18[race0]=0 622/622 t9M -> pal 0x13 =
         6-bit (0,42,20) = 8-bit (0,168,80)). Unowned: the vendor indexes
         T18 with the RAW owner byte and NEVER gates on ownership (a build
         slot implies an owner per the 0x39a00 walk) — the port keeps 0xf3
         for that unreachable branch, named non-law.
  RADIUS WORD[item+0x17] * artScale: 0x1a737 fild WORD[item+0x17]; item+0x17
         is the THIRD 0x5e14d bbox word (0x1a304 mov eax,[esp+0x8] ->
         0x1a308 mov [esi+0x17]) = the bbox RIGHT extent (the blit arm uses
         +0x13/+0x15 as L/T, so word order L,T,R,B [inferred from the cited
         store order]); fmul scale_float (0x1a719, the SAME item+0xf 16.16
         scale the art blit uses) + fadd ds:0x82f69 (ROUNDING CONSTANT,
         loader-patched: static image read 0.0 in work/t73c_obj1slab.bin —
         named residue, modelled as lround) + fistp. rx==ry (0x1a77d sar 16
         pushed twice) so 0x5efb8 (ellipse fn, r==0 -> point branch 0x5efd1)
         degenerates to a filled circle. Port: radius =
         lround((mrec.left + mrec.width - 1) * artScale).
WITNESS (scripts/tP9SYSWITE1_shot.sh, seed 5, --dbg-pending-build hook added
to main.cpp on the --dbg-fleet-home precedent; runs /tmp/tp9sw2 pre-fix vs
/tmp/tp9sw3 post-fix): pixel diff = EXACTLY the two marker discs recoloured
(255,255,255) -> (0,170,81) = pal 0x13 6-bit (0,42,20) scaled 6->8 bit
[measured value (0,170,81); the +2 is chromePaletteArgb's rounding, exact
value asserted only as "not white" by the pin], and the small body's disc
grew 49px/r4 -> 81px/r5 (the record-bbox radius at artScale 0.25); the
large body's stayed 149px/r7. White-cluster census: pre-fix 3 clusters
>=9px (13 sun-core + 49 + 149), post-fix 1 (the 13px sun core, faithful
tSYSSCR-2 F8 glow). PIN: planetart_build_marker_ink_radius_tp9syswite1
(tests/test_planetart_tsys2pa.cpp P5), MUTATION-CAUGHT 2/2 (ink 0x13->0x14
FAILS, radius term +99 FAILS), suite 1069/0.
WITNESS GAP (named): the vendor's exact marker RADIUS at a known camera zoom
was not witnessed against a vendor screenshot (no banked vendor system-view
capture shows a building planet); the radius LAW is cited (0x1a737 chain) and
the port-side behaviour change is measured, but the pixel-exact vendor
marker size remains uncaptured — the white-vs-green defect (the complaint)
is closed by the ink law alone.

## W9 — DEPTH-ORDER HALF: no sort exists in producer or renderer (negative).

The renderer fn 0x1a4f8 walks its list SEQUENTIALLY: loop 0x1a85d iterates
ebx++ against the list count [win+0x800] (inc at 0x1a850, bound cmp
0x1a868/0x1a86e), and a full call-scan of 0x1a4f8..0x1a900 shows NO sort
routine (calls: asserts 0x2a428, blits 0x5d5a1/0x5efb8/0x2fe04, line fn
0x5bf71, record resolve 0x1fc34, build gate 0x39a00, helpers 0x1a8dc/0x1a954
= list count/append). The producer range 0x1bfa4..0x1d360 call-scan likewise
shows no sort (only asserts + float helpers + the list-append 0x1a338/
0x1a344 family). => THE VENDOR HAS NO DEPTH SORT for system-view bodies:
draw order = APPEND ORDER into lists A (win+0x2d3e) / B (win+0x253a), drawn
A-then-stars-then-B by frame painter 0x1d85d (0x1d893 call 0x1a4f8 list A,
0x1d89a call 0x1e698 star pass, 0x1d8a7 call 0x1a4f8 list B — already cited
in OQ-SYSSCR/_wip_tSYS2BG2). What decides who paints
later is the PRODUCER walk order (0x1d36 fn, per-record appends at 0x1a338)
— UNREAD for a depth-keyed insertion step; that is the remaining open half
of P9-SYSDEPTH (next task tP9SYSDEPTH-1). Do NOT invent a z-sort: this
negative says there is none to port; the complaint's "back planet over
front planet" must come from insertion order (or from the marker-disc
defect W8 just fixed making overlaps look wrong).

## W10 — P9-SHIPGONE half: NOT TOUCHED this iteration (rides Q10 capture).

## W11 — tP9SYSDEPTH-1: W9 IS REFUTED. THE VENDOR DOES DEPTH-SORT. (2026-12-20)

W9's negative ("no sort exists in producer or renderer") was produced by
call-scanning TWO ranges: the producer 0x1bfa4..0x1d360 and the renderer
0x1a4f8..0x1a900. THE SORT CALL SITS IN NEITHER. It sits in their CALLER, the
frame pre-pass 0x1d7dc, which W9 never opened. W9's conclusion is withdrawn.

### The pre-pass 0x1d7dc (TRIGGER: called from the window paint paths 0x15fd9,
### 0x172c9, 0x174f1, 0x1765d, 0x1b189, 0x1b21a, 0x1b271, 0x1b2d4, 0x1b39d,
### 0x1b3f8 — PREDICATE: none, unconditional; RESOLVER: the list sort).
```
1d7e3  lea ecx,[eax+0x1d36]      ecx := win+0x1d36   (list OBJ)
1d7eb  lea edx,[ebx+0x253a]                        (list B)
1d7f1  call 0x1a338              CLEAR count [eax+0x800]   (0x1a338 = mov [eax+0x800],0; ret)
1d7f6  mov eax,edx
1d7f8  call 0x1a338              CLEAR list B
1d7fd  lea eax,[ebx+0x2d3e]                        (list A)
1d803  call 0x1a338              CLEAR list A
1d808  lea eax,[ebx+0x3542] ; call 0x1a8dc          CLEAR the 4th list (count [+0x1900])
1d813  mov eax,ebx ; call 0x1bfa4                   PRODUCER fills all four
1d81a  mov eax,ecx ; call 0x1a39c                   SORT list OBJ   <-- THE SORT
1d821  mov eax,edx ; call 0x1a39c                   SORT list B     <-- THE SORT
```
0x1a338 is the list CLEAR (`mov DWORD [eax+0x800],0; ret`), NOT an append —
W9 called it "the per-record append site"; it is not (W9 mis-read). The
per-record append is 0x1a344 (`[eax+ebx*4]=edx; inc [eax+0x800]`, cap 0x200),
called from the producer at exactly 0x1c350, 0x1c9ce, 0x1c9e8.

### THE SORT 0x76ec6 (generic, element size 4 = a pointer list)
0x1a39c: `mov ecx,0x1a364; mov ebx,4; mov edx,[eax+0x800]; call 0x76ec6`
= sort(list, count=[list+0x800], elem=4, comparator 0x1a364). 0x76ec6 is a
median-of-3 quicksort (median helper 0x76e6e, swap helper 0x76e48, insertion
cutoffs at count<=10 / >=17 / >=29 / >=43 — 0x76f0c/0x76f19/0x76fee/0x7701a),
ascending UNDER ITS COMPARATOR (median helper 0x76e80..0x76ebb returns the
median element per the comparator's own ordering; partition 0x77102 advances
while cmp(elem,pivot) < 0).

### THE COMPARATOR 0x1a364 — DESCENDING BY THE FLOAT AT item+0x2f
```
1a367  mov eax,[eax]        ; a = *pa  (the display-record pointer)
1a369  mov eax,[eax+0x2f]   ; KEY A = float [item+0x2f]
1a372  mov eax,[edx] ; mov eax,[eax+0x2f]   ; KEY B
1a37e  fcomp [esp] ; fnstsw ; sahf          ; KEY A vs KEY B
1a384  jbe  0x1a38d
1a386  mov edx,-1           ; KEY A >  KEY B -> -1  (A FIRST)
1a38d  jae  0x1a394
1a38f  mov edx,+1           ; KEY A <  KEY B -> +1  (A LAST)
                           ; equal     -> 0
```
=> the list ends up ORDERED BY item+0x2f DESCENDING, and the renderer 0x1a4f8
walks it FORWARD (ebx++ 0x1a850 against [win+0x800] at 0x1a868) = **THE
FARTHEST RECORD IS PAINTED FIRST**. Painter's algorithm by depth. The hit-test
0x1a3b8 walks the SAME list BACKWARD (0x1a3da `dec edi; sub esi,4`) so the
NEAREST record wins the hover — which is now self-consistent with the already-
cited tSYS2-HOVER "last-drawn/topmost wins" law instead of merely coinciding
with it.

### WHAT item+0x2f IS (PREDICATE: the producer's body arm; RESOLVER: the store)
Producer 0x1bfe0 (called by 0x1bfa4), body arm:
```
1c299  mov edx,[esi+0x1]         ; the body's world record
1c2c2  lea eax,[esp+0xc4]        ; 3-float world position
1c2c9  call 0x530b4              ; 3x3 matrix transform -> out[0],out[1],out[2]
1c2ce  fldz ; fcomp [esp+0xcc]   ; out[2] is the DEPTH (camera-space z)
1c2da  jae  0x1c355              ; CULL unless depth > 0
1c30d  call 0x53374              ; pinhole: divides by [eax+0x8] == that same depth
1c328  mov eax,[esp+0xcc]        ; the depth float
1c33f  mov [esi+0x2f],eax        ; item+0x2f = DEPTH       <-- the sort key
```
0x53374 divides by [eax+0x8] (`53389 fld1; 5338b fdiv [eax+0x8]`), so the
third transformed component IS the perspective divisor — the same quantity the
port already computes as `czm` in fieldProject (sysview.cpp, t631-SYSZOOM law)
and already culls at `czm <= 0` (the same 0x1c2da gate, cited there as
"draw only if rotated z > 0"). Confirmed as a divisor a second time at
0x1c5d0 `fld [win+0x4f1a]*16384.0 ; fdiv [esi+0x2f]` = the sprite scale
K/depth, clamped at 0x1c5e8 (fcomp ds:0x4a2 = 6.19e+26 -> 32768.0).
LARGER item+0x2f = FARTHER = painted EARLIER = painted BEHIND.

### THE ONE EXCEPTION THE VENDOR CODES INTO THE KEY (0x1c593)
```
1c58a  mov al,[esi] ; cmp al,0x7
1c595  jne 0x1c5a3
1c597  fld  [esi+0x2f]
1c59a  fadd DWORD ds:0x8305a      ; ds:0x8305a = -1.0 (read from
                                 ;   work/ascend_payload.bin 0x8305a = bf800000)
1c5a0  fstp [esi+0x2f]            ; kind 7: depth -= 1.0  -> sorts NEARER ->
                                  ;   paints LATER -> paints ON TOP
```
A 1.0-unit nudge of the depth key, i.e. a tie-break that floats kind-7 records
just in front of anything at the same depth. Named, not ported (the port has no
kind-7 record class; see residues).

### WHICH LISTS GET SORTED, AND THE PAINT ORDER
Producer append sites and their target list (list ptrs staged at 0x1c1e1
win+0x1d36 -> [esp+0x124], 0x1c1ee win+0x253a -> [esp+0x12c], 0x1c208
win+0x2d3e -> [esp+0x134]):
  0x1c350 -> [esp+0x134] = list A (win+0x2d3e)  — the kind-4 arm (0x1c290
             `cmp bh,0x4`, the only arm reaching that append) — NOT SORTED
  0x1c9ce -> [esp+0x124] = list OBJ (win+0x1d36), marks [item+0x1f]=0xffffffff
  0x1c9e8 -> [esp+0x12c] = list B  (win+0x253a), marks [item+0x1f]=0
  (the 0x1c9a7 float compare `[esp+0xbc] - [esp+0x108]` vs 0 picks OBJ vs B)
Frame painter 0x1d85d paint order (already cited in _wip_tSYS2BG F1): list A
0x1d893 -> stars 0x1e698 -> list B 0x1d8a7 -> ... -> list OBJ 0x1d92f.
So: A unsorted (behind everything), then B sorted far->near, then OBJ sorted
far->near ON TOP of B. A body (planet = kind 1, the marker arm 0x1a72a
`cmp ch,1`) is in OBJ, so BODY-vs-BODY occlusion is decided by the 0x1a39c
depth sort — exactly the thing the playtest-9 complaint says is broken.

### PORT STATUS: THE PORT HAS NO SUCH SORT
`systemOrbits` (rewrite/src/ui/sysview.cpp:274-303) pushes one OrbitDot per
`s.planets` entry IN RECORD ORDER with no depth key at all, and the ui.cpp
field painter draws that vector in order. So the port paints bodies in planet
RECORD order, not depth order: a body that is farther from the camera can be
drawn after (over) a nearer one. That is the playtest-9 "objects don't
correctly occlude other objects behind them" complaint, and it is a real port
defect, not a marker-disc artefact. W8's marker fix was necessary but is NOT
the whole of cluster 1.

### SORT DIRECTION PROVED (comparator + partition both read, not assumed)
COMPARATOR 0x1a364 (eax=list-slot A, edx=list-slot B; list holds 4-byte POINTERS):
```
1a367 mov eax,[eax] ; mov eax,[eax+0x2f]   ; key A = float [itemA+0x2f]
1a372 mov eax,[edx] ; mov eax,[eax+0x2f]   ; key B
1a37e fcomp [esp] ; fnstsw ; sahf          ; A vs B
1a384 jbe 0x1a38d
1a386 mov edx,-1                           ; A > B  -> -1
1a38d jae 0x1a394 (edx=0)                  ; A == B ->  0
1a38f mov edx,+1                           ; A < B  -> +1
```
= DESCENDING comparator. SORT 0x76ec6 partitions ASCENDING UNDER ITS
COMPARATOR (left-hand scan 0x770fd: call [ebp-0x14]; `jg` stop, `jne` advance
= advance while cmp<0; median-of-3 helper 0x76e6e returns the median element
per the comparator's own order; insertion cutoffs count<=10 0x76f0c, <17
0x76fee, <=42 0x7701a, median-of-9 above). Ascending under a descending
comparator = ARRAY ORDERED BY KEY DESCENDING. The renderer 0x1a4f8 walks the
list FORWARD (counter at [esp+0x40]/ebx, bound `cmp eax,[edx+0x800]` 0x1a868,
exit jge 0x1a8c7) => FARTHEST ITEM PAINTED FIRST = painter's algorithm by
camera depth. The hover hit-test 0x1a3b8 walks the SAME sorted list BACKWARD
(0x1a3da `dec edi; sub esi,4`) => NEAREST hit wins — the tSYS2-HOVER
"last-drawn/topmost wins" law is now EXPLAINED, not just observed.

### WHICH LIST IS WHICH (frame painter 0x1d85d order, already cited tSYS2BG F1)
0x1d893 list A (win+0x2d3e) FIRST — NOT sorted (0x1d7dc only sorts 0x1d36 and
0x253a); the kind-4 arm (0x1c290 `cmp bh,4`) appends list A at 0x1c350 and the
renderer skips kind 4 when [win+0x504a]==0 (0x1a87f) and the hit-test always
skips it (0x1a447) — background layer (nebulae, tSYS2BG2).
0x1d8a7 list B (win+0x253a) — SORTED.
0x1d92f list OBJ (win+0x1d36) LAST (topmost) — SORTED.
Every non-kind-4 record (kinds 0 sun, 1 planet, 3 lane) leaves the producer
through the SAME tail 0x1c9a7: `fld [esp+0xbc]; fsub [esp+0x108]; jb 0x1c9d8`
— >= plane-height ([esp+0x108] = [win+0x4f16]*ds:0x83056 + [win+0x1d22],
0x1c780: zoom*0.125 + camera y) -> list OBJ (0x1c9ce, [item+0x1f]=0xffffffff),
below plane -> list B (0x1c9e8, [item+0x1f]=0). BOTH lists are depth-sorted,
so BODY-vs-BODY occlusion is the sort regardless of which list a body lands
in. [esp+0xbc]'s exact per-kind provenance is a NAMED RESIDUE (written per
kind at 0x1c3b4/0x1c623/0x1c64c/0x1c66e/0x1c690/0x1c6bc/0x1c6f8); it does not
change the body-vs-body law.

### THE SORT KEY IS THE PERSPECTIVE DIVISOR (already the port's czm)
0x1c587 `mov [esi+0x2f],eax` with eax=[esp+0xcc] = the THIRD output of the
camera transform 0x530b4 (out[2] at [eax+0x8]) — the SAME slot the pinhole
0x53374 divides by (`fld1; fdiv [eax+0x8]` 0x53389/0x5338b), i.e. the
perspective divisor. The port already computes exactly this quantity as the
`czm` term of fieldProject (sysview.cpp, the t631-SYSZOOM affine czm =
kFieldSinTilt*Yw + kFieldCosTilt*Zw + zoom) and already culls czm<=0 (the
vendor culls depth<=0 at 0x1c2da `jae skip` BEFORE storing the key). KIND-7
NUDGE 0x1c593: `fld [+0x2f]; fadd ds:0x8305a (-1.0, read from
work/ascend_payload.bin 0x8305a = bf800000); fstp [+0x2f]` = kind-7 records
sort 1.0 NEARER = paint 1.0-later. Named residue (no kind-7 class in the
port's body list).

### PORT (this iteration, tP9SYSDEPTH-1)
sysview.h/.cpp: OrbitDot gains `depth` (the vendor item+0x2f analogue = czm at
the dot's projected position); new fieldDepth() = the fieldProject czm term
(fieldProject now calls it — one source of truth); systemOrbits sets depth per
dot and returns the vector sorted DESCENDING by depth (stable_sort; the
vendor's quicksort is not stable but float depth ties are measure-zero —
stability chosen for determinism pins, named as a modelling choice).
ui.cpp field painter: the sun block is SPLIT so bodies with depth > sunDepth
paint BEFORE the sun and bodies with depth <= sunDepth AFTER it — the vendor
sun is an ordinary item in the SAME sorted list (its forced y=0 per
0x1c404/tSYSZOOM F5 gives czm = zoom exactly), so a far body must sit BEHIND
the sun disc and a near body in front. sysHoverHit/hitOrbitDot need NO code
change: the vendor hit-test walks the sorted list backward (nearest wins) and
the port already iterates the vector backward (sysHoverHit) / tie-breaks to
the later index (hitOrbitDot `<=`), which after the sort both mean NEAREST
WINS — the same list-consistency property the vendor has.
NAMED RESIDUES (not ported this iteration): (a) the OBJ-vs-B plane-height split
— the port paints ALL lane droplines before ALL bodies, while the vendor sorts
ABOVE-plane lane stubs INTO the body list (0x1c9a7 test above) so a near
above-plane stub can overlap a far body; (b) the kind-7 -1.0 key nudge; (c)
list A (nebulae) unsorted-first — the port's nebula pass already precedes
bodies, matching without a sort.

## W12 — tP9SYSDEPTH-1 PORT LANDED + WITNESSED (2026-12-20)

PORT (rewrite/src): fieldDepth() extracted as the single source of the czm
term (sysview.cpp:196; == 0x530b4 out[2] == the 0x53374 divisor == vendor
item+0x2f). OrbitDot gains `depth` (sysview.h). systemOrbits sets depth at
the LIFTED position (same (X,Y,z) as d.pos — 0x1c404 forces bit-0x10 items
to the camera plane, so the vendor's key is taken at the projected point)
and returns the vector stable_sort'ed DESCENDING by depth (the 0x1a39c/
0x1a364 law). ui.cpp painter: the sun is now an ORDINARY ITEM in the sorted
order — drawn before the first body nearer than sunDepth =
fieldDepth(cam,0,0,sysSunHeightCells(zs)) (which cancels to exactly zoom,
matching the vendor's camera-plane key), with a tail drawSun() for the
all-bodies-farther case. sysHoverHit already walked BACKWARD (0x1a3da law),
so nearest-body-wins hover falls out of the same sorted vector with no
edit. EVIDENCE-ROLE: TRIGGER = window paint path -> 0x1d7dc pre-pass (paint
presentation, not a player action — this is a PRESENTATION-law port, no
input-affordance claim).

TESTS: new rewrite/tests/test_sysdepth_tp9sysdepth1.cpp (2 pins):
fieldDepth == hand-computed czm for a 4x3 grid + monotone-in-Y; orbits
sorted descending at yaw 0.7 + deterministic. MUTATION-VERIFIED: flipping
the comparator to ascending fails 8 CHECKs (dots[i-1].depth>=dots[i].depth
x4 + determinism x4), reverting restores 1071/0. test_sysview_t410
orbit-dots test updated: colonised body now found BY planetIndex==0 (the
vector is no longer record-ordered) + new descending-order CHECK.
SUITE: 1071 tests 0 failed (was 1069).

WITNESS (port-run, not vendor): scripts/tP9SYSWITE1_shot.sh
--dbg-pending-build seed 5 -> /tmp/tp9sw1_depth/sysview.png: white census
13 px = the faithful sun-core glow ONLY (r2 fit 5x5 at 234,237); green
build markers on both bodies; no white discs. Occlusion overlap itself is
not visible in this single system (bodies do not overlap at this yaw) —
the sort is a LAW port from cited disassembly, not a screenshot-fitted fix.

RESIDUES (named, not shipped): (a) lane droplines still paint as a separate
pass before ALL bodies; the vendor sorts above-plane lane stubs INTO the
same list (0x1c9a7 arm) so a near stub can overlap a far body; (b) the
kind-7 -1.0 key nudge (0x1c9ce arm) not modelled; (c) list A (nebulae)
unsorted-first — the port's nebula pass already precedes bodies, matching
without a sort; (d) the vendor sort is unstable median-of-3 quicksort, the
port uses stable_sort (float ties measure-zero; stability keeps pins
deterministic) — named modelling choice.
