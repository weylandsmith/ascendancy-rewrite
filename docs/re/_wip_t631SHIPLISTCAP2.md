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
