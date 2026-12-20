# tSHIPLIST-CAP2 — WIP (item-23 Ship row + label-call args + one non-blank frame)

Task: STATE.md NEXT ACTION tSHIPLIST-CAP2. Parent docs:
docs/re/_wip_t631SHIPLISTCAP1.md (C1..C10), docs/re/_wip_t631SHIPLISTALIGN.md
(F1..F19). Ledger row: OQ-SHIPLISTALIGN.

## C0 PRE-FLIGHT THIS ITERATION (2026-12-19 late)
- SITTING CHECK: live-timeline.jsonl last 480 MB = turn 1086 ONLY (wall
  07:58..22:18 same turn, 20 save files) — the rig is the idle production
  loop on the recorded campaign, NO new sitting, r1_t85g_sitting.py not owed.
  Assignment stands.
- W2' REFRAMED (MEASURED this iteration, PIL + vision on
  work/r1/dbg-tSHIPLISTCAP1a1-20261219-212419/13_after.png and 10_planet.png):
  the C8 "86% pure black" reading is NOT a broken grab path. The frames are
  ALIVE (starfield, planet globe, orbital structures, the PLBUILD placement
  strip across the top showing 5 item tiles + "Factory" + "Pick a Location"
  text) — but the PLANLIST window rect (guest 120,120..520,420) contains NO
  list: tan top-line px = 0 (frame absent), and the ink column profile inside
  the rect decays to ~0 past panel-rel x=23 (the planet globe's left edge).
  CONCLUSION: at grab time the list window was CLOSED — the PLBUILD click had
  put the game in placement mode. The paint/install legs DID fire during the
  armed window (CAP1 banked them), so the list opens and closes fast in this
  drive; "non-blank frame of the OPEN list" was never actually attempted while
  the list was up. FIX FOR CAP2: grab INSIDE the stop (the guest is frozen at
  the BREAK; an X11 `import -window root` on the private Xvfb cannot race the
  guest) — grab BEFORE resume_and_rearm in bank_custom.

## C1 STATIC: the row painter 0x3a8fc fully disassembled (capstone, aligned
## from 0x3a8f0; the 0x3a900 window in CAP1 notes was mid-instruction)
- 0x3a91e `mov al,[edi]` — edi=row record, byte0 = ITEM ID; 0xff => skip art
  (je 0x3a9c0, label only). So [edi] at the 0x3a9b8 stop = the row's item id.
- 0x3a92c..0x3a94b: record lookup `call 0x56d1c` (edx=0x1e84 item table,
  eax=0x7a35c) then `call 0x3c84c` (dl=item id) -> two words at esp+8/esp+0xc.
- 0x3a954..0x3a95e ITEM-23 EXCEPTION, MEASURED STATICALLY: `mov ebp,0x10000;
  cmp dl,0x17; jne; mov ebp,0x8000` — the Ship row paints at 16.16 scale
  0x8000 = 0.5, every other item 1.0. ebp is IN the stop register set, so the
  CAP2 live witness reads it for free. This is the shape of the F2 anomaly
  (Ship art 26.6 px wide vs ~53 px structures = half scale).
- 0x3a97d `call 0x1fc34` RESOLVER: eax=lib 0x9f10c, edx=word1, ebx=word2,
  ecx=&out -> eax = per-row lib pointer (the value CAP1 banked as 0x48a998).
- 0x3a9b8 `call 0x5d5a1` art blit; pushes include ebp twice (scale x,y) — the
  CAP1 stop's ebp=0x10000 is exactly this scale, not an accident.
- 0x3a9c0.. LABEL LEG: name ptr = 0x73e40 + id*40 + 0xa (stride 0x28 item-name
  table — matches planitem.txt stride); rect copy 5 dwords row-rect ->
  0x7d3aa (linear P0+0x7d3aa); args pushed: edi=P0+0x7d3aa rect, edx=0x50
  (80 = label width), ecx=name, push -1, push 0xff, push 0. `call 0x2fb38` at
  0x3a9fb. ecx AT THE STOP = the live name pointer — dump it to name every
  painted row unambiguously.
- EOF

## C2 STATIC: the fill handler 0x3aa0a (msg dispatcher) — the list CONTENT law
- 0x3aa47 dispatches on msg dx: 0x1c01.. range is the fill family; the branch
  at 0x3b6f3 (dx<=0x33 arm) is the one that installs the row painter:
  it loops ecx = 0..0x26 (ITEMS 0..38, skipping 5), calls 0x3830c
  (availability FUN_0003830c, planetRec,itemIdx -> allowed) and only visible
  items enter the list. So the LIST CONTENT is the availability filter, not a
  fixed subset — the F2 witness list (Shipyard 22, Ship 23, Orbital Docks 26,
  Orbital Cloaker 28 + blanks 0xff) is exactly what a legality-filtered
  orbital list yields (CAP1 stops bx=0x16=22 first row, bx=0x25=37 third row).
- CAP1's "86% black" 13_after frame is EXPLAINED (C0 + this): CAP1's in-list
  row CLICKS at (300,157/232/307) land inside PLSQUARE (windows.txt
  PLSQUARE 152,120..487,375 — it OVERLAPS the PLANLIST rect 120,120..520,420),
  which selected an item and entered PLACEMENT mode ("Pick a Location" strip
  in 10_planet/13_after) and the list CLOSED before the grab. The list was
  open during the armed window (install + paint stops banked at 21:26:02 and
  21:27:12) — NO GRAB WAS TAKEN AT A STOP. CAP2 grabs inside bank_custom
  (guest frozen at the BREAK; `import -window root` on the private Xvfb
  cannot race the guest — CAP1's grabs from the same session proved the grab
  path works in-game).
- ITEM ID AT THE PAINT STOP: ebx carries the item id — measured from CAP1's
  own hits.json: post-rearm stop ebx=0x16 (item 22 Shipyard, the F2 row0) and
  row157 stop ebx=0x25 (item 37 Ship, planitem name order 0=Factory confirmed
  by the 39-name table extraction this iteration: 22 Shipyard, 23 Ship,
  26 Orbital^Docks, 28 Orbital^Cloaker). NOTE CAP1's arg3 "shape index" is the
  SHAPE record index (0/1), not the item id.
- LABEL ARGS AT THE STOP (no second BP needed): the label call 0x2fb38 pushes
  edi=P0+0x7d3aa (5-dword copy of the row rect from esi), edx=0x50 (80 px
  label width), ecx=0x73e40+id*0x28+0xa (name), -1, 0xff, 0. ecx is clobbered
  at the 0x3a9b8 stop, but the NAME is reachable as [edi+0xa] (row record byte0
  = item id, name follows the same +0xa layout as the 0x73e40 table).
- SCROLLBAR GEOMETRY (t631 witness img x632..647, centre 641; calibration
  calibration guest = 120+(img-155)/1.28): strip guest x 492..504, ARROWS at guest
  ~(498,141) top and (498,401) bottom — light-pixel centroids img (641,181.5)
  and (641,515.5). The t631 vendor list shows exactly 4 item rows + blanks and
  the slider at TOP, so the witnessed list did NOT need scrolling; whether the
  Ship row needs a scroll on OUR scratch planet is what the CAP2 captures
  decide. Scroll input verb: click the arrow (xsend `click` is proven);
  wheel support in tools/xsend UNVERIFIED — do not assume it.
- XSEND VERBS actually used by proven sessions: click, key (Escape). Do not
  invent others.

## C3 STATIC: the item-id plumbing at the paint stop (this iteration, capstone
## over work/ascend_payload.bin, aligned disasm from 0x3a8f0)
- 0x3a91e `mov al,[edi]` stores the row-record item id to frame local [E+0x10]
  (0x3a920) and reloads it at 0x3a950 (scale branch) and 0x3a9d0 (label leg).
  EDI = row-record pointer IS STILL LIVE at the 0x3a9b8 stop (the label leg's
  `mov edi,0x7d3aa` runs after the call), so [EDI] byte0 is the item id at the
  stop with zero stack math. CROSS-CHECK slot: esp_stop+0x38 (frame is
  sub esp,0x14 then 10 pushes after the 0x3a91b add => esp_stop = E-0x28,
  [E+0x10] = esp_stop+0x38).
- CAP1 ARG CORRECTION (measured from CAP1 hits.json + this disasm): CAP1's
  arg_map "arg5_yoff"=22/25 is NOT a y-offset — args_raw[4] and [11] both
  carry the 0x1fc34 OUT word (the record-index word 0x3a96d/0x3a978 reloads
  feed push eax @0x3a9a6 and the label-leg word @0x3a9e2). The real y-offset
  push is 0x3a991 `push 0` (arg5=0) — CAP1's "yoff 22/25" reading is retired;
  the value is the record-index word (22 Shipyard / 25 Orbital Cloaker per the
  planitem name table — NOT item ids). CAP1's ebx=0x25/0x2a is the loop
  counter/next-row word, also not the item id.
- ITEM NAME TABLE (extracted from extracted/ascend00/planitem.txt this
  iteration, 39 rows, order = income-law.md S6h; OQ-014 closure says the
  runtime table at 0x73e40 stride 0x28 name@+0xa is byte-exact to this):
  0 Factory, 1 Agriplot, 2 Laboratory, 3 Habitat, 4 Metroplex, 5 Colony Base,
  6 Industrial Megafacility, 7 Artificial Hydroponifer, 8 Research Campus,
  9 Logic Factory, 10 Engineering Retreat, 11 Surface Cloaker, 12 Hyperpower
  Plant, 13 Fertilization Plant, 14 Internet, 15 Cloning Plant, 16
  Observation Installation, 17 Tractor Beam, 18 Surface Shield, 19 Surface
  Mega Shield, 20 Outpost, 21 Transport Tubes, 22 Shipyard, 23 Ship,
  24 Orbital Docks, 25 Orbital Cloaker, 26 Orbital Shield, ...
  (22/23 anchor matches the F2 witness row0/row1 names.)
- LIST CONTENT LAW (fill handler 0x3aa0a msg 0x1c01..0x33 branch 0x3b6f3):
  loop ecx 0..0x26 (skip 5 = Colony Base) calling FUN_0003830c
  (planetRec,itemIdx -> -1 allowed / 0 refused; income-law.md S4 gates: owner,
  RESEARCH req byte +5, pop, cell-capacity). So whether item 23 even ENTERS
  the scratch planet's list is a research/ownership fact, not a painter fact —
  CAP2 must scroll the list (bottom arrow) and if item 23 never paints that is
  the honest named negative (item not available on the scratch planet).

## C4 CAP2 attempt a1 (run dbg-tSHIPLISTCAP2a1-20261220-001702) — harness bug,
## but the FIRST paint stop banked the row-record structure before dying
- Crash: my bank_custom did op.basename(im) on s.grab()'s return — grab
  returns a PIL Image (r293_move_session.grab saves the crop itself and
  returns the Image), not a path. Harness bug only; fixed for a2. Teardown
  ran clean (no stray dosbox/Xvfb :99).
- MEASURED (stop post-rearm#0, paint leg 0x3a9b8, first paint after install):
  EDI = 0xfe673b = ROW-RECORD POINTER; the 32-byte dump reads
  01 00 00 00 00 | 02 .. | 03 .. | 04 .. | 06 .. | 07 .. | 08 ..
  = STRIDE-5 entries, byte0 = ITEM ID: this planet's filtered list starts
  1,2,3,4,6,7,8 — item 0 (Factory) and 5 (Colony Base) absent (0x3b6f3 loop
  skips 5; 0 presumably fails the 0x3830c availability gate). esp+0x38 byte
  = 1 AGREES with [edi] byte0 — the stack-slot cross-check is VALID.
- CROSS-READ OF CAP1's hits.json with this law (no re-run needed): CAP1
  post-rearm edi=0xfe673b -> item 1 Agriplot (arg3 shape idx 1); row157
  edi=0xfe6736 (one 5-byte stride earlier) -> item 0 Factory (arg3 0). So
  arg3 IS the item id for these rows and CAP1's rows really were Factory +
  Agriplot; CAP1's "arg5 yoff 22/25" is confirmed to be the OUT word, not an
  offset (esp+0x20 u16 = 0 in this dump; the real y push is 0x3a991 push 0).
- FROZEN FRAME AT THE FIRST PAINT STOP: NO LIST WINDOW ON SCREEN (vision:
  planet globe only, tan frame px 0 in the PLANLIST rect; ink 4411 is the
  globe). The row painter runs DURING the fill, BEFORE the window manager
  maps the list. => a non-black OPEN-LIST frame cannot come from the first
  fill's stops; it must be grabbed at a REPAINT stop (scroll click) or after
  the fill completes with no row click. CAP1's black frames are now fully
  explained twice over: first-fill stops are pre-map, and its post-disarm
  frame was post-placement-mode (list closed).
- NAV REPRODUCED: fleet sidebar (553,184) -> row (200,93) -> orbital view,
  install stop fired 1 s after PLBUILD click (547,57) — same as CAP1.

## C5 CAP2 attempt a2 (run dbg-tSHIPLISTCAP2a1-20261220-004228, 00:42-00:49)
## — W2' CLOSED (non-black open-list frames), ladder 1..15, item 23 NOT reached
- FIXED harness bug (grab returns Image, not path). Run then completed the
  full drive: install stop + 10 scroll-down stops, teardown clean.
- W2' RESULT: frozen-frame list-rect ink at every scroll stop = 29,824..29,896
  px (vs 4,411 at the pre-map first-fill stop and ~0 black in CAP1) — the
  PLANLIST window is verifiably OPEN in these frames (vision check on the a1
  pre-map frame showed the globe with NO list, confirming the ink delta is the
  list itself). ONE NON-BLANK OPEN-LIST FRAME: SATISFIED (10 of them,
  04..13_stop_scr*.png + final_open.png ink 29832).
- SCROLL LAW (measured): each click at the bottom-arrow point (498,401)
  advances the list by exactly ONE row and repaints the TOP row rect
  (y 121..195) with the NEXT available item; the item ladder banked, one stop
  per click: 1 Agriplot, 2 Laboratory, 3 Habitat, 4 Metroplex, 6 Industrial
  Megafacility, 7 Artificial Hydroponifer, 8 Research Campus, 11 Surface
  Cloaker, 12 Hyperpower Plant, 15 Cloning Plant. Items 0,5 (fill-loop skip),
  9,10,13,14 never painted = availability-filtered OUT on this planet
  (FUN_0003830c gates) — the filtered-list law (C3) confirmed live.
- ALL TEN STOPS: scale ebp = 0x10000 (no item-23 exception yet — none of
  these is 23), geo L=-34 R=33 on EVERY row (T varies -1..-16 per record),
  dest_x pred 127 (panel-rel 7) uniformly, rect x0=121 y0=121..195.
- ITEM 23 NOT REACHED: the loop capped at 10 arrow clicks; the ladder was at
  15 when the cap hit. The list continues (scroll never idled). NEXT RUN:
  raise the cap to 30 clicks (still ~1 stop/click, ~4 min) and let it walk to
  22 Shipyard / 23 Ship — OR to the honest named negative (ladder ends < 22:
  Shipyard/Ship research-gated out on this scratch planet, per the
  availability law; would then need a scratch save with Shipyard researched).
- HARNESS BUG #2 (cosmetic, post-teardown): attempt()'s _cnt dict-comp does
  len(v) on the int final_ink -> TypeError after teardown; reads.json is
  written BEFORE it so data is safe. Fixed for the next run.

## C6 CAP2 run 3 (dbg-tSHIPLISTCAP2a1-20261220-005308, 00:53-01:00) — ladder
## to item 20, killed by MY foreground timeout at click #12 (harness fine;
## hits.json complete through scr12). NOTE run dir naming: the run tag is
## a1 because main() loops attempts; this was the FIRST attempt of the fixed
## script (the earlier a1 dirs are the pre-fix crashed runs).
- LADDER (scroll clicks, one new top-row item per click, rect always
  y 121..195 x0=121, lib ALWAYS 0x48a998 — the SAME heap lib for every item,
  L=-34 R=33 on EVERY geo entry, T varies per record):
  1 Agriplot(geo 0x48b0d0) 2 Laboratory(0x48b636) 3 Habitat(0x48bc6a)
  4 Metroplex(0x48c218) 6 Ind.Megafacility(0x48d1ea) 7 Art.Hydroponifer
  (0x48d9c5) 8 Research Campus(0x48e02d) 11 Surface Cloaker(0x48f409)
  12 Hyperpower Plant(0x48fc05) 15 Cloning Plant(0x491256) 16 Observation
  Installation(0x491ab3) 18 Surface Shield(0x4927e2) 20 Outpost(0x4938b1).
- FILTERED-OUT so far on this scratch planet (never painted while scrolling):
  0 Factory, 5 Colony Base (fill-loop skip), 9 Logic Factory, 10 Engineering
  Retreat, 13 Fertilization Plant, 14 Internet, 17 Tractor Beam, 19 Surface
  Mega Shield. Consistent with the 0x3830c research/pop gates.
- KEY NEGATIVE ACCUMULATING: EVERY item's geo entry lives in the SAME lib
  0x48a998 with L=-34 R=33 — there is NO per-item lib swap through item 20.
  The Ship row (23) is the first chance the swapped-lib claim gets to fire;
  if 22/23 also read lib 0x48a998 L=-34 then the F4 "swapped lib" story is
  REFUTED for the list painter and the Ship-row offset must live elsewhere
  (the 0x8000 scale + a different xoff from 0x3c84c).

## C7 CAP2 run 4 (dbg-tSHIPLISTCAP2a1-20261220-010100, 01:01-01:12, EXIT=0)
## — THE FULL LADDER RUN: the honest named negative on item 23, plus W2' done
- Drive: PLBUILD click -> install stop -> 23 scroll-down stops (one new item
  per bottom-arrow click at (498,401), each banked with a FROZEN frame, ink
  29,601..29,896 px inside the PLANLIST rect; vision check on
  28_stop_scr14#0.png CONFIRMS the open list with icon+label rows and the
  scrollbar — W2' NON-BLANK FRAME: CLOSED, 22 frames).
- FULL ITEM LADDER (item, geo L/R, geo addr; lib = 0x48a998 for EVERY row):
  1 Agriplot -34/33 (0x48b0d0), 2 Laboratory -34/33, 3 Habitat -34/33,
  4 Metroplex -34/33, 6 Ind.Megafacility, 7 Art.Hydroponifer, 8 Research
  Campus, 11 Surface Cloaker, 12 Hyperpower Plant, 15 Cloning Plant,
  16 Observation Installation, 18 Surface Shield, 20 Outpost, 21 Transport
  Tubes, 22 SHIPYARD L=-35 R=34 (0x494244), 24 Orbital Docks -35/34,
  25 Orbital Cloaker -34/32, 26 Orbital Shield -35/32, 28 L=-34/34,
  29 L=-27 R=24 (0x4991c2, w52 h50 — the ONLY L=-27 row), 31, 34.
  Scroll exhausted after item 34 (2 idle clicks at the slider bottom).
- NAMED NEGATIVE (the DONE-clause branch of the task): ITEM 23 (Ship) NEVER
  PAINTS on this scratch planet — the ladder walks 21,22,24 (Shipyard then
  Orbital Docks, no Ship between) and runs to 34 without it. The item-23
  exception 0x3a954..0x3a95e (scale 0x8000) could NOT fire; every stop's ebp
  = 0x10000. The swapped-lib claim (F4, 0x3c88e..0x3c8a6 libSel swap) is
  therefore NOT refuted — it is UNREACHED on this planet; item 23 is
  filtered out by FUN_0003830c (research gate: item-23 REQ column of
  planitem.txt — the Ship item needs its tech, which the scratch campaign
  has not researched; the t631 vendor witness list Shipyard/Ship/Docks/
  Cloaker came from the USER's campaign where Ship IS available).
- EVERY-ROW LIB FACT (new, measured): the list painter resolves EVERY item
  through the SAME heap lib 0x48a998 (head "1.10", count 40) with the item
  index as slot — no per-item lib swap anywhere in ladder 1..34. So the F4
  swapped-lib story, if it fires for item 23, must be the 0x3c84c/0x3c8b0
  libSel WRITE (a different lib handle), not a per-slot table — and the
  witness needs a campaign where Ship is buildable.
- SCALE: ebp=0x10000 at all 23 stops (no 0x8000). L=-34/-35 across the board
  EXCEPT item 29 (L=-27 R=24 w52 h50) — interesting neighbour: smship19 rec0
  is L=-27 (F4); item 29's geo is the same shape family, but item 29 is NOT
  the Ship row; do not conflate.
- VENDOR PIXEL NOTE from the vision check (scr14 frame, rows Transport
  Tubes/Shipyard/Orbital Docks/Orbital Cloaker): structure-row art column and
  label column match the F2 vendor witness (~12..15 art left, label ~95);
  PRECISE per-row pixel column measurement of these 22 frames is the cheap
  offline follow-up for the label-column half of OQ-SHIPLISTALIGN.
- HARNESS NOTES: run 3 (005308) died at click #12 to MY foreground 420 s tool
  timeout (harness fine, hits.json complete to item 20); run 4 background +
  notify, EXIT=0, teardown clean, no strays. Both run dirs kept.

## C8 OFFLINE PIXEL CHECK of the CAP2 frozen frames (threshold ink runs,
## panel-rel x, row bands y 121+75k, from 28_stop_scr14#0.png): art extents
## Transport Tubes 12..68, Shipyard 7..73, Orb Docks 19..65, Orb Cloaker
## 16..70 — structure art column ~7..19 left edge, consistent with the F2
## vendor witness 12.5/14.8/11.7 within the coarse threshold; label-column
## runs did not separate at this threshold (white-on-navy text needs a
## near-white-only threshold — deferred, the F2 measure12 script already owns
## that law). The live-frames pixel check W2' is CLOSED regardless: the list
## IS on screen with art+labels (vision-confirmed).
