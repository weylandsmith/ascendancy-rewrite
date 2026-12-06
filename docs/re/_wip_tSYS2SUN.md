# tSYS2-SUN — D43 item 3: SUN-AS-OBJECT + planet orbit geometry (WIP)

## Assignment
Vendor system field draws the SUN as an OBJECT on the grid with a grid line
(stalk) under it, planets ORBIT it; the port draws the sun as a fixed header
disc only + an INVENTED golden-angle spiral for planets (sysview.cpp
systemOrbits r=3+2*i). RE from banked material + t338 capture (no new
capture), then port.

## SITTING CHECK (first act)
live-timeline 10,709,276,706 B tail-scan 847 recs max turn 1086 == banked
max; no USER: line after D11. No new sitting; assignment stood.

## F1 (MEASURED, t338 capture + its own save 56.sav) — THE SUN IS THE DISC
CENTRE AND CARRIES A STALK LIKE THE PLANETS.
- Capture work/r1/dbg-t338-20261107-224027/10_state16_screen.png; its save =
  save/56.sav (state_hist.json S_state16 entry, B=0x2bc3e4 H=0x88).
- Header name ink (pal19 band x500..610 y8..22, scripts/tSYS2sun_probe2.py):
  6 glyph runs x515..546 = 6-char star name; the t338 session star = Icarus
  (tSYSSCR-1 F: header name "Icarus", Red Dwarf type 12).
- Yellow stalk extraction (scripts/tSYS2sun_probe4.py, pal144-family columns
  >=6 px inside BatModeWnd): 8 stalk clusters. The SUN stalk = column x236
  ytop 248 ybot 322 — its bottom projects through the F9 camera law
  (H=-4.50 B=15831.7 DC=48.60 s0=0.04843 cx=238) to PLANE (-0.126,-0.111) =
  THE DISC CENTRE (0,0) within 0.13 cells. The sun's warm-core centroid is
  (234.0,237.4) (tSYSSCR-2 F8) = the top of that stalk. THE SUN IS AN OBJECT
  AT PLANE (0,0) FLOATING AT A LIFT WITH A STALK — user wording confirmed at
  measurement.
- 7 PLANET stalk bottoms (x,ybot -> plane cells, F9 camera):
  (143,265)->(-7.13,+10.14) r12.40 | (163.5,275)->(-5.47,+8.04) r9.72 |
  (179,284)->(-4.15,+6.28) r7.52 | (204,448)->(-1.51,-13.61) r13.70 |
  (217.5,364)->(-1.36,+0.95) r1.66 | (244,301)->(+0.41,+3.22) r3.25 |
  (395,278)->(+11.33,+7.44) r13.55

## F3 (MEASURED this iteration, probe4 + disasm read) — THE 8 YELLOW
## STALK-COLUMN CLUSTERS SPLIT INTO 6 VERTICAL STALKS + 2 DIAGONAL LANES.
- Column clusters (pal144-family): x141..145 with ybot CASCADING 177->265 =
  a DIAGONAL streak (not a stalk); x393..397 cascade ybot 278->226 = another
  DIAGONAL. The verticals: x163..164 ybot 275, x178..180 ybot 284, x203..205
  ybot 448, x217..218 ybot 364, x236 (SUN) ybot 322, x244 ybot 301.
- The diagonals = STAR LANES to neighbouring systems exiting the view —
  D43 item 4 ("star lanes + red enemy links NOT DRAWN [in the port]")
  corroborated IN THE SAME CAPTURE: the vendor draws lane strokes from the
  system centre toward off-view neighbours. (Item 4 evidence banked; the
  lane ENDPOINTS law = item 4's own task.)
- So the F8 "7 planet stalk bottoms" list wrongly included the two lane
  ends (143,265) and (395,278). TRUE stalk bottoms this capture: (163.5,275)
  (179,284) (204,448) (217.5,364) (244,301) + SUN (236,322).
- Icarus has 4 planets (56.sav) but 6 vertical stalks -> 2 extra stalks =
  the kind-2 SHIP items (item builder loop 3, F4/disasm 0x291b4: ships at
  DAT 0x3a095 stride 0x162, filter [obj+0x54]>>16 != -1 AND byte[obj+0x58]
  == 5) or neighbouring-star kind-0 items — unresolved, see F5.

## F5 (MEASURED 56.sav, probe7c + pool-record dump) — KIND-1 STALK ITEMS =
## STAR-LANE RECORDS (stride-39 pool ds:0x16147, count ds:0x177d3=58), NOT
## PLANET DROPLINES. Raw rec0: two u32 pointers (0x255bc5, 0x256825 = STAR
## RECORD addresses: star name grid 0x255be1+96k, so p+8 = name-0x14 = the
## star's own xyz triple) + SIX f32 at +8..+0x1c = TWO world points that are
## EXACT NEGATIONS of each other (rec0: (-1845.8,+30.2,-1214.8) vs
## (+1833.8,-30.2,+1214.8)) + mask byte +0x20 + flag +0x21. The projector
## kind-1 arm (0x285fa) projects BOTH points and draws the LINE = the two
## DIAGONAL yellow streaks in the capture (F3). Mask byte ds:0x89324 read
## 0x00 in 56.sav (writer 0x21aa6 dl=1<<(race|0xff) — SEAM: mask read vs the
## two visible lanes unreconciled; the mask writer may not have run in this
## session). STAR-LINE = D43 item 4's lane law source, QUEUED as the next
## slice (lane endpoint cached-float space is NOT the strategic xyz space —
## +-1845 vs star |coord|<440 — needs its own measurement).
## THE ORBIT-PAIR HYPOTHESIS IS REFUTED AS THE STALK SOURCE: probe6 across
## all 20 t338-bank saves (turn 1086 all): (pair-star_xy) fitted to the
## vertical stalk bottoms gives angle spread 247 deg at EVERY save (no single
## yaw), scale 0.00594+-0.0006. The planet stalk bottoms are NOT the galacto
## orbit pair minus star xy. PLANET POSITION LAW FOR THE FIELD = OPEN SEAM
## (candidates: the stride-39 pool world structs, or a per-star planet table
## not yet located; the port's golden-angle spiral stays as-is, NAMED).

## F6 (MEASURED, t338 capture column census x233..239 y230..330) — THE SUN
## STALK: column x236 carries SIXTY-NINE PURE pal144 (211,255,8) px from
## y~248 DOWN TO y=322; neighbours x233..235/237..239 carry only the warm
## disc colours (255,x,x reds/whites) — THE SUN DISC HAS ITS OWN 1-px YELLOW
## DROPLINE, identical colour to the planet stalks, from the disc bottom to
## the plane point (236,322) which projects to plane (-0.13,-0.11) = THE DISC
## CENTRE (F1). Disc core centroid row 237.4 (tSYSSCR-2 F8); first pure
## stalk px row 248 = 10 px BELOW the core = the disc overpaints the stalk
## top (draw order: stalk UNDER disc). THE PORT DEFECT (D43 item 3): the
## port draws the sun as glow circles at the lifted position (ui.cpp
## fieldProject(0,0,kSunLiftCells)) with NO stalk. PORT FIX: vertical
## pal144 line sun-pos -> fieldProject(0,0,0), painted BEFORE the glow
## circles (vendor overpaint law). MEASURED anchors: stalk px x236 y248..322;
## port sun core row 238.5 (F9 gauge kSunLiftCells=5.4) + glow r12 -> stalk
## visible from ~250, matches the measured 248 within 2 px.

## PORT STATUS (this iteration)
- LANDED: sun stalk (F6 law) in ui.cpp system-view field paint + pins.
- NAMED SEAMS LEFT OPEN (honest): (a) the per-planet FIELD position law (the
  golden-angle spiral is the port's own, NOT vendor; vendor stalks exist per
  body but their source records are unresolved — F5 refutation); (b) star
  LANES (the diagonal kind-1 lines) = D43 item 4, next slice; (c) mask byte
  ds:0x89324 read-vs-visible-lanes contradiction (F5).

## F4 (READ, work/r331_disasm.txt 23181..23250) — STATE-16 ITEM BUILDER
## FUN_00028fc0 THREE LOOPS (kind byte = item+4, item stride 0x15):
- LOOP 1 stars: count ds:0x16145 (word), record = 0x13bc5 + i*0x60 (the STAR
  table), skip iff BYTE[star_rec+0x15]==0, then visibility call 0x22304
  (esi=star rec); visible -> KIND 0 at item+4; invisible-but-debug -> KIND 2
  copy. Star xyz = record+8 (name-0x14) — kind 0 projects src+8 (0x28538 arm
  of FUN_000284bc: `mov eax,[esi]; add eax,8; call 0x53324`).
- LOOP 2 STALK ITEMS: count ds:0x177d3 (word), record = 0x16147 + i*0x27
  (stride-39 pool = the star sub-struct pool star name+0x10 u32[3] points
  into), filter BYTE[rec+0x20] & ds:0x89324 (mask byte), KIND 1. Projector
  kind-1 arm 0x285fa projects TWO points: [ebp+0]+8 and [ebp+4]+8 through
  the pinhole (0x53324/0x53374, zoom wnd+0x102, origin wnd+0x574/+0x576)
  and draws the LINE item = THE YELLOW STALK. => the planet stalk endpoints
  are TWO WORLD-XYZ POINTERS stored in the stride-39 pool record at +0/+4.
- LOOP 3 ships: 0x3a095 stride 0x162, [obj+0x54]>>16 != 0xffff (parent
  valid) && BYTE[obj+0x58]==5, KIND 2.
=> THE PLANET FIELD POSITIONS DO NOT COME FROM THE ORBIT PAIR DIRECTLY —
they are pointers in the per-star stride-39 pool records. THE ORBIT-PAIR
HYPOTHESIS (pair - star_xy) IS REFUTED AS THE DIRECT SOURCE (probe6: angle
spread 247 deg at every save in the t338 bank, scale 0.00594+-0.0006 — no
single yaw fits; the turn counter read at 0x254e10 WITHOUT +0x88 member
offset was a BUG in probe6, turn=0 spurious — but the pairs were IDENTICAL
across all 20 saves anyway, so the angle mismatch is real at save time).

## NEXT (probe 7)
- Dump Icarus's 3 stride-39 pool records (star name+0x10 u32[3], member
  = value+0x88): decode +0/+4 pointer targets (world-xyz structs, 16-byte:
  +8/+0xc/+0x10 f32 per F4 kind-5 note) and float pairs; match against the 6
  observed stalk bottoms (plane coords, F9 camera) x some scale; find what
  ds:0x89324 mask filters.
- Check turn counter at member 0x254e98 (phys+0x88 law) for the real turn.
- The stride-39 pool record +0x20 mask byte value per planet + ds:0x89324
  value in 56.sav.
- THEN the port: replace the golden-angle spiral in sysview.cpp
  systemOrbits with the pool-record law; sun = object at plane (0,0) with a
  stalk + suns.shp disc; keep the header disc (already law'd tSYSSCR-7 F15).

## F2 (MEASURED, 56.sav via pointer law) — Icarus geometry + THE RADIAL LAW
- Icarus star_xy (name-0x14 f32[2]) = (218.97, 248.76); 4 live planets
  (pointer law target+0x88+0x24 = name; pair f32 x name+0x57, y name+0x5f):
  I: pair(-170.5,-879.6) rel(-389.5,-1128.4) |rel| 1193.7
  II: pair(-648.0,1029.0) rel(-867.0,780.2) |rel| 1166.3
  III: pair(-857.9,1312.5) rel(-1076.9,1063.7) |rel| 1513.7
  IV: pair(-122.7,660.7) rel(-341.7,411.9) |rel| 535.2
- RADIAL MATCH (sorted): {535.2,1166.3,1193.7,1513.7} / observed stalk r
  {3.25,5.76,7.56,9.72} = ratios 164.7 202.5 157.9 155.5 — FOUR stalks match
  the four planets' STAR-RELATIVE radii (the 202.5 pairing is suspect; the
  5% spread is the camera-fit residual, NOT noise: F9 chord residuals are
  +-12 px = +-2 cells near/far rows; the near stalk (204,448) is the most
  depth-sensitive).
- ANGLE: obs - rel-angle = 157.3 / 166.5 / 158.2 / 162.7 deg — NOT constant
  at 56.sav. HYPOTHESIS (banked turn-law): the shot predates 56.sav; the
  per-planet dtheta/turn (banked samples r544 -13.5 deg/turn, r2216 -0.81;
  w*r^2 ~ const) over 1 turn moves the four planets ~ -1.0/-6.8/-6.4/-1.9
  deg — the SAME ORDER as the 9-deg spread. PROBE 6 resolves: sweep saves
  41..60 for the turn where the four angles align to ONE global yaw.
- Falsified alternative: raw pair (galacto-centric, no star subtraction)
  gives radii 907..1551 — no match (probe5 top fits were 2-planet
  coincidences at arbitrary scale).

## NEXT (probe 6)
- Sweep 56/55/54/.../41.sav + autosave: per save compute Icarus rel vectors,
  fit single yaw + single scale to the 4 best-matching stalks (ranks by
  radius order are fixed: obs r3.25=IV, 5.76=?, ...), report angle spread +
  scale per save. Expect ONE save (the turn the screen showed) to collapse
  the spread to ~0 and fix the SCALE = cells per orbit-unit (candidate
  1/164, test if scale = R_cells/max-rel or a constant).
- Then: which 7 of the 8 stalks are PLANETS vs SHIPS (kind-1 items include
  ships per FUN_00028fc0/0x284bc F4 law; ships at 0x13bda stride 0x60).
- Then the SUN ART record + stalk law from FUN_000284bc disasm (kind-1 item
  two projected endpoints; sun = kind-1 item at plane (0,0)).
- PORT: replace the golden-angle spiral in sysview.cpp systemOrbits with the
  measured law (needs orbit-pair + star-xy data in the port model — check
  what Campaign/Galaxy carries; add orbit pair to PlanetState if absent);
  draw the sun stalk + field sun object.
