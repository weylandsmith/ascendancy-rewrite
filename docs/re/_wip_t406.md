# t406 WIP — PLANETS: OWNED-ONLY + PLANET VIEW + PROJECT SET (2026-11-16)

## F0 — SCOPE (queue row STATE.md:972 + t405 aftercare STATE.md:985)
(a) membership filter to OWNER == player AND inhabited (the owner's "displays
planets I don't own" complaint); (b) the state-17 planet view opened by a row
click, incl. the PROJECT slot SET interaction ("can't set a project on my home
planet"); aftercare: row-0 frame clips the backdrop "name" header cell.

## F1 — DEFECT MEASURED (repro, this session, scripts/t402_status_witness.sh
## OUT=/tmp/t406_repro, seed 5, Xvfb :96, pre-change build)
/tmp/t406_repro/status-open.png native grade: header "Player  (2 Planets
Occupied, 1 System Controlled)" (correct for seed 5: 1 owned star), and exactly
TWO rows — "Amoroso I (Small Husk Planet) / No Project" and "Amoroso II (Small
Husk Planet) / No Project". The campaign model has ONE PlanetState per STAR
(campaign.h:701, "per star (only owned stars use it)"); Amoroso II..N are
star-record planet NAMES (mapgen.cpp:177 `p.name = pool[i] + " " + roman(...)`)
with NO pop, NO items, NO queue — the port paints a row per name. The t249
vendor law (selfplay.md t248 PROOF 2) counts NAMED planets with
NAME+0x33 == race0, and PROOF 1 ties ownership to the star mask; the vendor
list at t1086/t1254 held colonised worlds only (104/124 colonised planets,
header 60/102). THE PORT'S statusPlanets() therefore fabricates rows for
UNINHABITED worlds of owned stars = the owner's exact complaint
("displays planets I don't own"). Selection logs the star name only
("ui status select Amoroso"), so two rows of one star are indistinguishable.
AFTERCARE visible in the same shot: the backdrop's art "name" header cell at
the left edge reads "na" — row 0's PORT frame starts at y 46 and covers the
header cell band (art header cells y~48..82 per t405 F8).

## F2 — VENDOR TABLE GROUNDING FOR THE STATE-17 SCREEN (windows.txt, verbatim,
## extracted/ascend00/windows.txt lines cited)
PLANETALLOC TYPE 7 ln1486 rect 0,0-639,479 msg 3 HELPINDEX planal; children
STATE "1 17": PLANLIST TYPE 10 ln1504 120,120-520,420 SHAPEFRAME 7 msg 0;
PLSQUARE TYPE 14 ln1520 152,120-487,375 msg 1; five TYPE-29 panels
PLRES 50/0 (7,7-114,106), PLIND 50/1 (123,7-230,106), PLPRO 50/2 (239,7-346,106),
PLPOP 50/4 (355,7-454,106), PLBUILD 51/1 (463,8-632,106) — already tabled in
ui/planetwin.h (t276). PLSQUARE children PLSQBUT0..5 TYPE 0 ln1620..1706
MOUSEFOCUS 1: y-bands 300-330, 265-295, 230-260(PLSQBUT5), 195-225, 160-190;
PLSQBUT0..4 SENDMESSAGE 0, PLSQBUT5 SENDMESSAGE 55 p1 0. NOTE the file has
FIVE distinct y-bands and TWO buttons sharing 265-295 (PLSQBUT1/2) — the table
alone cannot order the six buttons; NAMED SEAM until the consumer is read.
Backdrop candidate: 17np.shp k0 639x479 + k4 625x357 (ui-runtime.md:493,
banked not cited).
## F2b — OPEN: the vendor project-SET consumer (PLBUILD msg 51 / PLANLIST).
REFUTED-ROUTES t341(2) pins the queue WRITER census: ONLY stores of +0x52
cell / +0x54 item are fn 0x38840 0x38af5..0x38b26 (chain 0x38818->0x3875c->
0x38718->0x38753; 17 direct callers incl. UI leg fn 0x3aa0a). Selector legs
fn 0x3f130 run ONLY when [p+0x54]==0xff (caller gate 0x3ea). t342: the human
queue is PLAYER-INPUT class (vendor never auto-queues for owner 0).

## F3 — STATE-17 OPEN PATH + PROJECT-SET LAW, MEASURED FROM BANKED DISASM
planet.txt (extracted/ascend00, vendor tutorial text, verbatim):
- info00: "There are two ways to access a planet. The first is by entering
  the System Display, and then selecting the planet by clicking on it";
  info01: "Once the planet is selected, clicking on it again will take us to
  the Planetary Display." (system-view route = t410; the STATUS-LIST route:
  info05 "the ability to click on either the planet or the star to go
  directly to them" from the Planets screen — OUR route, row click -> 17.)
- info04 (PROJECT SET, the user's missing interaction): "Clicking on the
  Current Project panel ... A list of possible projects will be displayed.
  To select a project, choose it from the list, and then click on the colored
  square where the structure should be built." PLBUILD = "Project Display"
  (help.txt 1622-1628); PLANLIST/PLSQUARE helpindex 0.
QUEUE-ARM GATES (fn 0x38840 cmd0 leg, work/r331_disasm.txt verbatim, the
t341-census'd sole writer 0x38af5..0x38b26):
  0x388e2 slot byte == 0xff (queue empty)   0x388ec item < 0x27 (39)
  0x388f7..0x38922 free-pop gate: (WORD[+0x42]-WORD[+0x4c]) >= UPOP(item)
      else 0x38b92 (reject; recalc runs, nothing stored)
  0x3892a..0x38940 item == WORD ds:0x73e3c (first-table-row bound leg)
  0x38b16 item != 0x23 -> slot byte := item; 0x38b26 +0x54 := item;
  0x38af5 +0x52 := 0xffff unless flags&2 item (t341 S1 class).
  The ACC WORD +0x50 is NOT touched by the arm (reset lives at 0x39290
  completion / 0x37f8d worldgen / 0x3a153 demolish) — port mirrors.
  The CELL word the UI passes is consumed by the checker 0x3a65 leg only;
  COMPLETION always routes through the picker (t43 law, campaign.cpp
  buildPhase) — so the port's order sets item + gates, cell assignment
  stays the cited picker (the vendor's click-a-cell step is a NAMED SEAM:
  the rewrite has no surface-grid painter yet).
  REJECT SHAPE: silent (recalc + return; no sound channel — SOUNDCHANNEL 0
  on every PLANETALLOC child).

## F4 — BACKDROP GRID vs LIVE GRID (aftercare, measured numpy + native vision)
10status k0 decoded (/tmp/t405/10status-RGB.png, numpy this session):
  header cells y 48..85 ("name" x 7..~135, planet-icon cell ~136..167,
  "size and type" from ~175, wide third cell to 618; HLINEs y48/49/51/83/85
  span 612 px); row dividers y 117/119,151/153,185/187,219/221,253/255,
  287/289/291 = pitch 34 DECORATIVE GRID (seven empty cells, size-ladder
  icons per cell); bottom arrows y 425..478.
  The LIVE t3 capture (planets_header_t1086_after_open.png) shows the
  SELECTION markers at pitch 112.8 (t402 law) — the runtime list draws its
  OWN rows over the art, one row = 3 art cells. => the art grid is NOT the
  row law; the header cells (48..85) ARE (native-vision: "name" leftmost,
  2x crop confirms). THE t405 AFTERCARE DEFECT: port rows top 46 -> row 0's
  dark frame paints OVER the "name" cell (renders "na"). FIX (measured):
  rows top 117 = the first art divider line (t3 capture: table top border
  native y 117.2, marker centres 135.6/248.8/360.8 vs pitch-112-from-117
  centres 136/248/360 — EXACT +-0.4). Text columns move to the art's:
  sphere x ~140 (icon cell), line1/line2 x ~180 ("size and type" column).

## F5 — LEDGER TARGETS FOR THIS ROW
- membership: statusPlanets + statusHeaderFor must count INHABITED owned
  planets (pop>0 analog of the vendor owner byte + NAMED filter, t248
  PROOF 2) — the port currently emits one row per star-record NAME
  (Amoroso II..N have no PlanetState) = "displays planets I don't own".
- new pure module ui/planetview.{h,cpp}: screen-17 composition (reuses the
  t276 panel table), project LIST law (research-gated, item<39), order gate
  (free-pop cmd0), Campaign::orderProject thin setter (pendingItem only;
  completion keeps the cited picker).
- statuslaw: kScreenPlanet=17 joins the known set (row-click opens it; the
  rail never does — no rail button targets 17, t405 F1).

## F6 — 17np.shp k0 DECODED (tools/shp_pngdump + game.pal, native vision)
/tmp/t406_17np0.png (639x479): FIVE framed panel boxes across the top strip
(borders land on the PLRES/PLIND/PLPRO/PLPOP/PLBUILD windows.txt rects) over
a full-size black field with an outer frame; k4 (625x357) is a near-empty
dark record. => k0 IS the PLANETALLOC backdrop candidate (prefix law +
size + panel-border agreement; the panel rects are the CITED part, the
binding stays [inferred] per the ui-runtime naming caveat). The planet
surface grid (PLSQUARE) is NOT in the art — runtime-drawn (help.txt: "the
planet's surface is divided into individual squares... Orbital items ...
only visible when hilighted") => the port's surface-grid painter is a named
seam; the state-17 screen ships backdrop + panels + project list.

## F7 — STATUS ROW LAYOUT, MEASURED ON THE t3 CAPTURE (numpy, 1.25x)
Table border HLINEs at capture y 146 (=native 116.8, top) and 572..579
(=457.6+ bottom) — CONFIRMS kStatusInterior top 117, not 46. Row-0 content
runs (native x): selection marker 64..69; system name (cyan) 206..258;
planet text column starts ~260; the big sphere art 74..182 overlaps the
icon cell + name column (the vendor paints the sphere BIG left of centre).
ART HEADER CELLS (10status k0 numpy): "name" x 7..135, icon cell 136..167,
"size and type" 168..~297, third cell to 618; cells y 48..85.
=> PORT LAW CHANGES THIS ROW: kStatusRowsTop 46 -> 117 (kills the "na"
clip); row text moves into the art columns (sphere in the icon cell region,
lines at x >= 175); row 0's dark FRAME fill must not paint the header band
(rows start below y 85 anyway).

## F8 — IMPLEMENTED + PINS + WITNESS (this session)
Code (rewrite; suite 356->360/0):
- statuslist.cpp statusPlanets + statusHeaderFor: ONE COLONISED PLANET per
  owned star (the port's PlanetState is per star; the old per-star-record-NAME
  loop emitted "Amoroso II" etc. = D13 "displays planets I don't own").
  Vendor basis: t248 PROOF 1/2 (owner byte set == colonised; header counts
  NAMED+owner). Pins updated with a regression fence (old shape > new count).
- statuslist.h kStatusRowsTop 46->117 MEASURED (F4/F7): kills the t405
  aftercare "na" clip; row text/sphere/marker moved into the art's columns
  (marker x62, sphere centred in the icon cell 136..167, text x 200, bands
  x380). Row frame starts x 60.
- NEW ui/planetview.{h,cpp} (pure; run_tests): PlanetView readout (title via
  the shared statusLine1 assembly, pop/used/cap, gauge selectors, project +
  days, noFreePopulation = the 0x508da predicate); projectOptionsFor
  (REQUIRES-gated, table order, item<39; free-pop is an ORDER gate not a
  list filter); projectOrderable (cmd0 gates 1/2/3); PLANLIST hit-map
  (rect verbatim ln1504, PORT pitch 24 named seam).
- Campaign::orderProject (campaign.h/cpp): arms pendingItem iff queue empty
  && item<39 && freePop >= UPOP; acc word untouched (resets 0x39290 law);
  silent false = vendor reject shape. Completion picker unchanged (t43).
- statuslaw: kScreenPlanet=17 joins the known set (screenKnown/shapeLib
  17np.shp); NO rail change (no button targets 17 — t405 F1). t388 pin
  re-scoped: no-clamp pinned on 13/99; 17 asserted known.
- ui.cpp: row click -> screen 17 ("ui status select <planet> -> planet view
  (state 17)"); state-17 painter (17np k0 backdrop + panel frames +
  readout + PLBUILD slot text); PLBUILD click toggles the PLANLIST; list-row
  click -> orderProject ("ui planet project <planet> <item> (ordered|
  rejected)"; ordered closes the list).
PINS test_planetview_t406.cpp x4 (hitmap; gates incl. silent-reject-leaves-
state + queue-busy + domain 39; list membership incl. Interstellar-Trucking
absent; readout + rows-top fence + screenKnown 17).
WITNESS scripts/t406_planetview_witness.sh VERDICT PASS: one row per owned
star; row click opens 17; PLBUILD opens the list; "Amoroso I Factory
(ordered)". NATIVE VISION GRADES: status-open — ONE row "Amoroso I (Small
Husk Planet)", art "name"/"size and type" headers FULLY VISIBLE (clip fixed);
planet-view — title/pop/gauges/project panel + 8-item gated list readable.
REMAINING DEFECTS (honest, banked for t411+/t410): (a) the 17np backdrop
paints a flat green field (palette/key seam — same class as t388's
luminance-ramp note); (b) the PLANLIST overlaps the readout text (PORT list
placement; vendor PLANLIST rect is ln1504 verbatim — the readout position is
the PORT's, PLSQUARE grid unimplemented); (c) the decorative 34px art grid
still shows through where our 112px rows don't cover (vendor does too — the
live capture shows the same empty cells); (d) no surface grid / orbital
squares (PLSQUARE seam, F6); (e) Esc from 17 goes to the MAP (escapeToMap
law) — the vendor returns to the opener [unmeasured; t410 will pin the
chain depth].

## F9 — LEDGER (strict-close)
Closes NOTHING: no OQ row owns D13 chrome/function rows (checked
OPEN-QUESTIONS rows touched by t402..t405 — same disposition). The owned-
only list, the planet view, and the project SET are D13 queue-row t406
deliverables, witnessed by F8, dispositioned when the OWNER re-plays. OQ-027
still awaits the user's final audio verdict. No REFUTED-ROUTES additions
needed (no dead route was re-tried; the t341/t342 writer census was REUSED
as banked law, not re-run).

---
# tPLACE-1 CORRECTION TO F3/F2b (2026-11-30, this session) — the F3 reading
# of fn 0x38840 was INCOMPLETE and is superseded for the placement question.
# Source: work/r331_disasm.txt (objdump of work/ascend_restored.bin), verbatim
# addresses below. No re-census performed (t341(2) respected): this reads the
# ALREADY-CENSUS'D writer fn's internal dispatch, which the census did not cover.

## P1 — fn 0x38840 SIGNATURE AND DISPATCH [verified from disasm]
  EAX = planet rec (-> ESI); EDX = CELL WORD (word-saved 0x38852, re-read
  0x388a2); CL = CMD BYTE (dispatch 0x38b8a cmd0 / 0x388ba / 0x388c3 / 0x388c9);
  BL = ITEM BYTE (saved 0x3884c to [esp+0x20]).
  ENTRY GATE 0x38857: if cell == 0xffff then 0x3887c `je 0x38b92` REQUIRES table
  field6 bit 0x2 SET AND cmd == 2 (0x38882 jne->reject). So cell==0xffff is legal
  ONLY for bit-0x2 (cell-less/orbital) items via cmd 2; a REAL cell (!=0xffff)
  passes freely for any cmd.
  0x3888f: [esp+0x18] := (cell < U16[rec+0x18]) - 1  (cell-in-range flag).
  0x388a7-0x388b8: EDI := U32[rec+0x10] + (cell==0xffff ? 0 : cell*4)
    => THE QUEUE SLOT IS PER-CELL, STRIDE 4. Slot layout:
       +0 u32 (item byte at bits 24-31; 0x38c3b reads U32[slot+1]>>24)
       +1 u8  item id (0xff = empty)
       +2 u16 acc/build flags: bit0, bit1, bit2 set at 0x38a92/0x38b6f family
       +3 u8  written 0 at 0x38999/0x38b60
  CMD DISPATCH: cmd<1 -> 0x38b8a (test cl: cmd==0 -> 0x388e2 ARM leg; else
  reject). cmd<=1 -> 0x389be (CANCEL leg). cmd<=2 -> 0x38a38. cmd==3 -> 0x38a9f
  (PLACEMENT leg, below). cmd>3 -> 0x38ba4 + return -1.

## P2 — THE +0x52 WRITER IS THE HUMAN PLACEMENT LEG (cmd 3) [verified]
  0x38af5 writes +0x52 := 0xffff UNCONDITIONALLY, then 0x38b0e
  `+0x52 := ax (the passed CELL)` executes ONLY when the item-table WORD
  flag 0x2 is CLEAR (0x38b05 `and al,0x2` / 0x38b0c `jne` skips the store).
  => LAW: for items WITHOUT bit 0x2 (surface items) the ORDERED cell is stored
  TWICE: +0x52 := cell (0x38b12) AND the per-cell slot 0x38b1b
  `BYTE[edi+0x1] := item` where EDI = slotbase+cell*4 (item 0x23 exempt from the
  slot store). For bit-0x2 items (cell-less/orbital) +0x52 stays 0xffff and no
  slot is reserved. PLACEMENT IS THEREFORE RECORDED AT ORDER TIME, not at
  completion — the vendor's human click sticks by construction.
  So the human click's cell DOES reach the record — F3's "completion picker's
  domain" claim is wrong for surface items: the cell is recorded at order time
  in the per-cell slot, NOT at completion time.
  0x38a13/0x38a19 (cancel leg): clearing only resets +0x52/+0x54 when the
  cancelled cell matches.

## P3 — THE cmd-2 SUB-LEG (0x38a3a) AND THE VALIDATOR [verified]
  Dispatch resolved precisely: 0x38b8a handles cmd==0 (ARM); 0x389be handles
  cmd==1 (CANCEL); BOTH cmd 2 and 3 enter 0x38a38, where `je 0x38a9f` (flags
  from cmp cl,3) sends cmd==3 to the placement leg and cmd==2 falls through.
  cmd==2 sub-leg 0x38a3a: 0x38a55 `jne` -> if item flag 0x2 is SET (orbital /
  cell-less item) jump 0x38a9f, i.e. VALIDATION IS SKIPPED; when flag 0x2 is
  CLEAR (surface item) 0x38a60 loads BX := the passed CELL and 0x38a65 calls
  fn 0x3830c(rec, cell) — return 0 => REJECT 0x38b92. Then 0x38a72 slot flag
  bit0: clear -> 0x38a9f; set -> item must == 0x23 else reject; 0x38a92 slot
  flag bit2 clear -> 0x38a9f else reject.
  FLAG 0x2 SEMANTICS [inferred from the three sites]: bit 0x2 of item-table
  WORD (item*0x28 + 0x73e46) == "needs no surface cell" (orbital): entry gate
  0x3887c REQUIRES it set when cell==0xffff; P2's +0x52 store requires it
  CLEAR; the validator call requires it CLEAR.
  ## OPEN: fn 0x3830c = the CELL-LEGALITY validator for an ordered surface
  ## cell = prime candidate home of the RED/BLUE/GREEN terrain-boost law.

## P4 — THE BOOST LAW IS THE T35 CLASS-CELL BONUS, INDEPENDENTLY WITNESSED
  Recalc FUN_00038ba4 (work/r331_disasm.txt, verbatim): for each item it calls
  fn 0x3958c(rec, itemId) -> the item's CELL index, then reads the slot flags
  WORD [slotbase + cell*4 + 2] bit 0 (ACTIVE) before counting
  (0x38d57/0x38d61 for item 12, 0x38d92/0x38d9c for 13, 0x38dcd/0x38dd7 for 14
  — the three doubler items; and 0x38cc4/0x38cce, 0x38cde/0x38cf2,
  0x38d07/0x38d17 for the +1 class bonuses). Bonus classes (income-law.md S
  lines 31-33, already cited): IND +1 iff slot cls==2; PROS +1 iff cls==3;
  RES +1 iff cls==4.
  EDGE-COLOUR law (planets-ui.md S14, verified asm 0x3bbd6..0x3bc52): class
  2 -> pal 117 RED, class 3 -> pal 146 GREEN, class 4 -> pal 255 BLUE.
  ITEM CHANNELS: Factory = IND, Laboratory = RES, Agriplot = PROS.
  ==> USER D38 LAW (red->Factory, blue->Laboratory, green->Agriplot) IS THE
  T35 CLASS-CELL BONUS LAW. Two independent witnesses (vendor asm + 2026-11-30
  playtest) now agree on the class->channel mapping and on the colour->class
  mapping. This is a CORROBORATION, not new measurement of the +1 magnitude.
  ==> THE DEFECT IS THEREFORE PLACEMENT, NOT ECONOMY: the port already applies
  the class bonus, but assigns the cell itself (T40 "lowest free cell on
  completion"), so the player's chosen terrain never reaches the economy.

## P5 — THE FULL HUMAN ORDER CHAIN, CALLER SIDE [verified, fn 0x3aa0a msg legs]
  PLANETALLOC widget fields: +0xab BYTE = selected item (0xff none),
  +0xae WORD = selected CELL (0xffff none), +0xb0 WORD = ship-item cell latch.
  msg 0x1c01 leg 0x3b3b6: item := [w+0xb2] (list row), cell := [w+0xae].
    (i) cell==0xffff leg 0x3b3d6: item flag bit 0x2 must be SET (0x3b3fc je
        0x3b4ab) -> 0x3b411 call fn 0x38840(rec, EDX=0xffff, ECX=2, BL=item),
        accept-clear [w+0xab]:=0xff at 0x3b419. CELL-LESS ITEMS ONLY.
    (ii) CELL-SELECTED leg 0x3b425: 0x3b43d call CHECKER fn 0x3830c(rec, EDX=
        item) — LEGAL == return -1 (0x3b442 `cmp eax,0xffffffff; jne 0x3b487`
        -> reject-and-clear). item 0x17 latches [w+0xb0] := cell (0x3b45d).
        0x3b482 call fn 0x38840(rec, EDX=[w+0xae] CELL, ECX=2, BL=item).
        0x3b487 unconditional [w+0xab]:=0xff.
  ==> THE HUMAN BUILD ORDER IS CMD 2 WITH THE CLICKED CELL IN EDX. cmd 2 enters
  0x38a38, falls through the validator leg and lands on the placement leg
  0x38a9f, which stores +0x52 := cell (0x38b12) AND BYTE slot[cell]+1 := item
  (0x38b1b, item 0x23 exempt). cmd 3 (0x3a3f0/0x3a455/... callers) jumps
  straight to 0x38a9f, SKIPPING validation.
  CMD 0 (0x388e2) is a DIFFERENT command: it reserves a cell for an item
  directly (slot+1 := item 0x38948, slot+2 flags |= 1 @0x38958) and does NOT
  touch +0x52/+0x54 — it is NOT the build queue arm. The queue arm is cmd 2.
  fn 0x38718 (chain 0x38818->0x3875c->0x38718) dispatches on incoming ECX:
  ECX==-1 -> cmd 0 (0x38731), else cmd 2 (0x3873f) — and it only fires when the
  target slot is EMPTY (0x38725). fn 0x3875c = the candidate-collector picker
  (enumerate cells, checker 0x3830c, collect, 0x7824f draw) used by fn 0x38818
  and the AI selector callers 0x3f344/0x3f481/0x3f747/...
  COMPLETION TAIL (fn 0x392a2 leg, 0x3913b..0x3917a) [verified]: reads +0x52,
  indexes the slot, tests the slot's CLASS byte rock bit (0x39149/0x3914b);
  rock path clears the bit (0x39156) + frees slot item (0x39164) + free-tech
  grant; NON-rock path 0x3917a `or BYTE [slot+2],0x1` = ACTIVATE THE RESERVED
  SLOT. +0x52 := 0xffff reset at 0x39290. fn 0x394d8 (the per-turn cost probe,
  called 0x390a3 with EDX=+0x52) reads slot[cell]+1 for the pending item id
  (0x394f1/0x394f4) — i.e. the vendor's own cost calc already keys off the
  ORDERED cell.

## P6 — PORT WIRING SHIPPED THIS ITERATION (tPLACE-1)
 - PlanetState.pendingCell (+0x52 analog, -1 == 0xffff) + Campaign::pendingCellFor.
 - Campaign::orderProject(star, item, cell = -1): stores the cell when the item
   table flag bit 0x2 is CLEAR (0x38b12 polarity), else -1.
 - buildPhase completion: `orderedOk ? ordered : drawItemCell(ps)` on BOTH the
   dig leg and the surface leg; orderedOk = in cellClasses range AND (surface
   item => cell < surfaceCells). +0x52 reset at completion (0x39290).
 - ui.cpp: the cell-selected leg 0x3b425 passes `hit`, the armed-cell leg passes
   `planetCell`; both log `cell N class C` (the class is the byte the tile EDGE
   COLOUR law renders, planets-ui.md S14 — so a witness can grade the user's
   red/blue/green law without a second model read).
 - campaign.cpp logs `build complete star S item I cell N` at completion
   (console-only witness hook).
 - PINS tests/test_placecell_tplace1.cpp x6 (suite 685/0): click sticks to
   completion; cell-less order still uses the picker; class2->IND +1; class4->
   RES +1; class3->PROS +1 (each against a same-seed class-0 control, and each
   asserting the OTHER channels do not move); the AI selector arms with
   pendingCell == -1. Seeds: the frontier of legal cells on a fresh home planet
   covers only part of {0,1,2,3,4} — seed 2024 {0,1,4}, seed 11 {2,3,0}
   (tests/probe_tplace1_cells.cpp).
 - MUTATION-VERIFIED: (A) forcing the completion to always drawItemCell ->
   10 failures incl. the click-sticks pin; (B) deleting the class-2 +1 leg ->
   exactly the red/IND pin. Both reverted; suite re-run green.

## P7 — END-TO-END WITNESS (scripts/tPLACE1_witness.sh) VERDICT PASS
Xvfb :97, seed 5, `--ui --campaign 160`. Chain: RESUME -> STATUS -> row 0 ->
planet view -> walk tile centres to the first BUILD-popup cell -> Build bar ->
PLANLIST row 0 (Factory) -> Esc Esc to the map (NEXTTURN's STATE is "1 1",
map-only) -> pump NEXT TURN to completion. Log lines (verbatim from the run):
  ui planet popup build cell 5
  ui planet project Amoroso I Factory (ordered armed cell 5 class 0)
  build complete star 13 item 0 cell 5
=> the ordered cell 5 is the completed cell 5, and the class the order logged
matches the app's own `ui planet classes` array at index 5. Screenshots in
/tmp/tplace1_shots (popup-build, list-open, after-order, completed).
NOTE the earlier `--campaign 1` run silently capped the run at turn 1, which is
why the completion line never appeared — a harness instrument, not law.
