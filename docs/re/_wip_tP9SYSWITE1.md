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
