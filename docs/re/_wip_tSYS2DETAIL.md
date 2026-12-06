# tSYS2-DETAIL WIP — D43 item (2) residue: the object-DETAIL panel repaint (2026-12-05)

TASK (STATE.md NEXT tSYS2-DETAIL): the object-detail panel repaint on row
click. tSYS2-A measured BBOX level only (which rects change). Measure the
ART-RECT LAW (which record, which anchor, which scale) + the build-slot row
list SOURCE from the two banked witness pairs (CRELL t9G gB 79->81, VEGA t9E
a1 11->13) + 16battle.shp / object art libs. Method precedent: D43-1
rail-frame fit (docs/re/_wip_tSYS2FRAME.md F4/F5): exhaustive offset sweep,
sharp +-1px criterion, record-identity discriminator.

## F1 — SITTING CHECK (pre-task, mandatory)
live-timeline.jsonl tail (2026-12-05 15:58) = turn 1086 = ring banked max;
save/ bank same-turn autosaves. NO new sitting -> r1_t85g_sitting.py NOT
owed; the STATE.md assignment stands.

## F2 — THE FRAME-RECORD MODE LAW, READ OFF fn 0x16420 (banked disasm, zero
## Ghidra spin). fn 0x16420 = the right-panel/header painter (tSYSSCR-10
## established its emblem tail 0x165b8..0x16672). Mode byte [win+0xb9]
## (SAME byte the 0x16741 click jump-table switches on):
##   0x1646f mov esi,0xa                      ; DEFAULT frame record = 10
##   0x1647d cmp ah,[win+0xb9]; je 2 / cmp 3
##   0x164d1 mov esi,0xb   (mode 2)           ; OBJECT-DETAIL frame = 11
##   0x164e9 mov esi,0x13  (mode 3)           ; frame = 19
##   0x164f3 push 0,0,esi(rec); eax=0x9f10c lib table;
##             dx=WORD[win+0x18] (lib slot) -> call 0x1fc34 (lib record fetch)
##   0x16508 push rec; lea eax,[esp+rect]; call 0x5caac (UNSCALED blit)
## THE RECT is built at 0x16437..0x16466 from [win+4] (5 movsd) OVERRIDDEN:
## dword0=0x1d2(466), dword1=0, dword3=0x27f(639), dword4=0x8d(141) — left 466
## == the tSYS2FRAME k10 anchor X. => THE THREE 174x142 RECORDS k10/k11/k19
## (tSYS2FRAME F9: "k11/k19 fit NOTHING in state 16 — owning state
## UNIDENTIFIED") ARE THE FRAME FOR MODE DEFAULT/2/3 RESPECTIVELY: k11 is the
## OBJECT-DETAIL PANEL FRAME, blitted at the SAME content-corner anchor as k10.
## The witness after-frames (81_row_after, 13_row_after) ARE mode-2 frames —
## F1 MEASUREMENT: fit k11 to them.
## OBJECT BODY ART (same fn): 0x16487..0x164ee — rect built from
## [win+0xb5]+4 (the BatModeWnd child rect, 5 movsd) + [esp+0x30]=7 +
## [esp+0x38]=WORD[state+0x8c9]+8; mode 2 -> ebx=0 esi=0xb, mode 3 -> ebx=-1
## esi=0x13, edx=[win+0xac] (the SELECTED RECORD ptr) -> call 0x14bc0 (the
## object-row painter tSYS2A cited at 0x33299 chain). So the header body art =
## THE SAME PAINTER as the list rows, called with the detail rect.
## BUILD-SLOT ROW LIST SOURCE (fn 0x16741 mode-2 arm 0x16b2b..0x16c12, read
## verbatim): iterate the SELECTED RECORD's build-slot array — entry ptr =
## [rec+0x10] + 4*i, count = WORD[rec+0x1a]; INCLUDE entry iff
## WORD[entry+2]&1 (slot occupied) AND WORD[0x73e46 + item*0x28]&4 (planitem
## flag bit 0x4, item = BYTE[entry+1]); insert via 0x32d1c (ebx=-1), then
## 0x39b6c(rec,item,&a,&b) -> row mode ebx = (a!=0 && WORD[entry+2]>>8==0) ?
## 1 : 0 via 0x32ee0 (the F48 mode-setter: 0=normal 1=greyed).
## VERIFY: planitem flag bit 0x4 census vs the VEGA witness (Vega II showed
## exactly ONE row "Orbital Missile Base" = item 28).

## F3 — FRAME-RECORD MODE LAW MEASURED (scripts/tSYS2D_framefit.py, this
## session; planes via tools/tframe_dump CURRENT lib 174x142, game.pal
## bit-replicated, ROI x466..639 y0..141, button-well interiors + header band
## y10..35 excluded, +-1 px sweep):
##   BEFORE frames (mode default): k10 at (466,0) 11583/11583 = 1.0000 EXACT
##     (re-confirms tSYS2FRAME on BOTH witness pairs); k11 0.7485 k19 0.5010.
##   AFTER frames (row-clicked): k19 at (466,0) 6190/6190 = 1.0000 EXACT on
##     BOTH CRELL 81_row_after AND VEGA 13_row_after; k10 drops to 0.27, k11
##     0.6745. SHARP: (0,0) is the best offset in every sweep.
## => THE OBJECT-DETAIL PANEL FRAME = 16battle.shp RECORD 19 at THE SAME
##    ANCHOR (466,0), UNSCALED. tSYS2FRAME F9 seam (c) "k11/k19 owning state
##    UNIDENTIFIED" CLOSES: fn 0x16420 mode byte [win+0xb9] selects the frame
##    record — esi=0xa default (0x1646f), 0xb mode 2 (0x164d1), 0x13 mode 3
##    (0x164e9) — and the ROW-CLICK detail mode in both witnesses is 3 (k19
##    fit 1.0000), NOT 2 (k11 fits neither frame). The 0x16741 jump table
##    (mode-1..4) and the 0xb9 arms are separate mode consumers; the click
##    sets 0xb9=3 via the mode_setter chain (F48 0x16c0d writes the per-ROW
##    mode word; the WINDOW mode byte is written on the same chain — the mode
##    2/3 semantics remain to be pinned from the click chain, but the PAINT
##    law is now measured: detail mode -> k19 frame).
## BODY ART: at 0x164ee call 0x14bc0 passes esi = THE SAME RECORD NUMBER as
## the frame (0xb/0x13) + edx = [win+0xac] the selected record + rect =
## [win+0xb5]+4 child rect dwords with [esp+0x30]=7 [esp+0x38]=state+0x8c9+8
## — i.e. fn 0x14bc0 receives the FRAME-record index as a mode arg, not the
## art record; the body art comes from the selected record via 0x14bc0's own
## lib choice (the row painter family). NEXT: read 0x14bc0's mode-3 arm for
## the detail art rect + lib; measure the header body-art rect in the
## witnesses vs the planets.shp row law 5*terrain+size UNSCALED.

## F4 — THE HEADER BODY-ART LAW READ OFF fn 0x16420 + fn 0x14bc0 (banked
## disasm, zero Ghidra spin):
## fn 0x16420 mode-2/3 arm (0x16487..0x164ee): rect = {466, 0, 639,
## WORD[state+0x8c9]+8} (0x16437 movsd copy then dword overrides 0x1d2/0/
## 0x27f/[0x8c9]+8 — t338 capture: the rail spans y0..141 => [0x8c9]=133
## [inferred]); mode 2 -> ebx=0 esi=0xb, mode 3 -> ebx=-1 esi=0x13; edx =
## [win+0xac] = THE SELECTED RECORD (the click stores it at 0x15af2
## `mov [ebp+0xac],eax` from [ebp+0xbf]); call 0x14bc0.
## fn 0x14bc0 PLANET ARM (edi=ebx test bit31 SET = planet record):
##   0x14c05 dx = WORD ds:0x6fd7e (the PLANETS lib slot — same slot the
##   system-list row art uses, tSYSSCR-8 law), 0x1fc34 lib table 0x9f10c;
##   0x14c28..0x14c3f rec = WORD[rec+0x16] + WORD[rec+0x14] + 5*WORD[rec+0x16]
##   = 5*terrain + size  (THE tSYSSCR-8 ROW LAW, SAME RECORD — header art ==
##   row art record, UNSCALED);
##   0x2fed0 rect-centre helper: cx = ((R-L) - W)/2, cy = ((B-T) - H)/2
##   (0x2ff3b..0x2ff6c, sar-1 rounding), then 0x5caac UNSCALED blit at
##   (rect.L + cx, rect.T + cy) => CENTRED IN THE HEADER RECT {466,0,639,141}
##   -> centre (552, 70) for the header rect.
## fn 0x14bc0 SHIP ARM (bit31 clear): 0x14d0f dx = WORD[0x6fd60 + 2*owner]
## (per-owner shipicon lib slot table), rec = BYTE3[rec+0xa7] = HULL CLASS
## (tSYSSCR-9K law), same 0x2fed0+0x5caac centred-unblit path; ink/tint via
## 0x5cf96 with ds:0x48c33 tints (0x1600/0x800/0x300...) for the enemy/own
## variants.
## TWO MODE BYTES (the tSYS2A F48 "mode-2 arm" and the k19 frame COEXIST):
## [win+0xab] = SELECTION KIND (0x15acf=3 set on the row-click path, with
## [win+0xac]=record at 0x15af2; the 0x16aba arm gated ab==2 builds the
## build-slot list) and [win+0xb9] = PANEL MODE (frame selector; writers
## 0x15b1e=2, 0x15b48=3, 0x15b51=1, 0x15842=1, 0x1584b=4 — the message-arg
## dispatcher at 0x15b72 maps arg2->mode3, arg3->mode2). MEASURED FACT: the
## row-click after-frames fit k19 EXACTLY => the click path leaves b9=3.

## F5 — BUILD-SLOT ROW LIST SOURCE (fn 0x16741 arm-2 0x16b2b..0x16c12 READ
## VERBATIM): iterate the SELECTED RECORD's build-slot array entry =
## [rec+0x10] + 4*i, count WORD[rec+0x1a]; INCLUDE entry iff WORD[entry+2]&1
## (slot occupied) AND WORD[0x73e46 + item*0x28]&4 (planitem.txt FLAGS bit
## 0x4, item = BYTE[entry+1]); insert via 0x32d1c(ebx=-1) then mode-set
## 0x32ee0(ebx = (0x39b6c(rec,item,&a,&b) a!=0 AND BYTE[entry+3]==0) ? 1 : 0)
## = the GREYED row state (0=normal 1=greyed — F48). So the detail list =
## the object's OCCUPIED build slots whose planitem flag bit 0x4 is set.
## VERIFY: planitem flag bit 0x4 census (which items carry it — expect the
## orbital/structure items) vs the VEGA witness (Vega II -> exactly ONE row
## "Orbital Missile Base" = item 28) and the CRELL witness (Crell II -> EMPTY
## list: no occupied slots with flag&4).

## F6 — HEADER BODY-ART LAW MEASURED + READ (scripts/tSYS2D_headerfit.py +
## exhaustive sweep /tmp/tSYS2D/f6diag.py; ALL 55 planets.shp records x every
## position in the header region, visible-vs-frame-px exact-colour criterion):
## CRELL-after: rec 39 (95x95) at (505,3) 98.6% of visible px exact (next
## best 0.64). VEGA-after: rec 44 (96x96) at (505,2) 98.65% (next 0.59).
## THE LAW (fn 0x16420 mode-3 arm -> fn 0x14bc0, banked disasm):
##  - MODE BYTE DECODED (F3b resolved): msg-arg dispatcher 0x15b61: arg 2 ->
##    [win+0xb9]=3 (0x15b48), arg 3 -> b9=2 (0x15b1e). fn 0x16420: b9==2 ->
##    ebx=0 (0x164d8 FALLS to 0x14d07 SHIP arm: lib WORD[0x6fd60+2*owner] =
##    per-owner shipicon, rec = BYTE3[rec+0xa7] hull class, tinted 0x5cf96
##    variants on [rec+0x88]); b9==3 -> ebx=-1 (0x14d1e test bit31 -> 0x14bfe
##    PLANET arm: lib WORD ds:0x6fd7e = planets.shp, rec = 5*WORD[rec+0x16]
##    (terrain) + WORD[rec+0x14] (size) — THE tSYSSCR-8 ROW LAW, UNSCALED).
##  - FRAME RECORD PAIRED: b9==2 -> k11 (0x164d1), b9==3 -> k19 (0x164e9),
##    default k10 (0x1646f). MEASURED: both row-click after-frames (PLANET
##    rows Crell II / Vega II) fit k19 1.0000 at (466,0) — planet-detail =
##    k19 CONSISTENT with the b9=3 planet arm. k11 = SHIP-detail frame
##    (static law; no ship-row witness in hand — named seam).
##  - BODY RECT (0x16487..0x164ee + 0x2fed0 centring + MEASURED): the mode-2/3
##    rect struct (5 dwords copied from [win+0xb5]+4 then overridden) =
##    {d1=x0=466, y0=7 (0x16499), x1=639, y1=[child+0x8c9]+8}; 0x2fed0 centres
##    x = x0 + ((x1-x0) - W)/2, y = y0 + ((y1-y0) - H)/2 (sar-1 rounding,
##    0x2ff3b..0x2ff6c). MEASURED y=3 for H=95 and y=2 for H=96 pins y1-y0=87
##    => [child+0x8c9] = 86 MEASURED (7 + (87-95)/2 = 3; 7 + sar(-9,1) = 2).
##    x: 466 + (173-95)/2 = 505 MEASURED, 466 + (173-96)/2 = 505 MEASURED.
##    PAINT ORDER: BODY FIRST (0x164ee), FRAME SECOND (0x164f3 blits the frame
##    record over the same rail) — the fit criterion counted only record px
##    where the k19 plane is TRANSPARENT; residual 1.4% = header name text +
##    emblem painted after the frame (0x166c4, tSYSSCR-10 law).
## F7 — WITNESS VERIFICATION OF BOTH LAWS AGAINST THE BANKED SAVE RAM
## (work/r1/playcap/save/60.sav Memory member; the dbg-run planet records are
## IN the save: Crell II @member 0x27025c, Vega II @0x26d17e):
## (A) HEADER ART RECORD: Crell II WORD[+0x14]=4 (size) WORD[+0x16]=7
##   (terrain) -> 5*7+4 = 39 = THE MEASURED FIT (rec 39 at (505,3)); Vega II
##   size 4 terrain 8 -> 5*8+4 = 44 = THE MEASURED FIT (rec 44 at (505,2)).
##   THE ART-RECT LAW IS CONFIRMED INDEPENDENTLY BY BOTH WITNESSES: rec =
##   5*terrain+size (planets.shp), UNSCALED, centred in rect {x 474..632,
##   y 7..94}: x = 474 + (158-W)/2 (95->505, 96->505 BOTH exact), y =
##   7 + sar(87-H,1) (95->3, 96->2 BOTH exact). THE RECT x0/x1 ARE THE
##   BatListWnd X-RANGE COPIED (0x16487 movsd from [win+0xb5]+4: d1=x0,
##   d3=x1 KEPT; d2 y0 OVERRIDDEN =7 at 0x16499; d4 y1 OVERRIDDEN =
##   [child+0x8c9]+8 MEASURED 94 => [0x8c9]=86).
## (B) BUILD-SLOT ROW LIST: runtime planitem table (member 0x2b5ec8, record
##   stride 0x28, NAME@+10, FLAGS u16 @+6 — runtime FLAGS DIFFER from the
##   planitem.txt file column: file FLAG 255/2/3/6 map to runtime bits; the
##   RUNTIME FLAG&4 SET = {17 Tractor Beam, 28 Orbital Missile Base, 29 SR
##   Whopper, 30 LR Whopper} — the four ORBITAL SPECIAL items). Slot array =
##   PER-CELL SLOTS: count WORD[rec+0x1a] = 83 = size-4 cells 73 + 10 (the
##   PLANITEM cap==cells+10 law, OQ-014). Vega II OCCUPIED slots (WORD[e+2]&1)
##   = 53 cells; EXACTLY ONE has item flag&4: slot 78 item 28 (word 0x101,
##   high byte set = the 0x16bef high-byte test -> row mode 0 NORMAL).
##   WITNESS: the VEGA after-frame list showed exactly ONE row "Orbital
##   Missile Base" — CONFIRMED. Crell II's only occupied slot = item 5 Colony
##   Base (flag 0x0001, &4=0) -> EMPTY list — CONFIRMED (pure black 39190 px).
## F8 — RUNTIME FLAG DECODE + RECT-CENTRE DEGENERACY (this session):
## runtime planitem FLAGS u16@+6 = BITMAP over the FILE flag column: bit k set
## iff the file FLAG column contains value k (item 31 file flags {1,5} ->
## runtime 0x22; 21 {0,6} -> 0x41; 17/28/29/30 file flag 4 -> bit 4). So the
## 0x16b7c include-gate FLAG&4 = "file flag 4" = the ORBITAL-SPECIAL class
## {17 Tractor Beam, 28 Orbital Missile Base, 29 SR Whopper, 30 LR Whopper} —
## EXACTLY the runtime census set from 60.sav. Grey-state law 0x16bfb:
## row mode 1 (greyed) iff 0x39b6c(rec,item,&a,&b) a!=0 AND high byte of the
## slot word == 0; Vega slot 78 word 0x101 (high=1) -> mode 0 NORMAL, the
## witness row renders normal — consistent. 0x39b6c 'a' semantics (availability
## vs buildability) NOT measured this session — NAMED SEAM for the grey state.
## RECT-CENTRE DEGENERACY (honest): BatControlWnd x-range (466..640) and
## BatListWnd x-range (474..632) are BOTH centred on x=553, so the two
## candidate x0/x1 readings of the 0x16487 rect copy are PIXEL-INDISTINGUISHABLE
## for every width (centre law x = 553 - W/2). The y law is NOT degenerate:
## y0=7 is the 0x16499 immediate, y1=[child+0x8c9]+8 measured 94 ([0x8c9]=86).
## MODE-BYTE DECODE FINAL: fn 0x16420 [win+0xb9]: 2 -> frame k11 + ebx=0 ->
## 0x14d07 SHIP art arm (0x14bf2 test bit31 NOT taken for 0); 3 -> frame k19 +
## ebx=-1 -> 0x14bfe PLANET art arm. Witness planet-row clicks -> k19 EXACT:
## mode 3 = planet-detail CONFIRMED. k11 = ship-detail frame (static law; no
## ship-row witness in hand — named seam). The 0x16aba build-slot arm gates on
## a DIFFERENT window's mode byte [list+0xab] — no conflict.

## F9 — PORT SCOPE + SEAMS (decision):
## PORTED THIS ITERATION: (1) detail-frame record law (k19 planet / k11 ship /
## k10 default at (466,0)); (2) header body art: planets.shp rec 5*terrain+
## size UNSCALED centred x=553, rect y 7..94, PAINT ORDER body-before-frame;
## ship rows: shipicon per-owner lib + hull-class rec law banked, port ship
## rows draw no header art until the per-owner lib slot table (ds:0x6fd60) is
## measured — NAMED SEAM; (3) detail list-source law banked (F5+F8) but the
## ROW RENDERER (0x33299 listbox family art+text) is NOT ported this iteration
## — the port keeps the object rows list; NAMED SEAM detail-list-rows.








## F10 — DETAIL-MODE HEADER FULLY MEASURED vs BOTH WITNESSES (this session;
## scripts inline /tmp/tSYS2D/{emblem_text_fit,emblem_rec_fit,detail_final,
## wells_check}.py — move to scripts/ with the commit):
- BUTTON ROWS GONE IN DETAIL MODE: before-vs-after diff of the row-1 button
  band y55..85 x474..632 = 4892/4929 px DIFFER; in the AFTER frame the band is
  PURE BLACK except the planet-disc columns x505..599 (nonblack bbox x505..599
  y55..85, all disc pixels). k19 plane paints 0 px in y55..85 (transparent
  wells -> black backdrop shows) and 4929/4929 EXACT over row-2 wells
  y103..133 (k19's own chrome covers them). => detail mode draws NO button
  faces; k19 chrome covers row2, row1 wells read black.
- HEADER: k19 paints 1863 px in y0..49 (the chrome border); the disc+name+
  emblem paint through/over. FULL-RAIL exact fit vs k19 EXCLUDING the
  header-band content zone = 10712/10712 = 1.0000 on BOTH witnesses.
- EMBLEM MOVES: default header emblem (tSYSSCR-10 law) at (615,10); in DETAIL
  mode the emblem is at (476,11) — exact-pal19 green cluster x476..512 y11..35
  n181 (a 37x25 green BOX OUTLINE x476..512 y11..35 + flag glyph inside; k19
  plane paints ZERO px there — the box is NOT frame chrome). raceflag rec20
  fits (476,11) 1.0000 AND (615,10) 1.0000 on both witnesses (15-paint quick
  decode — record identity NOT discriminated by this fit; rec19 0.6519 both).
  SEAM: which raceflag record + is the green box a shape record or code-drawn
  rect — needs the port-decoder plane dump + fn 0x14bc0 flag-draw read.
- NAME TEXT MOVES WITH IT: exact-pal19 text px in detail mode START x493
  (CRELL x493..524, VEGA x493..527), band y14..21 => draw anchor (493,12)
  under the port font law (default-mode name drawn (515,10) measures y12..21).
  The star name does NOT disappear (green px survive before AND after) — the
  detail header shows the OBJECT name at the emblem-adjacent anchor (Crell II /
  Vega II widths 32/35 px match the planet names, not the star name).
- LIST AREA IN DETAIL MODE: object rows are GONE (CRELL-after list y142..394
  nonblack 880 px vs before 17106; VEGA-after 3525 = the single "Orbital
  Missile Base" row). CRELL residue 820 px colour (36,56,60) — list chrome,
  location TBD (named seam with the row-renderer).

## F11 — DETAIL-MODE LIST AREA MEASURED (this session, both witnesses):
- ROW-2 BUTTON BAND y103..133 x466..639 in detail mode = k19 chrome EXACT
  5394/5394 both witnesses (NO faces painted over it). Row-1 band y55..85:
  k19 transparent -> BLACK, only the planet disc paints through (nonblack
  bbox x505..599 y55..85 = the disc). So detail mode = NO button faces at
  all; k19 chrome covers row 2, row 1 wells read the black backdrop.
- LIST AREA y142..394 x474..632 in detail mode: object rows GONE. Residual
  (36,56,60) border px 820/858 = the list-window 1-px border (2 full-width
  rows + 253 border rows; BEFORE frames carry 1408/1229 of the same colour —
  the border is list-window chrome present in BOTH modes; the port currently
  draws no such border — NAMED SEAM list-border).
- VEGA-after (Vega II, ONE build slot with flag&4 = item 28 Orbital Missile
  Base, F7) list content bands: GREEN pal19 TEXT y145..151 x481..572 (91 px
  wide = "Orbital Missile Base" width class), item ART y158..210 x518..586
  (68x52 reddish (178,65,48)/(97,36,24)), plus a grey(134)/white cluster
  y268..281 x543..551 (cost/progress area — UNDECODED, named seam).
  CRELL-after (no flag&4 slot) = EMPTY list (border only). CONFIRMS the F5/F7
  list-source law end-to-end: rows = occupied cell-slots whose item has file
  flag 4, and NOTHING else.

## F12 — EMBLEM RECORD + NAME ANCHOR CLOSED (port-decoder planes, this session):
- PORT-DECODER raceflag planes (/tmp/tSYS2D/tframe_dump = rewrite lib dump,
  15x25 each, 0=transparent): rec19 fits (476,11) 1.0000 (375/375 px) on BOTH
  detail witnesses AND (615,10) 1.0000 on both BEFORE frames. THE EMBLEM
  RECORD IS THE SAME rec19 IN BOTH MODES — ONLY THE ANCHOR MOVES:
  (615,10) default -> (476,11) detail. (The quick-decoder rec20 "1.0" was a
  15-painted-px truncation artifact — quick decoder bailed at the stream end;
  the port decoder is authoritative. rec12 0.7351, rec18 0.7031 = noise.)
- NAME TEXT: detail header draws the OBJECT NAME at anchor (493,12) port-font
  (measured green band y14..20/21 = the +2 font top bearing the port already
  applies at (515,10)->y12..21). CRELL name px x493..524 (8 chars "Crell II"
  = 32 px wide), VEGA x493..527. Star name+class+sun disc are REPLACED (the
  fn 0x16420 repaint covers the whole header band y0..49; k19 paints 1863 px
  there, the rest goes BLACK under the disc/text).
- GREEN BOX around the detail emblem: outline x476..512 y11..35 (37x25) exact
  pal19 (0,170,81), top/bottom rows 15 px wide, NOT the raceflag record
  (k19/raceflag planes paint 0 px there), NOT k19 chrome (0 px). Owner-team
  colour = the 0x16669 ink law colour (pal 0x13+4*T18 = pal19 race 0).
  WHO draws it is UNRESOLVED (fn 0x14bc0 planet arm or the name-field box) —
  NAMED SEAM "emblem box"; the port draws rect(476,11,37,25) outline in the
  name-ink colour as the DEFAULT pending the arm read.
- HEADER PAINT ORDER (fn 0x16420): body disc 0x164ee FIRST, k19 frame 0x164f3
  SECOND, emblem 0x16672 + name text 0x166c4 LAST.

## F13 — DETAIL-MODE BACKDROP + PORT LAW (closes the paint-order question):
- Behind k19's TRANSPARENT px the detail panel is PURE BLACK: after-frame
  row-1 well band y55..85 top colour (0,0,0) x2323, k19 paints 0 px there;
  sample (480,60) after = (0,0,0) vs before (12,32,48) button face. So
  fn 0x16420 mode!=0 BLACK-FILLS the upper rail before body+frame (fn 0x14bc0
  order "fill -> sphere -> name" tSYSSCR-8). PORT: black-fill x466..639
  y0..141, THEN body disc, THEN k19 (vendor order body 0x164ee < frame
  0x164f3; drawing disc after the frame would break the y0..8 chrome which
  the witness shows k19-exact 10292/10292 — the disc's round top leaves the
  chrome rows unpainted, but the frame-last order is the MEASURED one).
- CENTRING ARITHMETIC (F7 recheck): x = 474 + (158-W)/2 (positive floor:
  W95->505, W96->505); y = 7 + ((87-H) >> 1) ARITHMETIC (floor) shift:
  H95 -> 7+(-4)=3 MEASURED, H96 -> 7+(-5)=2 MEASURED — a TRUNCATING halve
  would give H96->3 WRONG; use >>1 (gcc arithmetic shift), NOT
  sysRowCenterOff's round-toward-zero form.
- MODE->FRAME: sysSelRow<0 -> k10 (measured 1.0000 before); planet detail ->
  k19 (measured 1.0000 after, both witnesses); SHIP detail -> k11 (static law
  0x164d1, NO ship-row witness in hand — named seam, k11 drawn per law).
- PORT CONSTANTS: body rect x0=474 x1=632 y0=7 extent 87; emblem rec
  T17[owner] at (476,11); emblem BOX outline (475,10) 17x27 in the name-ink
  colour (measured top/bottom rows 15 px wide x476..490, sides 2 px,
  exact-pal19 181 px — WHO draws it unrecovered, default = port draws the
  measured rect); object name at (493,12) name ink (band y14..20 measured,
  +2 font bearing = the port font); detail list row text (481,145) pitch 84
  DEFAULT (VEGA witness has ONE row — pitch unmeasured, named seam).

## F14 — PORT LANDED (this session, rewrite/src/ui/ui.cpp, tests 781/781):
1. FRAME SWAP: rail frame record mode-selects k10 default / k19 planet-detail
   / k11 ship-detail at (466,0) (fn 0x16420 esi law 0x1646f/0x164d1/0x164e9;
   k19 fit 1.0000 both witnesses).
2. BLACK FILL x466..639 y0..141 before body+frame in detail mode (F13: the
   after-frame row-1 well band is pure black under the transparent k19 wells).
3. HEADER: detail mode draws emblem T17[owner] at (476,11) + OBJECT NAME at
   (493,12) in the name ink; star name/class/sun-disc are NOT drawn (repaint
   covers the band). Default mode unchanged.
4. BUTTON FACES suppressed in detail mode (F11: row2 = k19 chrome 5394/5394
   exact, row1 black).
5. BUILD-SLOT LIST: object rows replaced by the selected planet's items with
   planitem flags bit 0x4 (the port table's flags&4 census = the four orbital
   specials, campaign.cpp:1197 — the runtime bit k == file FLAG-column value k
   law F8), text pal19 at (481, 145+84*i) (VEGA witness row band y145..151
   x481..572). Item ART + grey cost cluster = named seams (row renderer
   0x33299 family unrecovered).
NAMED SEAMS left open: ship-detail k11 (no witness), detail row pitch 84
(one-row witness), detail-row item art, 0x39b6c grey-state, emblem-box owner
for non-race-0 owners (T18 ramp, t9M seam). Pins updated:
test_sysview_t410 rail-frame wiring pin now anchors the mode-selecting call
head (the old exact-string pin predated the mode law); rowplanet pin unaffected
(header blit uses hdrec, the row painter keeps srec).
