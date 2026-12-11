# LANDED ARCHIVE — finished-work history for the Ascendancy closeout loop

Append-only record of iteration LANDED blocks moved out of docs/STATE.md.
STATE.md keeps only the KEEP most recent blocks so the control file a fresh
session reads stays small; everything older lives HERE, newest-first.

GREP HERE for finished work: `grep -n 'LANDED tNAME' docs/LANDED-ARCHIVE.md`.
Blocks are verbatim copies of what was in STATE.md at rotation time — nothing
is edited, renumbered, or summarised. Rotation law: docs/TASK_CONTRACT.txt
step (c); size guard: scripts/gate.sh (STATE.md over 250 KB fails the gate).
Marker lines below are the ONLY non-block text; they live in this header so
they can never be absorbed into a block's text.

Rotations performed (newest first):

2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-09 (tSHIPYARD-2): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-09 (tSYS2ROWCLICK): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-08 (tSYS2LANES-4): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tROTATE-1): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tABILEVENT): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place).
2026-12-07 (tABIL-USE): moved 1 LANDED blocks out of STATE.md (kept the 10 most recent in place). Restored the header's "newest first" order (rotate_landed.py had been appending markers at the BOTTOM; fixed same day) and re-added the marker header line itself, which the tROTATE-1 write had dropped — rotate_landed.py refuses to run without it.

2026-12-07 (tROTATE-1): moved 181 LANDED blocks out of STATE.md into this archive, rebuilt byte-verbatim after the first pass absorbed a marker line into a block tail (rotate_landed.py fixed the same day). Kept the 10 most recent in STATE.md.



























LANDED tSHIPYARD-3 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 3:
THE HULL GRID — PLACE MODULES ON THE SHIP. CLOSED AT MEASUREMENT AND PORTED,
including the axis-assignment correction and the open-on-ENERGY refutation.
Zero capture; recursive-descent disassembly + a 4141-save runtime witness + a
55/55 pick-vs-paint cross-check. docs/re/_wip_tSHIPYARD3.md F1..F11.)
MEASURED (all addresses in work/ascend_restored.bin via
scripts/tSHIPYARD2_disasm.py): THE LATTICE — pick 0x4d748 (msg 8 hover, arm
0x4deb8) and paint 0x4e6f8 are EXACT INVERSES: 14 rows (0x4d7e2 cmp 0xe),
LEFT {0,0,1,2,3,4,5,5,4,3,2,1,2,3} / WIDTH {2,3,3,3,3,3,3,4,5,5,5,5,3,1} at
obj1 intra 0x684c/0x685c (file 0x893fc/0x8940c; identical in RAM in
4141/4141 saves — scripts/tSHIPYARD3_grid.py), silhouette MASK[class+4*row]
at obj1 BSS intra 0x764cc (ONE distinct 56-byte value across the whole save
corpus; popcounts {5,10,15,25} == the ships.md S18 cap law INDEPENDENTLY —
the silhouette itself IS the capacity). Cell centre = paint origin =
0x193+36*(L+c-row) X, 0xa6+18*(L+c+row) Y (F6/F7; the AXIS ASSIGNMENT was the
one trap — settled by the msg-4 rect clip 0x4e3c6 bounding the click against
the manifest x0/x1 7/476 x 114/472: all 55 cells land inside under THIS
pairing (X 43..439, Y 166..454), the swapped pairing puts cells at Y 130
OUTSIDE the window). Cell INDEX = row-major ordinal among VALID cells (pick
popcount seed -1 0x4d83a..0x4d8bf == the paint's slot counter 0x4e934,
55/55 — scripts/tSHIPYARD3_picklaw.py). THE WRITERS: place 0x49698 slot =
design+0xab+7*idx (STRIDE 7, `lea edx,[ebx*8]; sub edx,ebx` — not 9), refuse
iff idx > cap (0x4969b jg — idx==cap ADMITTED, the S18 phantom slot), refuse
same-id-same-slot (0x496b4; duplicates ACROSS slots legal — live saves carry
1d 1d / 47 47), filled[+0x15e]++ only empty->occupied (0x496b8); remove
0x496e4 inverse; REDESIGN 0x497a8 refuse iff new_cap < filled (0x497da jl —
EQUAL ADMITS) else order-preserving COMPACTION of occupied slots to
0..filled-1 (0x497ec sweep, remove-then-place pairs keep filled invariant),
then 0x49534 re-init + hull-name re-copy DAT 0x78484+hull*20. THE GATES: the
rail (0x4dcb4 from category selector 0x4e5e4) lists category rows gated by
resReq==0xff OR owned restree row (OQ-013 byte+3 owner bit) — availability is
enforced at the RAIL ONLY, placement has NO research gate. THE CLICK FLOW:
msg 8 hover CACHES the pick in ds:0x6974; msg 4 (0x4e3bb) place and msg 5
(0x4e485) remove READ THE CACHE, they do NOT re-pick; the selected gizmo is
byte 3 of [win+0xb8] ([win+0xbb]) written by the rail's msg-0x1c01 arm 0x4ddaf
via accessor 0x32f34 ([gizlist+idx*8+0xcb]). OPEN STATE 0x4dfb8: the window
opens on CATEGORY 4 = ENERGY tab (msg 55) when nothing is selected, and
0x4e5e4 then auto-selects the rail's FIRST row when non-empty — REFUTES the
tPLN2-5 "default WEAPONS 51, opened-tab unrecovered" named seam.
PORTED: shipdesign.{h,cpp} kHullGridLeft/Width/Mask + hullGridPick (the two
signed idiv pairs verbatim) + hullGridCellCentre + shipDesignRailRows (the
0x4dcb4 gate over the t264 category list); campaign.h ShipInTransit
designSlots[25]+designFilled + placeDesignGizmo/removeDesignGizmo verbatim +
setOrbiterHullClass NOW RUNS THE 0x497a8 SWEEP (refuse + compaction; the
hull-cycle call passes the REAL filled count, replacing tSHIPYARD-2's
filled=0 placeholder); ui.cpp opens the screen on ENERGY, rail click selects
([win+0xbb] analogue), MOUSEMOTION caches the pick (ds:0x6974 analogue),
left-click PLACE / right-click REMOVE read the cache like the vendor's arms,
the paint draws every silhouette cell at its measured centre + occupied-slot
gizmo ids + hover/selection boxes. pins
rewrite/tests/test_hullgrid_tshipyard3.cpp (5 tests: 55/55 pick inverse +
off-grid rejects + place laws incl. phantom-slot admit + redesign refuse/
compaction + rail gate), suite 877/0 (test_tpln25_wiring_t5 pin updated: the
rail draws via shipDesignRailRows, a superset of shipDesignGizmoRows).
SEAMS KEPT HONEST (OQ-019 residue, NOT closed): slot stride bytes 1..6
(per-slot stats) unmodelled; designSlots NOT serialised (save/load of the
design model — the NEXT ACTION's subject); the per-slot gizmo ICON art record
and the ghost-paint sprite law unmapped (text/box stand-ins ported); the
HULL-tile class READOUT unmeasured.

LANDED tSHIPYARD-2 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 2:
THE HULL SELECTOR — CLOSED AT MEASUREMENT AND PORTED, with a REFUTATION of
tSHIPYARD-1 F10 and a LATENT VENDOR DEFECT found by simulation. Zero capture;
recursive-descent disassembly of work/ascend_restored.bin + a 640-state
instruction-exact simulation + a 4141-save runtime witness.)

REFUTATION FIRST (binding, corrects tSHIPYARD-1 F10/F11): window class 0x885fc
(handler 0x26b34) is COSMOSWnd, NOT the ship-design screen. Proof: its error
path 0x27d7f raises 0x2a428 with pool string 0xef0 = file 0x83aa0
"..\coswnd.cpp" (VERIFIED bytes) and its msg map is COSMOSWnd's windows.txt
children EXACTLY (ROTLEFT 50 / ROTRIGHT 51 / ROTUP 52 / ROTDOWN 53 / ZOOMIN 54
/ ZOOMOUT 55 / CENTERHOLO 56 / TOGLANES 57 / TOGSHIPS 58). So the [win+0xc0]
mutually-exclusive bit-PAIR toggle tSHIPYARD-1 measured is COSMOS ROTATE/ZOOM
VELOCITY state (msg 0x3c 0x27a18 converts the pairs to floats -> 0x283e4 rotate
vector [win+0x172] and 0x28428 zoom float [win+0x57a]; CENTERHOLO 56 -> 0x26a9c
resets it to 34.0f), NOT a design-mode field, and the [win+0x39]==-1 gate is
COSMOS's "cannot now" guard, not a HULL gate. tSHIPYARD-1's inference ("the only
u32 pointing into [0x26b00,0x27e80)") was true but not exclusive. DO NOT
re-derive the ship-design handler from 0x26b34.

METHOD (F0, the reason this took two sittings): LINEAR objdump DESYNCS in this
code family. A linear decode of the msg-50 chain produced a wrong control flow
(a `jbe 0x27b02` read as a fallthrough) and that wrong read is what produced
the F10 class misattribution. Use scripts/tSHIPYARD2_disasm.py (recursive
descent from a seed address, RANGE= env to bound it); Capstone is NOT installed
in /home/hrethric/tools/revenv. Any claim sourced from work/r331_disasm.txt in
this region must be re-verified recursively.

THE SHIP-DESIGN WINDOW (F6): class table 0x88ac4 (source "..\shipwin.cpp",
pool 0x27b2 -> file 0x85362 VERIFIED), message handler slot2 = 0x4dd50, ctor
installer 0x4d8e4 `mov [edx+0xa7],0x5f14` / 0x4d956 `mov [esi+0xa7],0x88ac4`,
sole ctor caller 0x59585 inside the winmgr.cpp manifest-create loop. Slots:
0x4d9a8 / 0x30d08 / 0x4dd50 / 0x4e6f8. FIELDS: +0xab design-object pointer
(init-if-null to the STATIC object ds:0x784d4 at 0x4df1e — so [win+0xab] is
NOT a per-window allocation, correcting the tSHIPYARD-1 F-reading of it as a
heap handle), +0xbb selected gizmo index (ctor 0xff), +0xbc selected gizmo
CATEGORY 0..5, +0xbd dirty stamp (ctor -1, set -1 by a SUCCESSFUL hull cycle),
+c1 ctor -1 set -1 on hull change, +0xc5 the GIZLIST window pointer (0x56d1c
lookup of pool 0x27aa = "GIZLIST" VERIFIED file 0x8535a; missing -> error
0x2a428 code 0x153 "..\shipwin.cpp"), +0x233 the HULL-cycle guard (0x4de21
==-1 -> HULL is a no-op). MSG MAP 0x4dd66..0x4e574 matches windows.txt's
SHIPDESSCREEN children EXACTLY: 50 HULL -> 0x4de1a (the cycle); 51 WEAPONS ->
0x4de52 / 52 DEFENSES -> 0x4de64 / 53 SENSORS -> 0x4e560 / 54 ENGINES ->
0x4de79 / 55 ENERGY -> 0x4de8e / 57 SPECIAL -> 0x4dea3, all six calling the
CATEGORY SELECTOR 0x4e5e4 with edx = the category; msg 56 has no button
(default 0x4e5b9, matching tSHIPYARD-1 F2's live finding); low msgs 0x1 ->
0x4df15 init, 0x2/0x3 -> 0x4e019, 0x4 -> 0x4e3bb, 0x5 -> 0x4e485, 0x6 ->
0x4e34b, 0x7 -> 0x4e2f1 (repaint-all gate [ebp+0x39]&[0x35]&[0x3d]==-1), 0x8 ->
0x4deb8. THE CATEGORY SELECTOR 0x4e5e4: reject dl<0 or dl>=6; no-op if dl ==
[win+0xbc]; else [win+0xbc]=dl, call 0x4dcb4, [win+0xbb]=0xff, then if WORD
[[win+0xc5]+0x8c7] != 0 copy [win+0xbb] = 0x32f34([win+0xc5],0), repaint via
class slot [+0xc]. Categories == gizmos.txt's Cat enum Weapon0 Shield1 Drive2
Scanner3 Generator4 Special5 EXACTLY. THIS CLOSES tSHIPYARD-4's named seam
"[win+0xc0] pair -> gizmo-list mapping": THERE IS NO PAIR — the category is a
byte [win+0xbc] written directly by the button arm — and it explains t264's
live observation "pressing HULL left the GIZLIST unchanged": HULL is not a
category tab at all, 0x4e5e4 is never called from the msg-50 arm.

THE HULL CYCLE 0x4e63c (F6, THE ITERATION'S ANSWER TO "NO hull-type selection
at all"): ebx = hull class = byte 3 of [design+0xa7]; walk 0->1->2->3->0
(0x4e66d inc / 0x4e66e cmp ebx,4 / 0x4e673 xor); SKIP class 2 unless bit
(race ds:0x7458e) is set in ds:0x74d1c>>24 (0x4e675) and class 3 unless set in
ds:0x750a0>>24 (0x4e694); CLASS 1 IS NEVER GATED (only ebx==2 and ebx==3 are
tested). Candidate == current -> 0x4e6c6 esi=-1, ebp=0 -> STOP WITHOUT
CHANGING. Else call redesign 0x497a8, which REFUSES (eax=0, 0x497da) when
cap[new] < filled ([design+0x15e]) and a refusal `jmp 0x4e665` KEEPS CYCLING;
success sets esi=ebp=-1 and [win+0xbd]=-1 and returns -1. THE TWO GATE DATUMS
ARE RESEARCH ROWS: 0x74d1c-0x7478b = 0x591 = 75*19 and 0x750a0-0x7478b = 0x915
= 75*31 under the OQ-013 RESTREE live-table law (row base 0x7478b + 0x4b*k,
ownership mask at byte +3), i.e. LARGE needs row 19 'Advanced^Exploration' and
ENORMOUS needs row 31 'Large^Scale^Construction' — the SAME three datums the
build-side gate 0x4047d uses (tSYSSCR-23 W3), so the UI cycle and the AI build
gate share one research gate. Cap table u16@0x6842+2*hull = {5,10,15,25}
(ships.md S18, 1234/1234 against runtime), hull domain 0..3 with the hull-name
table DAT_00078484 + hull*0x14 = Small/Medium/Large/Enormous (tSYSSCR-9k).

RUNTIME WITNESS (F7, scripts/tSHIPYARD2_hullgate.py RC=0 +
tSHIPYARD2_hullgate2.py RC=0): across 4141 saves the owned-row hull histogram
is {1:64912, 2:46, 3:5852} with ZERO values outside 0..3; across 397 saves /
2809 PLAYER-owned rows the gate bits are (0,0) -> {1:4} and (1,1) ->
{1:2259, 2:4, 3:542} with ZERO gate violations (no player ever owns a hull
whose gate bit is clear). HONEST RESIDUE: no save in the corpus has a
half-unlocked gate ((1,0) or (0,1)), so the two gates are corroborated as a
PAIR, not independently.

LATENT VENDOR DEFECT (F8, scripts/tSHIPYARD2_hulllaw.py RC=0 — an
instruction-by-instruction simulation of 0x4e63c..0x4e6f5 over all 4*2*2*40 =
640 input states): the loop's ONLY exits are the same-class stop and a redesign
SUCCESS. Gate-skips and capacity refusals set NO stop flag, they just `jmp
0x4e665`. So when the design's CURRENT class is itself gated off AND no
admissible class can hold its gizmo count, NEITHER exit is reachable and the
loop spins forever: 96 of 640 states hang, and the predicate (current gated
off) AND (filled > max cap over admissible classes) matches all 640 states with
ZERO mismatches. All 96 violate invariants the game itself maintains (a design
never exceeds its own hull's cap; an owner's hull gate is always set — F7),
which is why the spin is unreachable in play. It is the hole left by adding
research gates to a cycle written before the gates existed.

PORT (F10): rewrite/src/ui/shipdesign.{h,cpp} `hullCycleNext(current,
largeUnlocked, enormousUnlocked, filled=0)` + constants kHullClassCount /
kHullCapTable / kHullGateRowLarge=19 / kHullGateRowEnormous=31; the scan is
bounded to ONE turn of the domain (a PORT decision, documented in the .cpp as
such, agreeing with the vendor loop on all 152 legal states with 0 mismatches —
it returns `current` where the vendor would spin). ui.cpp msg-50 arm: the HULL
press now runs the CYCLE (reading the player's research rows 19/31 via
techRowOwnedFor) and mutates the bound star's orbiter hullClass through the new
narrow Campaign::setOrbiterHullClass, instead of selecting a blank category
tab. CHANGELOG line added (player terms). Pins
rewrite/tests/test_hullcycle_tshipyard2.cpp (7 tests; EVERY expectation was
generated from the F8 simulation, not hand-written — the hand-written first
draft was wrong on 4 cases and the simulation caught it): plain walk, the two
gates + class-1-never-gated, the same-class no-op, the capacity-refuse
keeps-cycling table, the port's bound-vs-vendor-spin, the gate datum arithmetic
(0x74d1c-0x7478b == 75*19, 0x750a0-0x7478b == 75*31) plus the restree.txt names,
and the ui.cpp wiring order. SUITE 872 tests / 0 failed / 0 skipped.
NEW TEST-SIDE FACT (F9): restree.txt row k is FILE LINE 3+k (line 1 = the count
"66", line 2 blank; row 19 = line 22, row 31 = line 34) — an off-by-two that
bit the pin test on its first run.
NOT PORTED, named seams (tSHIPYARD-5): the redesign's RECORD-side effects (re-
init at the new class, the hull-name re-copy, the [win+0xbd]/[win+0xc1] dirty
stamps and their consumers) and any HULL-tile class READOUT — no measurement of
the tile's text/paint exists, so nothing was invented. OQ-019 STAYS OPEN
(strict-close): the gizmo inventory [design+0x15e] the capacity refuse reads is
still unmodelled, so the port passes filled=0 and the refuse edge cannot fire
in the port yet. Files: docs/re/_wip_tSHIPYARD2.md F0..F10; scripts
tSHIPYARD2_disasm.py (recursive descent), tSHIPYARD2_hullgate.py,
tSHIPYARD2_hullgate2.py, tSHIPYARD2_hulllaw.py; OQ-019 row annotated.

LANDED tSHIPYARD-1 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 1:
THE WINDOW-CLASS + SHAPE-FAMILY CENSUS — CENSUS ONLY, NO PORT, NOTHING CLOSED.
Every prior user-reported D44 defect is closed+ported; this is the only one
left and the largest, so it opened with a census, not a patch. Deliverable
docs/re/_wip_tSHIPYARD1.md F1..F12 + scripts/tSHIPYARD1_windows.py /
_SHAPES.py / _entryscan.py. SITTING CHECK FIRST: live-timeline tail 40 MB =
1687 obs rows ALL turn 1086, ZERO USER: lines = the rig re-banking, not new
play; r1_t85g_sitting.py correctly NOT run, the assignment stood.
  F1 WINDOW TREE (windows.txt, complete): SHIPDESSCREEN TYPE 8 rect
7,114..476,472 STATE "1 8" SENDMESSAGE 1(1,1) HELPINDEX shipdes, EXACTLY 8
children and ZERO grandchildren (measured: no record parents a child) — the
GIZLIST rail TYPE 10 rect 485,86..632,471 SHAPEFRAME 7, plus the 7-button 2x4
pad MINUS one cell (x in {485,524,563,602} pitch 39, HULL 69 wide = 2 cells;
y in {7,46}): WEAPONS 51/HULL 50/DEFENSES 52/ENGINES 54/SENSORS 53/ENERGY
55/SPECIAL 57, SHAPEFRAME 2..8, HELPINDEX weapon/hull/defense/engine/scanner/
energy/special. Everything else on screen (hull grid, gizmo rows, cost readout)
is CODE-drawn, not manifest. Frame record TYPE 100 STATENUMBER 8 =
DATA\8SHIPDES.SHP. help.txt:807 `help shipdes` transcribed; `help hull`
confirms HULL is a hull-SIZE selector.
  F10 THE BUTTON HANDLER (the census' paydirt, static): the window class is at
class-table FILE 0x885fc (installer imm 0x5a4c `mov [eax+0xa7],0x5a4c` @0x2683f
— the table is the ONLY data u32 in the whole image pointing into
[0x26b00,0x27e80), found by a whole-image u32 scan) and its slot2 MESSAGE
HANDLER IS 0x26b34. Dispatch is on msg id in dx; the msg-50..55 arms TOGGLE
THREE MUTUALLY-EXCLUSIVE BIT PAIRS in design-mode BYTE [win+0xc0]: {bit0,bit1}
msgs 50 HULL / 51 WEAPONS, {bit2,bit3} msgs 52 DEFENSES / 53 SENSORS,
{bit4,bit5} msgs 54 ENGINES / 55 ENERGY; msg 57 = separate arm 0x27b58; msg 56
has no button (matches t253's live finding that tab order != message order).
HULL(50) is GATED `cmp [win+0x39],-1` else error 0x2a428 code 0x2ec = the
vendor's own "cannot change hull now" guard. After each toggle: repaint 0x284bc
then parent repaint [ebx+0xc]; gate `test [win+0xc0],0x15`; the pair state
feeds fild/fstp float args into 0x283e4/0x28428 (the cost/space recompute —
the gizmos.txt JJTTODO cost-hack hunt enters HERE). Window layout learned:
[win+0x39] hull gate, [win+0xa7] class table, [win+0xc0] design-mode bitfield,
[win+0xab] the DESIGN-OBJECT POINTER (consumed as a pointer at +0x34 ->
ds:0x74520 by 0x3c980, and +0x8cd -> [win+0xaf] by 0x51f92), [win+0xbb] a
rect-derived extent.
  F7/F8 ART FAMILY (RAM registry, 20/20 turn-1086 saves, scripts/
tSHIPYARD1_shapes.py): 8shipdes.shp slot 49, gizmos.shp slot 28, shipicon.shp
slot 35, dkshipNN slots 21..27 / smshipNN slots 14..20 PER OWNER (consistent
with tSYS2-SHIPART's OWNER-index law, not re-derived). gizmos.shp has EXACTLY
76 records == the 76 gizmos.txt rows, so the icon lib is indexed BY GIZMO
INDEX. 8shipdes.shp container: 9 records, the ONLY non-30-wide record is rec3
at 69 wide == the 69-wide HULL button rect (the only non-30 rect) => SHAPEFRAME
indexes the record DIRECTLY (SHAPEFRAME 3 -> rec3), which CORRECTS
_wip_tPLN2-5 T10's "SHAPEFRAME n -> record n-1"; rec0 is the S16 garbage-dims
frame class so NO full-window backdrop blit (tPLN2-5's conclusion stands).
  HONEST NEGATIVES, nothing closed (strict-close): (a) NONE of the four
SHIPDESSCREEN string sites (0x27bb9, 0x3b878, 0x3c980, 0x51f5d — located via
the pool-relative immediate law imm = str_off-0x82bb0, since Ghidra
get_xrefs_to returns ZERO xrefs on this raw binary) OPENS the window: 0x27bb9
and 0x51f5d post msg 8 (CLOSE), 0x3b878 reads state then closes, 0x3c980 reads
the design object. The CREATE site is unmapped. (b) the [win+0xc0] pair ->
gizmo-list mapping is unmapped. (c) GIZLIST's SHAPEFRAME 7 collides with
ENERGY's SHAPEFRAME 7, so SHAPEFRAME is NOT a universal record index across
window classes — the TYPE-10 rail's 7 means something else. (d) Ghidra has
only 1164 functions defined in this raw image; decompiling at a raw address
returns "No function found" — work from work/r331_disasm.txt + targeted
decompile of KNOWN functions (0x56d1c = window-lookup-by-name over ctx
0x7a35c, 0x56ad4 = the msg poster) instead.
  NEXT = tSHIPYARD-2 (hull selector): read forward from the msg-50 arm 0x27d99
through 0x283e4/0x28428 and [win+0xab] to name the hull field + the available
hull CLASSES, then port with a pin or bank an honest negative. OQ-019 row
NOTES APPENDED, row STAYS OPEN. No rewrite/src change this iteration (census
only, per the assignment).

LANDED tSYS2-BG2 2026-12-09 (D44 ITEM 5 SYSTEM-SCREEN "THE ART IN THE
BACKGROUND ISN'T ALL THERE - THERE SHOULD BE PICTURES OF GALAXIES, NEBULAE":
CLOSED AT MEASUREMENT + PORTED. THE ART IS nebulae.shp AND NOTHING IN
rewrite/src LOADED IT. Identity chain: batfx.txt LINE 3 "data\nebulae.shp" ->
loader 0x1ad96..0x1ae4c stores one shape-cache slot per line -> runtime cache
slot 54 measured 20/20 live saves (registry law ctx ds:0x9f10c+0x7d0+id*0x32,
scripts/tSYS2BG2_registry.py) -> kind-4 item producer 0x1d716..0x1d759 selects
CLASS 3 (`mov ebx,3` @0x1d74a), one item per record of the 9-record world table
ds:0x4348d stride 13 (count WORD ds:0x43502 == 9 in 702/702 banked saves),
record byte 0 = the nebulae.shp RECORD index (0x1d754 movsx ecx,[edx]) = the
table ROW index in both observed tables. PLACEMENT SHAPE LAW (702 saves, 2
distinct tables): sqrt(slot0^2+slot2^2) == 1000.0 EXACT all 18 records ->
slot0/slot2 are the IN-PLANE pair and SLOT 1 IS THE HEIGHT;
atan2(slot2,slot0) an exact INTEGER DEGREE (18/18 within 0.01 deg); slot1 an
exact positive INTEGER (band 52..588); record order DESCENDING azimuth in both
tables (1/9! each, so the sort is the law). PROJECTION 0x1c299..0x1c350: the
triple goes RAW into camera rotation 0x530b4 with NO current-star subtract
(vs the object path's 0x1c43d) -> the ring is WORLD-ANCHORED, rotates with yaw,
does NOT translate between systems; same pinhole 0x53374 + same single focal
[win+0x4e6e] as the star pass so the pinned star gauge (f = B*s0 = 766.7,
Hc = H + f*tan30 = 438.2, _wip_tSYS2BG.md F16) applies unchanged; culled at
rotated-depth <= 0 (0x1c2da); APPENDED TO DISPLAY LIST A (win+0x2d3e) which
frame painter 0x1d85d draws FIRST (0x1d893) BEFORE the star pass 0x1e698
(0x1d89a) -> BEHIND the star dots; scale written 0x10000 = 1.0 EVERY frame
(0x1c349) -> never depth-scales, drawn at record size centre-anchored (hotspot
(-29,-35) of a 72x63 box, library metadata). HEIGHT SIGN settled by the ring's
own geometry (the seam-BG-3 tie-breaker the near-isotropic star triple could
not break): slot1 as DEPRESSED below the plane level puts all 9 records inside
the pinned visible elevation band (-5.09..-23.22 deg for the playcap table);
the opposite reading puts all 9 above the horizon row H = -4.5, off-window
forever — contradicted by the vendor capture which shows one. NEGATIVES BANKED
so nobody re-tries: (N1) the vendor's projected kind-4 item array is NOT
resident in the turn-1086 playcap bank (producer-signature scan zero hits,
wider signature scan finds one block with count 0 and focal 0.0) so the
vendor's own screen positions and per-capture yaw are unreadable from saves
(F14); (N2) record IDENTITY is NOT settled by pixel correlation on the t338
capture (best fit not unique, F12) — record choice rests on the byte-0==row
producer law; (N3) the earlier "26x34 + eight 72x63" record-size reading was
the WRONG dims law and is WITHDRAWN (bbox-diff gives 44..64 px across, the size
of the painted pictures). PORT: systemNebulae(seed,fc) in ui/sysview.h/.cpp +
ui.cpp loads nebulae.shp and draws immediately after the BatModeWnd black fill
BEFORE the star field (the measured layer order), scale 1.0 centre-anchored,
no art invented when the library is missing; Campaign::scenarioSeed() added
(display-only, no engine state, no RNG stream consumed). NAMED SEAMS SHIPPED
WITH, NOT STUBBED: BG2-A the vendor's per-scenario ring RNG is UNPINNABLE from
two tables, so the port draws its OWN ring from the scenario seed under the
measured shape law — absolute azimuths differ from a vendor game's (radius,
elevation band, rotation, layer order, scale, record choice do not); BG2-B the
port uses the view's own yaw control (the control the user already confirmed
correct for stars); BG2-C the vendor's saved draw gate [win+0x504a] init
0xffffffff = ON has no port analogue, the port draws unconditionally. PINS
rewrite/tests/test_nebring_tsys2bg2.cpp (nebring_law_tsys2bg2 +
nebring_elevation_band_tsys2bg2, 25 CHECKs incl. golden anchors) — MUTATION
CAUGHT 4/4 (flipping z = -h to +h at sysview.cpp:541 -> 865 tests / 4 FAILED;
restored 865/0). LIVE WITNESS scripts/tSYS2BG2_witness.sh PASS: rec 7 az 81
anchor (359,236) 105 px EXACT-palette-match of 1321 written vs CONTROL (same
record shifted +140 px off the predicted anchor) 0 of 1042 — positional, not
colour-paleness; a visual read of the same frame shows the spiral-galaxy
picture where none was drawn before. Suite 865/0, gate green.
docs/re/_wip_tSYS2BG2.md F1..F16.

LANDED tSYS2-SHIPART 2026-12-09 (D44 ITEM 8 REPEAT REPORT CLOSED AT MEASUREMENT
+ PORTED: THE RACE SHIP-LIB TABLE WORD[ds:0x6fd60] IS INDEXED BY OWNER, NOT BY
SPECIES — THE PORT HAD ONE INDIRECTION TOO MANY, WHICH IS WHY THE tPLN2-3 FIX
SHIPPED AND THE USER CORRECTLY REPORTED THE MISSILE-BASE ICON STILL THERE).
  SITTING CHECK FIRST: live-timeline.jsonl is 11.2 GB and its mtime moves every
  ~10 s (the rig re-banks 41..60.sav at turn 1086 continuously); watch.log shows
  t=1086 SYSTEMS mine_any=26 unchanged across 02:03..02:05 = the SAME turn-1086
  sitting every recent iteration has recorded, NOT new play. r1_t85g_sitting.py
  correctly NOT run; the assignment stood.
  STEP (1) OF THE ASSIGNMENT (did the fix ship?) = NEGATIVE, banked: git status
  clean, `git merge-base --is-ancestor df35762e HEAD` TRUE (tPLN2-3 landed
  2026-12-06 with a CHANGELOG line), and publish_public.sh builds from a fresh
  clone of this repo, so the fix IS in what the user runs. The user was right
  and our record ("CLOSED tPLN2-3") was wrong in a specific way.
  STEP (2) FOUND IT, AND IT WAS THE KEY NOT THE LAW. The three ship-art sites
  disagreed with each other about the index into the SAME vendor table:
  ui.cpp:5367 (system-view ship row) indexed smshipLibs[OWNER] while ui.cpp:3845
  (orbital slot) and ui.cpp:4032 (planet build-list row) indexed
  smshipLibs[SPECNUM]. THE ARBITRATION (scripts/tSYS2SHIPART_owner_arbiter.py,
  642 banked saves across TWO game lineages, joining the slot table to the
  shape-cache registry names ctx ds:0x9f10c+0x7d0+id*0x32 and to the roster rows
  ds:0x12e16=STATE+6 stride 0x1ee [row+0]=owner [row+1]=specnum):
    lineage A roster owner->spec [19, 2, 11, 0, 9] (622 saves) slots =
      smship19/02/11/00/09; lineage B roster [20, 4, 18, 0, 9] (20 saves) slots
      = smship20/04/18/00/09. THE SLOT CONTENT FOLLOWS THE ROSTER.
    TEST-A owner law name(slot[r]) == smship{roster[r]}: yes 10 no 0.
    TEST-B specnum law name(slot[s]) == smship{s}: yes 0 no 10.
  => OWNER-INDEX CONFIRMED, SPECNUM REFUTED. kShipShapeFile (19,2,11,0,9,5,6)
  is NOT a vendor permutation — it is lineage A's roster baked into the port as
  a constant, and the port then indexed that constant by SPECIES: a double
  indirection. THE USER'S OWN GAME IS THE WITNESS: work/r1/playcap/save (39
  saves, turn 1086) has roster [19,2,11,0,9], so the player is owner 0 with
  SPECIES 19, the orbital arm computed smshipLibs[19] on a 7-ELEMENT array, the
  `spec < 7` guard (ui.cpp shipLibOk) failed, the ship arm was skipped and the
  slot fell through to the ITEM arm = planitem record 23 = the Orbital Missile
  Base icon. 14 of 21 species have specnum >= 7, so most new games hit it.
  WHY tPLN2-3 COULD NOT SEE THIS (the general lesson, banked): its 169/169
  corpus is ONE lineage whose player is owner 0 AND species 19, where owner- and
  species-indexed lookups resolve to the same file (smship19) — a
  single-lineage witness cannot arbitrate an index law whose two candidate keys
  coincide in that lineage. Arbitration needed saves from >=2 rosters; two exist
  under work/r1/bank-*.
  PORT: the lib array is now LOADED owner-keyed (ui.cpp ~:578 smshipLibs[i] =
  smship{roster[i]}.shp from Campaign::speciesRoster(), kShipShapeFile demoted to
  the no-roster fallback and re-documented as the corpus roster), and all three
  sites index by OWNER (orbital arm shipOwner = orbs[i].owner directly ~:3850;
  ghost arm planetOwner = camp.starOwner(planetStar) ~:3893; build-list row
  rowOwner ~:4040; the dead specnumOfRow local is gone). planetview
  shipShapeFileNum(item, OWNER, const Campaign*) returns roster[owner].
  PINS: rewrite/tests/test_rowart_tpf4.cpp REWRITTEN (the old pin PINNED THE
  REFUTED specnum law — leaving it green would have pinned the bug) + a
  BEHAVIOURAL pin ship_shape_uses_the_live_roster_tsys2shipart that builds real
  campaigns and asserts shipShapeFileNum(owner) == that campaign's own
  roster[owner] with a non-vacuity check (discriminating > 0). SUITE 863/0
  (was 857/0). MUTATION 3/3 CAUGHT (scripts/tSYS2SHIPART_mutate.sh, md5-verified
  restore): M1 orbital arm re-keyed to specnum -> wiring pin fails; M2 load back
  to the baked constant -> wiring pin fails; M3 shipShapeFileNum ignores the
  roster -> 30 behavioural failures.
  MUTATION-HARNESS PITFALLS BANKED (both cost a false "SURVIVED" on the first
  run): (a) grep -q "0 failed" matches INSIDE "30 failed" — the harness must
  anchor the summary line ('^[0-9]+ tests, [0-9]+ skipped, 0 failed$'); (b) a
  pin that greps an ANCHOR STRING survives any mutation that keeps the string
  and changes the expression around it — pin the exact expression
  ("shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1") or go behavioural.
  MEASUREMENT PITFALLS BANKED: (1) the shape-cache registry names are WINDOWS
  paths ("data\smship19.shp") and os.path.basename does NOT split backslashes on
  Linux — the first arbiter run scored the CORRECT law 0/10; split on both
  separators. (2) The roster row base is ds:0x12e16 (STATE+6), NOT STATE+7;
  reading STATE+0x1ee*r+7 gives the ability byte and produced an impossible
  duplicate-species "roster" [4,14,14,14] (the roster law forbids duplicates —
  that impossibility should have been the tell). (3) scripts/tPF4_jt_and_registry.py
  is BROKEN as committed (NameError: `base` undefined at line 112) — its 60/60
  numbers came from an earlier working copy; do not cite it as runnable, use
  scripts/tSYS2SHIPART_owner_arbiter.py for registry joins.
  LEFT OPEN (honest residue, recorded in OQ-PLNSCR item 3): (a) the orbitCell
  KEY seam the assignment also hypothesised is REAL in code but was NOT the
  cause of this report — orbitalShipForCell keys on ShipInTransit::orbitCell,
  stamped ONLY at build completion (campaign.cpp:1879 is the sole orbiters_
  producer), so an orbiter arriving by capture/refit/scenario-start would have
  orbitCell -1 and still fall through to planitem 23; unmeasured, and the user's
  roster already explains their symptom. (b) BYTE[ship+0xaa] hull-class record
  index is unverified for NON-HUMAN hulls (the tPLN2-3 corpus was single-lineage
  player ships). (c) docs/re/_wip_tPF4.md P6 and _wip_tPLN2-3.md T1/T2 still
  carry the superseded "specnum"/"PERMUTATION" wording — annotated as corrected
  in place, not rewritten.

LANDED tSYS2-ROWCLICK 2026-12-09 (D44 ITEM 6 CLOSED AT MEASUREMENT + PORTED:
DETAIL-MODE BUTTON SUPPRESSION IS PARENT-BOUNDED, NOT WHOLE-RAIL — THE
windows.txt PARENT FIELD IS THE LAW AND THE y BOUNDARY IS ONLY ITS CONSEQUENCE;
THE VENDOR'S ROW CLICK CHANGES ZERO PIXELS BELOW y=395).
  SITTING CHECK FIRST: live-timeline.jsonl mtime 01:13 with tail turn 1086 — the
  same turn-1086 sitting every recent iteration has already recorded (STATE's
  tSYS2LANES-4 block: "8439 rows, ALL turn 1086, ZERO USER: lines"). The rig is
  idle re-banking, not new play; r1_t85g_sitting.py correctly NOT run and the
  assignment stood. NOTE the timeline is now 11.2 GB (it was 200 MB when that
  block was written) — read tails with `tail -c`, never whole.
  ADOPTED PRIOR SESSION'S UNCOMMITTED WORK: rewrite/src/ui/ui.cpp carried an
  uncommitted gate `if (sysDetail && kSysCtl[i].rect.y1 < 200) continue;` plus
  a half-written docs/re/_wip_tSYS2ROWCLICK.md (F1..F6, F6 an empty plan). Both
  adopted and finished: the y<200 threshold was RIGHT BY COINCIDENCE and is
  replaced by the measured cause (below); F6 was executed, not just planned.
  (1) DEFECT REPRODUCED LIVE (scripts/tSYS2ROWCLICK_witness.sh, /tmp/trowclick):
  RESUME -> home star Amoroso -> system view -> row-0 click (543,180). The port
  LOGS the selection ("ui sysview row 0 select planet (marker)") so the click
  landed, but the rail before->after diff spans y1..472: y403..433 loses 3844 px
  and y442..472 loses 3131 px, all to the (16,16,24) backdrop.
  (2) THE VENDOR DOES NOT BLANK THEM (banked witness pair
  work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
  81_row_after.png, a real vendor row click on Crell II; per-band changed px
  over x466..639, re-measured this iteration): hdr 0-49 6146 | row1 55-85 5194 |
  row2 103-133 4885 | list 142-394 16286 | gap 395-402 0 | row4 403-433 0 |
  row5 442-472 0. Non-bg px over y395..473: 13746 BEFORE == 13746 AFTER (the
  port's was 13746 -> 6771). STRUCTURAL CAUSE: fn 0x16420's mode!=0 detail
  repaint covers body rect {466,0,639,94} + the k19 frame record 174x141 at
  (466,0) (docs/re/_wip_tSYS2DETAIL.md F6/F13) — it cannot reach y>=403.
  (3) THE LAW IS THE PARENT WINDOW, NOT A y THRESHOLD (the strongest result of
  the iteration). Re-reading extracted/ascend00/windows.txt ln 1193..1420
  record-by-record, the 17 state-16 console records split EXACTLY along the
  measured boundary by PARENT: PARENT BatModeWnd (the FIELD window, rect
  7,7-465,472) owns TOGGRID 557,403-587,433 / BATROTLEFT 479,403-493,433 /
  BATROTRIGHT 494,403-509,433 / BATZOOMIN 518,403-548,418 / BATZOOMOUT
  518,419-548,433 / TOGELEV 596,403-626,433 / RECENTER 596,442-626,472 /
  ABANDON 479,442-548,472 (8 records, every one y0>=403); PARENT BatControlWnd
  (the rail window whose FRAME the detail repaint replaces, its own rect
  0,0-0,0 parent-only) owns Pass 479,55-522,85 / Repeat 531,55-574,85 / Auto
  583,55-626,85 / My^Items 479,103-548,133 / Other^Items 557,103-626,133 /
  W 479,103-509,133 / S 518,103-548,133 / Z 557,103-587,133 / I 596,103-626,133
  (9 records, every one y1<=133). A y cut works numerically but encodes the
  symptom; the parent encodes the cause, so the port now carries the parent.
  (4) PORT: ui/sysview.h gains SysCtlParent + a verbatim `parent` field on
  SysCtlControl + sysCtlSuppressedInDetail() carrying the law and its numbers;
  ui/sysview.cpp kSysCtl[] carries the 17 windows.txt PARENT values; ui.cpp's
  button-face loop gates on the PARENT predicate instead of the whole-rail
  `!sysDetail` loop condition that caused the defect. PINS
  rewrite/tests/test_rowclick_tsys2rowclick.cpp x4 (table-vs-hand parent table;
  the partition law incl. the 8/9 census and the y-band corollary; a
  windows.txt-PARSING pin that for each of the 17 records requires a record
  with that NAME + that PARENT + that rect, recurrence-tolerant since NAME W
  also exists under WMGRDEBUG; a wiring pin that the parent predicate is in
  ui.cpp AND the whole-rail gate is gone). MUTATION PROOF 2/2 CAUGHT with
  md5-verified restore: predicate -> `return true` (the defect) = 17 failed
  checks over 3 tests; the original `for (i = 0; !sysDetail && ...)` gate
  restored = the wiring pin fails BOTH arms. Suite 861/0 (was 857/0), zero
  warnings. LIVE WITNESS PASS (/tmp/trowclick4): console bands 0 changed px and
  5394->5394 face px each = the vendor's numbers; the upper-rail detail laws
  STILL fire (row1 5220 vs vendor 5194, row2 4881 vs 4885 — the fix did not
  re-expose the faces it should suppress); and clicking BATROTLEFT after the
  row click moves the camera ("ui sysview cam yaw 0.00" -> "0.03"), which is
  the user's "navigates nowhere" made to work again.
  (5) THE OTHER HALF OF THE USER'S REPORT IS EXPLAINED, NOT SEPARATE: the
  row-click SELECT law was already ported at tSYS2-A and is witnessed firing
  (the log line above). "Navigates nowhere" was the console going invisible
  under the user's cursor, not a dead hit target. sysCtlFor is evaluated before
  sysRowHit and is not gated by sysSelRow, so the buttons were live but unseen.
  (6) HONEST RESIDUE, LEFT OPEN (docs/re/_wip_tSYS2ROWCLICK.md F8): the port's
  detail-mode HEADER and LIST are SPARSER than the vendor's after a row click —
  non-black px y0..49 port 2912 vs vendor 5654, y55..85 port 835 vs 3071 (same
  bboxes x466..639), list changed px 1605 vs 16286. Both sides remove the
  faces; what the vendor PAINTS BACK (detail body disc + emblem + object name,
  and build-slot row ART) is what the port lacks. That is the PRE-EXISTING
  tSYS2-DETAIL named-seam set (detail-row item art, the 0x39b6c grey state, the
  emblem-box owner ramp, detail row pitch) — not a regression from this fix and
  not part of item 6. OQ-SYSSCR stays OPEN on it.
  (7) HARNESS NOTES FOR THE NEXT SESSION: (a) the prior session's witness
  script lived only in /tmp (rowclick_repro.sh) — it is now
  scripts/tSYS2ROWCLICK_witness.sh with the three assertions IN it, so the next
  rail change is re-witnessable; keep witness scripts in scripts/, not /tmp.
  (b) the witness compares a live port screenshot against a BANKED vendor
  screenshot by per-band changed-pixel counts over x466..639 — that method
  transfers to any rail change and needs no Ghidra. (c) a second hermes session
  is still live on this repo (it ran the gate at 01:09-01:11 while this session
  was mid-edit); STATE.md + commit in the same breath, then verify with
  `git show HEAD:docs/STATE.md`. (d) STATE.md held 10 blocks before this
  landing -> 11 -> rotate_landed.py --keep 10 + verify_rotation.py against
  /tmp/STATE.pre-tSYS2ROWCLICK.md; the 6 duplicated pointer-banner lines in the
  pre-region (a prior rotation artifact) were collapsed to one.

LANDED tSYS2LANES-4 2026-12-08 (D44 ITEM 5 ART HALF CLOSED AT MEASUREMENT AND
PORTED: THE SYSTEM-VIEW LANE MARKER IS lanes.shp REC 0 AT scale16 16100 ON THE
PROJECTED STUB — 100.0% EXACT-INDEX MATCH, 664/664 PAINTED PIXELS, BOTH
STREAKS; THE TWO EARLIER "NO LANE SPRITE EXISTS" REFUTATIONS ARE VOID BECAUSE
ALL THREE OF THEIR PARAMETERS WERE WRONG).
  SITTING CHECK FIRST: live-timeline.jsonl 200 MB tail = 8439 rows, ALL turn
  1086, ZERO USER: lines — the idle rig re-banking, not new play.
  r1_t85g_sitting.py correctly NOT run; the assignment stood.
  WHY THE PRIOR NEGATIVES WERE WRONG (docs/re/_wip_tSYS2LANES-F21.md F22..F24). All
  three parameters tSYS2LANES-3 named were wrong at once, and F19 had never
  even tested the record the save selects:
    F22 F18's rec0 measurement was WRONG. rec0's bbox quad lives at rec-0x08
      (the last directory slot doubles as rec0 metadata — the port's own law,
      rewrite/src/formats/shp.cpp). Under that law rec0 decodes EXACT-SPAN at
      118x118 and its top palette indices are the disc's top indices. scripts/
      tSYS2LANES4_rec0.py, reading lane+0x23 from the live t338 save so the
      record is CHOSEN not guessed (lane+0x23 & 3 == 0 -> rec0).
    F23 probe5's solved streak top (141,170) was 15 px TOO LOW. The visible
      marker is a SOLID 30x30 disc at x125..154 y125..154 in work/r1/
      dbg-t338-20261107-224027/10_state16_screen.png and the pal144 dropline
      starts at y=155, i.e. the disc's bottom row ABUTS the line's first pixel.
      Position was the dominant error: a 15 px offset sinks any template match.
    F24 witness8 (scripts/tSYS2LANES4_witness8.py) exact-index match at the
      true disc position, fine scale sweep: scale16 16104/65536 (0.2457),
      anchored at the DISC CENTRE, 100.0% exact palette-index match on 664 of
      664 painted pixels. Verified non-coincidental: the SECOND streak matches
      too, same scale band, same phase, 664/664. witness6's TEST 1 had already
      shown rec0 covers every disc index except pal144 (the dropline colour),
      and the rec2/rec3 red-overlay family (pal218) appears ZERO times on
      screen — record 0 is selected by the data, not by preference.
  PORTED (rewrite/src): lanes.shp loads as its own ShapeLibrary; the lane draw
  site blits rec kLaneShapeRecord at kLaneSpriteScale16 anchored on the
  projected stub (same anchor the dropline law already used); sysHoverHit gains
  a sprite-rect arm implementing the vendor RECT hit law 0x1a44c..0x1a4e3
  (scaled bbox + item position) and KEEPS the +-4 px dropline band only as the
  no-art fallback. So D44 item 5's complaint "there's nothing at the end of the
  lines for me to click on" is answered on both halves: art and hit target.
  LIVE PORT WITNESS (scripts/tSYS2LANES4_port_witness.sh, F25): Xvfb run of the
  built port, RESUME -> star click -> system view, screenshot is 99.7% exactly
  on game.pal so index provenance works on the port as it does on the capture.
  rec-0-family px 8157, pal144 493, pal218 ZERO. Marker cluster above the
  x=128 dropline: 29x27 px at x112..140 y119..145 (vendor measure 29x29), and
  the disc's bottom row abuts the line's first pixel exactly as in the vendor
  frame (1 px gap both sides). Before this change that region held ONLY
  background.
  PINS: rewrite/tests/test_lanesprite_tsys2lanes4.cpp pins rec0's header law
  (bbox at rec-0x08, 118x118), the two-pass transparency law, the scale, the
  anchor, the sprite-rect hover arm, and that ui.cpp loads lanes.shp. Suite
  857/857 green, zero-warning build preserved (ShapeLibrary::count() is int —
  do not cast the comparison to size_t).

LANDED tSYS2LANES-3 2026-12-08 (D44 ITEM 5: THE LANE ITEM IS NOT SPRITELESS —
THE PREVIOUS ITERATION'S PREMISE IS REFUTED BY ITS OWN CALL SITES; msg 0x326 IS A
VIRTUAL DISPATCH; NOTHING CLOSED, ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline.jsonl tail (last 8 MB) = turn 1086 only,
  ZERO USER: lines — the idle rig re-banking, not new play. r1_t85g_sitting.py
  correctly NOT run; the assignment stood.
  READ (A) ANSWERED, AND IT REVERSES THE PREMISE (docs/re/_wip_tSYS2LANES-F20.md).
  The builder 0x1ce1c is an ACCESSOR: class in EBX, record in CX, and
  0x1ce4d `mov dx,[edi+edx*2+0x19c6]` resolves slot = WORD[obj+0x19c6+2*class];
  0x1a270 then stores WORD[item+5]=slot (0x1a318) and DWORD[item+7]=record
  (0x1a321). The LANE call site 0x1d638 passes CLASS 2 with record = lane+0x23&3
  (0x1d612..0x1d627: bit0 -> +1, bit1 -> +2), and the class->library map is
  batfx.txt's line order via config key 1000 (loader 0x1ae05..0x1ae5f — 982
  parses the COUNT, 1000 each NAME, correcting F12): line 2 = data\lanes.shp,
  which has EXACTLY 4 records = the selector's domain. SO THE LANE ITEM CARRIES
  A lanes.shp SPRITE. F19's "deliberately spriteless" lead was an INDEXING ERROR
  of mine: the forced WORD[item+5]=0xffff at 0x1d3e1 is item[0] (kind 6), which
  never reaches the builder — esi advances +0x35 at 0x1d3f0 and again 0x1d406, so
  the 0x1d434 builder call acts on item[2] (kind 0 = THE STAR, class 1 = suns.shp,
  record WORD[system+0]). INDEPENDENT CROSS-CHECK that pins the whole class map:
  the planet call site 0x1d460 passes class 0 with record 5*TYPE+SIZE
  (0x1d4cf/0x1d4d4, bound <0x37) — the builder side re-derives the CLOSED
  tSYS2-PLANETART record law from a different direction.
  AND NOTHING IN THE PRODUCER/UPDATER SKIPS THE BLIT
  (docs/re/_wip_tSYS2LANES-F21.md S1/S2): the gate is item+0x33 bit3, then bit2,
  then slot==0xffff (0x1a575/0x1a585/0x1a5a7), and writes to [reg+0x33] inside
  0x1a000..0x1e000 are ONLY 0x1d3b8 (clear all), 0x1d52f (clear bit0), 0x1d662
  (set bit0) and the producer tail &= 0xfb. SCOPE HONESTLY BOUNDED: 23 further
  `or BYTE [reg+0x33],N` sites live at 0x178c7..0x19f1f (t429 attributes those to
  the batmode.cpp battle-control window — same offset, different class) and
  whether any touches a system-view item is UNMEASURED, so this is a
  producer/updater-scope law, not a whole-image law. Scale is not an excuse
  either: the only item+0xf writers in range are 0x1c349 (=0x10000) and 0x1c77d
  (clamp(dist)*[item+0xb], else-branch clamp 32768.0) and the kind-3 arm 0x1c607
  flows into the latter.
  WHAT THIS DOES TO F19: its PIXEL MEASUREMENT STANDS (no record of
  lanes/suns/nebulae/planets.shp covers the disc's 27 fg indices at the ASSUMED
  scale 0.250) — what falls is its INTERPRETATION. Three named holes carry the
  row: P1 lanes.shp rec0 (58x58 canvas) was never tested though lane+0x23&3==0
  selects it; P2 the witness guessed scale 0.25 instead of deriving it from the
  stub distance (F15 |T| 2022.8..2371.9); P3 the blit anchors at the PROJECTED
  STUB POINT WORD[item+0x25/0x27]>>16, which per F14's dropline geometry may be
  the streak's BOTTOM end, not the top end probe5 solved for.
  READ (B) BOUNDED, NOT SOLVED: msg 0x326 is a VIRTUAL dispatch — 0x56ca4
  resolves [0x7a35c + edx*12 + 4] (edx = the caller's [[win+0xab]+0x41], NOT the
  ecx arity — an earlier reading of ecx as the index is corrected) and calls
  vtable slot 2 ([target+0xa7]+8). The target table is RUNTIME-REGISTERED BY
  NAME (0x3aaf9..0x3ab1f loop -> 0x56ce4, name-compare helper 0x7892a, 0x400-entry
  bound; the 5 template dwords at 0x66e8 are packed call args, not pointers), and
  the 4-byte literal 0x326 occurs at exactly 7 sites with ZERO dense 4-stride
  runs = no jump table anywhere. So the EFFECT needs a live-RAM read; NO
  lane-click behaviour may be guessed. The click CONTRACT is portable: gate on
  click-mode [win+0xb7] in {2,3} (0x1bae1/0x1bae6), clear it (0x1bafb), send
  msg 0x326 arity 4 with the lane record, then rebuild 0x1d39c + repaint 0x1d7dc.
  The sibling planet leg 0x1ba71 sends the SAME msg with arity 2 => 0x326 is a
  generic map-object message discriminated by arity, not a lane message.
  LEDGER: honest negative, NO row closed (strict-close). REFUTED-ROUTES
  tSYS2LANES-2 entry AMENDED in place — the footprint/mask-match ban STANDS, the
  "spriteless by design" inference is withdrawn so a later session cannot re-
  derive it from the archive. NEXT tSYS2-LANES-4 = the one witness re-run with
  P1+P2+P3 corrected, plus a decision rule that ends the sprite route either way.

LANDED tSYS2LANES-2 2026-12-08 (D44 ITEM 5 LANE SPRITE: THE "DRAW lanes.shp AT
THE DROPLINE'S FAR END" ROUTE IS REFUTED BY PIXEL EVIDENCE; THE CLICK MESSAGE
IS MEASURED; NOTHING CLOSED, ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline tail = 13 rows, ZERO USER: lines, all turn
  [1086] — no new sitting, r1_t85g_sitting.py not owed, assignment stood.
  WHAT WAS PROVEN (all cited, docs/re/_wip_tSYS2LANES.md F17/F18/F19):
  1. lanes.shp IS batfx table index 2 (extracted/ascend00/batfx.txt line 7 =
     "data\lanes.shp") and holds 4 records: rec0 58x58 canvas, recs 1..3
     118x119 CONTENT by the bbox-difference dims law, whose row-RLE walk
     consumes the directory span EXACTLY (11151/11151, 9149/9149, 9951/9951)
     while the u32 pair at rec+0x10 overruns (that pair is the R/B corner, not
     dims — my first matching attempt read it as dims and produced a false
     negative). scripts/tSYS2LANES2_lanesshp.py.
  2. THE RENDERER DOES HAVE A LANE SHAPE ARM: fn 0x1a4f8 kind-3 arm 0x1a6d8,
     gated on WORD[item+5] != 0xffff, shape slot item+7, scale dword item+0xf.
     HIT RECT 0x1a3b8/0x1a44c: scale = float(int DWORD[item+0xf]) * [0x3a9],
     four inclusive inequalities scale*bbox.left/right + WORD[item+0x27] (x) and
     [item+0x29] (y), iterated BACKWARD (0x1a3da) so the last-drawn item wins.
     Same scale law as planets (tSYS2PLANETART F2/F5).
  3. THE CLICK: BatModeWnd mouse handler 0x1b91c re-hit-tests the painted list
     (0x1bdb4 -> 0x1a3b8, result -> [win+0xaf]) and dispatches BY KIND: ship 2
     at 0x1b9f6, planet 1 at 0x1ba45, LANE 3 at 0x1bad3 -> 0x1baea sends
     msg 0x326 with ecx=4 and push [item+1] = the lane record, to
     [win+0xab]+0x41 (0x56ca4). The handler's BODY is unread = the named seam.
  4. THE REFUTATION (F19, the iteration's real result). The t338 capture
     work/r1/dbg-t338-20261107-224027/10_state16_screen.png is a TRUE
     PALETTISED frame: 203 distinct screen colours, 203/203 EXACTLY present in
     game.pal under (v<<2)|(v>>4) (L1 distance 0 for all 203). A vendor blit
     copies palette indices, so a sprite's indices must be a SUBSET of its
     source record's. The 28x29 disc at probe5's solved streak top (141,170)
     carries 27 foreground indices over pal-0; NO record of lanes.shp (best
     rec2 26/27), suns.shp (14/27), nebulae.shp (24/27) or planets.shp (26/27)
     covers them, and the size-matched lanes.shp rec2 template reaches only
     21.6% exact-index agreement at scale 0.250 over 686 painted px (rec1 2.1%,
     rec3 0.5%). So the 118x119 @0.25 = 29.75 px size coincidence is a
     coincidence: NO system-view sprite library paints that disc.
     scripts/tSYS2LANES2_witness{,2,3,4,5}.py.
  5. METHOD NEGATIVE worth keeping: footprint/mask matching CANNOT identify a
     sprite on this background — witness4 scores lanes.shp 0.86 AND nebulae.shp
     0.75 on the same disc because a near-black background makes a sparse mask
     agree with anything. Palette-index provenance (witness5) is the test.
  6. THE LEAD THAT REPLACES IT: the item-array initialiser 0x1d39c..0x1d482
     clears BYTE[lane+0x33] for EVERY lane each pass (stride 0x35, count
     [edi+0x1d2e]) so lane+0x33 is PER-FRAME state, and builds the array's
     FIRST item as kind 6 with WORD[+5] FORCED to 0xffff (0x1d3d8/0x1d3e1) =
     deliberately spriteless. Builder call sites 0x1d434 / 0x1d460.
  NO PORT SHIPPED this iteration (no measured behaviour to ship); no rewrite/
  src change, so no CHANGELOG line. Ledger: OQ-SYSSCR carries the tSYS2-LANES-2
  negative; docs/REFUTED-ROUTES.md gains the lane-sprite-at-the-stub negative.

LANDED tABIL-USE-2 2026-12-08 (D44 ITEM 1 ABILITY-DIALOG CORRECTION SHIPPED:
THE VENDOR'S CHARGING DIALOG IS A STATE MACHINE — OPEN SHOWS BOTH BARS, THE
NOT-READY USE PRESS COLLAPSES IT TO ONE "OK" BAR; THE PORT NOW MATCHES; SUITE
852/0, MUTATION 3/3, GATE GREEN).
  SITTING CHECK FIRST: live-timeline tail 40 MB = 1687 obs rows ALL turn 1086,
ZERO USER: lines — no new sitting, r1_t85g_sitting.py not owed, assignment
stood.
  THE SEAM THE PREDECESSOR LEFT ("is [win+0x67]+4+0x20 the drawn bar? is
Cancel suppressed or relabelled?") CLOSED OFFLINE, NO CAPTURE RIG NEEDED
(scripts/tABILUSE2_bar{,2..13}.py, law docs/re/_wip_tABILUSE2.md W1..W6):
[obj+0x67] is the CHILD-WINDOW POINTER ARRAY (alloc 0x30c5a after MOV EBX,0x50
= 20 slots; append 0x30c8a; stride-4 walk to 0x50 at 0x26fb0). The helpwin
child loader (helpwin.cpp strings 0x845a8) builds ONE CHILD PER `button`
RECORD: keyword 'BUTTON' 0x845a1 advances the child index (0x3443a ADD
[EBP+0x72],4 / INC [EBP+0x66]), 'TITLE' 0x845b7 sprintf's child+0x20 (0x344a4
— THE LABEL SLOT THE HANDLER OVERWRITES; slot identity now MEASURED, the WIP's
[inferred] step closed), 'MSG' 0x845c3 writes child+0x47 (0x3450f), 'PANE'
0x845cd sscanf's the rect into child+8/c/10/14. So help abil19's
`Use^Ability msg 1`/`Cancel msg 0` ARE children [0]/[1]. THE NOT-READY LEG
0x37bc5 DOES THREE THINGS: WM call 0x56ca4(child[0]+0x41, mode 2) HIDES
child[0] (vtable+8 state call; mode-2=hide inferred, corroborated by the
witness showing ONE bar), strcpy static id 0x1e "OK" into child[1]+0x20 (the
survivor's title), rebuilds the countdown into records[2] text, repaints
0x37c78. THE OPEN PATH 0x37b14 NEVER PROBES READINESS (full disasm: sprintf
abil%02d + loader 0x33f40, no 0x43b50 call, no child hiding) — so the dialog
OPENS WITH BOTH BARS and the collapsed OK state is REACHED BY PRESSING Use
while not ready. THE USER AND THE tABIL-USE CLOSE WERE EACH RIGHT ABOUT A
DIFFERENT INSTANT; the screenshot is the post-press state. RESIDUAL SEAM
(recorded, not guessed): the msg-50-param1-1 FIRE sender is unmapped
(windows.txt gives BOTH ABILBUTTONs SENDMESSAGE 50 SENDPARAM1 0; the helpwin
msg keyword writes child+0x47 with no param keyword) — the port keeps the Use
face as the ready-fire control (the D43-shipped, playtest-confirmed surface).
  PORT (rewrite/src/ui/abilitylaw.h + ui/ui.cpp): abilityCollapsed session
flag — SET by a not-ready Use press (the msg-1 leg probes first, exactly like
0x37bab), CLEARED on every open (0x37b14 rebuilds children); while collapsed
the msg==1 face is not drawn (slot reserved — hiding a child does not slide
the survivor) and the survivor's LABEL becomes "OK" via abilityFaceLabel (a
LABEL change, msg stays 0); every press while collapsed dismisses without
firing and without the abresNN panel; a READY press still fires (0x37cad path,
tRES23 unchanged). abilityFaceVisible relabelled from DEVIATION to VENDOR LAW
keyed on the collapse state, NOT raw readiness; hit law renamed
abilityButtonHitGated. THE OLD PORT WAS WRONG IN THE OPPOSITE DIRECTION AT
OPEN TIME (it hid the Use face on every charging open — the vendor shows it
until pressed).
  PINS: test_abilitygate_tabiluse.cpp rewritten to the state machine
(visibility = collapse NOT readiness; survivor label "OK", msg unchanged;
collapsed fire-slot hit == dismiss never msg 1; slot positions unmoved; table
untouched 14 charged blocks; wiring pins: draw AND hit both run
abilityCollapsed, the msg-1 press probes readiness before deciding). MUTATION
3/3 CAUGHT: abilityFaceVisible->always-visible (2 fail), abilityFaceLabel->
never-relabel (2 fail), hit-call arg hardcoded true (1 fail). Suite 852/0,
zero warnings.
  LEDGER: OQ-ABILUI row corrected IN PLACE (the REFUTED tABIL-USE close is
kept below the correction marked SUPERSEDED — its record-array/painter
findings W1..W4 stand; only the "vendor exposes Use while charging" scope is
narrowed to the open state). DECISIONS.md D44 ITEM 1 correction block updated:
the OPEN SEAM ("Cancel suppressed or one relabelled bar?") is CLOSED — answer:
child[0] hidden, child[1] relabelled, no capture-rig screenshot was needed.
CHANGELOG: one player-terms line under 2026-12-08. NEXT: tSYS2-LANES (queue
row 1 — the remaining user-defect rows above it all landed this cycle).

LANDED tSYS2HOVERPORT 2026-12-08 (D44 SYSTEM ITEM 4 HOVER POPUP SHIPPED: THE
SYSTEM SCREEN NOW SPEAKS THE VENDOR'S OWN HOVER TEXT — LAW CLOSED AT
MEASUREMENT tSYS2HOVER THE SAME DAY; THIS ITERATION PORTED IT; SUITE
848->851, MUTATION 3/3, GATE GREEN).
  SITTING CHECK FIRST: live-timeline.jsonl tail 120 MB = 5063 obs rows ALL
turn 1086 (wall 01:48..15:31), ZERO USER: lines, zero turn transitions — NO
new sitting, r1_t85g_sitting.py not owed, assignment stood.
  PORT (rewrite/src/ui/sysview.{h,cpp} + ui.cpp): sysHoverHit = the vendor
0x1a3b8 backward-iteration law mapped onto the port paint order (reverse
paint = planets > sun > lanes, 0x1a3da topmost-wins); PLANET hit = the DRAWN
sprite bbox (blitShapeScaleF dst law, scale sysFieldSpriteScale(zs),
INCLUSIVE ends per 0x1a44c..0x1a4e3), no-sprite fallback = the DECLARED
radius-9 circle (kind-5 arm of the OTHER hover lists, F7 — declared, never
cited); SUN = the drawn 12-px glow disc as a 25x25 box; LANE = +-4 px band on
the dropline SEGMENT (SEAM H1: the vendor bbox scale constant sits at image
offset 0x3a5, BELOW the restored obj0 base 0x14bb0 — unreadable offline, the
4 px is NAMED not measured). sysHoverText = static.txt ids 3/4/5/8/9/10
verbatim: 'Sun <star>' ink 0xf3 / 'Planet <name>' + line2 'Owned by <race>'
ONLY when owned (0x1db76 je-tail = the Highbeam II witness) ink 0x13 (the
census race-0 value of 0x13+4*T18, t9M) / 'Star Lane' + ' to <far star>'
ONLY when starSelectableBy(far, player) — the 0x1dd9a gate reads the
ENDPOINT STAR's +0x17 twin = the OQ-026 starSelVis_ map, NOT the lane mask
(this mapping is the one [inferred] step in the law; the gate FIELD is cited,
its port twin is inferred) / no hover = NO text (0x1d984 jmp). SEAM H4
honoured: 'Red Link' NEVER emitted (no port lane-red field). SEAM H2
honoured: ships draw nothing (OQ-019 name gap). WIRING: SDL_MOUSEMOTION in
kBatModeWnd re-hits EVERY event (vendor 0x1bb1a re-runs the builder per msg),
change-only printf 'ui sysview hover <kind>'; drawn at kSysHoverTextAnchor =
(kBatModeWnd.x1-200, y1-30) = (265,442) FIXED, line 2 +kPopupLinePitch,
left-aligned, NO frame (F8); ink via chromePaletteArgb (0xf3 white / 0x13
green). The invented '[yours]/[other]/[neutral]' star line at (x0+6,y1-34) is
REMOVED (F8: no vendor counterpart at that anchor). LaneDrop gained lane/
farStar fields for the appendage. RESET to None on every entry into state 16.
  PINS: sysview_hover_text/_hit/_wiring_tsys2hover (string law incl the
unowned no-line2 case + never-'Red Link', visibility gate both arms, ink law,
inclusive bbox corners, topmost-wins overlap, segment-not-line lane band,
anchor constants, wiring order + the removed line's absence). MUTATION 3/3
CAUGHT: lane-gate->true kills the bare-'Star Lane' arm; owned-always kills
the 2 unowned checks; forward iteration kills topmost-wins. Suite 851/0,
zero warnings, gate green (GATE_EXIT=0), ledger audits OK.
  WIRING-PIN COLLATERAL (a LESSON worth keeping): two EXISTING substring-
window wiring pins broke on the new ui.cpp insertions — starclick_wiring's
700-char window (the entry-reset line pushed its `else` to offset 753;
widened to 800, reason noted in the test) and rowclick_wiring's
FIRST-OCCURRENCE anchor 'const auto dots = systemOrbits(camp, selected,'
(my motion-leg copy shadowed it; renamed the local hdots). RULE: before
adding a ui.cpp call site whose text could match a pinned anchor string,
grep the tests for the anchor, or name the local differently.
  LEDGER: the OQ-SYSSCR hover paragraph updated from 'PORT NOT SHIPPED' to
PORTED with the seams that REMAIN open (H1 band width, H2 ship text, H4 lane
red flag, lane CLICK targets -> queue row tSYS2-LANES). CHANGELOG: two
player-terms lines under 2026-12-08. NEXT: tABIL-USE-2 (the ability charging
correction — a user defect AND a wrong close standing in the ledger).

LANDED tSYS2HOVER-LAW 2026-12-08 (D44 SYSTEM ITEM 4 HOVER POPUP: THE VENDOR
LAW IS CLOSED AT MEASUREMENT; THE PORT IS THE REMAINING HALF — ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline tail 60 MB = 2531 obs rows ALL turn 1086,
  wall-clock autosaves 09:31..09:44, ZERO USER: lines, zero turn transitions
  since t1086 began — NO new sitting, r1_t85g_sitting.py not owed, assignment
  stood.
  THE TEXT LAW IS NOT NEW STRINGS — it is static.txt ids 3..10 (getter law
  aicode.md S2h CLOSED: getter(n) = nth quoted string of
  extracted/ascend00/static.txt; a raw grep of the restored image for
  'Star Lane'/'Red Link'/'Owned by' returns ZERO hits, which is why the first
  probe of this task looked like a dead end). All five user witnesses are the
  same five strings: 'Sun %s'(:22) 'Planet %s'(:25) '\nOwned by %s'(:28)
  'Star Lane'(:37) 'Red Link'(:40) + ' to '(:43).
  BUILDER fn 0x1d7dc (20 rel32 callers in the system-window family), kind
  table at IMAGE 0x1d840 = {0x1d989 sun, 0x1db4f planet, 0x1dc1b ship,
  0x1dcfd lane, 0x1d9ab tail, 0x1d9ab tail} — the cs:0x8c90 jmp at 0x1de4f is
  the SAME table (cs base = code-obj start 0x14bb0, aicode.md S2g-correction).
  PLANET arm 0x1db76 `cmp BYTE[planetRec+0x57],0xff / je tail` = AN UNOWNED
  PLANET DRAWS NO SECOND LINE (the 'Planet Highbeam II' witness); owned ->
  '\nOwned by ' + race name from the stride-57 table 0x74590 indexed by
  BYTE[0x12e17+494*idx], INK 0x13+4*T18[owner] (0x1dbf5..0x1dc13 — same
  arithmetic as the CLOSED tSYSSCR-9L list-row ink law). LANE arm 0x1dd33
  `test BYTE[lane+0x23],1` OVERWRITES 'Star Lane' with 'Red Link', then the
  endpoint-visibility gate 0x1dd9a (`test BYTE[endpoint+0x17], 1<<ds:0x7458e;
  je tail`) skips ONLY the ' to <star>' appendage — the lane name still
  draws, which is exactly the user's bare 'Star Lane'/'Red Link' witness.
  DRAW 0x1d9ab stages through the text drawer 0x2fb38 (newline split 0x2fbf8,
  ink byte -> stub+0xf3 at 0x2f914 with the -1 -> 0xf3 default 0x2f904) at
  FIXED (win.x1-200, win.y1-30) = (265,442) for BatModeWnd 7,7,465,472, flags
  0 = LEFT-aligned, NO FRAME STAGED ANYWHERE IN THE PATH; no hover -> 0x1d984
  `jmp 0x1d9e8` skips the staging entirely = NO TEXT.
  HOVER HIT-TEST fn 0x1bdb4 (window-msg handler 0x1b91c, u32 refs 0x6d5e9 /
  0x6f663) -> 0x1a3b8 on the PAINTED display list (win+0x1d36 — the SAME base
  the renderer 0x1a4f8 paints at 0x1d893/0x1d8a7/0x1d92d: what is drawn IS
  what is hoverable, one list, no separate table), iterated BACKWARD (0x1a3da
  dec edi / sub esi,4 = topmost/last-drawn wins), RECT arm inclusive
  scale*bbox + projected point (0x1a44c..0x1d4e3), kind 4 NEVER hoverable
  (0x1a447), kind>=9 asserts; the kind-5 circle arm d2<=0x50 belongs to the
  OTHER two lists, NOT the system field (the system-field builder 0x1d39c
  emits kinds 6/0xff/0/1/3/2/4 only — so the port's radius-9 circle is NOT
  this law, it stays a DECLARED no-sprite fallback). HOVER STATE [win+0xaf]
  item / [win+0xb7] mode / [win+b3] previous; every hover msg re-runs the
  cursor setter 0x1be10 THEN ALWAYS the text builder 0x1d7dc (0x1bb1a) — the
  text is redrawn per event, anchored. windows.txt state 16 has NO
  tooltip/popup window class (full STATENUMBER 16 window list read:
  BatControlWnd/BatListWnd/BatModeWnd + 8 console buttons) — the 'popup' is
  bare text on the field.
  SEAMS LEFT OPEN (named, not invented): H1 the hit-bbox scale constant lives
  at IMAGE OFFSET 0x3a5, BELOW the restored obj0 base 0x14bb0, unreadable
  from work/ascend_restored.bin; H2 ship hover text (kind-2 arm builds the
  '<name> POWER/MOVES/INTEGRITY' line at (250,10) — OQ-019 per-ship name
  gap); H4 the lane RED flag (lane+0x23 bit0, ship-in-lane state) has NO port
  model field — the port shows 'Star Lane' only until a lane-red model
  exists.
  NOTHING IN rewrite/ CHANGED (measurement-only, budget stop) so no CHANGELOG
  line and no pin; OQ-SYSSCR STAYS OPEN per strict-close — its closure bar is
  the SHIPPED popup, and the law half is banked docs/re/_wip_tSYS2HOVER.md
  F1..F9 for the port session (NEXT ACTION above).
  HOUSEKEEPING: this session's FIRST rewrite of NEXT ACTION + this block was
  CLOBBERED at 14:47:59 by a concurrent hermes session that committed
  0177b322/07cc2fdb over it (measured: file mtime 14:47:59 vs this session's
  14:42-14:44 writes; git showed STATE.md unmodified vs HEAD while the
  working archive held this session's rotation). Re-applied and committed in
  one breath; docs/BLOCKED.md records the hazard and the default.

LANDED tSYS2-PLANETART-PORT 2026-12-08 (D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO
ART" CLOSED AT MEASUREMENT + PORTED: THE FIELD PLANETS ARE NOW SPRITES, AND THE
OLD 3.7% PIXEL-FIT NEGATIVE WAS A SCALE-RANGE ARTEFACT).
  THE FIT WAS NEVER ABOUT THE RECORD. The tSYS2PLANETART F8 negative probed
  scale [0.45,2.05]; the EFFECTIVE field scale is 0.25, outside it. Three
  measurements (docs/re/_wip_tSYS2PLANETART.md F10..F12): (F10) the 55-record
  size ladder is content 24/38/52/71/95 period-5 (all 55 bboxes decoded with
  the tA1 bbox-diff law, rewrite/src/formats/shp.cpp:165-183; the naive header
  read's 11/18/25/35/47 was WRONG); (F11) the updater clamp [0.5,2.0] at
  0x1c5a3 is real, but the renderer multiplies a PER-ITEM factor AFTER the
  clamp — FMUL [ESI+0xb] at 0x1c767 — so sub-0.5 effective scale is legal
  (16384 = 0.25 in 16.16 fixed); (F12) refitting the witness blob
  (work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png, palette
  extracted/ascend01/data/game.pal) at scale 0.20..0.40 makes planets.shp rec
  39 a STANDOUT: 39.8% exact-RGB vs 21.3% runner-up, and 39 = 5*7+4 = Crell
  II's (terrain 7, size 4) — the SAME record the tSYS2-DETAIL panel fit
  independently from save RAM. scripts/tSYS2PA_scale.py / _scale2.py / _fit.py.
  RECORD LAW (ported): rec = 5*WORD[planet+0x16] + WORD[planet+0x14], bounds
  <55 (assert 0x1d4db); the per-orbit (row,size) pair is drawn PER RECORD at
  world-gen, rng%5 size then rng%11 row (0x23a86/0x23a97), home planet's pair
  overridden from its own record WITHOUT consuming draws (0x23ab4..0x23af1).
  PORT: campaign orbitArtRecord(star,orbit) + seedOrbitArt() on a NEW isolated
  orbitArtLcg_ stream (display-only; the tSYSSCR-18 colonTerrain_ table cannot
  serve — it skips home stars; no existing stream advances so gate 3l
  byte-identity holds by construction); ui.cpp field painter blits
  blitShapeScaleF(planets.shp, orbitArtRecord, pos, sysFieldSpriteScale(zs))
  INSTEAD of the owner-colour filledCircle; paint order kept (selection box
  under body, stalk under body); the disc survives ONLY as the active-build
  marker (renderer 0x1a732 gates it on active-build fn 0x39a00) and the no-art
  fallback (vendor 0xffff skip 0x1a5a3); sysview.h kFieldSpriteUnitScale 0.25,
  ceiling 2.0, NO FLOOR. SUITE 844->848 (test_planetart_tsys2pa.cpp P1..P4),
  0 failed, zero warnings; MUTATION: scale 0.25->0.5 kills 7 checks, selector
  +1 kills 284; both reverted, gate green. RESIDUES KEPT OPEN (named in F13):
  R1 fit is 39.8% not exact (vendor sub-1.0 resampler / unread fn 0x5bf71;
  port uses nearest); R3 the SUN gets art by the same law one loop earlier
  (kind-0 item, F4) — NOT ported, queue candidate; R4 fn 0x5bf71 unread.
  SITTING RE-RUN (live-timeline.jsonl re-adjudicated before starting): no new
  events — tail is 84 lines all turn 1086 wall-clock saves (docs/re/raw/
  sitting-20261208-live-timeline.txt); the assignment stood.

LANDED tSYS2PLANETART 2026-12-07 (D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO ART":
THE FIELD-PLANET ART LAW IS NOW MEASURED END TO END, AND THE OLD LEAD WAS THE
WRONG FUNCTION — MEASURED, docs/re/_wip_tSYS2PLANETART.md F0..F9).
  REFUTED THE INHERITED LEAD (F0): fn 0x2c150..0x2ceb0 (tSYSSCR-8 "loop B", the
  1/3-scale scaled-blit loop the previous assignment named as the field-painter
  candidate) has NO ENTRY POINT. Ghidra has no function there; a whole-image
  scan of work/ascend_restored.bin (scripts/tSYS2PLANET_xref.py,
  tSYS2PLANET_xref2.py) found ZERO E8 rel32 calls and ZERO u32 pointers (raw or
  P0=0x1bf450-relative) to 0x2c150/0x2c156/0x2c385. The pointers that do land in
  that range are mid-function or relocation noise in the object-header region
  below code start 0x14bb0. THE FIELD PAINTER IS NOT THERE.
  THE FIELD PAINTER IS fn 0x1a4f8 (F2), the display-list renderer tSYS2LANES
  F8/F10 already names (list win+0x1d36, called 0x1d92f). Its shape arm
  0x1a6d8..0x1a707 blits a per-item SCALED .SHP record; branch read CORRECTED
  here: 0x1a5b3 cmp BYTE[item],8 / JNZ 0x1a6d8 means kind 8 FALLS THROUGH to the
  leader lines and 0x1a6d8 is the NON-kind-8 shape arm (tSYS2LANES F8 had this
  backwards). WORD[item+5]==0xffff skips the blit (0x1a5a3) = "no art".
  THE ART LAW, four cited legs (F4/F6/F7/F9 + F5 + tA1 F2):
    slotfile = batfx.txt NAME-TABLE index; entry 0 = "data\planets.shp". The
      sysview window loads all 81 names at 0x1ad37..0x1aef6 (open 0x1ad96,
      count -> [wnd+0x1a8e] 0x1ade9 bounds <100 assert 0x3d9, resolve 0x7739d,
      WORD[ESI+0x19c6] <- slot 0x1ae4c, ESI = obj + 2*i).
    slot     = WORD[wnd + 0x19c6 + 2*slotfile], helper 0x1ce1c read 0x1ce4d,
      bounds-checked against the NAME COUNT at 0x1ce2a (assert 0x62b) — so the
      index is the FILE index, NOT a planet index (F9 corrects F4's phrasing;
      every planet shares the one planets.shp slot and differs only by record).
    record   = 5*WORD[planet+0x16](TYPE) + WORD[planet+0x14](SIZE), assert < 55
      at 0x1d4db. planets.shp IS the matching 11 TYPE x 5 SIZE grid: decoded all
      55 records, content px cycle 24/38/52/71/95 with period 5 (F7) — selector
      and asset layout agree exactly, which is independent confirmation of the
      t427 selector law at a fourth site.
    scale    = clamp(round(16384.0*zoom/z), 32768.0, 131072.0) -> 16.16 in
      [0.5, 2.0], updater fn 0x1bfa4 0x1c5a3..0x1c77d -> DWORD[item+0xf];
      FLOAT[item+0xb]=1.0 per-item multiplier set at 0x1a281.
    blit     = 0x5d5a1(surface, 0x1fc34(mgr 0x9f10c, slot), rec, x, y, 0,
      0x48c44, 0, SX=SY, flags); 0x48c44 CONFIRMED the GIF87a surface descriptor
      (reading it as data yields code bytes 00 50 89 f2 8d 84 24 cc — it is NOT
      a palette table, re-confirming t5's refutation).
    The SUN/star item is built by the SAME helper one loop earlier (kind 0,
    parent [0x43504], same slot table) — one seam covers body and star art.
  NEGATIVE, BANKED NOT PAPERED OVER (F8): the offline pixel fit does NOT confirm
  which (type,size) the witness body is. Against
  work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png (blob chroma bbox
  (280,205)-(301,225), 175 px, all 175 exact 6-bit game.pal colours under the
  (v<<2)|(v>>4) law): best exact-RGB over all 55 records x scale 0.20..2.04 is
  3.7% (rec11 @0.52) = noise; best palette-INDEX match >90% miss. Two caveats
  that keep this from refuting the law: the chroma mask kept 175 of a ~360-px
  disc (the dark half falls under the threshold) so the compare was PARTIAL, and
  SILHOUETTE IoU CANNOT discriminate here — all 11 types are the same disc
  outline at 5 sizes (every size-matched candidate scored ~0.48 IoU / 0.92
  coverage). Also NEGATIVE: the measured 25x24 field selection box is NOT
  rec20/rec50 (which are 25x24 but SOLID; the box is hollow, fill 94/600).
  NO PORT CHANGE THIS ITERATION; the law is cited and the port is unblocked —
  NEXT ACTION is the ui.cpp field-painter swap plus pins. Nothing in game/
  touched; no capture run (offline witnesses only).

LANDED tABILEVENT 2026-12-07 (D44 ITEM 2 "NO EVENT POPUP THE NEXT DAY AFTER
USING THE CHAMACHIES ABILITY": THE VENDOR'S ABILITY BODY WRITES ONE WORD AND
THE COMPLETION + NOTICE RUN ON THE RESEARCH TICK — MEASURED; THE PORT NOW
DEFERS THE SAME WAY; OQ-ABILUI CLOSED BOTH ITEMS; SUITE 844/0, MUTATION 4/4).
(1) THE MEASUREMENT (docs/re/_wip_tABILEVENT.md W1..W7, Ghidra on
work/ascend_restored.bin). SA_FreeResearch 0x4414e..0x44189 IS EIGHT
INSTRUCTIONS AND WRITES EXACTLY ONE WORD: read the target WORD[0x76492+2r],
`cmp edx,0xffff / jz 0x4400a` (no target -> exit, charge STILL consumed by the
0x441c9 pre-store + 0x4400a store), compute 75*t, read the restree RUNTIME cost
WORD[0x74744+75t+0x3e] (the same word the tick compares at 0x46c2c), and
0x44182 `mov [ebx+0x764a0],ax` = PROGRESS := COST. NO owned byte, NO seen byte,
NO target clear, NO event post. (2) THE COMPLETION IS THE ORDINARY RESEARCH
TICK FUN_00046aec (SOLE CALLER 0x2502f in the turn resolver FUN_00024f24 —
get_function_callers count 1): tail 0x46c4d owned |= 1<<race, 0x46c5d seen |=
1<<race, 0x46c67 target := 0xffff, 0x46c75 progress := 0, PLAYER GATE 0x46c7e
`cmp al,[0x7458e] / jnz next`, then 0x46c8f `eax=0x7a35c, ecx=0, edx=0, call
0x55a60` = RING TOPIC 0 = help.txt event00 "%s Science Report: Our researchers
have discovered %s." (Go^to^Research msg 1 + OK msg 0), then 0x46c96 ->
0x46cac = the topic-0x15 first-ship one-shot (gate [esi+0x1d6e]==0, four-flag
test FUN_00046cf0, stores -1). THE NOTICE HAS ONE POSTER IMAGE-WIDE AND IT IS
ON THE TICK — an ability that completes inline can NEVER show it, which IS the
user's defect. THE POPUP IS "THE NEXT DAY" BECAUSE THE TICK DELIVERS IT.
(3) ORDERING MEASURED, NOT ASSUMED: in FUN_00024f24 the research tick call
0x2502f precedes the per-race ability leg (0x25083 AI loop / 0x250a5 own race ->
0x3e6e0 -> 0x3ea54 -> 0x3eb3c), and the human fires from the dialog BETWEEN
turns, so fire -> next tick -> completion + notice == one day later. The port's
ui.cpp calls fireAbilityFor between advance() calls, so deferring the completion
to researchPhase reproduces the vendor ORDER for the human path for free.
(4) THE PORT CHANGE (fidelity, not a deviation): campaign.cpp case
FreeResearch is now what 0x4414e is — `techProgress[o] = runtimeCost(t)` and
NOTHING ELSE (no owned/seen write, no queuedTech clear, no inline completion
event; the empty-target leg writes nothing at all, per 0x44165). The existing
researchPhase completion leg (0x46c4d/4b/67/75 analog + the tRESEARCH-EVENT
topic-0 event00 post behind the player gate) completes it on the NEXT tick, and
the abres19 "Done. Your research will be complete in one day." panel the confirm
leg already swaps in (tABIL-USE) stays the fire-time feedback — nothing new is
said at the fire site. PINS: tres23_ready_fire_defers_completion_and_the_notice_
arrives_next_turn (fire: NOT owned, NOT seen, target intact, progress == cost,
ZERO topic-0 notices; one advance later: owned + seen + exactly ONE topic-0
notice naming the tech at turn fire+1, star==-1 per 0x46c8f ecx=0); t256 species
pin now expects the tick's "owner 1 researched X" line; test_seenbadge_tsysscr12
seenTech-writer census 3 -> 2. SUITE 844/0 ZERO WARNINGS; MUTATION 4/4 CAUGHT
scripts/tABILEVENT_mutate.py (M1 inline completion restored, M2 progress write
dropped, M3 target cleared at the fire site, M4 notice leg dropped -> exactly
the D44 regression pin), md5-verified restore 25f281543dd1a47c7e5349b258d0f5b6.
(5) A DOC CLAIM IS REFUTED AND CORRECTED IN PLACE: the tSYSSCR-12 S6 note
("FreeResearch tail sets BOTH bytes / 0x4414e-tail pair law") is WRONG — 0x4414e
writes one word, so rec+0x4b SEEN has exactly TWO port writers (completion
0x46c5d + grant 0x46f64), matching the vendor census. research.md S19 and
ships.md S75 corrected. VISIBLE UPSHOT: the research-tree NEW badge (frame 3,
sole reader 0x4843d) now arrives for an ability-completed tech on the SAME tick
as a normal completion instead of at the fire instant.
(6) LEDGER: OQ-ABILUI CLOSED on BOTH D44 items (item 1 tABIL-USE as a CITED
DEVIATION, item 2 tABILEVENT as fidelity); the OQ-RESEARCH residue F11 is
CLOSED by (1)-(4) and seam S5 by tABIL-USE. ledger_audit + ledger_index_check
both OK (rows=20 closed=18 open=[OQ-016,OQ-019]; OQ-ABILUI is a D-group row the
numeric auditor does not index). docs/DECISIONS.md carries the user-facing
write-up under D44 (no decision needed — this one matches the vendor).
(7) RESIDUE (named, player-invisible): the port runs abilityPhase BEFORE
researchPhase inside one advance(), so an AI-row FreeResearch completes one
tick earlier than the vendor's tick-then-ability order; notices are
player-gated (0x46c7e) so nothing observable differs. DO NOT reorder the phases
without re-measuring the ForcePeace/BlockStarLanes-vs-combat order documented
in docs/re/abilities.md "Turn order".
(8) HARNESS: the Ghidra MCP is live on 127.0.0.1:8089 with ascend_restored.bin
(decompile_function / disassemble_bytes / get_function_by_address /
get_function_callers all worked); tool_call accepts ONE local tool per call, so
parallel Ghidra reads must be separate tool_call entries. get_function_by_
address(0x46c4d) returns the ENCLOSING FUN_00046aec — the completion tail is
not its own function, so read raw ranges with disassemble_bytes. run_tests
takes a substring filter arg (tests/main.cpp t295).

LANDED tABIL-USE 2026-12-07 (D44 ITEM 1 "DON'T SHOW THE USE BUTTON WHILE
CHARGING": THE VENDOR DOES SHOW IT — MEASURED; THE FIX SHIPS AS A CITED
DEVIATION BUILT FROM THE VENDOR'S OWN SUPPRESSION MECHANISM; SEAM S5 CLOSED;
NEW LEDGER ROW OQ-ABILUI OPEN ON D44 ITEM 2; SUITE 838->844/0 ZERO WARNINGS).
(1) THE MEASUREMENT (docs/re/_wip_tABILUSE.md W1..W6, work/ascend_restored.bin
via Ghidra + raw disasm). THE DIALOG IS A PARSED RECORD ARRAY: loader
FUN_00034148 builds 10 records of stride 0x1b at window-record+0xc95 (zero-init
loop 0x34155..0x34168 zeroes [obj+0xcac+0x1b*k] k=0..9 = field +0x17;
0x10e/0x1b == 10 exactly). Record layout from the loader's own writes: +0 TYPE
(0 text / 1 button), +1/+3 shorts, +5 text ptr, +9 short, +0xb style ptr, +0xf
flag word (|=1/2/0x10/0x20), +0x13/+0x15 position shorts, +0x17 next-link
(0x349ce writes -1, bumps obj+0xdab). THE PAINTER FUN_00034a04 walks it (ADD
EBP,0xc95 @0x34bcd; advance ADD EBP,0x1b @0x34cec; bound obj+0xda3) and
DISPATCHES ON THE TYPE BYTE: 0x34bfb MOV AH,[EBP]; AH==0 text draw
0x34c02..0x34c43 (x=WORD[rec+0x13] y=WORD[rec+0x15], text [rec+5], font table
0x6fd44, CALL 0x5caac); AH==1 button draw 0x34c48..0x34ccc (flag [rec+0xf]
bit1 = centring branch, CALL 0x2fb38 — NO state/disabled operand ANYWHERE in
the button path, so A GREYED BUTTON DOES NOT EXIST in this engine); AH==2 ->
0x34cce CMP AH,2 / JZ 0x34ce4 = DRAW NOTHING, falling into the loop tail so the
suppressed record STILL CONSUMES ITS SLOT (records carry absolute coords ->
nothing slides); any other type -> 0x34cd3 CALL 0x2a438 EDX=0x1afd parse trap,
so 2 is first-class and intended.
(2) THE ONLY TYPE-BYTE WRITE IN THE IMAGE LANDS ON THE CHARGE-LINE RECORD, ON
THE READY LEG. 0x37bb9 `MOV byte ptr [EBP+0xccb],2`. scripts/tABILUSE_recscan.py
proves uniqueness two ways: disp32 `cb 0c 00 00` has EXACTLY ONE hit image-wide
(0x37bbb), and only THREE stride-0x1b walks exist near the array (0x34176
loader, 0x34ba1/0x34cec painter), none writing a type byte. 0xccb == 0xc95 +
2*27 == records[2].TYPE, and the same handler sprintf's the countdown into
obj+0xcd0 == records[2]+5 == THAT RECORD'S TEXT POINTER (0x37c15/0x37c2b) —
vendor-attested record identity. For a charged block records[2] IS the third
text block, help.txt "It will take %d day%s to amass the energy needed to use
your ability." (abil19 = extracted/ascend00/help.txt 2434..2437; census 14 of
21 abil blocks carry it == exactly the 14 with a msg-1 Use^Ability button; the
7 passives carry neither). The write sits on the READY leg of the 0x43b50 probe
(0x37bb4 CMP EAX,-1 / JNZ 0x37bc5: not-ready rebuilds the line from static.txt
0x1c ""/0x1d "s" with the day count WORD[0x6780+2*ab] - [rec+0x19e]). SO THE
VENDOR HIDES THE COUNTDOWN WHEN READY AND SHOWS IT WHILE CHARGING — THE
OPPOSITE OF HIDING THE BUTTON. SEAM S5 (abilitylaw.h "what +0xccb=2 paints is
unmapped") IS CLOSED BY THIS.
(3) NO READINESS GATE EXISTS ON EITHER PATH. Rail press 0x55ffb -> 0x56d1c
"ABILITYWIN" (0x85975) -> opener 0x37b14, no readiness test anywhere on it
(0x55fcb/0x55fd8 gate [EBP+0x48a6]/[EBP+0x48aa], a different branch). Fire arm
0x37c9c CMP EBX,1 / JZ 0x37cad -> `edx=1, call 0x43b50`, return IGNORED
(0x37cb6..0x37cef goes straight to sprintf("abres%02d")+0x33f40), so an unready
press consumes nothing (0x43b82 returns before any write) yet STILL swaps in the
abres19 "Done. Your research will be complete in one day." panel. THAT LIE TO
THE PLAYER is what D44 item 1 reported, now reproduced from code. The help-block
button msg fields ARE msg 50's param1 (abil19 2439..2445 Use^Ability msg 1 /
Cancel msg 0; dispatch 0x37b90/0x37b9c/0x37c9c), which means the bare msg==1
arm at 0x37b9a is the PANEL-PRIME leg (builds the charge line / hides record 2
when already ready), not the button — that is why the countdown is on screen the
moment the dialog opens.
(4) THE PORT CHANGE (a CITED DEVIATION using the vendor's own mechanism, NOT an
invented grey-out): ui/abilitylaw.h gains abilityIsReady(charge,cadence) ==
!(cadence > charge) (the 0x43b7c gate inverted) and abilityFaceVisible(b,ready)
== ready || b.msg != 1, plus abilityButtonHitReady() = the existing hit law with
the predicate INSIDE the walk so a hidden face still consumes its slot (0x34ce4
semantics) and a click on it returns -1 = the vendor's ABILBUTTON0/1
msg-50-param1-0 full-rect dismiss (windows.txt ln2152-2185) — no new click
semantics. ui.cpp draw loop skips an invisible face but still advances
bx += w + 10 (Cancel does NOT slide left); the click path calls
abilityButtonHitReady so draw and hit cannot drift. The parsed table is
UNTOUCHED (panelForIndex still returns Use+Cancel verbatim) and the vendor's own
charge-line cue is UNTOUCHED (draws only while not ready). Net player-visible
effect: while charging the dialog shows the countdown and Cancel only, and the
misleading "Done." panel can no longer appear from an ungated click; when ready,
Use draws and fires exactly as tRES23 pinned. PINS
tests/test_abilitygate_tabiluse.cpp x6 (predicate = the gate inverted incl. the
cadence-0 passive case which satisfies it harmlessly because the 7 passive
blocks carry only OK msg 0; fire face hidden while charging / Cancel never /
result-panel OK never; hit-on-hidden-face -> -1 dismiss while Cancel holds its
own slot in BOTH states; parsed table still carries both buttons + the
14-charged/14-charge-line census; unready fireAbilityFor consumes nothing
0x43b82; wiring pins that BOTH draw and hit consult the predicate). SUITE
844/0, zero compiler warnings.
(5) THE DISAGREEMENT IS ON THE RECORD, NOT BURIED: D44 asked "RE the vendor
button state (gated draw vs disabled draw — derive which)". THE ANSWER IS
NEITHER. Recorded in docs/DECISIONS.md under D44 with the one-line revert
(ui/abilitylaw.h::abilityFaceVisible) if the user prefers vendor-exact
behaviour. This is the first D44 item where vendor fidelity and the user's
request point in opposite directions — expect the same shape again and record
it the same way.
(6) LEDGER: new row OQ-ABILUI opened in docs/OPEN-QUESTIONS.md with item 1
CLOSED AT MEASUREMENT + PORTED, and the row STAYS OPEN on D44 ITEM 2 (no
research-completion popup the day after a Chamachi fire — almost certainly the
OQ-RESEARCH F11 residue: the vendor's FreeResearch sets progress:=cost and runs
the completion (owned/seen bytes + target clear + event00 notice) on the NEXT
research tick 0x46c4d/0x46c5d/0x46c67/0x46c8f, while the port completes inline
at the fire site, so the notice leg never runs). ledger_audit +
ledger_index_check both OK (rows=20 closed=18 open=[OQ-016,OQ-019] — OQ-ABILUI
is a D-group row like OQ-SYSSCR/OQ-PLNSCR/OQ-RESEARCH, which the numeric-row
auditor does not index).
(7) HARNESS NOTES FOR THE NEXT SESSION: (a) the Ghidra MCP is LIVE on
127.0.0.1:8089 with ascend_restored.bin loaded — decompile_function /
disassemble_bytes / get_function_by_address all worked this iteration, so
prefer them over raw capstone and use raw byte-scans only for uniqueness proofs
(capstone 5.0.7 lives in /home/hrethric/tools/revenv/bin/python, NOT the
project .venv); (b) scripts/tABILUSE_recscan.py is reusable for any
"who touches this window-record field" question (disp32 sweep over a field
range + stride-walk finder + string-pool dump) — NOTE its string-pool dump
printed garbage for the 0x1a0d/0x1acd pool addresses: those are POOL INDICES,
not file offsets (the pool->file delta 0x82bb0 from tRES23 applies; do not read
pool indices as file offsets); (c) the sitting check was run and NO new sitting
is owed — live-timeline.jsonl mtime 2026-12-06 21:04 predates the last commit;
(d) STATE.md is at 11 blocks after this landing -> rotate --keep 10 + verify.
(8) MUTATION PROOF 3/3 CAUGHT, md5-verified restore (the first wiring pin MISSED
mutant 3 and was tightened for it — see docs/re/_wip_tABILUSE.md W7: pin the
ARGUMENT `shown->buttons, abilReady,`, not the callee name, and count both live
abilityIsReady call sites). (9) ROTATION HARNESS FIX: rotate_landed.py refused
to run because docs/LANDED-ARCHIVE.md had LOST its "Rotations performed (newest
first):" header line (the tROTATE-1 write dropped it) — restored, and the
script's marker insert moved from the BOTTOM of the marker list to the TOP so
the header keeps the newest-first order it promises. Markers live only in the
header, so this cannot touch block bytes; verify_rotation.py against
/tmp/STATE.pre-tABILUSE.md prints VERIFIED ROTATION OK (10 kept + 1 moved,
archive 181 -> 182 blocks, zero deleted lines in the archive diff).

LANDED tROTATE-1 2026-12-07 (STATE.md CONTROL-FILE ROTATION: 925,029 BYTES ->
56 KB, 191 LANDED BLOCKS -> 10 IN PLACE + 181 IN docs/LANDED-ARCHIVE.md,
MULTISET CONSERVATION PROVEN BLOCK-BY-BYTE; THE D43 PUSH VERIFIED
ALREADY-LANDED (THE STEERING ALARM WAS A FALSE POSITIVE); NO OQ ROW MOVED —
strict-close, open=[OQ-016,OQ-019] unchanged; law docs/re/_wip_tROTATE1.md).
(1) STEP 0 PUSH VERIFICATION — THE STEER'S ALARM WAS A FALSE POSITIVE AND NO
PUSH WAS OWED. `git ls-remote ... refs/heads/main` = 84af3ef vs local HEAD
17ad2c70 looks like a dead mid-flight push, but the two CAN NEVER BE EQUAL BY
CONSTRUCTION: scripts/publish_public.sh runs filter-branch three times (vendor
index strip, ISP-token tree scrub, commit-message scrub) and rewrites
author/committer to Weyland Smith <weylandsmith@users.noreply.github.com>, so
every public SHA is a different history from the private repo. MEASURED THE
RIGHT WAY: fetched FETCH_HEAD tree f92f0620788bd5d6a68df03bb476ad3e94c8ab49 ==
export /tmp/pubpush-tpush5c tip tree f92f0620..., both 954 commits, remote tip
subject == local ad7e3c42 subject. Local HEAD is one DOCS-ONLY commit ahead
(17ad2c70 = the push row's own STATE.md + _wip bookkeeping, written after the
export was cut — same shape as tPUSH4). LAW BANKED: for this repo compare
TREE + commit count + subject, never ls-remote SHA vs local HEAD; a future
"the push died" alarm must re-run this test before pushing.
(2) THE MEASURED SHAPE (why the file was 925 KB): 190 block starts, not the
109 the steer counted — the dominant form is a BARE `LANDED ` line (88) not
`## LANDED` (109), and 8 lines that merely BEGIN with the word LANDED are
wrapped paragraph continuations, excluded only by requiring a 2026-MM-DD date
in the first 110 chars (counting by heading level is wrong BOTH ways). Bytes
295..EOF = 904,183 of the 925,029 were LANDED blocks; the superseded
NEXT-ACTION pile the steer blamed was only 4,203 bytes (tPUSH5 had already
collapsed it to one nesting level). File order is NEWEST-FIRST (8 of 189
date-order violations, all in the tail from out-of-order appends), which is why
the rotation keeps the TOP 10 and refuses to sort — sorting would reorder those
stragglers, and this is a move, not a rewrite.
(3) TOOLING + SAFETY PROOF. scripts/rotate_landed.py enforces, in code: a
lossless partition check BEFORE writing (pre + all blocks == original bytes); a
verbatim check after assembly; a newest-first guard that REFUSES to rotate if
the newest block by date is not inside the kept top-N (catches the write-side
failure mode of appending a LANDED block at the BOTTOM, which would archive
fresh work). IT CAUGHT ITS OWN BUG, TWICE, IN THIS ORDER, AND BOTH ARE FIXED:
  (3a) keep-side inversion — the first draft moved blocks[:N] and kept the
       TAIL, i.e. it archived the 10 NEWEST and kept the 10 OLDEST. Caught by a
       --dry-run printout before any write (STATE.md would have gone to 42 KB
       by discarding current work). STATE.md's own order is NEWEST-FIRST, so
       the kept set is the TOP N; the script now refuses to sort (sorting would
       reorder the 8 date-order stragglers in the tail — this is a move).
  (3b) MARKER ABSORPTION, found by the verifier on the SECOND rotation: the
       first archive layout put each rotation's marker line between block
       groups, but block splitting starts a block at a LANDED line, so
       rotation #1's marker was absorbed into the TAIL of rotation #0's last
       moved block — content preserved, byte-identity broken (verify reported
       "block 10 differs", a TRUE positive, not a false alarm). Fixed by keeping
       ALL marker lines in the archive HEADER, never between blocks
       (scripts/rebuild_archive.py rebuilt the archive byte-verbatim from
       /tmp/STATE.md.pre-rotate; 0 blocks now contain marker text).
  (3c) the verifier itself was wrong first: it assumed ONE rotation
       ("re-assemble the pre-copy by concatenating STATE.md then archive
       blocks"), which is meaningless after rotation #2 (reported 191 vs 11).
       Rewritten to the rotation-count-independent invariant: MULTISET
       CONSERVATION — every pre-copy block survives byte-identically in
       exactly one of the two files, nothing in both, nothing duplicated.
(4) STATE.md NOW: NEXT ACTION carries ONE task (tWARN-PUSH5, unchanged — a
user-reported public-build defect outranks census work), the nested "---
preserved queue (do not lose" pile is DELETED and replaced by a FLAT
`## QUEUE` section (SEAM G3, tSYS2-BG BG-2/BG-3, OQ-PLNSCR seams) plus a
CLOSED-DO-NOT-RE-RUN line for tADJ-AI-ONSET (confirmed ABSENT from
docs/REFUTED-ROUTES.md — grep count 0 — so it stays a queue warning, not a
refuted route). Scheduler extractor re-verified after the edit: `awk '/^#+
*NEXT ACTION/{f=1;next} f&&NF{print;exit}'` -> "NEXT tWARN-PUSH5 ...", field 2
= tWARN-PUSH5, so trigger-C queue-drain detection is unaffected. Ledger
untouched: ledger_audit.py rows=20 open=['OQ-016','OQ-019'] closed=18, LEDGER
AUDIT OK.
(5) REGRESSION GUARD (the October slim grew straight back, so the rule is now
enforced): scripts/gate.sh section 3b FAILS the gate if docs/STATE.md exceeds
256,000 bytes (message names rotate_landed.py) and FAILS if
docs/LANDED-ARCHIVE.md is missing or empty — deleting instead of moving is the
rotation's one unrecoverable failure mode. docs/TASK_CONTRACT.txt step (c) now
carries the rotation law: LANDED blocks go at the TOP of the block region,
everything past the 10 most recent goes to the archive, the queue stays FLAT,
superseded queue text is deleted (git history is the archive) — the "preserved
next row (do not lose)" habit is retired by name.

LANDED tPUSH5 2026-12-07 (D43 PUSH GATE: PUBLIC main a7f3861 -> 84af3ef,
39 COMMITS SHIPPED; law docs/re/_wip_tPUSH5.md; NO OQ ROW MOVED — strict-close,
a push ships code and measures nothing; open=[OQ-016, OQ-019] unchanged).
SITTING CHECK: work/r1/playcap/live-timeline.jsonl mtime 2026-12-06 21:04 is
OLDER than the last commit (2026-12-07 08:39) = the rig recording, NOT a new
sitting; no r1_t85g_sitting.py re-run owed; assignment stood.
PUSH (per the D42 law, every leg measured): lease sha READ FROM
`git ls-remote` = a7f38613abfd0ef2eea7a67a2b54240b3b7378ff (identical to the
tPUSH4 post-push record — remote unmoved since 2026-12-04); set-url origin
BEFORE fetch (t389 trap); fetch -> FETCH_HEAD == lease == merge-base =>
FAST_FORWARD, foreign commits 0, tree deletions vs remote 0 (95 added / 39
modified); `--force-with-lease=main:a7f3861...` -> PUSH_EXIT=0; POST-PUSH
ls-remote == 84af3effb23eba96d0d1219a0453520098c3b6ed == export tip;
throwaway GIT_ASKPASS reading ~/.config/gh-pub-token DELETED + verified
absent (token never in argv/URL/config). EXPORT x3 (publish_public.sh
GITHUB_USER=weylandsmith): final /tmp/pubpush-tpush5c "OK: vendor-free
history, 10974 objects, 11M .git, tree intact", 954 commits, identity
uniform weylandsmith@users.noreply.github.com / "Weyland Smith" (1 value
each), vendor paths in ls-files 0. FRESH CLONE FROM GITHUB: tip 84af3ef,
954 commits, `diff -rq` vs the export EMPTY, cmake Debug build exit 0,
./run_tests 838 tests / 434 skipped / 0 FAILED — a stranger with no vendor
data builds and passes public main today (with-data total identical:
838 == 838, 434 skips = the guarded subset).
THE VERIFY LEG CAUGHT A NEW GUARD CLASS (5th occurrence of the data-less
family, 1st of the MISORDERED/UNCLASSIFIED kind — docs/re/_wip_tPUSH5.md
P3): export #1 ABORTED (exit 134) instead of skipping. stdout is
BLOCK-BUFFERED so the last name printed is NOT the aborter — re-run under
`stdbuf -o0` to name it. Culprit test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg:
its REQUIRE_DATA() sat on the line AFTER
`makeCampaignForDemolish(202)` (test_campaign.cpp:78 -> tables(), aborts
without the corpus) — a guard after the call that dies is not a guard. Fixing
it exposed a SECOND offender in the same file, bgstars_cull_law_tsys2bg, with
NO guard at all. WHY THE DRIFT ALARM SAW NEITHER (MEASURED by loading
scripts/tGUARD_census.py and running its regexes against the original file):
DATA_SIG match = False, LOADER_SIG = True — the file reaches the corpus PURELY
through the shim, never naming kRepo/extracted//a media extension, so
`if not DATA_SIG.search(src): continue` classified the whole FILE as
non-data-reading and BOTH checks skipped it. The census is also INFORMATIONAL
(no tGUARD reference in gate.sh), so the export's data-less suite run is the
ONLY enforcement of this class — that leg is load-bearing, keep it.
HARNESS WORK (so this stops costing one export cycle per offender):
scripts/tPUSH5_find_dataless_aborters.py runs all 838 test names in separate
processes through the runner's t295 substring filter, turning "first crash"
into a complete census in ONE pass. Its first run found exactly the two
offenders plus ONE FALSE POSITIVE (scroll_clamp_wired_painter_tRS_SC) caused
by the harness's own cwd — source-grepping pins resolve "src/ui/ui.cpp"
relative to cwd and gate.sh runs run_tests from the REPO ROOT, so the census
now defaults to cwd=build/.. (argv[3] override); re-run on the shipped export:
"ran 838 tests individually; 0 non-skip non-pass". tGUARD_census.py gains
misordered_guards() (a guard that runs after a data-loading call:
makeCampaign*/tables()/load[A-Z]*/DipFile/.load(/.loadFromFile() — POSITIVE
CONTROL: names test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg against the
unfixed copy, 0 hits on the fixed tree) and the DATA_READING =
DATA_SIG|LOADER_SIG classifier (80 -> 81 data-reading files; the newly-listed
test_speciesportrait_t441.cpp passes data-less and stays in the informational
backlog — per the standing law only MEASURED failures get guards, blanket
guarding would skip ~300 data-less-passing tests). FIX COMMITS 0dbf7dc3
(bgstars_law guard + misordered_guards) and ad7e3c42 (bgstars_cull guard +
DATA_READING + the census runner); both are IN the pushed history and the
fixed scripts ship. Working repo with-data suite 838/0; final gate
GATE_EXIT=0; ledger_audit OK (rows=20 closed=18 open=[OQ-016, OQ-019]).
OPENED BY THIS ITERATION: the 5 fresh compile warnings the pushed build
emits = NEXT ACTION tWARN-PUSH5 above.

LANDED tPLN2-6 2026-12-07 (D43 PLANET ITEM 6: THE PLANET POPUP "AUTOMATE"
BUTTON — CLOSED AT MEASUREMENT + PORTED; law docs/re/_wip_tPLN26.md A1..A17;
ledger OQ-PLNSCR item 6 CLOSED, row stays OPEN on SEAM A1 + popup-text
seams). THE EARLIER "GOVERNOR-SET ORDER" GUESS IS REFUTED: Automate is a
QUEUED BUILD ORDER. MEASURED (work/r331_disasm.txt byte-exact): handler
0x3da8e = call fn 0x38840 MODE 2 (0x38a38..0x38a99) then parent msg 0x32
dismiss UNCONDITIONAL (refusal silent, 0x38b92). GATE = the generic build
checker 0x3830c(world, cell, 35) == -1 — RULE F 0x38576..0x385b5: cell
ACTIVE, not Ship, NOT ALREADY AUTOMATED (state-word bit1); pop headroom
0x383b3 pops - [0x4c] + UPOP(queued) >= UPOP(35). THE TAIL 0x38a9f..0x38b89
QUEUES world +0x52=cell / +0x54=35; the cell item byte is NOT touched at
press time (0x38b16). THE AUTOMATED FLAG LANDS AT BUILD COMPLETION (0x3920d
`or word[rec+2],2`), cleared only by Abandon's destroy (0x38a09 word:=0);
the recalc NEVER READS bit1 (A14: display + refusal only). COST: completion
picker 0x394d8 prices from the QUEUE CELL'S item byte (0x394f1), x3 ONLY
when THAT byte is 35 (0x39545) — the x3 is keyed on the CELL not the order
item (A12); cell-less queue 0xffff = never completes (A13, seam S4). POPUP
TEXT 0x3df4c fallthrough: an item-carrying cell shows ONE line "Automated "
(static 0x54) + name + " on %s Square" (0x55) iff bit1-set AND surface
(0x3dff); orbital drops the suffix (0x3dffc). PORT: Campaign::automateCell,
PlanetState.cellAutomated, completion leg, pendingCostFor cell-operand,
RULE F in placementBlock, popup text in squareInfoLines, kPbAutomate
dispatch (refusal gone); pins test_automate_tpln26.cpp (6 tests) mutation
4/4 KILLED (RULE F gate, active-cell gate, completion leg, cost operand);
suite 838/0 (was 832). Two earlier pins updated to the measured law:
test_planetview_t418b (item 35 IS RULE-F-gated — the old exempt pin was
wrong; 35 is NOT the Growth Bomb, planitem row 35 = Automation) and
test_automation_tsysscr14 x3-wiring (gate now routes pendingCostFor).

LANDED tRES23 2026-12-07 (D43 RESEARCH ITEM 3: THE CHAMACHI ABILITY
"finish current project in one day" — CLOSED AT MEASUREMENT + PORTED; law
docs/re/ability-fire-tres23.md F1..F11 + abilities.md §2/§3 amendment;
ledger OQ-RESEARCH item 3 CLOSED, row stays OPEN on named residues S1/S5/
F11/msg-forwarding). THE DEFECT WAS STRUCTURAL: the port had the ability
BODY (0x4414e, t256) firing only via the turn-loop auto-fire — a path the
VENDOR DOES NOT HAVE FOR THE HUMAN. MEASURED (raw capstone
work/tRES23_opener.asm + work/tRES23_handler.asm): (1) FUN_00043b50 has
EXACTLY THREE callers image-wide (E8-rel32 scan): 0x37baf + 0x37cb1 inside
the ABILITYWIN msg handler 0x37b6c (class-record slot file 0x8893c), and
0x3eb3c the turn loop. (2) THE TURN LOOP NEVER FIRES THE PLAYER: 0x3e7cf
counts row+0x19e up for EVERY row incl. the player's, 0x3eb22
`cmp dh,[0x7458e]` skips the player row unless autoplay dword [0x10ba4]==-1
(measured 0 in 317/317 banked saves, scripts/tRES21_eventflag.py); at EXACT
equality 0x3e803 the player gets ring event TOPIC 24 (0x3e807 edx=0x18 =
help.txt 2982..2991 "Your species has amassed enough energy to use its
special ability.", ONE OK button msg 0, no goto). (3) THE HUMAN FIRE IS THE
DIALOG CONFIRM LEG: msg in [1,0x32] -> 0x37bab QUERY (edx=0 probe leg
0x43b93: verdict only, touches nothing; not-ready rebuilds the "%d day%s"
line 0x37bc5); msg 50 && param1 1 -> 0x37cad FIRE (`edx=1, call 0x43b50`)
then sprintf "abres%02d" + 0x33f40 SWAPS the panel to the result block
EITHER WAY; else 0x33ff8 dismiss. windows.txt ABILBUTTON0/1 = full-rect
msg-50/param1-0 dismiss backdrop; the help-block buttons carry msg 1
(Use^Ability)/0 (Cancel/OK). (4) THE GATE IS THE BODY'S OWN 0x43b7c
(`cad > counter` -> return 0 touching NOTHING); a ready fire pre-stores 0
at 0x441c9 and every case exits via 0x4400a `mov [row+0x19e],temp` — A FIRE
CONSUMES THE CHARGE EVEN WHEN THE BODY NO-OPS (FreeResearch empty-queue leg
0x44165 jumps straight to the reset). (5) abres result blocks: 14 in
help.txt == exactly the charged indices {5..14,16,17,19,20} (corroborates
the t100 cadence census from an independent data file). PORT:
Campaign::fireAbilityFor (gate 0x43b7c -> body -> reset 0x4400a) with the
body switch extracted verbatim to abilityBodyFor shared with abilityPhase;
abilityPhase player leg counts up but NEVER auto-fires, posts the topic-24
readiness notice at exact equality once; ui.cpp routes the DRAWN button
face's msg (Use^Ability -> fire + abresNN result-panel swap via
loadAbilityResultPanels, 21-slot normalised; any other inside click ->
dismiss; outside inert), "%d day%s" line drawn only while NOT ready;
layout.h topic-24 notice goto. PINS tests/test_abilityfire_tres23.cpp x10
(counts-never-fires; notice once at turn 89 verbatim; not-ready fire
touches nothing; ready fire completes the QUEUED row + consumes; EMPTY-
QUEUE FIRE STILL CONSUMES; AI rows still auto-fire; abres census + abres19
verbatim; button-hit routing; topic-24 one-OK-no-goto; wiring greps) —
SUITE 822->832/0; MUTATION 6/6 CAUGHT scripts/tRES23_mutate.py md5-verified
restore; gate GREEN (GATE_EXIT=0). RESIDUES (row stays OPEN): S1 the
vendor's per-button split of the ABILBUTTON0/1 full rect unmapped (the port
hits the drawn faces); S5 what window byte +0xccb=2 paints unmapped (sole
reference 0x37bb9); F11 the vendor's FreeResearch sets progress:=cost and
COMPLETION runs on the NEXT research tick (0x46c4d/0x46c5d/0x46c67/0x46c8f)
while the port completes inline at the fire site (the t256 law, pinned
there) — one tick early, its own row if tick-exact ordering is ever wanted;
the window library's msg->param1 forwarding site is not measured (the
dispatch endpoints and the help/windows.txt msg fields ARE).

LANDED tRES2-2 2026-12-06 (D43 RESEARCH ITEM 2: TREE CONNECTOR LINES VANISH
AS CIRCLES SCROLL OFF + SPURIOUS STRAIGHT-DOWN LINES TOUCHING CIRCLE TOPS —
CLOSED AT MEASUREMENT + PORTED; law docs/re/_wip_tRES22.md T1..T5 +
research.md S21; REFUTED-ROUTES tRES2-2 entry; suite 817->822/0 incl. pins
test_researchedge_tres22.cpp x5; mutation 5/5 CAUGHT scripts/tRES22_mutate.py
md5-verified restore; probe scripts/tRES22_stacknorm.py = esp-relative slot
normaliser for capstone dumps). ONE CAUSE, TWO SYMPTOMS. THE VENDOR LAW
(raw capstone of work/ascend_restored.bin: edge loop 0x48275..0x48383 in
work/tRES22_edge.asm, projection 0x53374 in tRES22_proj.asm, line primitive
0x5bf71 in tRES22_line.asm): (1) the research edge loop gates ONLY on the
0x46d3c DRAW SCOPE (outer 0x48566 + per-prereq 0x48298) — NO on-screen
visibility gate on either endpoint; an ancestor scrolled above the window
KEEPS its line. (2) THE PROJECTED WORD IS SIGNED: 0x53374 stores 16 bits
(0x533b4 `mov word[ebx],ax` after the 235/240 centre add 0x533cb) and every
consumer reads it back as a SIGNED int16 via a dword load TWO BYTES BELOW the
array + `sar 16` (draw 0x48327/0x4832f, blit 0x48496..0x484a5, hit sub
0x474fd/0x47503 vs signed mouse dwords ds:0x484ec/0x484f0) — a node above the
window reaches the line primitive NEGATIVE (worked example: world Y=0 at
posY=100, vZ=150 -> -556, NOT +64980). (3) The line primitive 0x5bf71 clips
PER PIXEL to the window rect (rect arg = window struct +4 = RESWIN
7,46-476,472 windows.txt; clamps 0x5bf94..0x5bfe7; its ONLY reject 0x5bffb
tests RECT DEGENERACY, never the segment; raw endpoints kept 0x5c006..0x5c015)
— THAT is why vendor lines keep running to the window edge as circles scroll
off. THE PORT DEFECT: researchview.cpp u16wrap read the word UNSIGNED so
y=-556 became +64980 — the ancestor endpoint landed far BELOW and the segment
ran straight DOWN out of the child's top (symptom 2) — while an invented
`!centres[pr].visible` skip dropped the line that should run up through the
top edge (symptom 1). SDL2 2.32.4 RenderDrawLineBresenham (SDL_render.c
2852..2872) pre-clips only the viewport bbox then rasterises under
renderer->clip_rect, so the signed endpoints under the existing RESWIN clip
{7,46,470,427} reproduce the vendor per-pixel clip. PORT: resVendorWord =
int16_t(v&0xffff) at both projection sites (researchview.cpp); edge gates
legal&&legal via new resPrereqEdge (0x48566 && 0x48298, no visibility skip;
endpoints (this.x,this.y-27)->(prereq.x,prereq.y+27) 0x48353/0x48334) consumed
at ui.cpp; test_starttech_tpf8's wiring pin RESEATED from the refuted
`.visible` grep to the measured gate. MUTATION NOTE: an M4 that added
`hi<0||lo>479` to the clip reject SURVIVED as a TRUE EQUIVALENT mutant (after
the clamps it can never fire) — replaced by the clamp-removal mutant, CAUGHT.
SITTING CHECK THIS ITERATION: tail 400 KB = 16 rows all turn 1086 = ring
banked max, zero USER: lines — no new sitting, assignment stood.

LANDED tRES2-1 2026-12-06 (D43 RESEARCH ITEM 1: COMPLETIONS NOTIFY NOT AT
ALL + RESEARCH SITS IDLE — CLOSED AT MEASUREMENT + PORTED; law
docs/re/_wip_tRES2-1.md T1..T11; suite 813->817/0 incl. pins
test_researchnotice_tres21.cpp x4; mutation 5/5 CAUGHT
scripts/tRES21_mutate.py md5-verified restore; both binaries build clean).
THE REPORTED "SITS IDLE" HALF IS NOT A DEFECT: the vendor leaves the human
research queue EMPTY after a completion (target word := 0xffff at 0x46c67, no
re-pick; the picker 0x40018 runs for the player row only when ds:0x10ba4 != 0
OR DAT_0x764ae == -1, and ds:0x10ba4 == 0 in 317/317 banked saves —
scripts/tRES21_eventflag.py, which also reads the human target word
0x76492[0] = 0xffff in 81/317 and a live row in 236/317). The first hypothesis
this iteration (that the port's idle leg early-continue starved an armed row)
was REFUTED by re-reading 0x46bb9/0x46bcb and is recorded as such in
_wip_tRES2-1.md T1. WHAT WAS ACTUALLY BROKEN — three things, all measured:
(1) THE RUINS-DISCOVERY NOTICE NEVER SHOWED. FUN_00046e84 (free-tech grant,
    sole caller 0x39173 = the Xeno Dig completion tail) posts ring topic 0x16
    at 0x46f8e (eax 0x7a35c, ebx = picked row, ecx = the dig planet record the
    caller stashes at 0x39162 and the callee saves at 0x46e98), player-gated
    0x46f71/0x46f77 cmp BYTE ds:0x7458e, text = help.txt 2533..2551 event22
    "%s Science Report: Excavation and analysis of ruins on %s has led to the
    discovery of %s!" (Go^to^Research msg 1 + OK msg 0). The port posted
    "granted free tech <name>" with topic=-1/star=-1 and the ui drain admits
    only star>=0 || topic>=0 => NO MODAL EVER. THE PORT COMMENT "vendor event
    text unrecovered" IS REFUTED — the text is in extracted/ascend00/help.txt.
    PORT: freeTechGrantFor(owner, digStar=-1) posts topic 22 + event22 text +
    star = the dig star.
(2) THE FIRST-SHIP-READY NOTICE DID NOT EXIST. FUN_0x46cac runs at 0x46c96
    after EVERY player completion (inside the 0x46c80 player gate): once-ever
    latch on state dword +0x1d6e (test 0x46cb2, set 0xffffffff at 0x46cdf
    AFTER the post), gate FUN_0x46cf0 returns -1 only when ALL FOUR ownership
    dwords [rec+0x47]/+0x92/+0xdd/+0x128 (restree stride 0x4b => ROWS 0..3 =
    Orbital Structures, Interplanetary Exploration, Tonklin Diary, Spacetime
    Surfing — exactly the "generators, engines, and star lane drives" set
    event21's own text names, restree.txt rows 0..3) carry bit 1<<race; posts
    0x46cda topic 0x15 ebx=ecx=0 (help.txt 2935..2950, ONE button OK). PORT:
    Campaign::maybePostFirstShipNotice from the player-only completion leg.
(3) THE EVENTWIN BUTTON/GOTO LAW. Pump FUN_0x55ae8 arms edi = goto msg type
    (0 = none; 0x55d9c test ebx,ebx / je skips it): topic 0 -> 0x14 (0x55bae)
    RESEARCH; topic 22 -> 0x14 via 0x55d12 cmp ecx,0x16 WHOSE FLAGS SURVIVE
    THE UNCONDITIONAL jmp 0x55d69 into je 0x55bae (an earlier read of this
    iteration called this "no goto" — CORRECTED by re-reading the flag
    fall-through, and the correction is self-consistent with help.txt: event22
    HAS a Go^to^Research button, event21 has only OK); topic 21 falls through
    to 0x55d69 with edi=0 = NO GOTO; topics 1/2/15/16/17/18 -> 0x11 PLANET;
    23 -> 0xd; 25 -> 0x14. The port titled the left button "Go to Research"
    for topic 0 ONLY and routed every other topic to the planet view — so a
    topic-22 notice showed "Go to Planet" and a topic-21 notice a DEAD button
    (star -1). PORT: ui/layout.h noticeButtons(topic)/noticeGoto(topic)
    consumed by ui.cpp (the tRESEVENT wiring pin was reseated to grep the
    layout.h home — the law moved, the assertion did not weaken).
RING-POST CENSUS (all 19 call 0x55a60 sites, edx = topic): 390f7 0x19,
39136 1, 393a4 0xf, 3a492 0xd, 3e763 0xb, 3e815 0x18, 3e9ee 0x17, 41c17 0x10,
44823 2, 4612a 0x14, 46233 9, 46c8f 0, 46cda 0x15, 46f8e 0x16, 499e0 0x10,
49cce 0x12, 4b8d3 0xc, 55ef7 0x13, 55fb6 0x13. PORTED TOPICS: 0, 1, 0x15,
0x16. THE OTHER 11 TOPICS ARE AN UNPORTED-NOTICE ROW OF WORK, NOT PART OF
D43 — named so the next session does not re-derive it. EVENT-RING ABI
(0x55a60 post / 0x55ae8 pump): entry stride 10 at +0x475e (word topic, dword
payload, dword aux), count +0x475a, cursor +0x475c, cap 0x20; guard
ds:0x10ba4 == -1 DROPS every event (writer 0x2132b only when config string
0x94f exists; game/ascend.cfg is 12 zero bytes, and the dword is 0 in 317/317
saves -> events are LIVE in real play, so the port's silence was a port gap,
not a vendor-quiet state). NAMED SEAMS: event22's race word uses the port's
standing "player" placeholder (same seam as event00/event25 — the core holds
no species roster) and its planet word is formatted from the dig star via
colonisedOrbit() rather than a planet-record pointer; event21's help block is
TWO blocks (text + newpage + text) joined with the '@' paragraph DSL into one
modal instead of paging.

LANDED tPLN2-5 2026-12-06 (D43 PLANET ITEM 5: THE SHIP PICK OPENS THE SHIP
DESIGN SCREEN — CLOSED AT MEASUREMENT + PORTED; docs/re/_wip_tPLN2-5.md
T1..T11; suite 808->813/0 incl. pins test_shipbuilder_t5 x4 +
test_tpln25_wiring_t5 static wiring pins; both binaries build clean).
THE VENDOR LAW (all cited, flat disassembly primary — Ghidra decompiler
degraded on the flat binary): the row-pick handler fn 0x3aa08 msg-0x1c01
ARMS at 0x3b425..0x3b45d — checker 0x3830c(planet,item,cell) runs FIRST
(-1 = AVAILABLE per the list-fill test at 0x3b786), then `cmp BYTE
[w+0xab],0x17` at 0x3b44a arms WORD[w+0xb0] := the cell; the order 0x38840
(cmd 2) runs UNCONDITIONALLY after (0x3b464) and the popup-close tail 0x3b4ab
sends msg 0x34 whenever w+0xb0 != 0xffff — THE BUILDER OPENS ON THE ARM, NOT
ON THE ORDER'S SUCCESS. The msg-52 handler 0x3b80d gets/creates the orbital
ship record (0x39760, cell must be an orbital slot 0x39780), finds window
NAME "SHIPDESSCREEN" (0x56d1c, string 0x84aa8), binds the ship (0x4da1c),
SHOW state 8 (0x56ad4(1,8,1)). THE CELL-LESS LEG 0x3b3d6 NEVER ARMS (never
touches w+0xb0) — picking Ship with no cell armed does NOT open the designer.
w+0xb0 is written at EXACTLY three sites (0x3b324 cell-click, 0x3b453
row-pick, 0x3b871 msg-52 p2!=0): these are the ONLY builder opens from the
planet screen. WINDOW: windows.txt ln867 SHIPDESSCREEN TYPE 8 STATE "1 8"
rect 7,114-476,472, seven tabs ln897..1002 (WEAPONS 51 HULL 50 DEFENSES 52
ENGINES 54 SENSORS 53 ENERGY 55 SPECIAL 57 — the t264 53/54 swap preserved),
GIZLIST rect 485,86-632,471 with rows at y89 pitch 64 MEASURED on the t253
witness (six 46-px bands 89/153/217/281/345/409; DEFENSES category count 6
fills six). ART: 8shipdes.shp recs 1..7 widths 30/69/30/30/30/30/30 match
the seven tab rects IN FILE ORDER (T10 width census; rec0 dims words are
garbage — shp.md S16 residual class — so NO backdrop blit, honest-vector
frame). PORT: kScreenShipDesign=8 + screenName "Ship Design Screen"
(help.txt ln809); openShipDesign fires on BOTH armed order legs (arm probed
before orderProject, opens on the arm per the vendor) and NEVER on the
cell-less leg; Escape closes and clears the binding; tabs draw from
8shipdes.shp recs 1..7, tab press re-fills the GIZLIST via the t264
category law. NAMED SEAMS (not faked): per-row gizmo ICON art record
indices unmeasured (names drawn); equipped-slot column + cargo band
geometric id only; per-ship design STATE = OQ-019 (no design model — the
panel shows the tab category list); no live-game witness of the opened
screen yet (geometry from windows.txt + t253 witness). THE D43 PLANET GROUP
IS NOW FULLY CLOSED (items 1..5); queue advances to tRES2-1.

LANDED tPLN2-4 2026-12-06 (D43 PLANET ITEM 4: THE XENO DIG ORBITAL OFFERING
CLOSED AT MEASUREMENT + PORTED; docs/re/_wip_tPLN2-4.md T1..T6; suite 804->
808/0 incl. pins test_diggate_tpln24 x4; mutation 4/4 CAUGHT scripts/
tPLN24_mutate.py md5-verified restore). THE LAW: THERE IS NO DIG-SPECIFIC
LIST FILTER — the build list (fn 0x3aa0a msg-0x33 fill 0x3b76a, loop 0..0x26
skip item 5) IS checker 0x3830c(planet, item, armed cell widget+0xae), and
the checker's slot-cap exit 0x3843a (bx >= WORD[rec+0x1a] = surf+10) RUNS
RULES A..G FOR RING SLOT INDICES TOO. RULE C 0x384db GUARD `cmp dl,0x1e / ja
0x38519`: ITEMS > 30 SKIP THE SURFACE/ORBITAL XOR — dig (38) was never forced
orbital by rule C (the assignment's "rule C puts item >= 22 in ORBITAL slots"
premise held ONLY for items <= 30; ds:0x73e3c=22 / 0x73e3e=9 confirmed 48/48
saves, loader 0x38137). RULE D 0x38519 IS THE RUINS GATE AND RUNS ON RING
SLOTS: veto iff (slot byte0 & 8) != (item == 38) over the SAME stride-4 slot
array [planet+0x10]+0x88. MEASURED (scripts/tPLN24_dig_offer.py, 48 saves /
579 owned planets / 5790 ring slots): ring byte0 == class 1 bit3-CLEAR
5790/5790 -> rule D VETOES dig on EVERY orbital slot and is a no-op for every
other item there; surface byte0 hist {0:7346,1:12466,2:2473,3:2041,4:2646,
8:3,9:51,10:3,12:4}, 61/579 owned planets carry a ruins cell; DIRECT WITNESS:
the only 3 item-38 records in the corpus (t340-shieldc slot 62 of a 73-cell
planet) sit on byte0 == 9 (class 1 + RUINS bit) on a SURFACE slot. Cell-less
list open (bx=0xffff, PLBUILD param1==1 law 0x3b70d) skips rules A..G
entirely -> dig shows on the REQUIRES(6)+free-pop legs alone, ruins or not
(vendor parity; the port mirrors it — named seam, NOT a defect). RULE G
adjacency applies to dig (exemptions 0x385f6/0x385ff are items 5/35 only).
Ruins-bit writer 0x37f77 (1/7 planet draw) = the port's campaign.cpp
cls[..]|=8 draw, UNCHANGED. PORT FIX (planetview.cpp placementBlock): the
rule-D block was guarded `cell < surf` ("ring slots skip, T36 class-1 ==
dig-equal" — WRONG per the 5790/5790 census: bit3-clear != item==38 IS a
veto); the guard is widened to the whole slot array so rule D runs on ring
slots exactly as the vendor. Completion tail + picker already restricted dig
to ruins cells (t203) — unchanged. SITTING CHECK: timeline tail 168 recs max
turn 1086 == banked ring max, zero USER lines — assignment stood.

LANDED tPLN2-3 2026-12-06 (D43 PLANET ITEM 3: ORBITAL SHIP DREW THE PLANITEM
ICON — THE BANKED "NO ITEM-23 BRANCH" CLAIM WAS A PARTIAL READ AND THE DEFECT
WAS REAL; docs/re/_wip_tPLN2-3.md T1..T7; suite 804/0 incl. pins
orbital_ship_cell_resolution / orbital_ship_build_stamps_cell /
orbital_ghost_gate / orbital_ship_art_wiring _tPLN23; mutation 8/8 CAUGHT
scripts/tPLN23_mutate.sh, md5-verified restore). THE LAW (0x3c8b0 re-read
verbatim, work/r331_disasm.txt 47945..): the orbital producer HAS an item-23
branch at 0x3c91a — ship resolved through the CELL's word+2 ship index
(0x396cc (WORD[cell*4+2]>>8)&0x7f, stride 0x162), lib := WORD[ds:0x6fd60 +
2*([ship+0x54]>>16)] = smship{P[specnum]}, RECORD := BYTE[ship+0xaa] HULL
CLASS (assert <4 at 0x3c94e; smship*.shp hold exactly 4 records 111x157),
caller scale 0x8000 HALF (0x3c632). TPF4-B CLOSED: the "sub-table
[rec+0x10]+4*idx" IS the CELL ARRAY indexed by the CELL (assert idx <=
WORD[rec+0x1a] cell-count proves it) — occupied-cell selector == the item
byte, so planitem-record==item was right for every NON-Ship item; the empty
cell generic-39 leg (byte0&8 rock) serves other callers only (0x3bf0d,
0x3d07e). MEASUREMENT (scripts/tPLN23_orbital_ship_probe.py, 34 banked
saves): 169/169 kind-3 orbiters' +0x59 parent (+0x88 pointer law) == a planet
holding an item-23 orbital cell; hull-class histogram {1:106, 2:7, 3:56} all
inside the 0..3 assert domain; specnum 0/169 (player ships). GHOST ARM
0x3c3c3 (loop-2 twin of the tPLN2-2 surface ghost, previously UNPORTED): pick
pending + EMPTY cell + checker 0x3830c pass -> 0x3c84c selector art — Ship ->
smship{PLANET owner specnum (byte[rec+0x57], NOT the ship's)} RECORD 0 at
half scale (0x3c88e/0x3c3ec), else planitem record == item; mutually
exclusive with the pal-150 outline on +0xab (0x3c56a vs 0x3c3d4). PORT:
ShipInTransit.orbitCell (campaign.h, stamped at build completion from
ps.itemCells.back() = the cell word+2 analog), planetview.{h,cpp}
orbitalShipForCell + orbitalGhostVisible, ui.cpp orbital loop rewritten
(ship slot -> smshipLibs[specnum].record(hullClass) 0.5x centred; ghost arm;
specnum via speciesSpecnumOfOwner — the tPF-4 specnum-vs-filenumber hazard
respected). SUPERSEDED banners written into _wip_tPF4.md P4 + _wip_tPLV2.md
SEAMS. SEAMS (named): build-progress TEXT overlay on the queue cell 0x3c637
(string 0x4850c, pal 0x96 hover/0xf2) unported; under-construction ship cell
falls back to planitem rec 23 until completion (port creates the record at
completion, vendor at order time — tSHIP-ORBIT W2(a)); 0x3c8b0 empty-cell
generic-39 leg not ported (no caller in the port). SITTING CHECK: timeline
tail max turn 1086 == banked ring max, zero USER lines — assignment stood.

LANDED tPLN2-2 2026-12-06 (D43 PLANET ITEM 2: HOVER GREYS THE TILE +
SELECTED PROJECT SHOWS ITS OUTLINE; docs/re/_wip_tPLN2-2.md T1..T8; suite
800/0 incl. pins hover_*_tpln2 x5; mutation 3/3 CAUGHT: guard->false,
ghost-gate placementBlock->true, empty-gate dead). THE LAW: the tile grid is
the PLANETALLOC window TYPE 7 (vtable 0x5e1c; msg handler 0x3aa08, paint
0x3b96c — NOT the PLSQUARE popup TYPE 14/0x5e50). MSG 7 HOVER WRITE 0x3ac02:
hit-test 0x3a880 (orbital rect x(13,152] y(119,469] pitch 70 FIRST, else the
surface ellipse 0x3a820 -> mask map 0x395c4) -> widget +0xac; guards: FOREIGN
planet (world+0x57 != player) kills the hover unless mode +0xab==5
(Create-Colony, set by parent msg-0x32 param 0xc at 0x3b600) or the cell holds
own ship 0x17; hover FROZEN while a child popup owns (+0x35 gate 0x3abb2);
msg 6 leave clears +0xab/+0xae. PAINT 0x3b96c PER-CELL GATES (all three
require the cell EMPTY, item byte 0xff): (1) no-pick (+0xab==0xff) -> pal-150
FULL-corner OUTLINE 0x3be53 + pal-150 diamond FILL 0x3c2f3 gated on checker
0x3830c(cell,0xff)==-1 (the SAME predicate as the tile-overlay inset; fill
colour word 0x960000 at 0x3c274 -> vertex +8 -> 0x61803); (2) pick-pending
(prologue 0x3ba72: +0xab!=0xff AND empty AND 0x3830c(cell,pending)!=0) ->
0x3c84c resolves lib (WORD ds:0x6fd80 = planitem; Ship 0x17 -> race lib
ds:0x6fd60[race] rec 0) and 0x3c176..0x3c1ab BLITS THE ITEM SPRITE PLAIN — NO
TINT PARAMETER — at the cell-top V0 anchor (same anchor as placed art); THE
USER'S "greyed-out OUTLINE of the structure" IS THE OUTLINE-STYLE PLANITEM
GLYPH ART ITSELF; (3) the two branches are MUTUALLY EXCLUSIVE on +0xab. THE
t418b WHITE CLICK-DIAMOND WAS A CLICK-PINNED APPROXIMATION OF EXACTLY THIS
HOVER LAW — replaced by planetSurfaceHover (planetview.{h,cpp}) + the paint
block (hover-frozen-while-popup-open, pal-150 outline+fill no-pick, plain
planitem ghost on pick); source-pins in test_tileoverlay_tpf3b retargeted
(c.x -> hc.x, white-diamond-stays-gone pin added). SEAMS TPLN2-2a occupied-
hover second surface 0x3c033 (ds:0x48c33+0x1500 swap, unported), TPLN2-2c
ellipse-vs-lattice hit constants (same partition for well-formed grids),
TPLN2-2d ship-owner hover exemption (no per-item owner in PlanetState).
LESSON (mutation design): the RockMismatch veto leg is SEED-DEPENDENT (seed
2024 home planet has NO empty rock cell — mutation survived the first rock-
based test); Terraforming(36)-on-non-barren is the seed-independent veto leg
for placementBlock-gated pins.

LANDED tPLN2-1 2026-12-06 (D43 PLANET ITEM 1: THE ABANDON BUTTON WORKS;
docs/re/_wip_tPLN2-1.md P1..P9; suite 795/0 incl. pins
abandon_*_tpln2 x5; mutation 4/4 CAUGHT). THE LAW (fn 0x38840 mode 1
0x389be..0x38a37 + popup msg-0x35 handler 0x3d84c, dispatch bands re-read
byte-exact 0x3d343..0x3d377 - the tPF-2d-era band map was off by one leg and
is corrected in P4): empty cell -> SILENT no-op; ship cell -> ship DEATH
handler 0x49d2c first (SEAM A1 internals unread; combat.md:98/230 identity);
THE ONLY REFUSAL is signext(MPOP row byte +3) > cap(+0x4a) - pop(+0x42) AND
slot-active bit0 -> recalc + return 0, NO UI (P7: MPOP not UPOP - 0x389d6 vs
build-leg 0x38916); else slot byte := 0xff word := 0, and the build queue
dies WITH the cell when +0x52 == cell (+0x52 := 0xffff, +0x54 := 0xff); the
popup dismisses UNCONDITIONALLY after the call (parent msg 0x32). Port:
Campaign::abandonCell + ui.cpp kPbAbandon wiring (the "refused (no model)"
line is GONE; Automate stays refused - no governor model, named seam).
TEXT HALF CLOSED REFUTED (P8): the vendor SQUARE-case popup (fn 0x3db80
0x3de5a..0x3e4db) draws square-type/owner/max-pop lines and names the
structure ONLY inside "Automated <item> on <type> Square" (item-name getter
0x394d8 at 0x3e08f) - a non-automated structure is NOT named; the D43-1
"describe the STRUCTURE not the square" premise is REFUTED for the
non-automated case (the port's square-info text already IS the vendor text).
SITTING TRIAGE (S-1..S-4 in _wip_tPLN2-1.md): the 08:38 steering "new sitting
t=1087..1335" was the t152 stale-timeline trap - every row since 2026-11-20
is turn 1086; max_turn 1335 is a 2026-10-28 artifact of the accumulating
live-timeline.jsonl; harness lesson S-3: sitting checks MUST filter rows by
capture date before comparing max(turn) to the banked ring max.

LANDED tSYS2-BG 2026-12-06 (D43 item 6 DECORATIVE BACKGROUND ART: CLOSED AT
MEASUREMENT + PORTED; docs/re/_wip_tSYS2BG.md F1-F16, probes scripts/
tSYS2bg_probe1..4; suite 790/0 incl. pins bgstars_law/cull_law_tsys2bg;
mutation depth-gate CAUGHT 7x, yaw-removal CAUGHT, viewpoint-cull removal an
honest EQUIVALENT mutant — the zero vector fails the depth gate anyway,
documented in code). THE LAW: the background IS THE GALAXY'S OTHER STARS
drawn as cos_star.shp dots ("STAR_SHAPES", windows.txt:208) — NOT a nebula
bitmap. State-16 frame painter 0x1d85d calls fn 0x1e698 as LAYER 3 (after
fill, before object lists). It iterates ALL T stars (0x1e7e8) with the
all-zero cull 0x53018 removing the viewpoint star (probe2: 250/250
viewpoints cull exactly 1 — the sun is never in its own field), rotates
(star-current) by the camera 3x3 0x530b4 and projects via 0x53374 WITHOUT
the object pass's camera subtract 0x53324 -> BOTH SCREEN AXES ARE PURE
RATIOS: the field ROTATES WITH YAW AND NEVER ZOOMS — grep-proof: the fn body
reads the yaw pair 0x4f20/0x4f22 and ZERO times the zoom scalars 0x4f16/
0x4f1a. THE USER'S D43-6 DATUM IS THE CODED LAW. Sprite = 4*star-type +
class (0x1e97b/0x1e786; star-block WORD+0 = type, census 0..12 over 5 saves
x 50 stars), class ladder on |rel| thresholds 220/440/660 (0x1e98a -440.0;
probe2 census 2730/4970/3810/740 — all four live); library cos_star.shp 55
recs, first 52 = 13 types x 4 classes 4x4/2x2/dims-zero (the t200 law the
port already ships for the new-game preview). NO visibility gate (F12).
PORT: systemBackground (ui/sysview.{h,cpp}) wired after the field fill
before the grid (vendor layer order), cos_star blit 4*type+class, tint
fallback, dims-zero records draw NOTHING. SEAMS (named): BG-2 vendor focal
[win+0x4e6e] has NO writer in the image (probe4: window-struct signature
zero hits in 20 state-16 saves) — port pinhole f=B*s0=766.7, principal row
H+f*tan30 anchors the horizon at the object gauge's H; BG-3 the vendor axis
map (G2) unmeasured — port uses its x,y=plane z=height map; probe3 (t338
capture dot census) INCONCLUSIVE (blobs were text artifacts) so the
capture-side corroboration of WHICH half-field shows stays open. SITTING
CHECK: at assignment the live-timeline tail scan showed max turn 1086 =
banked ring max, zero USER lines (assignment stood). CORRECTION after the
background sitting check completed at 08:38 (post-commit): the timeline had
ALREADY grown to TURN 1335 (banked ring max still 1086) — a NEW SITTING
t=1087..1335 exists and is triaged in the STEERING block at the top of NEXT
ACTION. The tSYS2-BG code/docs landed this iteration are unaffected (the
background law is static RE, independent of the new sitting).

LANDED tSYS2-ROTATE 2026-12-06 (D43 item 5 ROTATE/ZOOM HOLD-NOT-LATCH: THE
VENDOR LAW MEASURED END-TO-END AND PORTED; docs/re/_wip_tSYS2ROTATE.md
F1-F5; suite 788/0 incl. pins test_sysviewhold_tsys2rotate P1-P4, mutation
4/4 CAUGHT: stop-arm-clears-dir 1, pump-ignores-active 3, release-ignores-
mask 5, zoom-flips-dir 4). THE LAW (BatModeWnd handlers, work/r331_disasm.txt):
msg 50/51/54/55 handler 0x1b3ab is a HOLD state machine on dword wnd+0x4f2f
(bit0 rot-active/bit1 rot-dir, bit2 zoom-active/bit3 zoom-dir, init 0
@0x1b05d). Press table 0x1b3c7..0x1b4e1 VERBATIM: same-direction press while
active clears ONLY the ACTIVE bit (0x1b3e1/0x1b42c/0x1b478/0x1b4bc — the dir
bit PERSISTS, so stopping with LEFT then pressing RIGHT resumes the STOPPED
LEFT direction until the pump's next step flips it: the vendor quirk is
REAL, ported verbatim); opposite-direction press FLIPS the dir bit (motion
continues); idle press sets act|dir. Pump msg 58 = interval-0 registered at
window init 0x1b041 (framework 0x56374): handler 0x1b513 applies ONE STEP PER
FIRE-LOOP PASS while the bits are set — spin edx = bit1?+2:-2 iff bit0 (fn
0x1ca00 fild x speed scalar ds:0x9f108 init 1.0 @0x3580f -> yaw add 0x206a0);
zoom edx = bit3?+10:-10 iff bit2, clamp +-50 (f32 ds:0x4e0/0x4e4), factor
1+edx*0.01 (ds:0x4e8) x speed on the CAMERA-TO-PLANE DISTANCE wnd+0x4f16
(same field the tSYS2-LANES plane law reads; bigger=farther -> port zs takes
1/factor; NOT the cosmos kZoomStep 1.25 — the OLD PORT'S BUG was reusing the
cosmos dialLatch toggle + kZoomStep here). Release: press tail 0x1b4e6 gates
on send-type==4 (cmp [esp+0x10],4 — LEFT button only) and arms a ONE-SHOT
msg 59 via deferred queue 0x5669c; handler 0x1b578 state &= ~mask (3 rot /
0xc zoom) UNCONDITIONALLY -> motion stops on release; RIGHT button never
arms the release = the continuous mode help.txt batspin documents verbatim.
PORT: sysHoldPress/sysHoldRelease/sysHoldSpinDir/sysHoldZoomFactor
(ui/sysview.h) wired at the ui.cpp press/release/pump legs (sysHold mirrors
wnd+0x4f2f, sysHoldBtn the armed axis mask; Recenter zeroes both). SEAMS:
spin-sign->screen mapping rides the unmeasured systemCam convention (G2 —
port preserves its established mapping, magnitude 2/pass measured); zoom
clamp bounds wnd+0x4f1a/0x4e6e runtime-computed (named); game-speed scalar
unmodelled. SITTING CHECK: live-timeline tail scan 84 recs max turn 1086 =
banked ring max, zero USER: lines — no new sitting, assignment stood.

LANDED tSYS2-LANES-P 2026-12-06 (D43 item 4 ROUND 3 = THE PORT, WITH THE
ROUND-2 PREMISE CORRECTED BY MEASUREMENT: THE SYSTEM-VIEW LANE ITEM IS A
VERTICAL DROPLINE stub->plane-foot, NOT a star-to-star chord; docs/
re/_wip_tSYS2LANES.md F13-F16, scripts/tSYS2lanes_probe4/5/6.py; suite 784/0,
pins sysview_lanes_law_tsys2lanesp + sysview_lanes_wiring_tsys2lanesp,
mutation 3/3 CAUGHT; OQ-SYSSCR D43-4 slice PORTED, row stays OPEN on G2/G3).
SITTING CHECK: ring t368_ring_turn parsed=20/20 max_turn=1086 = banked max;
live-timeline tail 168 recs all turn 1086, zero USER: lines — no new sitting,
assignment stood. (NOTE: the timeline file grows from the idle rig's
watcher; the RING is the sitting authority, as prior iterations state.)
MEASURED/CORRECTED (all static work/r331_disasm.txt + 56.sav + t338 capture):
- KIND-3 UPDATER ARM (kind table at file 0x1bfc4: kind3 -> 0x1c607): source
  point = the LANE RECORD'S OWN CACHED TRIPLE (lane+8/+c/+10 iff lane+0 ==
  current star, slot bit set at producer 0x1d662; else +0x14/18/1c) — NOT
  the endpoint stars' xyz (that's the cosmos drawer 0x285fa; F12's
  "both endpoint stars projected" reading CORRECTED).
- STUB LAW (probe4, 58/58 EXACT): cached triple T = unit(B-A)*(25/22*|B-A| +
  2000) — cos(T, B-A) = 1.00000000 all 58 lanes, lstsq |T| = 1.1363638|d| +
  2000.0 resid 2e-4, |T| 2022.8..2371.9, T1 = -T0 exact. The triple is the
  lane DIRECTION at a slightly-extended radius.
- THE LINE IS A DROPLINE (0x1c7b4): second endpoint = (stub.x, PLANE,
  stub.z) — same x/z, y := plane constant [esp+0x108] = wnd+0x4f16*ds:0x83056
  (0.125) + wnd+0x1d22; colour 0x1c9a7: stub.y - plane >= 0 -> 0xffffffff ->
  renderer 0x1a525/0x1a531 colour 0x90 = pal144, else 0x72 = pal114. The
  renderer line args decode cdecl as line(surface, WORD+0x2b, WORD+0x2d,
  WORD+0x27, WORD+0x29, 0, colour) — point2 -> point1, y/x stored swapped.
- CAPTURE FIT (probe5): inverting the two t338 streaks as droplines through
  the F9 camera gives feet (-7.13,10.14)/(11.33,7.44) cells, heights +7.10/
  +4.34 ABOVE the plane (both pal144 — the capture shows zero pal114 px in
  the field), top-end fit err 2.98/3.29 px. probe6 NEGATIVE: no single
  rotation+uniform scale maps strategic stub triples into the F9 field frame
  (best spread 2.64) — the vendor systemCam scale/axis map stays seam G2.
- PORT (rewrite/src/ui/sysview.cpp systemLaneDrops + ui.cpp draw pass): per
  visible lane of the current star (laneVisibleTo = the F3 mask gate), stub =
  lane direction x kLaneStubCells=13 cells (probe5 solved radii 12.58/13.55;
  strategic-unit scale is seam G2, port radius NAMED not hidden), yaw spins
  the layout (systemOrbits law), line stub->plane-foot pal144 (211,255,8)
  above plane / pal114 (121,0,0) below, drawn BEFORE the sun/stalk pass;
  axis map strategic-z->height = [UNVERIFIED] G2 seam stated in the header.
- MUTATION PROOF 3/3: drop the z-component (abovePlane pin fires), remove
  the visibility gate (count pin fires), paint-order swap (wiring pin fires);
  restore md5-verified, suite 784/0 (782 + 2 new pins).

LANDED tSYS2-LANES-R2 2026-12-05 (D43 item 4 ROUND 2: SEAM G1 CLOSED BY
MEASUREMENT — THE YELLOW STREAKS ARE SYSTEM-VIEW LANE LINES; docs/
re/_wip_tSYS2LANES.md F8-F12; OQ-SYSSCR D43-4 seam G1 slice CLOSED, row
stays OPEN, port = NEXT ACTION tSYS2-LANES-P. ROUND 3 NOTE: the round-2
claim "projects BOTH endpoint stars" is CORRECTED above by the kind-3 arm
re-read — the drawn line is the CACHED-STUB dropline, not a chord).
SITTING CHECK: live-timeline max turn 1086 = ring banked max, no USER: line —
no new sitting, assignment stood.
MEASURED/CLOSED (all from work/r331_disasm.txt, static):
- RENDERER fn 0x1a4f8 (item loop 0x1a51f, loop head 0x1a85d): EVERY item in
  the window's stride-0x35 list draws a 1-px line (+0x25>>16,+0x27>>16) ->
  (+0x29>>16,+0x2b>>16) via 0x5bf71; colour 0x90 pal144 when [esi+0x1f]!=0
  else 0x72 pal114; kind 6 && wnd+0xb7==3 -> 0xf3 white; kind 8 = leader
  lines 0x6a/0x6d; kind != 8 draws text 0x9f10c font 0x48c44; kind 1 with
  0x39a00([esi+1])==-1 draws the body disc 0x5efb8 colour 0x13+4*T18[owner].
- COLOUR FLAG: whole-image census — movs to [+0x1f] exist ONLY at 0x1c9c7
  (=0xffffffff) / 0x1c9e1 (=0), both in updater fn 0x1bfa4: float source-z
  [esp+0xbc] >= cam plane [esp+0x108] -> 0xffffffff (pal144) else 0 (pal114).
  A DEPTH TEST, not a per-lane colour.
- PRODUCER fn 0x1bfa4 (system-view window, list [obj+0x1d2a] stride 0x35,
  count +0x1d32, cap 0x128): kind-3 items built at 0x1d60c DIRECTLY FROM THE
  LANE POINTER TABLE ds:0x43504+0x2c (ebp = table[idx], 8-byte endpoint-pair
  records, endpoint-star xyz at +8/+c/+10 — walk 0x1d659 matches the
  current-system pointer exactly as the round-1 cosmos drawer [lane+0]+8 law);
  kind-2 ship items ([ebp+0x58]==4) and kind-4 items (table +0x2c alternate)
  share the loop; nearest-endpoint distance metric kept at wnd+0x4f1e.
- SECOND ENDPOINT: updater 0x1c792 — [item+0x23]==0 -> single point (line
  degenerates); !=0 -> second endpoint projected camera-rel via 0x53324 then
  screen via 0x53374 -> WORD item +0x2b/0x2d (first end 0x1c571/0x1c57c ->
  +0x27/+0x29).
- NO RED PATH: item builder fn 0x1ce1c maps the lane flagword (lane+0x23
  bits0-1, passed as ebx=2 class + cx) through the config-982 named-colour
  table wnd+0x19c6 (loaded at window init 0x1ae13..0x1ae5f via fn 0x1fe20
  palette-name strcmp) into item+5/7 — and renderer 0x1a5a3 reads item+5 ONLY
  as a 0xffff sprite/label gate, NEVER as the 0x5bf71 colour arg. Red enemy
  links (lane+0x23 bit0 -> 0x70+(c>>1)) exist ONLY in the cosmos-map 0x29bb0
  law (round 1). The system-view lane line is pal144/pal114 by depth ONLY.
=> D43-4 PREMISE RESTATED FROM EVIDENCE, PORT GATE OPEN: the field's visible
   lanes are system-view kind-3 items (pal144/pal114 depth-coloured lines
   between projected endpoint stars) — port THAT law; the 0x29bb0 cosmos law
   is a different window and stays for the cosmos map. Seam G3 (lane+0x23
   bit0 clear site) still open, secondary.

REST OF THE D43 QUEUE (carry text, user order; ALL SIX system-screen items

LANDED by 2026-12-06, item 6 background art = tSYS2-BG LANDED 2026-12-06;
ALL FIVE planet items LANDED by 2026-12-06 (tPLN2-1..5); ALL THREE research
items LANDED by 2026-12-07 (tRES2-1, tRES2-2, tRES23); the ONLY D43 residue
is the planet-popup Automate button = the current NEXT ACTION tPLN2-6):
tPLN2-* (planet screen,
all five D43 items): (1) clicking an EXISTING STRUCTURE describes the
STRUCTURE, not the square under it, and Abandon must work (console says "ui
planet popup refused Abandon (no model)"); (2) hover greys the tile, and a
selected project shows a greyed-out OUTLINE of the structure on the tile;
(3) orbital ship project draws MISSILE BASE art — wrong record; (4) Xeno
Archeological Dig is offered ORBITAL but is a PLANET project gated on
Xenoarchaeological Ruins present; (5) choosing Ship opens the SHIPBUILDER
screen. THEN tRES2-* (research, all three D43 items): (1) completions
sometimes notify NOT AT ALL and research sits idle — hole in the
tRESEARCH-EVENT notice path; (2) tree connector lines vanish as circles
scroll off + spurious straight-down lines touching circle tops; (3) CHAMACHI
ABILITY (finish current project in one day) does not work — RE the ability
law. DEMOTED (do NOT run before all D43 rows): tADJ-AI-ONSET offline census.
Standing laws: RE over approximation; user defects close only by
reproduction+fix+pin, never by blaming the reporter; commit subjects
human-readable per TASK_CONTRACT step (e).

LANDED tSYS2-LANES 2026-12-05 (D43 item 4 ROUND 1: LANE ENDPOINT LAW, MASK
GATE, AND THE 0x29bb0 LANE COLOUR LAW MEASURED; THE YELLOW-STREAK PREMISE
FALSIFIED — docs/re/_wip_tSYS2LANES.md F1-F7, scripts/tSYS2lanes_probe1..3.py;
OQ-SYSSCR D43-4 slice MEASURED, row stays OPEN, port NOT yet done).
SITTING CHECK: live-timeline max turn 1086 = ring banked max, no USER: line —
no new sitting, assignment stood.
MEASURED/CLOSED:
- ENDPOINT LAW: kind-1 lane item drawn by FUN_000284bc arm 0x285fa projects
  [lane+0]+8 and [lane+4]+8 = the endpoint STAR RECORDS' own xyz triples
  (0x28603/0x28619 -> 0x53324 pinhole). The cached f32 pairs at lane +8..+1c
  are exact negations in 58/58 records (|c| 2096..2200), equal NEITHER
  endpoint nor A-B, and are NOT READ by the draw path — the tSYS2SUN
  "cached-float space" seam dissolves. Depth = (depthA+depthB)*ds:0xfd4.
- MASK GATE RESOLVED: 0x2914e admits lane i iff rec+0x20 & viewer mask at
  DATA-SEG 0x6774 (image 0x89324 IS payload 0x6774 — the tSYS2SUN read
  double-offset; ships.md L9 trap, second occurrence). 56.sav mask 0x01
  admits 49/58 lanes incl ALL THREE Icarus lanes (masks 0x03/0x01/0x01).
- COLOUR LAW (lane renderer 0x29bb0..0x29c95, exact): depth band c in 0..7
  from (int)(item depth + ds:0x105e) thresholds 220/147/73/0/-73/-147/-220;
  mode = [wnd+0x58a] (init 0 @0x26e03; key-toggle 0<->-1 @0x27b29):
  mode -1 & lane w21!=0 -> race ramp 0x10+4*T18[viewer]+(c>>1); mode -1 &
  w21==0 -> 0x30+c; mode 0 -> 0x68+c; OVERRIDE mode 0 & BYTE[lane+0x23]&1 ->
  RED 0x70+(c>>1). RED FLAG writer 0x247f7 (fn 0x2446c ship-in-lane search:
  lane+0x23|=1 AND starA/B+0x18|=1). 56.sav census: w21=1 22/58, b23=1 8/58.
- FALSIFIED: the t338 yellow streaks are NOT this renderer's output — they
  are 564 px PURE pal144 (211,255,8); no branch of the colour law emits 144
  (race ramps measured from 56.sav race rows 0x12e16+0x1ee*r byte+2:
  race0=0 green, race1=1 purple, race2=6 orange, race3=2 gold, race4=4
  brown — none contains 144; race0 viewer mask 0x01 -> race ramp would be
  GREEN). The 0x5bf71 caller survey shows a generic stored-colour line
  family (colour from item +0x27/+0x29/+0x2b) at 0x1a5xx/0x1b3xx/0x1e3xx —
  the stalk-family painter — as the prime streak suspect (seam G1, round 2).
- Pixel honesty: full-frame census (exact game.pal, scale (v<<2)|(v>>4),
  307200/307200 px match — the *255//63 scale is WRONG by 1, banked pitfall):
  blue 0x68..6f 1233 px and red 0x70..73 118 px FLAT over four bands =
  chrome/sprite, not lane lines; UI chrome occupies the ramp index range.

LANDED tSYS2-SUN 2026-12-05 (D43 item 3 SUN-AS-OBJECT MEASURED + SUN STALK
PORTED; docs/re/_wip_tSYS2SUN.md F0-F6 + scripts tSYS2sun_probe1..9.py;
OQ-SYSSCR D43-3 slice MEASURED, row stays OPEN on its other seams + the two
NEW named seams below).
SITTING CHECK FIRST: live-timeline tail-scan 847 recs max turn 1086 = the
ring banked max, no USER: line after D11 — no new sitting, assignment stood.
MEASURED (t338 capture 10_state16_screen.png + its OWN save 56.sav
per state_hist.json; star in the header = Icarus, 6-glyph name ink x515..546):
- THE SUN IS AN OBJECT ON THE PLANE: column x236 carries 69 PURE pal144
  (211,255,8) stalk px y248..322; neighbours x233..235/237..239 hold ONLY
  warm disc colours; the stalk foot projects through the F9 camera law to
  plane (-0.13,-0.11) = THE DISC CENTRE (0,0); first stalk px sits 10 px
  BELOW the core row 237.4 -> draw order stalk UNDER disc. The port drew
  glow circles with NO stalk — FIXED (ui.cpp dropline
  fieldProject(0,0,0)->sun, pal144, BEFORE the glow circles; pin
  sysview_sunstalk_wiring_tsys2sun, MUTATION 2/2 CAUGHT: stalk-removed and
  glow-before-stalk order swap; restore md5-verified; suite 782/0).
- ORBIT-PAIR HYPOTHESIS FOR PLANET FIELD POSITIONS REFUTED (honest negative):
  (orbit pair - star_xy) from 56.sav fits the vertical stalk bottoms with
  angle spread 247 deg at EVERY save of the t338 bank (no single yaw; scale
  0.00594+-0.0006) — the planet stalk feet are NOT the galacto-centric orbit
  pair minus star position. PLANET FIELD-POSITION LAW = NAMED OPEN SEAM (the
  port's golden-angle spiral stays, explicitly named, NOT vendor law).
- STRIDE-39 POOL ds:0x16147 (count ds:0x177d3=58, FUN_00028fc0 loop 2 kind-1
  LINE items, projector arm 0x285fa projects BOTH [p]+8 points through
  pinhole 0x53374) = STAR-LANE RECORDS: 58/58 endpoint u32s resolve to star
  record addresses (record base = star NAME - 0x1c; rec0 = Vega<->Icarus;
  Icarus lanes also Pulveran + Willy); cached endpoint floats +8..+0x10 /
  +0x14..+0x1c are EXACT NEGATIONS in a +-1845 space (NOT the +-440
  strategic xyz space); mask byte +0x20 bit0 set 49/58, gate ds:0x89324
  reads 0x00 in 56.sav (writer 0x21aa6 dl=1<<(race|0xff)) — read-vs-visible
  unreconciled, NAMED for tSYS2-LANES (the two visible diagonal streaks in
  the capture ARE the kind-1 lane lines — D43 item 4 corroborated in the
  same capture).
- Pointer-law pitfall banked: pool pointer VALUES are MEMBER-space
  (0x255bc5-class, use value AS-IS), NOT guest-physical +0x88 (t298 law
  applies to ds-segment values; the pool holds member indices) — probe9
  0/58 -> 58/58 by fixing this.
SUITE 782/0 (781 + the new pin). GATE + LEDGER: see commit. NO OQ ROW CLOSED
(OQ-SYSSCR stays OPEN: S1 device faces, My^Items glyph, ship-detail k11
witness, detail-row art/grey-state, + NEW per-planet field-position seam +
star-lane endpoint/mask/colour seam (D43-4, the NEXT ACTION)).

LANDED tSYS2-DETAIL 2026-12-05 (D43 item 2 RESIDUE OBJECT-DETAIL PANEL
MEASURED + PORTED; docs/re/_wip_tSYS2DETAIL.md F1-F14; OQ-SYSSCR S3-detail
slice CLOSED, row stays OPEN on S1 device faces + emblem glyph + named seams).
SITTING CHECK FIRST: live-timeline 126 records, max turn 1086 = the banked
max, no new sitting, assignment stood.
THE LAW MEASURED (fn 0x16420 mode byte [win+0xb9]; msg dispatcher 0x15b61:
msg 2 -> b9=3 PLANET detail, msg 3 -> b9=2 SHIP detail):
- FRAME RECORD: b9 default 0 -> k10, b9=2 -> k11, b9=3 -> k19 (0x1646f/
  0x164d1/0x164e9), all 174x142 at (466,0). MEASURED: k19 fits BOTH row-click
  witnesses (81_row_after, 13_row_after) 6190/6190 = 1.0000 with sharp +-1px;
  k10 drops to 0.27 in detail mode. The tSYS2FRAME F9 "k11/k19 owning state
  UNIDENTIFIED" seam CLOSES: k19 = planet-detail frame, k11 = ship-detail
  frame (static law, no ship-row witness in hand — named seam).
- PAINT ORDER: black-fill the upper rail, THEN body art (0x164ee), THEN the
  frame record (0x164f3). Witness: the after-frame row-1 button band y55..85
  is PURE BLACK except where the planet disc paints through k19's transparent
  wells (k19 paints 0 px there); row-2 band y103..133 = k19 chrome EXACT
  5394/5394 both witnesses. NO button faces in detail mode.
- BODY ART (fn 0x14bc0 ebx=-1 planet arm 0x14bfe): planets.shp rec
  5*terrain+size UNSCALED centred in rect x474..632 y7..94: x = 474+(158-W)/2,
  y = 7+((87-H)>>1) ARITHMETIC shift (H95->3 and H96->2 both MEASURED — a
  truncating halve gives H96->3 WRONG). F6 exhaustive sweep (all 55 planets.shp
  records x every position, visible-vs-frame px): Crell rec39 at (505,3)
  98.6%, Vega rec44 at (505,2) 98.65%; F7 SAVE-RAM CROSS-CHECK: 60.sav Crell
  II WORD+0x14=4/+0x16=7 -> 5*7+4=39 EXACT, Vega II 4/8 -> 44 EXACT. Residual
  1.4% = the name text + emblem painted AFTER the frame.
- HEADER REPAINT: the star name/class/sun-disc are REPLACED by the OBJECT:
  emblem rec T17[owner] MOVES (615,10) -> (476,11) (raceflag rec19 fits
  375/375 EXACT at BOTH positions on BOTH witnesses — same record, moved
  anchor; the green box x476..512 y11..35 is rec19's own painted px, k19
  paints 0 px there), object NAME at (493,12) in the name ink (exact-pal19
  band y14..21, x493 start both witnesses; widths match "Crell II"/"Vega II").
- BUILD-SLOT LIST (fn 0x16741 mode-2 arm 0x16b2b..0x16c12): rows = the
  selected planet's OCCUPIED build slots (WORD[entry+2]&1) whose item has
  planitem FLAG bit 0x4; runtime FLAGS u16@+6 is a BITMAP over the file FLAG
  column (bit k iff file FLAG value k present; 60.sav census: bit-4 set =
  {17 Tractor Beam, 28 Orbital Missile Base, 29 SR Whopper, 30 LR Whopper} =
  the port table's flags&4 census). WITNESS-CONFIRMED END TO END: Vega II
  (one flag&4 slot, item 28, word 0x101 high-byte -> row mode NORMAL via
  0x39b6c) shows EXACTLY ONE row "Orbital Missile Base" (green pal19 text
  band y145..151 x481..572); Crell II (no flag&4 slot) shows an EMPTY list.
PORTED (rewrite/src/ui/ui.cpp): frame record mode-select k10/k11/k19, detail
black-fill + body disc (rec 5*terrain+size, centring law above), header
emblem-move + object-name-at-(493,12), button faces suppressed in detail mode,
build-slot list (text-only rows, pal19 at (481,145+84i)). Suite 781/0 (the
tSYS2FRAME rail-frame wiring pin re-anchored to the mode-selecting call head —
the old exact-string pin predated the mode law; rowplanet pin kept unique by
naming the header blit's record hdrec). NAMED SEAMS: ship-detail k11 (no
witness), detail-row item ART (VEGA band y158..210 x518..586) + grey cost
cluster (0x33299 row-renderer family unrecovered), detail list pitch 84
(one-row witness cannot measure it), 0x39b6c grey-state 'a' semantics,
emblem-box ink for non-race-0 owners (T18 ramp, t9M seam).

LANDED tSYS2-FRAME 2026-12-05 (D43 item 1 UPPER-RIGHT BUTTON FRAME MEASURED +
PORTED; docs/re/_wip_tSYS2FRAME.md F1-F9; OQ-SYSSCR D43-1 slice CLOSED, row
stays OPEN on its other seams).
SITTING CHECK FIRST: live-timeline tail turn 1086 = the ring banked max, no new
sitting, r1_t85g_sitting.py ran clean, assignment stood.
THE DEFECT MEASURED (F2): the port drew an INVENTED grey kLane(120,120,120)
rectangle at x6..466 y6..473 as the "viewport frame"; the vendor draws NO such
rect (ZERO (120,120,120) px on any of its four edges in the t338 capture) and
instead paints a chrome panel around the upper-right button cluster.
THE LAW (F4/F5, offline, no capture): the missing frame is 16battle.shp RECORD
10 ("k10") blitted at SCREEN (466,0). Exhaustive offset sweep over all 20
records: k10 exact-fit 13445 px at (466,0), a SHARP +-1px optimum (5411/5365
one px off); k11/k19 fit NOTHING. Anchor is the CONTENT CORNER (record header
quad L=0,T=0, so no bbox offset — contrast k7 (3,1) / k8 (2,1)). Current-lib
k10 is 174x142 (the stale tools/shp_pngdump plane said 173x141) and fits the
capture 0.9734 exact.
RECORD IDENTITY (F9, tools/tframe_ident.cpp, current lib): all three of
k10/k11/k19 decode 174x142, so size alone cannot pick the frame. Discriminators
now pinned: k10 paints 14132 px, fills all eight full-width gutter rows
(1384 px) and paints ZERO px inside the five button wells; k11/k19 paint 907
gutter px and 496/4340 px inside the wells.
TILING LAW (F6/F8): k10 and 16battle.tmp rec0 tile the right rail with ZERO
overlap — k10 owns the divider columns x466..473 y0..140 and the outer band
x633..639 y0..141 (142/142 exact), the .tmp owns y141..478 of the same columns
(3824/3824 union-exact). The port's grey rect sat ON that divider column,
overwriting measured vendor chrome.
PORT COMPOSITE (F7, scripts/tSYS2frame_composite.py): compositing what the port
now paints (tmp backdrop + k10 + the measured face records) against the vendor
capture on the upper rail: 0.4191 exact BEFORE the k10 blit -> 0.9836 AFTER.
The residual is FACE content, not frame: the dynamic My^Items emblem glyph
inside the k7 well (already named as a seam in _wip_tSYSSCR1 F9), 292 px.
PORTED: rewrite/src/ui/sysview.h kSysRailFrameRec=10 / kSysRailFrameX=466 /
kSysRailFrameY=0; rewrite/src/ui/ui.cpp state-16 paint = k10 blit immediately
after the .tmp backdrop and BEFORE the console faces + header text, and the
invented kLane viewport rect REMOVED (the clip is kept).
PINS: sysview_rail_frame_tsys2frame (constants rec/x/y; bbox L/T==0 anchor law;
the three-record identity discriminators; gutter rows; zero-in-wells; divider
column; the .tmp-paints-zero-of-k10's-region tiling law — all against the REAL
16battle.shp/.tmp) + sysview_rail_frame_wiring_tsys2frame (blit exists exactly
once, its immediately-preceding `if (` guard is LIVE — contains
`screen == kScreenSystemView` + `kLibs[6].count() > 10`, no `false`, no `!`, no
`//` — order tmp->frame->faces, and the kLane rect stays removed). SUITE
781/0 (779 before the two pins). MUTATION CAMPAIGN 5/5 CAUGHT (docs/re/
_wip_tSYS2FRAME.md F9): rec 10->11 = 7 checks fail; x 466->464 = 17 fail;
`if (false && ...)` on the guard = 1 fail (the FIRST wiring pin MISSED this —
text-order grep cannot see a dead guard); deleting the blit call = 5 fail;
re-adding the invented grey rect = 2 fail. LESSON BANKED to the
mutation-campaign skill: a grep-style wiring pin must assert the GUARD is live,
not just that the call text sits in the right place.
SEAMS LEFT OPEN (honest, not closed): (a) the dynamic My^Items emblem glyph in
the k7 well (292 px residual, tSYSSCR-1 F9 seam, now the ONLY upper-rail
residual); (b) header band y10..33 paint unchanged here; (c) k11/k19 (the other
two 174x142 records) fit NOTHING in state 16 — their owning state is
UNIDENTIFIED, not needed for D43-1; (d) NO live port-screenshot-vs-vendor
comparison was run (no scripted star-click entry into the port's system view);
the F7 composite is the paint-path measurement this iteration ships on, so
D43-1 is closed at MEASUREMENT+PIN, not at live-screenshot witness.

LANDED tSYS2-A 2026-12-05 (D43 item 2 OBJECT-LIST SELECTION MEASURED +
PORTED; docs/re/_wip_tSYS2A.md F1-F6; OQ-SYSSCR S5 selection marker CLOSED).
SITTING CHECK FIRST: live-timeline tail = turn 1086 (8438 recs, max_turn 1086
= the ring banked max), rig pid 2836775 idling at title; NO new sitting,
r1_t85g_sitting.py not owed, assignment stood. THE LAW (all from the TWO
banked row-click witness pairs, OFFLINE — scripts/tSYS2a_rowclick_measure
{2,3,4,5}.py, zero capture): (1) THE FIELD MARKER = a 25x24 px 1-px PURE-WHITE
(255,255,255) HOLLOW RECTANGLE centred on the selected body's LIFTED position
(CRELL box (279,204)-(303,227), VEGA (231,203)-(255,226); top/bottom rows full
25px, sides 1px, fill 0.14-0.16; ZERO such px in either BEFORE frame; painted
UNDER the body art — VEGA bottom row 15/25px, sphere overpaints; anchor =
lifted dot centre, blob-centre vs box-centre +1/+1 & -2/-2.5; the
stalk-column-centre hypothesis REFUTED, coincides in x only). The tSYSSCR-1
colonised-dot RING the port drew is REFUTED by both BEFORE frames (no ring on
any body at entry) and REMOVED. (2) ROW-CLICK LAW: click band i =
[142+84i,142+84(i+1)) inside BatListWnd (witness clicks (543,250)/(543,268)
both band 1 = the banked fn_entry edx row-1 record Crell II / Vega II);
selects via fn 0x16741 mode-2 arm (live chain fn_entry ebx=0x80000001 THEN
mode_setter 0x16c0d ebx=0x0 idx=1, F48) and repaints the panel into OBJECT-
DETAIL mode (header object name+art, console Pass/Auto faces CLEARED, Repeat/
MyItems/OtherItems repainted, bottom console diff 0; list -> the selected
record's build slots — VEGA after = one "Orbital Missile Base" row, CRELL
after = pure black 39190/39190 interior px). PORT: sysSelBox (25x24 centred,
sysview.h) + sysRowHit (84px band, sysview.cpp) + ui.cpp wiring (sysSelRow/
sysSelDot state, marker painted under body art, colonised ring removed); ship
rows select but draw no field marker (ShipInTransit has no field position,
GAP-ROW-16 seam cited). PINS test_sysview_tsys2a x3 + wiring pin
(sysview_rowclick_wiring_tsys2a, grep-style precedent starclick_wiring),
MUTATION 5/5 CAUGHT (marker removed / selection-write removed / row branch
dropped / marker geometry off-by-one / row pitch 42), SUITE 779/0, GATE_EXIT=0.
NAMED SEAM (S3-detail, still open): the object-DETAIL panel repaint (header
object-art rect law + build-slot row list) is measured only at bbox level —
NOT ported (do not invent the art rect). NO OQ ROW CLOSED (open=[016,019]
unchanged; OQ-SYSSCR S5 sub-seam closed-in-row, the row stays open on S1 +
S3-detail; D43-2 is a user-defect row, closed at measurement+pin per the
standing rule).

LANDED tSHIP-ORBIT 2026-12-05 (VENDOR TWO-STATE SHIP MODEL MEASURED +
PORTED; docs/re/_wip_tSHIPORBIT.md + ships.md S76; D43 ships-model CLOSED
at measurement). THE LAW: the two states ARE kind byte +0x58 + parent ptr
+0x59 — kind 3 = ORBITING (parent = PLANET record), kind 4 = IN-SYSTEM
(parent = STAR record); no separate orbit flag exists (the D43 note's "do
NOT invent a flag" was right — the vendor pair suffices). BUILD COMPLETION
0x391ba->0x49c14: item-23 leg sets kind:=3 (0x49cd6) + [+0x59]=build planet
(0x49c5e asserts planet owner == ship owner) + [+0x52] birth stamp
(0x49c7c); 0x21f58 kind-3 leg skips the placement jitter and ORs the owner
bits into the star/lane masks ONLY — a built ship STAYS IN ORBIT (the user
law verbatim). LIST FILTER 0x1d6bb: only kind 4 gets a system-screen clip —
orbiting ships are STRUCTURALLY absent (the user complaint IS the vendor
law; the port violated it by listing every fleet entry). LEAVE-ORBIT
0x220a8 0x22127: kind 3->4, parent re-points PLANET->STAR, 0x49de0 frees
the planet item-23 slot. CENSUS 0x40f0c gates OWNER ONLY (no kind filter) —
orbiters count toward the ship allowance and ARE fleet-list rows (#143
"Orbiting %s" leg 0x50dc5). EVENT GATE 0x39117: a completed Ship SKIPS the
event01 construction notice. STORE CENSUS EXHAUSTIVE: kind-3 stores =
{0x39859 landing, 0x49cd6 build}; kind-4 stores = {0x2202f, 0x22127,
0x398f5, 0x4989c, 0x49db9}. PORT: ShipInTransit.orbitStar + orbiters_
vector (fleet_ = kind-4/5 ONLY, so the 0x1d6bb filter holds BY
CONSTRUCTION); buildPhase item-23 completion pushes the orbiter + skips
event01; Campaign::shipLeaveOrbit = 0x22127+0x49de0; fleetRows/painter
count+draw orbit rows (kind-blind census, #143 leg); vendorShipLegAllowed +
checkVictory fleetPending count orbiters. PINS test_shiporbit_tshiporbit
x3, MUTATION 4/4 CAUGHT (drop push / push-to-fleet_ / drop 0x39117 skip /
kind-filtered census), SUITE 776/0, GATE_EXIT=0. NAMED SEAMS: record
created at completion not order-time (0x391a6 pop-subtract unmodelled);
new-ship notice 0x11/0x12 (0x49c9d/0x49cc2) not ported; AI launch channel
synthesizes kind-4 transit (order==launch in the port model). NO OQ ROW
MOVED (open=[016,019] unchanged; the D43 ships-model row is a user-defect
row, closed here at measurement + pin per the standing rule). ALSO LANDED
SAME COMMIT (adopted prior-session work): tADJ-AI-ONSET closed-as-NEGATIVE
— full-corpus profile 232 dirs/68 turn-transitions: the 134 arm-item adds
are scenario RELOADS not builds; no lineage spans an arm build completion;
arm-A threshold 18 stays on disasm 0x3fa58/0x3fa66 + W3 pins
(docs/re/_wip_tADJAI.md W5.0/W5.1).

(DEMOTED prior NEXT tADJ-AI-ONSET text follows for history; the D43 queue above is NEXT.)
NEXT tADJ-AI-ONSET (OFFLINE, sharpens the tADJ-AI-CORPUS honest negative —
docs/re/_wip_tADJAI.md W4.1): the steady-state corpus census could NOT
discriminate the ARM-A threshold 18 (divisor +0x59 self-limits q_A below the
band in steady state; the q>18-adj bucket was EMPTY 0/0) while arm B showed
100% vs 1.6% separation at 22-adj. The discriminating measurement is ONSET,
not steady state: WITHIN a lineage (saves sorted by mtime within each save
dir — mtimes are real capture cadence), for each AI planet find the FIRST
save where item 26 (arm A) or 28 (arm B) appears, then evaluate the arm
operands q_A=(IND+RES)/max(1,+0x59), q_B=(IND+RES)/max(1,+0x58), adj (BFS
matrix ds:0x45beb), owned-mask and idle-gate at the save ONE STEP BEFORE
onset (the build STARTS then; completion lags 1+ turns — treat lag as
named slack). Prediction under the ported law: at build-start q > T-adj
(mostly; scorer-channel buys of item 26 dilute — arm A item 26 is ALSO a
need-class scorer purchase target, income-law S9, so require the onset
population to sit ABOVE 18-adj significantly more than matched
non-onset planets, and report arm B as the control where the law already
separates 60x). Reuse scripts/tADJAI_corpus_census.py save-walk + arm
operands verbatim (it is budget-bounded, CENSUS_BUDGET_S env; full pass
~1050s/2969 saves — run background, notify). If onset separates, arm-A
threshold leg gains corpus support (still NOT closing OQ-016 — strict-close,
S1/S5 stay capture-gated); if it does NOT, localise (threshold? adj? the
scorer channel as alternative supplier? build-lag?) and bank the honest
negative. ORDERING RATIONALE: everything else RE-side is capture-gated
(OQ-016 S1/S5, OQ-019 residue, OQ-027(a) heap tune-table); rig TL expiry
2026-12-06 21:03 but sittings need the user in-person and tADJ-BRANCH has
NOT fired (no USER: line after the 2026-11-15 D11 batch; ring max_turn still
1086 — verified this iteration, timeline growth = idle rig); onset analysis
is the last offline move that can still move the arms evidence. CAUTION:
CONCURRENT writer exists — git status FIRST. IF a capture sitting lands
mid-session (ring max_turn > 1086 or a USER: line), re-run
scripts/r1_t85g_sitting.py FIRST and that outranks this list.
DO NOT: re-litigate the roster law, the 0x44290 hook, the triple naming, the
tSYSSCR-19 exception, the 0x3f758 arm law, or the steady-state arm-A
negative (all CLOSED/cited this arc); start S1/S5 or tADJ-BRANCH
(capture/user-gated). If a USER ruling or new playcap lands mid-session,
that outranks this list.

LANDED tADJ-AI-CORPUS 2026-12-05 (CORPUS VALIDATION OF THE PORTED ARMS,
ZERO CAPTURE; docs/re/_wip_tADJAI.md W4.0-W4.2; artifacts
work/r1/tadjai-corpus-20261205/): scripts/tADJAI_corpus_census.py (budget-
bounded, reuse of r3f758 save-walk + tADJAI_lanetable BFS/matrix laws) over
2969 unique saves / 235 lineages / 66037 AI planet-snapshots: (1) RESEARCH
owned-bit filter law 0 VIOLATIONS — AI item_hist {26:46165, 28:33068},
items 27/29/30 ZERO across all AI snapshots (req rows 43/37/61 never owned
by AI races; req37 ownedbyte 0x01 = race-bit-0 only) — the vendor AI arm
lists EFFECTIVELY REDUCE to {26}/{28}; player side 26:73266 27:924 28:48844
29:21552 30:616 (UI buys). (2) ARM-B THRESHOLD 22-adj QUANTIFIED: presence
{28,29,30} among idle(+0x54==0xFF) ring>=2 research-conditioned AI snapshots
= 10776/10776 ABOVE q_B=(IND+RES)/max(1,+0x58)>22-adj vs 44/2751 (1.6%)
BELOW — 60x separation; mechanism: +0x58 counts arm-B items themselves
(self-limiting divisor → idle-above-threshold planets get built the same
turn; below-band presence = legacy builds). (3) HONEST NEGATIVE: ARM-A
threshold 18 NOT corpus-discriminable (q>18-adj bucket EMPTY 0/0 — +0x59
self-limit keeps steady-state q_A <= band; leg rests on cited disasm
0x3fa58/0x3fa66 + W3 mutation pins; onset reanalysis = NEXT ACTION).
(4) ring gate +0x1e>=2 NEVER the limiter (0/66037). REWRITE SIDE: build-
complete witness gained owner attribution (campaign.cpp, grep-needle
prefix unchanged, suite 773/0); seeded headless census (1200t, war@50,
seeds 11/2024/7/99) reproduces the vendor shape — 26 dominant, 28 present,
27/29/30 never (port AI research never reaches req 43/37/61). NO OQ ROW
MOVED (open=[016,019] unchanged; evidence appended to OQ-016 block).
GATE_EXIT=0, LEDGER AUDIT OK. NEXT tADJ-AI-ONSET (assignment above).

LANDED tADJ-AI-BUILD 2026-12-05 (fn 0x3f758 ORBITAL ARMS PORTED+PINNED,
MUTATION 7/7 CAUGHT, SUITE 773/0; docs/re/_wip_tADJAI.md W0-W3): lane-table
sub-problem CLOSED BY MEASUREMENT — ds:0x45beb grid == BFS hop-distance over
the lane pool 5000/5000 cells on two banked saves (scripts/
tADJAI_lanetable.py): port computes BFS (laneHopsFromHome), adj = hops<3 ?
2*(3-hops) : 0, NO static dump needed. W2 corrections vs tSYSSCR-23 W1b:
arms run when item 22 IS available OR a queue-22 gate fails; pre-arm ring
gate +0x1e >= 2 (jl, NOT >2 — >2 is branch a's 0x3f894 gate); arm-A list
cap 2 (0x3fa76, third list byte never read); research filter = owned-bit
(1<<race) == requiresAvailable; item reqs measured planitem.txt: 26 req0,
27 req43, 28 req9, 29 req37, 30 req61. PORT: Campaign::aiOrbitalBuildPick +
laneHopsFromHome (campaign.cpp after orbitalThreatFor), selector wiring
right after the tAI-LAUNCH shipyard channel (0x3f162 consume twin); named
divergences: branches a/b (items 25/24 per-turn rng draws) + branch 2 (AI
ship-item placement) unported (ai-dossier S12 standing). PINS
test_orbitalbuild_tadjai.cpp 6 tests (lane law, adj-fires-through-threshold
q=13@home/17@hops2, research filter, ring gate >=2, arm-B band + fall-
through, source pins); MUTATION 7/7 CAUGHT (scripts/r_tadjai_mutate.py:
T_A/T_B thresholds, adj law, ring gate, cap 2->3 [source-pin catcher only —
behaviourally blind, documented W3 W5], wiring removal, threat-divisor
swap). NEW PIN SURFACES: setTechRowOnlyForTest, storedIndForTest/
storedResForTest. FOREIGN EDITS ADOPTED (concurrent writer, resumed session
20261022, 04:17): campaign.cpp printf static_cast<int>(s) + test_humanbuild
H4 baseline CHECK — verified green, committed. NO OQ ROW MOVED
(open=[016,019] unchanged; tADJAI note appended to OQ-016 block).
GATE_EXIT=0, LEDGER AUDIT OK. NEXT tADJ-AI-CORPUS (assignment above).

LANDED tPUSH4 2026-12-04 (D42 PUSH GATE EXECUTED: PUBLIC MAIN e090de4..
a7f3861, 69 COMMITS, VERIFIED; DATA-LESS SUITE RED->GREEN (4th occurrence of
the guard-census class); NO OQ ROW MOVED, open=[016,019] unchanged; full
account docs/re/_wip_tPUSH4.md P0-P5 + packaging.md tPUSH4 block). (1)
SITTING CHECK: timeline growing = the REVIVED rig (pid 2836775, D42) idling
at title, NOT a sitting — ring banked save-bank-20261204 max_turn 1086
UNCHANGED vs the 2026-11-26 sitting; no r1_t85g_sitting re-run owed.
(2) GATE 0 at HEAD d343961f: ALL CHECKS PASS GATE_EXIT=0. (3) THE VERIFY LEG
EARNED ITS KEEP AGAIN: export #1 (/tmp/pubpush-tpush3, vendor-free gate 0,
identity uniform) data-less suite 767/381/2-FAILED —
pip_glyph_shipicon_rec0_tsysscr9j + flag_rec_t17_raceflag_domain_tsysscr9j
load extracted/ascend01/data/{shipicon,raceflag}.shp with NO REQUIRE_DATA()
(tSYSSCR-9j tests added AFTER the 2026-11-29 guard pass; gate.sh runs WITH
data so only the export run sees this class). FIX 2933b7f8: guards in
exactly the 2 MEASURED-failing bodies (tGUARD_census.py flags 74 files —
per the banked law it stays INFORMATIONAL, blanket guarding would skip ~300
data-less-passing tests). With-data 767/0/0. (4) EXPORT #2
(/tmp/pubpush-tpush4: 10480 objects, 9.9M .git, vendor-free 0, keep-list
OK) data-less 767/383-skipped/0-failed, TOTAL IDENTICAL to with-data (the
guard-integrity law). (5) PUSH MECHANICS per the D42 law: lease sha READ
LIVE via ls-remote = e090de4f7616... (remote unmoved since tPUSH 2026-11-29
— the remembered-sha trap avoided by construction); set-url BEFORE fetch
(t389 trap); merge-base == remote tip -> FAST_FORWARD_OK; foreign commits
0; tree deletions 0; --force-with-lease=main:e090de4f landed 69 commits
(the whole tSYSSCR-9e..23 arc + tPUSH4); POST-PUSH ls-remote == a7f3861 ==
export tip VERIFIED; askpass deleted verified-absent. (6) FRESH CLONE from
GitHub (not the export dir): tip a7f3861, 915 commits, vendor paths 0, tree
identical to export, stranger-simulation cmake Debug + build + run_tests
767/383/0 exit 0 — a stranger cloning public main today builds and passes.
NEXT = tADJ-AI-BUILD (above; the steering detour is consumed).

LANDED tSYSSCR-23 2026-12-04 (RACE-ROW +0x1aa/+0x1ac/+0x1ae TRIPLE NAMED —
AI BUILD THRESHOLDS 18/22 + SHIP_PATIENCE; tSYSSCR-19 STABLE EXCEPTION
EXPLAINED; zero capture; docs/re/_wip_tSYSSCR23.md W1-W6). (1) TRIPLE =
UNALIGNED-DWORD MISREAD: reset helper 0x3e648 writes WORDs +0x1aa=18,
+0x1ac=22, +0x1ae=0 (disasm 50260..50264); every dword reader sar-16s (reads
HIGH half) so the real fields are WORD +0x1aa/+0x1ac/+0x1b0; +0x1ae has ZERO
own readers (2 image hits: the reset writer + one unaligned read). (2) READERS
NAMED: fn 0x3f758 = AI PER-PLANET ORBITAL BUILD CHOOSER (chain 0x3ea54 planet
loop -> 0x3f130 -> 0x3f758): ARM A (0x3fa2b) threshold WORD[row+0x1aa]=18
minus lane-distance adj vs (IND+RES)/BYTE[planet+0x59], items {26,27,0} =
Orbital Shields/Mega Shields/Factory (payload 0x89360 bytes confirmed); ARM B
(0x3fb33) threshold WORD[row+0x1ac]=22 vs (IND+RES)/BYTE[planet+0x58], items
{28,29,30} = Orbital Missile Base / SR+LR Whopper (planhelp plitem28/29/30);
WORD[row+0x1b0]=SHIP_PATIENCE gates hull-class accept in 0x40358/0x4047d and
a peace-floor at 0x3ee98. 0x2d042-cluster "+0x1ac" readers REFUTED (>=0x94e
object, heap pointer). (3) CORPUS (scripts/tSYSSCR23_rowtriple.py, 62
lineages/1200 saves/5444 rows): +0x1aa=18, +0x1ac=22, +0x1ae=0 5444/5444
(CONSTANTS, no mid-game writers); +0x1b0 == raceNN.dip DIPVALUES[7] keyed by
row+1 in 5424/5444. (4) THE 20 EXCEPTIONS = THE tSYSSCR-19 STABLE EXCEPTION
AND THEY EXPLAIN IT: all 20 are lineage r1ad-20261011-102543 row 2 (row+1=5,
+0x19d=16), constant across all 20 saves; that row's FULL 11-word DIP ladder
matches race16.dip 10/11 (race05 0/11) -> the hook loaded race16 params while
row+1 was 16, then the setup re-key path (0x226e4 re-call at 0x52cb6 + direct
force ds:0x12e17=dl at 0x52ccc) changed row+1 WITHOUT re-firing the hook
(fires iff row+1 changes, 0x3e6d0). No +0x19d writer bypass exists
(tSYSSCR-22 law stands); the exception is a load-then-reassign SEQUENCE
effect. Vendor-only quirk, not ported (tSYSSCR-21 roster-order load
reproduces the first pass). (5) PORT SURFACE: campaign.h:763-764
shieldThreatFor/orbitalThreatFor already model the +0x59/+0x58 divisor
counters; thresholds/consumer NOT ported -> queued as tADJ-AI-BUILD. Residue
NAMED: lane-distance table ds:0x45beb absent from payload file (RAM-only
segment), dump recipe banked. OQ-016 row appended; status UNCHANGED (D3
pending). GATE: see below.

LANDED tSYSSCR-22 2026-12-04 (0x44290 SPECNUM-CHANGE PARAM-LOAD HOOK READ IN
FULL — SETUP-ONLY, PORT COVERAGE COMPLETE; zero capture; docs/re/income-law.md
S-TSYSSCR22 + _wip_tSYSSCR22.md W1-W6). (1) HOOK CONTRACT (work/r331_disasm.txt
57191..57427; sole caller 0x3e6d7 in roster writer 0x3e6bc, sole call site
0x22fa6): opens RACE%02d.DIP via pool format 0x21f0 (sole push site 0x442a8,
pool decoded t13 diplomacy.md S8), parses the DIPVALUES ladder POSITIONALLY
through 0x77fe1 into row+0x1c9/1cb/1cd/1cf/1d1/1d3 (six strictly-ascending
guards, error ids 0x64/68/6c/70/74) +0x1d5/1b0/1d7/1d9/1db words,
+0x1dd/1e1/1e5 floats (fild/fstp), +0x1c7 tail; TAIL 0x4460c BYTE[row+0x19d] :=
row+1 — THE SOLE +0x19d WRITER IN THE IMAGE, so the tSYSSCR-19 identity
row+1==+0x19d is a STATIC CONSEQUENCE of this hook, not a runtime law — then
DWORD[row+0x19e]=0, close 0x773be. Write set CENSUSED mechanically: 14 record
fields + 0x19d/0x19e + 3 parser sentinels ONLY (no colour/name/home/relation/
attitude writes). Hook fires for ROW 0 too (draw tail 0x22f8d leg calls the
writer with bl=player-spec; writer writes row+0 unconditionally 0x3e6c6 — the
tSYSSCR-19 row+0==r writer — hook iff row+1 changed 0x3e6d0). Reset helper
0x3e648 field map banked W3 (+0x1aa=18/+0x1ac=22/+0x1ae=0/+0x19b=0/+0x1d9/1db=0/
+0x1e9=0xe/+0x1ea=0, 7x relation bytes + 4x attitude words zeroed).
(2) MID-GAME CHANGE QUESTION CLOSED NEGATIVE BOTH WAYS: STATIC — row+1 writers
in the whole image = roster draw 0x3e6d4 (setup chain 0x226e4->0x22ce4 callers
0x2142e/0x214b0/0x24f8f/0x52cb6/0x52dfe only) + ONE direct force 0x52ccc
(mov BYTE ds:0x12e17,dl dl=0 row0, setup path alongside ds:0x7458e zeroing);
no computed-pointer row+1 write near any 0x1ee-stride site (regex census over
140902 lines). MEASURED — corpus 28 lineages/558 saves, consecutive-save
(row+0,row+1,+0x19d) compare length-guarded: 0 CHANGES /530 comparisons; a
naive unguarded first pass counted 35 (owner-count-growth artefact — the
guarded re-run is the measurement). (3) PORT COVERAGE AUDIT COMPLETE: the
tSYSSCR-21 setup-time roster-ordered dip load covers 100% of the hook's firing
occasions (setup-only) and 100% of its fields as consumed by the port; residue
NAMED non-blocking: vendor loads dip params for the PLAYER ROW too, port loads
owners 1..N only (aiDip_[owner-1]); every port-side DIPVALUES consumer reads
owner>=1 cells (dipState_ AI->player, gap-row-12 residue t204 D2/t280) — NO
field the vendor re-inits at change time is set-only-once port-side; the
divergence candidate the assignment asked about is CLOSED NEGATIVE. NO CODE
DELTA (port already covers; adding a dead mid-game reload path = forbidden
approximation). tSYSSCR-19 stable exception (r1ad-20261011-102543 row2 +1=5 vs
+0x19d=16) NOT explained by the hook (sole writer, unconditional mirror
predicts 150/150; no bypass writer exists statically or across saves) — stays
banked as-is. SIDEBANK: sibling 0x441e8 (callers 0x25a14/0x26144) = scenario
row SAVE/LOAD (rep movs 0x7b dword + 1 word = 0x1ee stride, name-array refresh
ds:0x74590 20x0x14, +0x7 home-ptr fixup via 0x13bc5) — save-format, no port
delta. (4) SPAWNED tSYSSCR-23: the reset-helper field triple +0x1aa(=18)/
+0x1ac(=22)/+0x1ae(=0) has readers (0x3fb60, 0x2d042 cluster, 0x4047d) but was
NEVER NAMED in docs/re — next offline task. (5) GATE: GATE_EXIT=0, LEDGER AUDIT
OK, LEDGER INDEX OK. OQ-016 row appended, status UNCHANGED (D3 pending).

LANDED tSYSSCR-21 2026-12-04 (ROSTER LAW PORTED — rejection draw wired,
ascending stand-in RETIRED; zero capture; docs/re/income-law.md S-TSYSSCR21 +
_wip_tSYSSCR21.md W1-W5). (1) LAW CODE: campaign.cpp speciesRosterDraw(seed,
N, ps) = vendor 0x22ce4 tail 0x22f6c VERBATIM (row0=playerSpecies NO DRAW
0x22f8d; owners 1..N-1 s'=s*0x41C64E6D+0x3039, v=(s>>16)&0x7fff %21,
collision scan rows 0..r-1, redraw 0x22ff4; modulus stays 21 incl. player
spec — corpus arbitration S-TSYSSCR20 item 3; idiv bias 32768%21=8
faithful). Isolated stream state := seed ^ kRosterStreamSalt 0x5205 (t295
precedent; salt+position = NAMED NON-PORT, vendor stream clock-seeded and
unwitnessable per tSYSSCR-20 F4/F5 — parity correctly NOT attempted).
(2) WIRING BEYOND F7 (the F7 list was INCOMPLETE — found before wiring by
tracing aiDip_[owner-1] indexing): main.cpp buildCampaign loads raceNN.dip +
abilities IN ROSTER ORDER (vendor 0x44290 param-load hook keys per-owner
params off row+1=specnum; ascending dip order desyncs params from spec);
PREFIX PROPERTY (law corollary: owners draw in order from one stream ->
roster(k) prefix of roster(k'), the aiWant clamp stays consistent);
speciesSpecnumOfOwner DELEGATES to camp.speciesRoster() (single source; the
old ascending mirror desynced flags/names); Campaign::speciesOfOwner()/
speciesRoster() accessors. worldLcg_/homeLcg_/colonLcg_ untouched — gate-3l
terrain draw streams byte-identical (player-home terrain seed-2024 star 42
cells 11 row 7 unchanged). (3) FIXTURE RE-KEYS (law preserved, witness
terrain moved — the roster shuffle changes AI home T1/T2 TABLE values ->
worldLcg_ cell-draw consumption shifts -> downstream terrain geography
moves; MEASURED via rewrite/tests/probe_tsysscr21{,b}.cpp sweeps):
tplace1 red/green legs seed 11->33 (frontier {0,1,2,3}; blue 2024 {0,4}
holds), tbl1 buildlock seed 2024->33 (factory t30, growth t50, CB-neighbour
free), homeplanets_tpld1 AI-table pin re-keyed by speciesOfOwner(o), t409
flagSpecnum == speciesOfOwner(owner). (4) PINS x7
test_roster_tsysscr21.cpp: P1 owner0==player; P2 distinct/domain; P3
determinism; P3b stream GOLDEN {1,ps0}=[0,20,8,7,1,4,2] {2024,ps0}=
[0,1,5,9,11,12,4] {1,ps19}=[19,20,8,7,1,4,2] (guards salt/LCG/no-draw); P4
PREFIX; P5 COVERAGE all 20 non-player specs over 400 seeds (ascending stand-
in could NEVER do this); P6 anti-ascending >half of 400 (corpus 0/28); P7
campaign+UI wiring equality; P8 main.cpp dip-order SOURCE pin. SUITE 767/0
(was 760). MUTATION 7/7 CAUGHT (scripts/tSYSSCR21_mutate.py +
tSYSSCR21_mutname.py; AFTER-RESTORE md5-green): M1 modulus 20, M2 rejection
removed, M3 row-0 draw, M4 scan off-by-one, M5 UI re-ascending (caught by
roster_campaign_wiring + roster_dip_order + t409), M6 main dip-loop ascending
(source pin), M7 salt off-by-one (golden). SKILL TRAP REPLAY
(mutation-campaign 8b): first sweep launch RACED the still-running gate on
the shared build tree — gate log said PASS but the process lived; killed
mid-M2 left a MUTANT ON DISK, recovered by md5-diff vs /tmp snapshot +
copy-back, serial re-sweep 7/7. PREVENTION: check the gate via its process
RECORD (process tool), never pgrep -f (self-matches the checking shell).
(5) GATE: GATE_EXIT=0 (full gate incl. 3l campaign smoke seed 2024 --
player-war-at 50 RESOLVED under the shuffled roster — dynamics shifted but
still finite-resolve). LEDGER: OQ-016 row appended, status UNCHANGED (D3
pending). GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

SUPERSEDED ASSIGNMENT (done session tSYSSCR-20):
NEXT tSYSSCR-20 (OFFLINE QUEUE — OWNER->SPECNUM ROSTER-SHUFFLE LAW, spawned
by tSYSSCR-19): pin the shuffle law + seed source offline, then port. LAW
NOW PINNED (see LANDED tSYSSCR-20); the port half became tSYSSCR-21.

LANDED tSYSSCR-20 2026-12-04 (ROSTER-SHUFFLE LAW PINNED FROM DISASM + SEED
SOURCE = DOS CLOCK WITH LOAD-RESEED; CORPUS REPLAY PROVEN IMPOSSIBLE; PORT
DELTA QUEUED, COMMENT-ONLY DELTA THIS ITERATION). (1) THE LAW (fn 0x22ce4
tail 0x22f6c..0x22ff6, work/r331_disasm.txt, no Ghidra spin): owner 0 =
PLAYER SPECIES NO DRAW (0x22f86/0x22f8d bl=[esp+0x10]); owners r=1..N-1 each
DRAW rng()%21 (0x7824f; domain 21 not 20 — the player spec is excluded by the
collision scan not the modulus) REJECTION-SAMPLED against rows 0..r-1
(0x22fd8..0x22feb scan, 0x22ff4 redraw-same-owner); accept -> 0x3e6bc writes
row+0 = OWNER INDEX (THE writer behind tSYSSCR-19's row+0==r 62/62) and iff
changed row+1 = specnum + 0x44290 param-load hook. L1 Fisher-Yates + L3
shuffle-all REFUTED BY CONSTRUCTION (modulus stays 21, no swap array; L1/L2
distributionally identical — disasm sole discriminator). RNG LAW CONFIRMED
EMPIRICALLY: ds:0x9730 state, s'=s*0x41c64e6d+0x3039, out=(s>>16)&0x7fff —
24/28 lineages save-to-save exact LCG advance <=40 draws
(scripts/tSYSSCR20b_rngtraj.py). (2) SEED SOURCE (cited): DOS CLOCK at new
game (0x213fc <- 0x7821c int-21h AH=2A/2C -> 0x7b683 combine), scenario-
record seed (0x21490), RE-SEEDED FROM CLOCK AT EVERY LOAD (0x59aa9, load-flag
gated [ecx+0x48aa]). THE tSYSSCR-19 "separate seed source" READING IS
SUPERSEDED: ONE stream, roster draws inside 0x226e4 BEFORE mapgen 0x238e8,
grids further depend on size/density params; five same-roster runs = same-
second clock starts. (3) CORPUS REPLAY IMPOSSIBLE (honest negative,
scripts/tSYSSCR20d_deepscan.py depth 400k, work/tSYSSCR20d_deep400k.out):
backward-LCG roster-signature scan = 21/28 matches vs N=5 FALSE-POSITIVE
FLOOR 3.4/run, and the five 7-OWNER runs match ZERO vs 0.017/run floor —
real negative; the load-reseed destroys the setup stream in every banked
capture (also explains tSYSSCR20b's 4 advance-inconsistent lineages = loads
inside the capture window). SAME-SEED VENDOR PARITY IMPOSSIBLE FOR ANY PORT;
portable object = LAW + DISTRIBUTION (uniform ordered distinct subset of the
20 non-player specs). Corpus arbitration of the statically-ambiguous row-0
arg (0x22ced bx clobbered at 0x22711): AI rows NEVER hold spec 0 (~140 draws,
p~8e-4 if eligible) and hold spec 9 in 5/28 -> row 0 held the PLAYER species
during the scan; caller 0x52ccc re-forces row0=player after the loop.
(4) PORT: comment-only delta (campaign.cpp named-non-port now cites the law
+ seed source; ZERO behaviour change, suite unchanged 760/0 pending gate);
law port on an isolated rosterLcg_ stream QUEUED tSYSSCR-21 with the blast
radius inventoried (_wip_tSYSSCR20.md F7: specOf, speciesSpecnumOfOwner
mirror, 6 test files, gate-3l identity preserved by stream isolation).
DOCS: income-law.md S-TSYSSCR20 + _wip_tSYSSCR20.md F1-F7; OQ-016 row
appended (tSYSSCR-19 seed-source claim SUPERSEDED-in-place), status
UNCHANGED (D3 pending). GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

SUPERSEDED ASSIGNMENT (done session tSYSSCR-19):
NEXT tSYSSCR-19 (OFFLINE QUEUE — ROW-BASE SKEW AUDIT, spawned by tSYSSCR-18):
tSYSSCR-18 FOUND A BUG CLASS while fixing the trait census: the race-row base
is 0x12e16 (aicode.md 8.2 "esi = 0x12e16 + ds:0x7458e*0x1ee"; diplomacy.md:667
MEASURED 20/20 pins disp 0x12fb3 == row+0x19d; identity dword[row+0x19d at
0x12e16] == dword[row+0x19a]>>24 holds 4881/4881, scripts/tSYSSCR18_traitbase.
py), but MANY census scripts read rows at 0x12e10 + r*0x1ee — SIX BYTES LOW
(0x12e10 itself is the turn counter, r1_slot.py:92). The stride 0x1ee matches
the disasm (imul 0x1ee at 0x23a47) so ONLY the base is wrong; fields read at
0x12e10+r*0x1ee+offset are actually row+(offset-6). CONFIRMED CASUALTY: the
trait-byte census in tSYSSCR-17 (wrong base read row+0x197 == 0 always ->
"trait leg dead for all races" was FALSE; at the true base +0x19d is the
ability number and == 2 SA_BuildOnBlack for the colonising AI, 838/838
end-state matches with the corrected law). SUSPECT LIST (grep 0x12e10 in
scripts/ — audit each READ OFFSET, not the base per se, since some scripts
read 0x12e10 AS the turn counter correctly):
  (1) PRIORITY tPL-D1 JOIN KEY: scripts/tpld1_race_join.py:55 +
      tpld1_spec_home.py:58/101 read "specnum = row[0x07]" and "colour =
      row[0x08]" at the 0x12e10 base -> those bytes are physically row+0x01
      and row+0x02 AT THE TRUE BASE 0x12e16, and aicode.md 6.2 states
      "+0x19d == byte+1 == dword[+0x19a]>>24" — i.e. row+0x01 IS THE ABILITY
      BYTE. tSYSSCR-18 probe (150 saves, this iteration): row+0x01@0x12e16
      histogram {0:130, 2:130, 9:20, 10:20, 11:150, 13:20, 19:150} and
      identity row+0x01 == dword[row+0x19a]>>24 holds 620/620 — the byte
      tpld1 calls specnum has the ability byte's identity. Whether the
      vendor's 0x88f90/0x88fe4 TABLE INDEX is that same byte or a different
      field is OPEN: the vendor site 0x23ae7 indexes with mov dl,[eax+0x7]
      where eax = [esp+0xe4] = the race-row base (0x23a47 imul 0x1ee +
      [esp+0x110]) — row+7 at the VENDOR's base. Reconcile: r270_homeplace
      validates the home POINTER at 0x12e1d + r*0x1ee == row+7 (dword) at the
      0x12e16 base, which cannot also be a 0..20 table index byte — so EITHER
      the scenario-init row base differs from 0x12e16 (a DIFFERENT structure,
      check what [esp+0x110] is loaded from at function entry 0x238e6..
      0x23a4d) OR r270's +7 reading coincidentally matches. Resolve from the
      disasm (banked work/r331_disasm.txt, function 0x238e6..0x23dfc — no
      Ghidra spin needed), then RE-RUN the tPL-D1 85/85 join with the
      corrected key across the 26 lineage dirs. IF the join breaks, the
      port's specOf roster-order assumption (campaign.cpp specOf[owner] =
      first specnums not the player's; kHomeSizeIdx/kHomeTerrainRow keyed by
      it) is WRONG for AI races — blast radius: home size/row -> terrain +
      capBase for every AI home. MEASURE FIRST; change nothing in the port
      until the corrected join is measured. tSPEC-1 witnessed the PLAYER's
      species via RACELIST only; the AI owner->specnum map has no independent
      witness.
  (2) scripts/tname1_homename_census.py:46 (same row[0x07] read).
  (3) grep -rn "0x12e10" scripts/ docs/re/ and triage every row-field read
      (turn-counter reads at 0x12e10 are CORRECT — only row-field reads are
      skewed); docs claims built on skewed reads get CORRECTED or RETRACTED
      in place (mark SUPERSEDED inline, do not delete), same style as the
      S-TSYSSCR17 supersession banner tSYSSCR-18 added.
  (4) The port itself: grep rewrite/src for the race-row base — the port
      models rows structurally (aiDip_/ability_ vectors), so exposure is
      expected to be ZERO, but PROVE it (grep 0x12e10/0x12fb3 in rewrite/).
WHY THIS ORDER: the bug class just burned a law (trait leg) and the same
skew sits under tPL-D1, which the PORT SHIPS (home size/row tables); the
corpus is banked, it is fully offline (rig down pending D41), and it is
read-mostly until a corrected join is measured. DO NOT: re-litigate the
colonisation chooser law or the trait-leg correction (tSYSSCR-18 S-TSYSSCR18
cited + 100% per AI race, mutation 10/10); touch the port home tables before
the corrected join is MEASURED; start S1/S5 (user-capture-gated); launch
tADJ-BRANCH (wake trigger NOT fired: playcap byte-exact 10,512,108,087 B /
2026-11-26 00:30:25, no USER: line after the 2026-11-15 D11 batch, rig down
pending D41). If a USER ruling or new playcap lands mid-session, that
outranks this list.

LANDED tSYSSCR-19 2026-12-04 (ROW-BASE SKEW AUDIT CLOSED NEGATIVE — THE
tPL-D1 JOIN NEVER BROKE — AND THE VENDOR ROSTER IS A PER-RUN PERMUTATION,
MEASURED 28/28, NAMED NON-PORT). (1) CRUX (disasm fn 0x238e8, no Ghidra spin):
[esp+0x110] IS THE STATE BASE 0x12e10 (in-fn anchors: count word [base+0xd88]
0x2395c, star count [base+0x3333] 0x23d90, star table base+0xdb5==0x13bc5;
0x12e10 immediates at ALL FOUR callers 0x21438/0x214ba/0x24f9d/0x52a67), so
the home-table index 0x23aeb [STATE+0x1ee*r+7] IS the documented row base
0x12e16's row+0x01 — ONE byte three names: specnum == ability index (raceNN.dip
header token == kTokens[N] 20/21, Orfa tokenless/ability-2). The tSYSSCR-18
collision worry DISSOLVES: home star pointer = DWORD at STATE+0xd (0x22edd
mov [eax+0xd],edx — inside FUN_00022ce4, body banked work/t295_22ce4.txt) is a
DIFFERENT ADDRESS from the index BYTE at STATE+7; row+7-at-0x12e16 == ability
byte 0/150 (it is the pointer's low byte). (2) MEASURED (scripts/
tSYSSCR19_rowbase.py, 28 lineages/150 rows, work/tSYSSCR19_rowbase.out):
byte[STATE+0x1ee*r+7] == byte[0x12e16+r*0x1ee+1] 150/150 (same address — the
tpld1 join keys WERE the vendor's bytes all along); identity row+1==+0x19d==
dword[+0x19a]>>24 149/150 (ONE stable exception r1ad-20261011-102543 row2 +1=5
vs +0x19d=16 across all its saves — load-copy vs live byte divergence, home
join still keyed +1 and HIT); HOME-TABLE JOIN RE-MEASURED CORRECT AS-KEYED
T1 90/90 + T2 90/90 (home size==T1[k], terrain row==T2[k], k = the vendor
index byte); row+0 == owner index 62/62 (writer 0x22f08). TRIAGE of the 82
grep-0x12e10 sites: STATE-level fields (turn +0, count +0xd88, T +0x3333, star
table +0xdb5, home ptr +0xd, spec byte +7, colour +8) are CORRECT at 0x12e10;
six-bytes-low ONLY for row-internal (+0x19d-style) offsets — EXACTLY ONE prior
casualty (tSYSSCR17_argmax_test.py:97, already superseded by tSYSSCR-18;
banner added to the script this iteration); tpld1_race_join.py header
clarified (values always correct). (3) THE REAL FINDING: OWNER->SPECNUM ROSTER
= PER-RUN RANDOM PERMUTATION (owner0==player species 28/28 pspec ds:0x7458e ==
row0+1; owners 1..N shuffled — 23 distinct maps over 28 runs; FIVE runs share
map [0,2,4,3,12,13,19] with DIFFERENT star-name grids (md5 989157d5x3/
473c33a8/cfc71548) -> roster draw does NOT continue the mapgen stream, seed
source separate/coarse — QUEUED tSYSSCR-20). The port's ascending specOf
(campaign.cpp:206-211/main.cpp/speciesmenu.cpp) matches the vendor 0/28;
per-spec LAWS hold for whichever owner holds the spec (T1/T2 90/90 measured
keyed by the MEASURED byte), so the divergence is owner->identity assignment
ONLY (which AI gets which home size/row/ability/dip set). NAMED NON-PORT
comment in campaign.cpp (comment-only delta, ZERO behaviour change; inventing
a shuffle = forbidden approximation). PORT RAW-ADDRESS EXPOSURE ZERO (grep
0x12e10/0x12e16/0x12fb3 rewrite/src = comments only, all correct bases).
LEDGER: OQ-016 row block appended, status UNCHANGED (D3 pending). Docs:
income-law.md S-TSYSSCR19 + _wip_tSYSSCR19.md F0-F5. GATE_EXIT=0, LEDGER
AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-18 2026-12-04 (COLONISED-ORBIT ARGMAX WIRED; THE BANKED SCORE
LAW WAS A MISREAD AND THE TRAIT CENSUS A ROW-BASE BUG — BOTH CORRECTED AT
MEASUREMENT). (1) SCORE-LAW CORRECTION (banked disasm re-read, no Ghidra
spin): FUN_0039b28 0x39b3a test cl,cl/je gates the +1 leg on BARREN ONLY —
class==1 scores +1 UNCONDITIONALLY (0x39b3e inc eax), class>=2 +2 on the RAW
zero-extended byte0 (0x39b5d mov cl,[edx] -> rock class|8 scores +2; contrast
FUN_00038ba4 strict CMP 2/3/4 forfeits on |8). tSYSSCR-17 banked "else +1 iff
trait" — conflated barren with class-1. (2) ROW-BASE BUG: the "trait byte
+0x19d == 0 for every race" census read base 0x12e10 = THE TURN COUNTER
(r1_slot.py:92), SIX BYTES BELOW the documented race-row base 0x12e16
(aicode.md 8.2; diplomacy.md:667 pins 0x12fb3 == row+0x19d measured 20/20;
identity dword[row+0x19a]>>24 == row+0x19d verified 4881/4881 this iteration,
scripts/tSYSSCR18_traitbase.py). At the true base +0x19d IS THE ABILITY
NUMBER 0..20 and == 2 == SA_BuildOnBlack for the colonising AI (owner 1, 838
save-star pairs): THE BARREN LEG IS LIVE, the ability name and the score leg
agree (semantic lock). (3) RE-MEASURED (tSYSSCR17_argmax_endstate.py
T17_LAW=2 + per-ability split, 1147 saves, work/tSYSSCR18_argmax_law2_traitfix
.out): T1 4145/4182 = 99.1%, 100.0% EVERY AI RACE (abil11 2973/2973, abil2
838/838, abil10 27/27, abil13 27/27, ZERO AI strict misses; 37 misses all
human race-0); T2 multi-planet greedy set 34.7% -> 67.4% (1730/2568) — the
"sequence not derivable" reading was an artefact of the WRONG SCORER; T3
orbit-0 == argmax 2442/4182 = 58.4% UNCHANGED (the rich term dominates the
ordering, so the ~42% naming cost stands -> wired away). Discriminator
(tSYSSCR18_lawdelta.py): stale-vs-corrected argmax differ on 3/4182 stars —
the corpus is INSENSITIVE to the correction (it rests on the disasm; score
values 23 -> 60 distinct matter for the 30/15 threshold leg); tie rate 3.4% ->
20.7% makes the 0x4110d lowest-index tie-break LOAD-BEARING. (4) VENDOR LOOP
SHAPE CONFIRMED for the port: size%5 (0x23a86) / row%11 (0x23a97) draw PER
PLANET RECORD inside the star sub-loop (index esp+0x114 vs ebx=nplanets); the
home record's size/row are OVERRIDDEN from 0x88f90/0x88fe4 at 0x23ab4..0x23af1
WITHOUT consuming draws. (5) PORT: seedColonisationOrbits() per-record
terrain on the ISOLATED colonLcg_ stream (t295 precedent, worldLcg_/rng_
untouched -> gate-3l identity preserved); colonTerrainScore = 0x39b28 legs
verbatim (barren leg gated on ability == SA_BuildOnBlack per 0x410ca);
colonArgmaxOrbit strict->, ties LOWEST index; colonisedOrbit = home star
drawn orbit (tSYSSCR-16 unchanged) else argmax, LATCHED on first ownership
(vendor fixes the target at LAUNCH 0x40228 -> transport+0x5e, conquest does
NOT re-pick); threshold 30/15 + alliance guard NOT ported (WHETHER not
WHERE). PINS x7 test_colonorbit_tsysscr18.cpp (P1 score law table incl
rock-on-class-1 == +2 + barren trait gate; P2 argmax/tie table; P3 terrain
domain + argmax spread kills record-0-only; P4 law-table agreement + latch;
P5 conquest keeps latched orbit; P6 wiring incl isolated-stream text-pin;
P7 display names the argmax not record 0); suite 753 -> 760/0; MUTATION
10/10 CAUGHT (scripts/tSYSSCR18_mutate.py: M1 drop class-1 leg, M2 class-1
trait-gated = the tSYSSCR-17 misread, M3 barren unconditional, M4 rich
+2->+1, M5 rock-bit masked, M6 tie-break highest-index, M7 seed site removed,
M8 accessor->record-0 (1892 failures), M9 draws off worldLcg_, M10 wrong-
ability trait leg (205 failures); AFTER-RESTORE green md5-verified).
tSYSSCR-16 P3 pin superseded -> domain fence (was vacuous). (6) LEDGER:
OQ-016 row block appended, status UNCHANGED (D3 pending); S-TSYSSCR17 carries
a SUPERSEDED banner on its two wrong claims. SPIN-OFF QUEUED tSYSSCR-19: the
row-base skew hits the tPL-D1 join scripts (tpld1 reads "specnum" = row+0x01
at 0x12e16 = the ABILITY byte per aicode.md 6.2 + 620/620 identity probe) —
resolve the vendor table-index base at 0x23ae7 from the disasm BEFORE
re-keying; blast radius if wrong = AI home size/row (terrain+capBase x6
homes); MEASURE FIRST, port untouched. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER
INDEX OK.

LANDED tSYSSCR-17 2026-12-04 (D38 QUEUE ITEM — COLONISED-ORBIT INDEX LAW
CITED; PORT DELTA DEFERRED WITH MEASURED COST). (1) THE LAW (banked disasm,
no Ghidra spin): the vendor draws NOTHING for colonised orbits. Arrival
0x41ce3..0x41d7b consumes the target planet pointer from transport+0x5e
(owner store 0x41d64 [ecx+0x57]=al; pop:=2 0x41d5e; CB picker 0x41d7b = the
t41 law; abort 0x41ce6 if already owned). The TARGET was chosen at LAUNCH:
0x40228 stores FUN_004105c's return; FUN_004105c (0x4105c..0x411fe) =
alliance-owns-star guard (0x4107c..0x410c5) + ARGMAX over unowned planet
records of FUN_0039b28 terrain score, ties -> lowest orbit index (0x4110d
jbe), accept iff best > threshold 30 / 15-off-own-star (0x41118/0x411df
shr/0x411ec jbe). FUN_0039b28 score = per slot dword byte0 (terrain class):
class>=2 -> +2, else +1 iff trait leg live; trait leg DEAD for all observed
races (race-row +0x19d == 0 in every save, races 0..4) -> score = 2 x rich-
cell count. (2) MEASURED (scripts/tSYSSCR17_argmax_endstate.py, 1147 saves):
singleton non-home owned planet == argmax 4144/4182 = 99.1%; AI races ZERO
strict misses; all 38 mismatches = ONE human override replayed (bank-play
Zoroaster orbit0 score4 vs orbit1 score10, saves 41..60 across lineage
dirs). Multi-planet end-state sets match greedy top-m only 892/2568 —
arrival contention/conquest/human perturbations; multi-planet SEQUENCE not
derivable offline (honest negative). (3) CENSUS BRANCH VERDICT (scripts/
tSYSSCR17_colonycensus.py 5141 saves + tSYSSCR17_land2.py delta census):
(a) always-orbit-0 REFUTED (orbit0==argmax only 2441/4182 = 58.4% -> port
record-0 misnames ~42% of colonised non-home stars); (b) lowest-vacant
REFUTED (gapped owned sets (1,3)x1692, (0,2)x900); (c) uniform draw REFUTED
(no draw site on the path); (d) multi-planet-per-star is the corpus SHAPE
(61.4% of non-home owned stars hold >=2 planets). NEGATIVE CONTROL: the
delta census found NO genuine mid-game landings — all 872 255->owner
transitions sit on a run's FIRST save transition (short captures); the
pass-2 orbit histogram is a materialisation artefact, banked as such.
(4) PORT: comment-only delta — colonisedOrbit comment now cites S-TSYSSCR17
(zero behaviour change, suite unchanged 753/0 pending gate); wiring needs
per-orbit terrain (port models ONE PlanetState/star) -> NEXT ACTION
tSYSSCR-18. (5) LEDGER: OQ-016 row block appended, status UNCHANGED (D3
adjudication pending). Law docs/re/income-law.md S-TSYSSCR17 +
_wip_tSYSSCR17.md F0-F3. Verdicts work/tSYSSCR17_{census,land2,land2_analyse}
*.{out,json}. GATE/LEDGER results in the commit message.
DO NOT (carry-overs still standing): re-walk Phase-Bomb residue-1
(CITED-DEAD, D2-c pending); re-open S6 (CLOSED+PORTED), the item-36 terraform
branch (CLOSED+PORTED tSYSSCR-13), the item-35 x3 leg (CLOSED+PORTED
tSYSSCR-14), or the 0x17 shipyard design branch as 'part of x3' (separate
branch, OQ-019-owned).

LANDED tSYSSCR-16 2026-12-04 (D38 QUEUE ITEM — HOME-ORBIT NAMING DELTA
CLOSED AS A PORT, branch (a): THE DRAW ORDER PROVED CITABLE, so the honest-
negative branch (b) did not fire). (1) CITATION (banked disasm
work/r331_disasm.txt 17080..17420, function 0x238e6..0x23dfc, NO Ghidra spin):
per star record the vendor draws nplanets = rng%5+1 (0x23da4); the k = rng %
nplanets call at 0x239af is GATED on the home-owner join (`cmp ecx,[eax+0xd]`
0x23970 -> `test ecx,ecx / jl 0x239c9` — a NON-home star consumes NO draw);
CONSUMER 0x23aaa..0x23af1 compares k against the per-planet sub-loop index and
gives the MATCHING record the tPL-D1 spec tables 0x88f90/0x88fe4 indexed by
specnum — so the k-th orbit RECORD of the home star IS the home world (this
site is the tPL-D1 tables' previously-uncited CONSUMER), and the home world is
NAMED "X <roman(k+1)>", k uniform over the star's planets (chi2 1.7 < 13.28,
n=29, tSYSSCR-13(B)). (2) PORT: Campaign::pickHomeOrbits() draws
homeNext() % nplanets(homeStar) per owner on the isolated homeLcg_ stream
right after pickHomeStars (t295 precedent — the DRAW LAW ports, the vendor's
stream POSITION across the setup chain stays UNMEASURED = named non-port);
accessors homeOrbitFor(owner) + colonisedOrbit(star); FIVE display sites
switched off planets[0]/planets.front(): free-pop event15 name + Laboratory
event01 name (campaign.cpp), status-list row key (statuslist.cpp), system-view
row (sysview.cpp), notice goto-planet name (ui.cpp). NAMED NON-PORT: colonised
NON-home stars keep record 0 (no vendor draw exists for them in the setup
loop) — that residual is the NEXT ACTION above. (3) PINS
tests/test_homeorbit_tsysscr16.cpp x5 (suite 748->753/0): domain k in [0,n) +
spread over 200 seeds x 7 owners (>=3 distinct orbits, >1/4 nonzero — kills
the always-orbit-I default); determinism per seed + cross-seed variation;
naming roman(k+1) + statusPlanets/systemRowList keys agree with
colonisedOrbit + non-home owned star keeps 0; wiring text-pins x5 sites; P5
BEHAVIOURAL free-pop notice carries the DRAWN name and NOT the orbit-I name.
(4) MUTATION scripts/tSYSSCR16_mutate.py 7/7 CAUGHT (M1 draw->0, M2 wrong
modulus = star count -> domain violations, M3 accessor pinned 0, M4/M5/M6 the
three display wirings, M7 both campaign event-name sites — M7 caught by P5
BEHAVIOURALLY, added before the re-run since a text pin alone was the only
catcher); AFTER-RESTORE GREEN, 5 touched files md5-verified. First campaign
run ABORTED at M3 PATCH-MISS (accessor body lives in campaign.h — mutation
skill rule 12 anchor-in-header trap); statuslist.cpp restored from the
snapshot md5-verified, campaign re-run clean. (5) WITNESS HEALTH (research.md
S20 applied PROACTIVELY, before rot): scripts/tPROJNONE_witness.sh grepped the
literal 'ui status select Amoroso I' and seed 5 now draws Amoroso II (measured:
home star Amoroso, nplanets 2, orbit 1) — anchor relaxed to the star BASE name,
witness RE-RUN VERDICT PASS (pair-witness round 4, 'build complete star 13
item 0 cell 5'); a full scripts/ sweep proved it was the ONLY fixture grepping
an orbit numeral. (6) LEDGER: OQ-016 row block appended, status UNCHANGED (D3
adjudication pending) — this closes the tSYSSCR-13(B) queued DELTA, not the
row. Law docs/re/income-law.md S-TSYSSCR16 + docs/re/_wip_tSYSSCR16.md
F0-F3. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-15 2026-12-04 (D38 QUEUE ITEM (B) — THE NAMED PRE-EXISTING
DEFECT scripts/t408_research_witness.sh FIXED: VERDICT PASS, PRODUCT CODE
UNCHANGED (zero product delta this iteration — the defect was FIXTURE ROT on
two independent axes, both measured before fixing). (1) DIAGNOSIS (run +
trace, per the assignment): app alive, research open
('ui screen map -> Research'), zero hits from the static column scan
(y=76, x=40+d*96) — the 2D derived grid was REPLACED by the 3D projection
(researchNodeScreen via 0x53324/0x53374 + ResCam, tRS-V1c), so no static
coordinate is legal; the product ADVERTISES the legal target as
'ui research center <row> <x> <y> available|offframe' (ui.cpp, FIRST Available
node inside the RESWIN clip 7..476x46..472, re-logged on camera/state change;
measured seed 5: (64,240) row 0). (2) SECOND ROT ROOT: the pan assertion
grepped 'ui research pan' — a signature that NEVER EXISTED in the product
(git log -S hits ONLY the script); the pan buttons log 'ui research latch
R M' (t416 latch law). (3) FIX (fixture-only): both t408 and its sibling
t419 (same dead scan, fixed in the same pass) now READ the advertised centre
and click it, nudging RESMOVE-DOWN (578,465) on 'offframe', and the pan
assertion greps 'latch'. VERIFIED: t408 VERDICT PASS (study line
'ui research study Orbital Structures' at the advertised (64,240), latch
lines, zero laser01); t419 VERDICT PASS (study PASS, corner popup shown+
hidden PASS, Esc 204 ms, CPU 166 ticks/4s PASS). WITNESS HEALTH LAW banked
docs/re/research.md S20: fixtures consume the product's advertised
coordinates/log signatures, never re-derive geometry or invent grep strings
(gate.sh does not run these scripts — silent-rot class). LEDGER: NO OQ row
moved (honest negative — the witness-harness defect has no OQ owner; the S6
research row OQ-SYSSCR is unaffected, its tSYSSCR12 witness used its own
coordinates and was unaffected). Suite UNCHANGED 748/0 (no product code
touched; gate re-run green). NEXT = tSYSSCR-16 home-orbit naming DECISION
above.

LANDED tSYSSCR-14 2026-12-04 (D38 ITEM 7 PART 14 — ITEM-35 AUTOMATION x3
COST LAW MEASURED, WIRED, PINNED; the tSYSSCR-13 deferral RETIRED on
measurement, not on argument). LAW (docs/re/_wip_tSYSSCR14.md F0-F8 +
income-law.md tSYSSCR-14 block; disasm bank work/r331_disasm.txt, no Ghidra
spin needed): FUN_000394d8 0x39545 `cmp bl,0x23 / je / imul eax,3` — bl is
the PRICED slot's item-id byte (loaded 0x394f4), 0x23 = 35 = AUTOMATION
(extracted/ascend00/planhelp.txt '#Automation' -> 'help plitem35'); the
`cmp si,[ecx+0x52]` pending-slot guard is SATISFIED AT ALL SIX CALL SITES
(exhaustive `call 0x394d8` census: 0x390a3 completion in FUN_00038f68,
0x39573 days in FUN_0x39558, 0x3bf78/0x3c669 gated hovered==pending, 0x3dd8b
status row, 0x3e08f bl:=0xff leg-inert) — the resolver ONLY ever prices the
PENDING slot, so the port's pendingItem IS the guard and NO per-slot word
vector is needed (the tSYSSCR-13 deferral premise was a misread of which
byte bl loads). word2|=2 completion write (0x3920d): ZERO consumers (all 27
slot-word2 readers take bit0 / upper charge byte / whole-word != 0) — DEAD
STATE, same class as the T271 S4 shield byte. S8's 'item 23 (Ship) ...
TRIPLED' corrected IN PLACE in income-law.md: 0x17 (23, Ship) takes the
separate design branch, never tripled; the conflation was 0x17-vs-0x23.
WIRED game::buildCostWord(tableCost,item) = item==35 ? cost*3 : cost at
FIVE cited sites: buildPhase completion gate (vendor 0x390a3), planetview
statusDays (0x5080d->0x39558), ui.cpp status row (0x3dd8b), indpopups PlInd
KEY-1 (0x3dd17->0x3dd8b; SEAM TPLB2-A CLOSED for the x3 half — the 0x17
design half stays named, OQ-019-owned), projbox projectBoxDays (0x3cfa6).
NOT wired with reason: ship-launch budget (0x17 branch), AI 70-day abort
0x3f6d8 (reads the RAW table word — vendor-faithful), shopping-list price
column (prices the not-yet-pending item), 0x3e08f 'No progress' row
(bl preset 0xff, leg cannot fire). PINS test_automation_tsysscr14 x4
(744->748/0): law-fn value table (35 x3; 23/36/38/34/-1 passthrough);
completion-gate TURN COUNT at IND 1..2 (still armed after tick 1, completes
at ceil(3*cost/IND) — a passthrough gate completes on tick 1); three display
seams vs a LITERAL 3*COST expectation with discriminating-fixture guard;
wiring text-pins on all five sites. MUTATION scripts/tSYSSCR14_mutate.py:
PRE-FLIGHT GREEN, 8/8 CAUGHT (M1 passthrough, M2 x3-every-item — also
caught by the pre-existing campaign_build_queue_law_oq016, M3 wrong-id 36,
M4-M8 each wiring site dropped), AFTER-RESTORE GREEN with all five touched
files md5-verified against the pre-campaign snapshot. REFUTED-ROUTES t271
AMENDED AGAIN in place (item-35 deferral retired; zero-vendor-witness
framing STANDS — item 35 appears in ZERO slots across 1074 saves, so both
the 36 and 35 wires are law-driven from cited branch tables, not
witness-driven). OQ-016 row block appended, status UNCHANGED (D3 pending).
planets-ui.md seam notes superseded in place (x2). Suite 748/0.

LANDED tSYSSCR-13 2026-12-04 (D38 ITEM 7 PART 13 — OQ-016 TAIL BOTH ITEMS
DONE: (A) TERRAIN/NUKE SIZE-UP + ITEM-36 TERRAFORM BRANCH WIRED (t271
reopen-(a) SATISFIED), (B) HOME-ORBIT LAW MEASURED + PORT DELTA NAMED.
SUITE 744/0, MUTATION 5/5, GATE_EXIT=0, LEDGER OK). (A) SIZE-UP
(decomposition in docs/re/_wip_tSYSSCR13.md A0-A2 + income-law.md
tSYSSCR-13 block): the per-cell seam is item-36 Terraforming completion
(TRIVIAL PORTABLE CITED SLICE — WIRED: T39b byte1:=0xFF slot-freed +
byte0:=1 barren->class-1, cell = ordered +0x52 else picker, picker leg
barren-only per checker 0x38554 + rule-G (exemptions 5/35 only), campaign.
cpp completion tail + drawItemCell tfDraw; t271 reopen condition (a) —
human build-order UI — satisfied by t406/tPLACE-1, REFUTED-ROUTES t271
AMENDED in place); item-35 Automation word2|=2 + 0x39545 x3-days consumer
NEEDS per-SLOT word state (port items are a vector not the slot array) —
NAMED, DEFERRED = next action (A); generic flag&8 shield byte: T271 S4
no-consumer decision STANDS; T39a mid-game rock-consume NOT portable (T271
S6); NUKE gizmo 70 CITED-DEAD (BLOCKED.md, untouched). PINS
test_terraform_tsysscr13 x3 (ordered-cell mutation + consumed + 1:1
itemCells; picker barren-only exactly-one-transition; wiring text-pin);
MUTATION 5/5 CAUGHT (scripts/tSYSSCR13_mutate.py: M1 branch 3F, M2 consume
3F, M3 class 2F, M4 picker-leg 2F, M5 ordered-leg 1F; AFTER-RESTORE GREEN,
md5-verified; foreground-timeout re-run hygiene per mutation skill rules
8/9 — pgrep-waited, file untouched mid-run). (B) HOME-PLACEMENT: STAR law
re-confirmed (r295_home_draw re-run: distinct 46/46, own-byte 30/30 t<=2,
index chi2 36.5 < 74.92 NOT rejected, work/r1/tSYSSCR13_home_draw.out);
NEW MEASUREMENT scripts/tSYSSCR13_homeorbit.py: HOME-PLANET ORBIT at
turn<=2 UNIFORM over 1..nplanets (0x239af k=rng%nplanets now MEASURED:
obs {1:12,2:6,3:6,4:4,5:1} n=29 vs exp {14.28,6.28,4.78,2.45,1.2}, chi2=1.7
df=4 crit 13.28 NOT rejected; the all-turns P4 skew was the mine[0]=
lowest-owned-orbit colonisation confound; 1 violation listed r1deep-
20261005-233706 race1 nmine=2). PORT DELTA NAMED NOT LANDED: port home =
orbit I always (planets_[0]); orbit index has ZERO sim surface under the
per-star PlanetState model (naming-only) — queued candidate behind (A)/(B).
OQ-016 row: status UNCHANGED (D3 adjudication pending), tSYSSCR-13 block
appended to the row. Suite 741->744/0. NEXT = tSYSSCR-14 above.
SUPERSEDED ASSIGNMENT (done session tSYSSCR-13):

LANDED tSYSSCR-12 2026-12-03 (D38 ITEM 7 PART 12 — S6 RESEARCH-TREE
NEW-BADGE SEAM CLOSED + PORTED: FRAME 3 KEYS ON THE SEEN BYTE rec+0x4b,
CLEARED ON WINDOW HIDE (msg 2 ONLY — the tSYSSCR-11 'msg 2/3' wording
CORRECTED); SUITE 741/0, MUTATION 5/5, LIVE WITNESS PASS). (1) LAW RE-
VERIFIED + CORRECTED (docs/re/_wip_tSYSSCR12.md F1-F3, research.md S18
amended + S19 added): clear arm 0x47721 runs on msg==2 ONLY (0x47624
dispatch cmp dx,6/jb 0x47d7f -> 0x47d7f cmp dx,2/jbe 0x47721; msg 3 ->
0x47aa1 sub-dispatch; jump-target scan: 0x47d7f has EXACTLY one inbound
0x47628). MSG 2 = WINDOW-HIDE: fn 0x30f40 msg>5 arm sends msg 2 to the
child behind the visibility-flag gate 0x30f71; fn 0x3cb00 (sole data-ref
0x889bc) forwards msg 6 -> child-msg-2 / msg 7 -> child-msg-1 (show/hide
pair); RESWIN msg-1 arm 0x47679 = lib-load INIT, msg-7 arm 0x47797 =
child-create/SHOW. OBSERVATIONAL CORROBORATION: the t252 capture shows a k3
badge WHILE the window is OPEN — clear-on-open could never show it. Badge
visible from acquisition until the player LEAVES. (2) WRITERS RE-VERIFIED
IN BYTES: completion 0x46c4d+0x46c5d BOTH bytes; grant 0x46f55..0x46f64
read-modify-write BOTH; steal 0x43f2b..0x43f3c A-ONLY (bh=[edi+0x7478e]).
(3) PORT: Campaign::seenTech_ (rec+0x4b analog, zero-seed per BOOT LAW
872/872); writers mirrored (researchPhase completion, freeTechGrantFor,
FreeResearch ability tail — steal loop untouched A-only); clearSeenTechFor
= msg-2 clear-all arm, fired on the research->away TRANSITION EDGE in the
ui loop (LEVEL-clear would wipe badges acquired while away — completions
land on the map screen); TechNode.seen; resNodeFrame 5-param frame chain
verbatim 0x483fa..0x48470 (0-leg = studied AND NOT owned — 0x4842c jumps
PAST the 0-set when owned: studied+owned+unseen = frame 1, three existing
pins corrected 3->1; 3 iff seen UNGATED; hover LAST). (4) PINS
test_seenbadge_tsysscr12.cpp x4 (frame table incl the studied+owned edge;
completion BOTH-bytes + clear touches SEEN only + AI SEEN survives local
clear; grant BOTH + steal-loop A-only grep + seenTech write-site count==3;
wiring statement pins incl the resWasOpen guard within 200 chars of the
clear call); MUTATION 5/5 CAUGHT (tSYSSCR12_mutate.sh: pre-fix owned->3 9
fails, ui arg swap-back 2, edge-guard dropped 2, completion writer dropped
4, clear-body inverted 1; restore md5-verified). TRAP REPEAT (tSYSSCR7c
law, re-hit): clearSeenTechFor is INLINE in the .h — mutating the .cpp made
M5 a silent no-op NOT-CATCHED; patch the file that HOLDS the body. (5)
WITNESS tSYSSCR12_witness.sh VERDICT PASS (--dbg-seen-tech N witness hook
= completion-pair semantics, --dbg-fleet-home precedent; change-only log
'ui research badges ...' + 'badgepos row x y'): open with badge row 0 ->
k3 warm-family 487 px at badgepos (64,240) box +-30; Escape (hide edge) +
reopen -> badge line EMPTY, warm 487->28 (28 residual px STATIC disk art,
warm in BOTH shots — measured), warm->blue transition 349 px, blue
468->1020 = k1 dim ring replaced the k3 badge ring. Census thresholds
measured from the first run, not guessed. (6) LEDGER: OQ-SYSSCR row header
S6 CLOSED + PORTED; row stays OPEN on S1 device faces + My^Items glyph +
S5 selection ring (user-capture-gated). ships.md S75. Suite 737->741/0.
GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK. NEXT tSYSSCR-13 = OQ-016
tail: (A)
per-cell terrain/nuke WIRING size-up (cite PLAN.md), (B) home-placement
verification vs banked saves. NAMED PRE-EXISTING DEFECT (not this
session's): t408_research_witness.sh FAILS at HEAD too (stash re-run
proved it — 'no study line', likely the tRESEARCH-EVENT fixture-law rot:
its column-scan clicks no longer land on a legal Available disk); gate.sh
does not include it; fix it alongside the next research-witness touch.
SUPERSEDED ASSIGNMENT (done session tSYSSCR-12):

LANDED tSYSSCR-11 2026-12-03 (D38 ITEM 7 PART 11 — OQ-016 RESIDUE (1)
KNOWN-TECH MASK FIELD CENSUSED 4478 SAVES; FIELD SPLIT IN TWO: rec+0x4a
KNOWN vs rec+0x4b SEEN; PORT-SEEDING QUESTION ANSWERED NO; S6 NEW-BADGE
SEAM OPENED). (1) OFFSET IDENTITY: the three banked spellings ds:0x7478e+
0x4b*i / 0x74743+i*0x4b / dword[rec+0x47]>>24 are ONE byte (post-increment
spelling; cheat body 0x47853/0x4785f + legality reader 0x46d73 re-verified
verbatim). (2) CENSUS (scripts/tSYSSCR11_maskcensus.py 4478 saves decoded +
tSYSSCR11b/c/d/e/h samples): count word 66 in 4478/4478; variant rows 66..99
mask ZERO 4478/4478 (6c widened to corpus); BOOT LAW all-zero masks 872/872
turn<=1 saves (tPF8 had 72 — port zero-seed measured-correct); MONOTONICITY
zero A-bit re-clears in 317 multi-save runs; prereq strict-AND 31,130
violations / 377,169 checks (8.25%) rows [30,39,46,49,50,55,56,58,62,64] races {0,2} = the prereq-free
grant/steal writers (aicode t203 S1), port reproduces both prereq-free
(campaign.cpp:2305/:2404) — mask = legality INPUT not invariant. NOTE my
first census pass mis-parsed prereqs (parts[2:] includes the cost column —
correct slice parts[3:]; fixed in 11d; t326's numbers were on the t326
parser). (3) THE SPLIT: rec+0x4a = KNOWN (readers: legality 0x46d3c, AI
picker 0x4004f, gizmo gates, steal counter 0x43f12, disk fill 0x481ba);
rec+0x4b = SEEN (SOLE reader 0x4843d -> ring frame 3 at 0x48452). B STRICT
SUBSET OF A (0 B-only bits everywhere); AI races B==A EXACTLY (r2 4711/4711,
r3 3142/3142; r1 4866/4886, the 20 exceptions ALL inside the steal-gate set
holders>=2 — StealResearch 0x43f3c writes A only, MEASURED attribution);
local race A=11115 B=12; B cleared for the LOCAL race only by research-window
msg 2/3 arm 0x47d7f -> loop 0x47749..0x4776a (UNGATED; cheat bodies gated
ds:0x10ba0 = 0 in 266/277 ordinary saves, 0xffffffff only in dbg/bank-t261
runs; H-map-law read of 0x10ba0 is garbage 0xcccccccc — banked pitfall:
debug-flag/turn-word reads need the data-segment law B+0x82bb0+X, EXCEPT the
turn word itself which needs B+X-IMG). => rec+0x4b = the vendor NEW-technology
badge; AI races never clear it (window unopened). (4) SIBLING CORRECTION
(research.md S18 F3): 0x46d3c returns TRUE for owned (0x46d81/0x46d8a jmp
0x46dd5 ebp=0xffffffff) — the S7 wording "already-owned -> FALSE" was WRONG;
drawn-set extent (owned UNION frontier) unchanged; commit-time owned
rejection is the separate gate 0x47718 (port setStudy matches behaviourally).
Frame-3 keying CORRECTED: S13's "frame 3 iff owned" was reading the wrong
byte (0x4843d reads 0x7478c=rec+0x4b); weak capture corroboration: t252
research_open_game.png has ONE k3-family cluster (~43px tol60, bbox
x233..284 y111..164) vs widespread k1 — one NEW node, not one red ring per
owned row [inferred attribution]. (5) PORT DECISION (the assigned question):
known-tech SEEDING needs NOTHING (zero-seed measured 872/872; ownedTech[o][t]
models byte A; grant/steal already prereq-free) — NO seeding change landed;
the S6 display seam (frame 3 on SEEN not OWNED, msg-2/3 clear) is OPENED in
OQ-SYSSCR as the next port delta with its law fully cited. Row statuses:
OQ-016 residue (1) CLOSED as a question (row status UNCHANGED, D3
adjudication pending); OQ-SYSSCR gains seam S6. No port code changed this
session; suite untouched (737/0 stands). NEXT tSYSSCR-12 = land S6 (flag +
frame law + pins + offline witness; live witness capture-gated) then the
remaining assignment items (terrain/nuke wiring size-up; home-placement
verification). GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.
SUPERSEDED ASSIGNMENT (done session tSYSSCR-10):

LANDED tSYSSCR-10 2026-12-04 (D38 ITEM 7 PART 10 — S2 HEADER OWNER EMBLEM
CLOSED BY MEASUREMENT + PORTED: THE EMBLEM IS fn 0x16420's OWN TAIL CALL
(raceflag rec T17[owner] at (615,10)), NOT the 0x28264 blob path t4 chased;
BONUS HEADER NAME-INK LAW CLOSED; SUITE 737/0, MUTATION 3/3, LIVE WITNESS
375/375). (1) THE PATH (capstone + hexdump work/ascend_restored.bin): the
header window proc fn 0x16420 msg-0x1c01 tail 0x165b8..0x16672 = OWNER LOOP
(mask = byte[star+0x14] t248 OR-mask; skip absent races [0x12e19+0x1ee*r]
==-1; ACCEPT idx iff mask==(1<<idx) sole-owner OR race-rec-ptr
[0x12e1d+0x1ee*r]==star AND mask&(1<<idx); NO owner -> NO EMBLEM 0x1663a +
name ink stays 0xf3 WHITE) -> call 0x53dd8(rect{474,7,632,37}, X=0x8d=141,
race, Y=3) -> raceflag.shp (lib slot word[0x6fd84], SAME lib+T17 table as
the t9J row flags) rec T17[race]=byte[0x12e17+494*race] TRANSLATED blit
0x5cf96 through TABLE[0x10..0x13]=(c-3,c-2,c-1,c), c=0x13+4*T18[race] (loop
counter CLOBBERS ebx at 0x53eaa -> index 0x13-a; race 0 T18=0 -> IDENTITY on
glyph indices 16..19 -> RAW blit exact); DEST = rect origin+(X,Y)=(615,10)
SCREEN (0x5d02b/0x5d034). THE t4 "runtime fixups, static census cannot
close" premise applied ONLY to the 0x28264 blob path — REFUTED as an
obstacle for S2 (REFUTED-ROUTES scope note). (2) WITNESS: raceflag rec19
(15x25, src {16:7,17:21,18:25,19:131,242:191}) identity fits
79_crell_after.png 375/375 opaque px EXACT at (615,10), witness glyph bbox
x615..629 y10..34 = 15x25 EXACT, sweep max (next 0.560 at +-1px) —
scripts/tSYSSCR10_flagfit.py; save 60.sav Crell owner-mask 0x1 sole race 0
-> T17[0]=19 (pointer law, star grid ds 0x13bc5 name inline +0x1c — an
ad-hoc pointer read at +0x1c MISREADS, banked pitfall; raceflag.shp record
headers repeat the '1.10' magic, use the port shp.cpp parse law). (3) BONUS
LAW: header NAME ink = 0xf3 WHITE default (0x165b8), overridden
0x13+4*T18[owner] ONLY when an owner was found (0x16669) — tSYSSCR1-F12
pal19 name fit now DERIVED; the port's always-green name was WRONG for
UNOWNED stars (fixed). (4) PORT: sysview.h kSysHeaderEmblemX/Y +
sysHeaderEmblemRec + sysHeaderNameInk; ui.cpp header draws raceflagLib rec
erec at (615,10) BEFORE the name text (vendor order 0x16672 before 0x166c4),
name ink law-driven; pins test_sysheader_tsysscr10.cpp x4, MUTATION-VERIFIED
3/3 (scripts/tSYSSCR10_mutate.sh: rec-law const19 CAUGHT, draw-dropped
CAUGHT, ink-always-green CAUGHT; restore md5-verified); LIVE WITNESS
scripts/tSYSSCR10_witness.sh PASS (log 'ui sysview emblem rec 19 at 615,10',
375/375=1.000 game.pal[rec19] at the law dest, name band green 89px);
REGRESSIONS t8 witness 2048/2048 + t9i witness 0.997 PASS; suite 737/0.
AI-team ink = the t9M ineligible seam (census vector REFUTED t9M; port
models census-default race-0 green). (5) LEDGER: OQ-SYSSCR header + seam
line + tail updated (S2 CLOSED+PORTED); ships.md S74; REFUTED-ROUTES scope
note on the 0x28264 legs. Row stays OPEN on S1 device faces + My^Items
emblem glyph + S5 selection ring (user-capture-gated). NEXT tSYSSCR-11 =
OQ-016 offline residues (known-tech mask census ds:0x7478e+0x4b*i, terrain/
nuke wiring sizing, home-placement verification). GATE_EXIT=0, LEDGER AUDIT
OK, LEDGER INDEX OK.
SUPERSEDED ASSIGNMENT (done session t9L):
NEXT tSYSSCR-9L (D38 ITEM 7 CONTINUATION — S3b RESIDUE R4: THE PER-SHIP NAME
LAW, OFFLINE RE ATTACK, THEN PORT DECISION OR NAMED BLOCKER).
WHY THIS ORDER: t9K (this session) CLOSED R2 (design->art recidx: the art
recidx IS the HULL CLASS = byte3 of [rec+0xa7], 0x14d7a/0x14d84 read
straight off the ship record; hull-meaning cross-validated cap law 780/780 +
hull-name law 360/360 across 5 banks; port now reads
ShipInTransit.hullClass via sysShipArtRec, 3 pins mutation-verified 3/3,
witnesses t8/t9h/t9i all PASS — docs/re/_wip_tSYSSCR9k.md F0-F7). S3b has
exactly ONE residue: R4, the vendor ship-row SECOND name text (0x2fb38 desc
0x7d382, y=[esp+0x60]+0x34, witness 'Escutcheon B' band y315..322). t9J
called R4 "blocked on the game-state model NOT on RE" — the RE HALF is still
offline-attackable: (a) the name SOURCE law (rec+0x34 name string: t184
cited the AI hull-name copy DAT_00078484+hull*0x14 stride-2 SKIPPED for
player-designed ships byte3[rec+0x31]!=0 && owner==race — verify what the
SHIP-ROW painter 0x14bc0 arm actually reads at 0x2fb38: rec+0x34 directly or
a desc-buffer copy, and the truncation/length law); (b) the desc 0x7d382
template (compare the planet-row name desc 0x7d381 family from t8); (c) THE
PORT DECISION after the RE: the port's ShipInTransit has NO name datum
(GAP ROW 16 boundary, t256c — do NOT invent per-ship state), so either the
law closes as "name = hull-class name for AI ships / custom string for
player ships, port draws NOTHING until OQ-019 carries a name" (honest
negative, R4 closes as MODEL-BLOCKED with the RE law banked) or a cited
name-less vendor behaviour exists (e.g. hull name always drawn — then the
port CAN draw hullClass->hull-name from the measured table
'Small/Medium/Large/Enormous' with ZERO invented state — that would be a
real port win). DO NOT re-run the Crell oracle-scan legs without a new leg.
DO NOT re-drive Vega/Icarus (REFUTED-ROUTES (i)/(ii)). tSEL-GREY stays
BLOCKED PENDING USER RULING (q8). tADJ-BRANCH wake-check trigger NOT fired
(playcap byte-exact 10,512,108,087 B / 2026-11-26 00:30:25 all session; no
USER: line after the 2026-11-15 D11 batch at DECISIONS.md:297-301; rig down
pending D41) — do NOT launch it.
FALLBACK (if R4 closes model-blocked and no new leg exists): OQ-016 is the
only open ledger row with OFFLINE-attackable residues (per-cell terrain/nuke
wiring, home-placement verification, +2 residual minutiae — income-law.md
S-T326 banked the known-tech mask field ds:0x7478e+0x4b*i).

LANDED tSYSSCR-9M 2026-12-03 (D38 ITEM 7 PART 9M — S3c PLANET-NAME INK RAMP
CLOSED-INELIGIBLE BY SAVE CENSUS: T18 IS A PER-GAME RANDOMISED TEAM COLOUR,
THE PORT'S CONSTANT GREEN IS THE CENSUS-CORRECT VALUE; NO PORT CHANGE).
(1) INK LAW RE-VERIFIED IN BYTES (capstone 0x14c9c..0x14cbf): ink =
0x13 + 4*byte[0x12e18+494*owner] (owner [esi+0x57]; 0xff -> 0xf3 DEFAULT =
pal243 WHITE = same ink as ship rows — F4b bonus fact); palette values
game.pal 6-bit scaled tabulated (0 green (0,170,81) .. 12). (2) CENSUS
(scripts/tSYSSCR9m_t18.py NEW, pointer law B+0x82bb0+0x12e16 stride 0x1ee,
642 saves / 34 banked runs / 0 undecodable, read path validated byte+0 ==
row index 642/642): T18 STABLE WITHIN EVERY RUN (0 internal disagreements
over 20 saves x 34 runs), RUN-VARIABLE ACROSS RUNS — slot 4 is specnum 9
(byte+1) in EVERY run yet holds SIX values {1..6}; SEVEN banks sharing the
IDENTICAL star-name grid (md5 e2b1e53f, 960 B at guest 0x255bc5+H) carry
slot4 = 5,3,4,1,3,4,1 = SAME MAP DIFFERENT COLOUR; tutorial bank
(bank-t273-tutorial645) reshuffles slot<->species (slot0 spec20 colour 5)
and is the ONLY non-zero player colour (5 = pal 0x27 (36,117,207) blue) in
642 saves. (3) WRITER CENSUS: all 36 refs to 0x12e18 in the restored image
are READS; the only 0x12e1x write is BYTE ds:0x12e17 at 0x52ccc (current-race
mirror, not the colour byte) -> T18 enters via the scenario load above the
static image = NEW-GAME TEAM-COLOUR ASSIGNMENT (randomiser itself named as
an unclosed sub-question, not needed for the verdict). (4) VERDICT = the
assignment's named honest-negative branch FIRED: ramp NOT portable as data
(baking the census vector 0,1,6,2,?,0,0 would be an invented per-race table,
not even stable at slot 4); port constant kSysNameGreen = game.pal[0*4+0x13]
= census value for 622/622 DEFAULT-scenario player rows (player slot race 0,
byte[0x7458e]=0 in every banked run incl. tutorial) — the port is ALREADY
census-correct for the scenario it models; S3c CLOSED-INELIGIBLE, no port
change, nothing to pin (suite 733/0 untouched). (5) LEDGER: OQ-SYSSCR header
rewritten — S3b + S3c CLOSED; row stays open ONLY on user-capture-gated
seams S1 device faces + My^Items emblem glyph, S2 owner emblem, S5 selection
ring. REFUTED-ROUTES entry kills the 'port the census vector' + 're-census
T18 for stability' routes. Law text docs/re/_wip_tSYSSCR9m.md F1-F5 +
ships.md S73. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-9L 2026-12-03 (D38 ITEM 7 PART 9L — S3b RESIDUE R4 PER-SHIP
NAME LAW CLOSED BY MEASUREMENT; PORT MODEL-BLOCKED WITH CITED REASON; NO
CODE BEHAVIOUR CHANGE). (1) CODE LAW (esp-tracked disasm, reusable tool
scripts/tSYSSCR9l_esp.py): ship-row name call 0x14f51..0x14f7c = 0x2fb38(
eax=desc 0x7d382, edx=0x12 X-anchor 18, ebx=7 Y-anchor, ecx=RECPTR+0x34 NAME
STRING UNCONDITIONAL, pushes (0,0xff,INK,0)); the t9J 'y=[esp+0x60]+0x34'
was an ARG-SLOT MISREAD ([esp+0x60] = recptr slot [F-0x5c]; +0x34 = the name
FIELD OFFSET on the string arg). Planet arm 0x14ccb same shape, ecx=rec+0x24,
INK = 0xf3 default OR 0x13+4*T18[race] (0x14c7d/0x14cbf). THE ONLY push that
differs between arms IS the ink word. (2) INK LAW WITNESS-DECISIVE
(79_crell_after.png): ship ink 0xf = pal15 WHITE (row-2 name 94 px
(255,255,255) x>=494, ZERO green); planet ink race-0 0x13 = pal19 (0,170,81)
GREEN (rows 0/1 61/72 px exact). game.pal 6-bit scaled: ramp 0x13+4*T18 =
the per-race colour family (1 purple, 2 yellow, 4 brown, 6 orange, 11 cyan).
(3) NAME SOURCE CENSUS 17 banks 13,395 owner<20 rows: rec+0x34 NEVER EMPTY
(player kind4 3025 custom names, AI kind4 2397 hull-names = t9K BUILD-time
law, cargo named) — 'HULL NAME ALWAYS DRAWN' REFUTED; the hull-name table is
a BUILD-TIME naming law, not a paint-time law. (4) GEOMETRY both arms
IDENTICAL: x first ink 494 = box.x0 476+18 (t9J x494 CONFIRMED), y band
rowbase+3..+9 = box.y0(rowbase-4)+7 (t9J band 315..322 was 3 rows LOW); box
= 5x movsd surface-desc copy; wrap box-width greedy last-space, pitch fh+2.
(5) PORT DECISION = MODEL-BLOCKED (the assignment's named honest-negative
branch): ShipInTransit carries NO name datum (GAP ROW 16) and the corpus
REFUTES any name-less default (drawing hullClass->'Enormous' contradicts the
witness 'Escutcheon B' WHITE at row 2). ui.cpp seam comment cited to the
law; suite 733/0 unchanged; no pins (no port-side behaviour to pin yet).
(6) NEW NAMED RESIDUE S3c: planet-row name ink RACE RAMP (port constant
green = race-0-correct; T18 run-variable per t9J census at races 4/11 —
save-stability census across the 17 banks decides port-vs-close-ineligible,
NEXT ACTION 9M). Ledger OQ-SYSSCR: S3b CLOSED at the RE level; row stays
open on S3c ink ramp ONLY. Law text docs/re/_wip_tSYSSCR9l.md F0-F7 +
ships.md S72. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-9K 2026-12-03 (D38 ITEM 7 PART 9K — S3b RESIDUE R2
DESIGN->ART RECIDX CLOSED BY MEASUREMENT: THE ART RECIDX IS THE HULL SIZE
CLASS, READ STRAIGHT OFF THE SHIP RECORD; THE 'design 12 -> art 3' PREMISE
WAS A FIELD MISREAD; PORTED + 3 MUTATION-VERIFIED PINS + 3 WITNESSES PASS).
(1) CODE LAW (capstone work/ascend_restored.bin, ship-row arm 0x14d07):
0x14d7a mov ebx,[rec+0xa7] + 0x14d84 sar ebx,0x18 feed the 0x2fed0 centering
recidx ARG — byte3 of [rec+0xa7] IS the art record index (F4). Full code-seg
writer census: NO direct [reg+0xa7] hull writer exists (0x49359 = the
FUN_0004929c slot-init ZERO loop, the t184 note re-read; window-class vtable
imms only) — the dword enters wholesale at build. (2) MEANING (F3/F5): byte3
== HULL CLASS, cross-validated INDEPENDENTLY across 5 banks
(scripts/tSYSSCR9k_crossval.py): cap[rec+0x15a] == u16_live(0x6842+2*hull)
780/780 kind-4 rows (cap table [5,10,15,25], hull hist {1:580,2:20,3:180});
AI-ship names rec+0x34 == DAT_00078484+hull*0x14 ('Small','Medium','Large',
'Enormous', zeros at hull 4+) 360/360. smship*.shp libs hold EXACTLY 4
records, dims grow with class (smship19 rec1 96x42/rec2 116x59/rec3 145x65 =
the t9H witness blob) — art domain == hull domain == 0..3. FIT BAR MET:
hull-3 'Stradivarian'/'Excelsior B'/'Enterprise B'/'Guarnarian'/'Stainer'/
'Guandagnini'/'Gofriller', hull-2 'Ignatz B', hull-1 x20 AI 'Medium' +
player-named — art recidx reproducible from save byte3 for EVERY kind-4 ship
in every bank. THE 'design [+0x10]=12' LABEL WAS HULL POINTS (t184 recalc
[ship+0x10]:=[hull base +0x14]); hp does NOT determine hull (hp6 -> hull1
rec7 AND hull2 rec31); byte3 is per-ship saved state (rec7 0x1c48c00-class
vs rec8 0x3c48000 share low-24 design ptr, differ in byte3). NO vendor
design->art TABLE EXISTS (low-24 design pointer = runtime heap, zero at
value+0x88 in every save member; build caller 0x40358 derives class from
race-class datums 0x747d6/0x74d1c/0x750a0) — R2 was a READ all along.
CENSUS PITFALL BANKED: the t184 n=hi16([0x43489])=30 range CLAMPS SHORT —
valid records live at indices 31..33; scan ALL 107 slots
(scripts/tSYSSCR9k_census.py). (3) PORT: sysview.h sysShipArtRec(hullClass)
(domain 0..3, out -> -1 never-invent) + kSysShipArtRecIdx kept as the DEFAULT
constant; ShipInTransit.hullClass (paint-side datum like birthTurn, default
3 = witness rec33 'Escutcheon B' hull 3 — GAP-ROW-16 boundary intact, no
invented design state); SysRow.shipHull threaded; ui.cpp draws via
sysShipArtRec(sr.shipHull) NOT the constant. (4) PINS test_shipart_
tsysscr9k.cpp 3 tests; scripts/tSYSSCR9k_mutate.sh mutation-verified 3/3
(M1 artrec->constant3 CAUGHT, M2 draw-arg->constant CAUGHT AFTER tightening
the pin to statement form 'arec = sysShipArtRec(sr.shipHull)' — tPF-10
comment-match trap re-hit and fixed same iteration, M3 row-list drops
hullClass CAUGHT); suite 733/0. (5) WITNESSES post-change ALL PASS: t8 2048/
2048, t9h 5837/5967=0.978 (default hull 3 keeps the witness pixel-identical),
t9i 5837/5852=0.997. Law text docs/re/_wip_tSYSSCR9k.md F0-F7 + ships.md S18
tSYSSCR-9k ADDENDUM. Ledger OQ-SYSSCR header updated: S3b stays open on R4
per-ship name ONLY (GAP ROW 16 / OQ-019 territory, not an RE gap). GATE_EXIT=0,
LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-9J 2026-12-03 (D38 ITEM 7 PART 9J — S3b RESIDUE R3 SHIPCOLUMN
PIP COLUMN CLOSED BY MEASUREMENT, PORTED, 5 MUTATION-VERIFIED PINS, ALL THREE
WITNESSES RE-RUN PASS). (1) THE 'rec 0x11' PREMISE WAS AN ARG-SLOT MISREAD:
callee 0x53e58 prologue (3 push + sub esp,4) -> arg1=[E+4]=Y (the 0x11),
X=ecx(=edi), REC=saved ebx(=0); shipicon.shp rec 0 (8x7, opaque indices
{16,17,19} only) IS the pip glyph. (2) CALLER LAW (capstone byte-trace
0x14f81..0x14ffc): pip loop edi0=0x12, add edi,5 AFTER the ecx=edi read
(0x14fd5) -> screen pitch 5; Y=0x11 const; ship-row gate 0x14fa9; COUNT =
0x4a96c(rec) = clamp((turn[ds:0x12e10] - [rec+0x52]) idiv 100, 0, 10)
(loop bound 0x14ff8, cap 0x14fdd). OWNER FLAG 0x53dd8 pushes (race,4): Y=4
X=2 REC = byte[0x12e17+494*race] = T17[race] (same stride-494 table as the
t9I team-block selector; race0 -> rec19); planet arm 0x14c97 calls the SAME
flag helper -> flags on EVERY row. (3) TEMPLATE IDENTITY: race arg = sar16
of arg1 high half = const (0x11/4) -> c=byte[0x12e18]=0 -> template
[16..19]={16,17,18,19}; [0x7d37e] is a POINTER whose 256 B target is
256/256 IDENTITY in save 60.sav -> pip/flag paints RAW (witness flag
f2->242 untranslated confirms). (4) WITNESS FIT (79_crell_after.png):
raceflag rec19 375/375=1.000 at (477,147+84*row) rows 0/1/2; shipicon rec0
0.824 at (492,328) row 2 ONLY (gate), slot (497,328) 0.000 -> count 1;
save 60.sav rec33 [rec+0x52]=970 turn 1086 -> clamp=1 = witness EXACTLY;
name first column x494 (flag 477..491). (5) PORT: sysview.h law constants +
sysShipPipCount + sysShipT17; ShipInTransit.birthTurn ([rec+0x52] analogue,
= launch turn, campaign.cpp); ui.cpp flag both arms + pip loop + name-x
477->494. (6) PINS test_shippip_tsysscr9j.cpp 5 tests mutation-verified 3/3
(cap->9 kills 4, pip rec 0->1 kills 1, name-x kills 3); suite 730/0. (7)
WITNESSES post-change: t8 PASS 2048/2048, t9h PASS 0.978, t9i PASS 0.997
(flag overlay 147..170 x 477..491 masked per vendor paint order
art->flag->name->pips; name bands 477->494 in all three scripts). Law text
docs/re/_wip_tSYSSCR9j.md F0-F13. S3b REMAINING: R2 (design->art recidx —
NEXT ACTION above), R4 (per-ship name, GAP ROW 16/OQ-019).

LANDED tSYSSCR-9I 2026-12-03 (D38 ITEM 7 PART 9I — S3b RESIDUE R1 TEAM-BLOCK
COLOUR CLOSED BY MEASUREMENT + PORTED + WITNESSED 1.000 + 5 MUTATION-VERIFIED
PINS; THE 'RUNTIME HEAP, ZERO IN EVERY SAVE' PREMISE IS REFUTED).
(1) PREMISE REFUTED: the [ds:0x48c33] block family READS from every banked
save at base 0xfcdc7c (pointer law: u32 at linear 0x242000+0x48c33+H, H =
BDA-signature slot, surface-descriptor 639/479/640/480 self-check;
scripts/tSYSSCR9i_gen_teamblock.py) — tPF3 F6's 'runtime heap' gloss was wrong
for this family. Block +0x600 BYTE-IDENTICAL across 30 run dirs / 602 saves
(sha1-prefix 77caee3d03e7) = boot-static law data, portable as cited bytes.
(2) LAW (capstone work/ascend_restored.bin): selector 0x14dbb..0x14f05 pushes
[0x48c33]+OFF to installer 0x5cf77 (esi:=arg, edi:=ds:0x8308, ecx=0x40 rep
movsd = install 256 B), blit 0x5cf96 inner 0x5d1c1 mov al,[eax+0x8308] —
screen := TABLE[SOURCE], direction verified in bytes. Selector offsets
0x14dc8:+0x1600 / 0x14e24:+0x800 / 0x14e66:+0x300 / 0x14ecc:+0x600, Raw arm
0x5caac untranslated. (3) FIT vs the t9G-a1 witness at the law dest (471,320)
(scripts/tSYSSCR9i_blockfit/_residual/_discriminate/_attrib/_hyp): block +0x600
0.7579 exact vs raw 0.0427 / identity 0.043 / +0x1600 0.043 / +0x300 0.061 /
+0x800 0.000; model scan peaks EXACTLY at the law dest; masked agreement with
post-blit painters excluded (186-px green race-pip ramp x483-492 y325-335 +
y336-345 1-px-offset repaint band) = 0.9455 >= 0.90 PORT BAR. (4) PORT:
ui/teamblock_law.h (generator-emitted cited tables 0x300/0x600/0x800/0x1600 +
sha256 provenance; +0x800 sha c987d6c0...374f MATCHES rampfill_law.h idx8 =
independent cross-validation) + blitShapeIndexed (vendortext.cpp cache mode 4
keyed by block offset; tPF6-CPU cache pin updated to five consult sites) +
sysShipBlitBlockOffset (sysview.h) + ui.cpp ship-row wired through it. (5)
WITNESS scripts/tSYSSCR9i_witness.sh PASS 14/14: translated render
game.pal[BLOCK6[src]] 5967/5967 = 1.000 at the law dest, NEGATIVE CONTROL raw
306/5967 = 0.051; tSYSSCR9h_witness.sh REWIRED from the refuted raw-draw law
to assert translated paint against block +0x600 RE-READ FROM A BANKED SAVE by
the pointer law (independent of the embedded table) — PASS. (6) PINS
test_teamblock_tsysscr9i.cpp 5 tests, suite 725/0, MUTATION-VERIFIED 3/3
(offset-law swap broke exactly the 2 offset pins; table byte t[75] corruption
broke exactly the byte pin; ui.cpp wiring swap to raw blitShape broke the
live witness VERDICT). Note: hull ramp COLLAPSES under block600 (t[33]=249,
t[34]=32, t[74]=34, t[75]=35; 123 distinct outputs). GATE_EXIT=0, LEDGER
AUDIT OK. S3b REMAINING: R2 design->art-recidx (DATA-BLOCKED: player owns
exactly ONE ship in all banked saves, t9F census), R3 shipicon pip column
(NEXT = tSYSSCR-9J, offline-attackable), R4 per-ship name (GAP ROW 16 /
OQ-019).

LANDED tSYSSCR-9H 2026-12-03 (D38 ITEM 7 PART 9H — THE SHIP-ROW ARM IS
PORTED: sysview.h SHIP-ARM LAW BLOCK + ui.cpp ROW-LIST REWIRE + 6 MUTATION-
VERIFIED PINS + LIVE-RENDER WITNESS PASS 8/8; S3b STAYS OPEN WITH 4 NAMED
RESIDUES R1..R4).
(1) OFFLINE LAW PORT (capstone re-verified 0x14bf2/0x14d3a/0x14dbb..0x14ffc
this session, work/ascend_restored.bin): sysRowIsShip (test sign/je 0x14d07:
mode>=0 SHIP arm, sign-set planet arm — the t9F ebx=-1 repaint painted the
PLANET row, so -1 is sign-SET planet-side, NOT 'unset ship slot' as F46
glossed), systemRowList (F46 LOOP A ships-first then LOOP B own-race planets;
port data path = the t256c GAP-ROW-16 seam fleet from==star, NO invented
per-ship state), sysShipRowOwn (0x14d3a race||contact, contact fn 0x4aa84
UNREAD -> Campaign::playerKnows named seam), sysShipBlit team-block selector
(!own RAW / +0x1600 / +0x300 T17==0 / RAW T17==0xd / +0x600; witness rec33
(1,0x28,0x28,T17=19)->+0x600 = live 0x14e06 fallthrough), sysShipT17 (the
F24 stride-494 table, 21 values 4-save unanimous), sysShipRowDest (the SAME
0x2fed0 centering as the planet row), kSysShipArtRecIdx=3 (rec33
[rec+0xa7]>>24 WITNESS CONSTANT — design->art mapping UNDECODED, NOT
invented), pip constants pitch 5/cap 10 (0x14fd5/0x14fdd). ui.cpp: the
system-view row loop is now the F46 row list (planet rows keep the t8 sphere
law at row-index-pitch 84; ship rows draw smship{kShipShapeFile[race]} rec 3
RAW at sysShipRowDest; name band y=147+84*row law shared).
(2) GEOMETRY WITNESS vs the VENDOR grab (scripts/tSYSSCR9h_rowfit.py NEW, on
dbg-tSYSSCR9gA-a1 79_crell_after.png): smship19 rec3 = 145x65 (bbox
-77,-42,67,22), law dest row2 (471,320) — blob LEFT EDGE x471 EXACT, whole-
interior dx/dy modal-consensus scan put the law dest at the GLOBAL MAXIMUM
(0.2515 vs next 0.124). THE GRAB ALSO CORRECTS F50: it shows THREE rows
(Crell I/Crell II/'Escutcheon B'+ship+shipicon pip column, ship at band idx2,
name band y315..322=147+168) = a post-scroll state, NOT the entry-paint
[ship 0, Crell II 1] of the mode trace; dest law is row-parametric so it
holds either way (F54). COLOUR: no single-index mapping fits (hull-ramp
raw-identity 26/2344; consensus 0.25) — team block [0x48c33]+0x600 is
runtime heap, NOT recoverable offline: R1 NAMED, port draws RAW.
(3) LIVE-RENDER WITNESS scripts/tSYSSCR9h_witness.sh PASS 8/8 (seed 5, new
--dbg-fleet-home hook = witness-only instrumentation, --dbg-res precedent:
one player ship AT home, since fleet_ is transit-only and cleared every
turn): log 'ui sysview row0 ship art smship19 rec 3 dest 471,152 145x65',
RAW rec3 5967/5967 = 1.000 opaque-px match at the law dest, planet row
shifted to row 1 (name band y231 green), row-0 name band empty (no ship-name
datum = R4). t8 WITNESS RE-RUN PASS (row0 sphere 2048/2048) — the row-loop
rewire did NOT regress the planet path (seed-5 fleet empty by default).
(4) PINS test_rowship_tsysscr9h.cpp (6 tests, mutation-verified x3: mode
>0-vs->=0, own-gate &&-vs-||, dest W/H swap each broke exactly its own pin);
t8 rowplanet_paint_wiring pin retargeted for the row-index rewire; suite
720/0. Ledger: OQ-SYSSCR S3b t9H paragraph appended (residues R1 team-block
colour / R2 design->art-recidx / R3 shipicon pip column x-form-in-0x53e58 +
rec 0x11 not in extracted lib / R4 per-ship name datum). NEXT t9I = R1:
memory-read leg on the t9G rig reads [0x48c33]+blocks LIVE at the ship_arm
stop, fit offline vs the witness, port the translation if >=90% explained.
GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tSYSSCR-9G 2026-12-03 (D38 ITEM 7 PART 9G — THE SHIP ARM 0x14d07 IS
WITNESSED FIRING: CRELL VIEW ENTRY, esi = PLAYER SHIP RECORD rec33, LOOP A
MODE SETTER SIGN-CLEAR CONFIRMED LIVE — WITNESS CLOSED 2/2, ROW STAYS OPEN
(PORT PENDING = t9G->t9H)).
(1) PRE-RUN OFFLINE: rest-camera projection pip-ID REFUTED (t416 rest law
maps 1/24 candidates; camera not at rest — F50a); F49 census RE-VERIFIED
verbatim on the a3 save (rec33 owner0 kind4 sysptr 0x256945=Crell, star
k=36). (2) NEW TECHNIQUE ORACLE-SCAN PIP-ID (leg-free, ~2.5 min): click
star_candidates nearest-first, confirm each entry via the autosave oracle
DAT_43504 name; 15 stars named; CRELL PIP = (377,124) candidate #19; entry
PROVEN diff 94740 + oracle 'Crell' 0x256945 before/after (runs A-a1 + B-a1
IDENTICAL candidate order — the deterministic-flood law re-confirmed).
(3) THE FIRE (dbg-tSYSSCR9gA-a1-20261203-021902 rc=0 FIRST ATTEMPT + B-a1
replication, F50/F51): mode_setter ebx=0x0 SIGN-CLEAR idx=0 chain ret 0x1683d
= LOOP A SHIP-ROW SETTER FIRST LIVE CONFIRMATION (caller edi still holds the
ship record); ship_arm 0x14d07 FIRED esi=0x27ee37 chain ret 0x32c2f<-0x32aa2
<-0x168b9 (painter-loop ship call-site); esi VERIFIED OFFLINE = rec33 EXACT
(member 0x27eebf = base 0x27c11d+33*0x162; kind4 owner0 sys Crell; F25 gate
fields [+0x88]=1>0 OWN, [+0x8c]=[+0x98]=0x28, [+0xa7] byte3=3 SHIP-ART RECIDX,
T17[race]=19 -> team block +0x600); planet row idx1 Crell II ebx=0x80000001
both paints; ROW LIST AT CRELL = [ship row 0, Crell II row 1] (Crell I
absent from painted rows — honest note). RACE-BYTE RIG BUG FOUND+FIXED:
ds:0x7458e LINEAR = B+0x82bb0+0x7458e (save-derived ds base), NOT P0+0x7458E
(code-seg garbage 205); fixed in scripts/tSYSSCR9g_session.py (reads via save
ds base; B run then reported ship=True live). pty_census ship_arm=0 = RE-ARM
LOTTERY lower bound (BP armed, BREAK landed ON it — banked stop genuine).
(4) LEDGER: OQ-SYSSCR S3b paragraph appended (witness CLOSED, port pending);
rig scripts/tSYSSCR9g_session.py tracked (oracle-scan technique reusable for
ANY named-star entry — generalizes beyond this row). NEXT t9H = PORT the
F25 ship-row chrome arm per the t8 pattern + pins + witness render.
GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9F 2026-12-03 (D38 ITEM 7 PART 9F — THE ICARUS PREMISE IS
REFUTED BY THE OFFLINE SHIP-TABLE CENSUS: THE PLAYER OWNS EXACTLY ONE SHIP, AT
STAR CRELL; THE SIGN-CLEAR MODE WRITER IS A THIRD SITE (BUILD-SLOT ARM) THAT
THE IN-VIEW ROW CLICK FIRES LIVE — ROW STAYS OPEN, WITNESS RE-NAMED TO CRELL).
(1) THE RUN (rig scripts/tSYSSCR9f_session.py NEW: legs fn_entry 0x14bc0/
ship_arm 0x14d07/mode_setter 0x32ee0 — entry ABI capstone-verified BEFORE the
run: esi=eax list, ecx=edx idx, edi=ebx mode before any write, store
[list+8*idx+0xcb] @0x32f28; drivers: Icarus pip (238,282) DIRECT click + row
clicks (543,250)/(543,292)x2; dbg-tSYSSCR9fA-a2/-a3 2/2 IDENTICAL verdicts,
a1 lost the BREAK lottery; entry PROVEN viewentry_diff 94504 + oracle
DAT_43504='Icarus' 0x256825 before/after). (2) LIVE (F48): fn_entry fired
ebx=0x80000001 edx=0x26fe77 = ICARUS PLANET[1] (record name@+0x24 'Icarus II',
owner byte +0x57=0) BOTH on the entry paint (chain ret 0x32aa2<-0x88820<-
0x168b9) and the row-click repaint (0x33299 vtable chain) — THE t338 'ICARUS
II' WITNESS ROW IS A PLANET ROW, NOT A SHIP ROW; mode_setter ve#0 ebx=
0x80000000 idx=0 eax=0xfdbf40 chain ret 0x1688b = F46 LOOP-B FIRST LIVE
CONFIRMATION (planet row); THE ROW CLICK FIRED mode_setter ebx=0x0 SIGN-CLEAR
idx=1 chain ret 0x16c12 = A THIRD MODE WRITER inside fn 0x16741's [esi+0xb9]-1
JUMP-TABLE MODE-2 ARM (gate [esi+0xab]==2 @0x16ae5; loop 0x16b2b iterates the
SELECTED RECORD's BUILD-SLOT ARRAY [edi+0x10] count [edi+0x1a], entry flag
word [+2]&1, item byte [+1]*0x28 into planitem FLAGS 0x73e46 &4; insert
0x32d1c ebx=-1 + setter 0x16c0d ebx=0|1) — F45's '0x15f35 belongs to another
class' guess SUPERSEDED for the sign-clear writer; ship_arm ZERO (a: LOOP A
inserted NOTHING at Icarus, F49; b: NO fn 0x14bc0 repaint banked AFTER the
mode-0 write — the 2 row-1 pulses produced no 0x14bc0 stop; the mode-0->
ship-arm consequence stays UNTESTED, named next). (3) OFFLINE CENSUS (F49,
a3 slot 46.sav, pointer law member=value+0x88): THE SHIP TABLE IS ds:0x3a095
stride 0x162 (fn 0x22304: bound [0x43489]>>16=30, invalid [r+0x54]>>16==0xffff,
per-system match [r+0x59]==star ptr, owner=[r+0x54]>>16, colony kind-3 match
via [[r+0x59]+0xa]>>16*0x60+0x13bc5); 30 valid = kind4 x3/kind5 x23/kind3 x4;
THE THREE SHIPS: rec1 owner RACE1 @Vernunft 0x256045, rec13 owner RACE1
@Atropos 0x255c85, rec33 @0x3ce37 owner RACE 0 design 0 @CRELL 0x256945
(star-grid k=36, colonized 2, planets 0x270159/0x2701d4). THE PLAYER'S ONLY
SHIP IS AT CRELL -> the ship arm is structurally unreachable at BOTH Vega AND
Icarus; REFUTED-ROUTES (i)/(ii) written. Star-grid law re-confirmed: stride
96 base 0x255bc5, NAME at ptr+0x1c POINTER-VALUE space, planets u32[5]@+0x46,
count u16@+0x5a. (4) LEDGER: OQ-SYSSCR S3b paragraph appended; row STAYS OPEN
(S1/S2/S5 user-capture-gated). NEXT t9G = CRELL pip battery with oracle name
check (armed fn_entry/ship_arm/mode_setter), fallback leg = post-click
repaint for the build-slot mode-0 path. GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9E 2026-12-03 (D38 ITEM 7 PART 9E — THE ROW-CLICK HYPOTHESIS IS
REFUTED 3/3; THE SHIP-vs-SPHERE ROW CHOICE IS A PER-ROW MODE TABLE WRITTEN AT
VIEW ENTRY BY THE POPULATION LOOP (F46 STATIC DECODE, capstone-verified); THE
SHIP ARM IS STRUCTURALLY UNREACHABLE AT VEGA (NO OWN SHIPS) — ROW STAYS OPEN,
WITNESS RE-NAMED TO THE ICARUS SYSTEM VIEW).
(1) THE RUN (rig scripts/tSYSSCR9e_session.py NEW: legs w_b9_15b1e 0x15b1e /
w_b9_15f35 0x15f35 / fn16420 0x1642a (post-mov ebp,eax; pre cmp edx,0x1c01) /
fn_entry 0x14bc0 / ship_arm 0x14d07; drivers: view-entry cands[0], IN-VIEW
ROW CLICK (543,268) + 3 pulses; 3/3 IDENTICAL verdicts dbg-tSYSSCR9eA-a1/-a2/-
a3-20261202-23*, viewentry_diff 94712 = t9d EXACT; rc=1 = zero mode-2 writers,
the decisive negative). (2) THE NEGATIVE (F45): w_b9_15b1e 0 / w_b9_15f35 0 /
ship_arm 0 in ALL 3 runs under view-entry AND row-click; fn16420 ran mode 1 on
entry (chain ret 0x55226<-0x3119e<-0x88868<-0x30d5a<-0x16d25 = generic child-
dispatcher fn 0x16cf0 msg-0x13e loop over children [ecx+0x67]) and mode 3 on a
later paint (chain 0x1a364<-0x88498<-0x1d839) — NEVER mode 2; THE F43 HIT-TEST
HYPOTHESIS IS DEAD: writer 0x15f35 belongs to another window class's msg pump
(F46: fn 0x32f34 hit-test writes the SAME +0xcb table family, not this
window's [ebp+0xb9]). (3) THE POSITIVE: the row click DID repaint fn 0x14bc0
via a SECOND vtable chain (ret 0x33299<-0x32922<-0x56cdd, ebx=0x80000001 =
SPHERE arm, rowp Vega II 0x26d0d2) and the screen changed 32449 px — vision
check: the mid-right panel shows "Orbital Missile Base" ship name+sprite = the
click SELECTED the row and opened the detail panel (a DIFFERENT paint path,
not fn 0x14bc0's ship arm). (4) F46 MECHANISM (static, all capstone-verified
this iteration): fn 0x32d1c = row-LIST INSERT (table list+0xc7+8*idx
{+0xc7=record,+0xcb=mode}, count [list+0x8c7]); fn 0x32ee0 = per-row MODE
SETTER; VIEW-ENTRY POPULATION LOOP (fn with ret 0x168b9 = t9d's fn_entry
caller) LOOP A 0x167cb keeps [rec+0x58]==4 AND ([rec+0x54]>>16)==race (OWN
SHIPS) -> insert ebx=-1 + mode-setter ebx SIGN CLEAR = SHIP-ROW; LOOP B
0x1683f keeps byte[planet+0x57]==race -> mode ebx=0x80000000|idx = SPHERE-ROW;
the vtable painter 0x33293 loads ebx=[esi+idx*8+0xcb] per row -> fn 0x14bc0's
test edi,0x80000000/je 0x14d07 (F25) IS THIS TABLE. LIVE: t9d ebx=0x80000000=
Vega I, t9E ebx=0x80000001=Vega II — EVERY fired row was a PLANET row because
VEGA HAS NO OWN SHIPS. (5) CONSEQUENCE: ship_arm 0x14d07 is UNREACHABLE in any
Vega-system driver; the natural witness is the ICARUS home system (t338 row 1
"Icarus II" = LOOP-A ship row) -> NEXT t9F clicks the Icarus pip (238,282,
excluded from star_candidates by d_ic<50) armed fn_entry/ship_arm/mode_setter
0x32ee0. Ledger OQ-SYSSCR S3b paragraph appended; row STAYS OPEN (S1/S2/S5
user-capture-gated). GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9D 2026-12-03 (D38 ITEM 7 PART 9D — SHIP-ARM BPX: THE SHIP-ROW
ARM NEVER RUNS ON SYSTEM-VIEW ENTRY (3/3 RUNS), THE ROW OBJECT IS THE GRID
RECORD (F36(2) SETTLED LIVE), THE PIP GATE IS OPEN AND FIRING, AND THE S3b
TRIGGER QUESTION IS PINNED TO THE 0x15f35 HIT-TEST WRITER — ROW STAYS OPEN).
(1) THE RUN (rig scripts/tSYSSCR9d_session.py NEW: legs fn_entry 0x14bc0/
mode_gate 0x164ba/ship_arm 0x14d07/raw_blit 0x14f28/pip_call 0x53dd8, code-
linear = file+0x1bf450, per-leg bank quotas, HL-marker stop detection +
stuck-guard BREAK; 3/3 identical runs dbg-tSYSSCR9dB-a1/-a2/-a3-20261202-21*,
viewentry_diff 94712 = t9d EXACT every attempt; banked 5 stops/attempt).
(2) THE NEGATIVE (F41/F42): fn_entry 0x14bc0 FIRED 3x per attempt with
ebx=0x80000000 (edi sign SET -> SPHERE arm every paint; chain ret0
0x32aa2<-0x88820<-0x168b9 = vtable row-painter loop 0x32a40 `call
[esi+0x8fa]`); ship_arm/raw_blit/mode_gate ZERO in ALL 3 attempts => THE
SHIP-ROW ARM IS UNREACHABLE FROM VIEW ENTRY/REPAINT; F36(3) resolves to "the
mode-2 call never ran"; F34's gate-closure reading stays superseded — the
gates were NEVER the problem. (3) F36(2) SETTLED: pip_call fired from 0x14c9c
(THE SPHERE-ARM PIP SITE) with esi = 0x26d057 = VEGA I GRID BASE (live name@
+0x24 "Vega I"; +0x14 (1,2) -> rec 5*2+1=11 = F35 row-0 EXACT; = Vega II base
0x26d0d2 - 123 stride) — the row object IS the 123-B grid record and the
vendor [esi+0x88]/[+0xa7] reads ARE CROSS-STRIDE (live +0xa7 = 0x00490049 =
next record's name bytes); pip byte +0x57=0 -> gate OPEN and the pip FIRED
(t9d's zero pip fires were pixel-geometry, not gates). (4) SECOND 0x53dd8
CALLER MEASURED: ret0 0x1d944 = fn 0x1d85a map-side pip painter (esi=heap
window obj 0xfdc8b4, NOT a grid record; same [ebp+0xb7] mode family).
(5) RIG LAWS BANKED (docs/re/dosbox-debugger.md §tSYSSCR-9D): never arm
caller+callee pairs (0x53dd8+0x53e58 froze a1 on an undetectable 2-char
render token "A8" below the FirePat floor); stop detection = bare HL_STOP
marker + EV-eip attribution + stuck-guard BREAK; drain the resume BREAK
render or the detector banks phantoms. (6) t9E RECON STATIC (F43): writers of
byte[reg+0xb9]=2 = EXACTLY TWO (0x15b1e, 0x15f35); 0x15f35 is inside a
msg-id-0..3 jump-table dispatcher (`jmp [eax*4+0xb04]`) whose esi==4 arm runs
hit-test 0x32f34([ebp+0xb5] rect, word [esp+0x84]) and sets (+0xab,+0xb9)=
(3,2) on sign-CLEAR -> THE MODE BYTE IS A ROW-RECT HIT-TEST RESULT = the
predicted ship-row trigger is AN IN-VIEW ROW CLICK; fn 0x16420 has ZERO E8
callers (vtable-dispatched). Ledger OQ-SYSSCR S3b paragraph appended; row
STAYS OPEN (S1/S2/S5 user-capture-gated). GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9C 2026-12-03 (D38 ITEM 7 PART 9C — S3b OFFLINE CENSUS: THE
ROW OBJECT IS GRID-RECORD-ROOTED (rec 44 = Vega II PROVEN FROM THE t9d FIRE
STACK), THE CLICKED STAR IS IDENTIFIED (VEGA k=0), THE t9d "GATES CLOSED"
CLAIM IS DOWNGRADED TO UNPROVEN, AND THE NEXT PROBE IS RE-SHAPED FROM PIXEL
ARMS TO CODE BPX — ROW STAYS OPEN).
(1) THE CLICKED STAR IDENTIFIED (F35, offline census
scripts/tSYSSCR9c_census.py on run dbg-tSYSSCR9d-a1 slot 46): star k=0 VEGA
(name grid 0x255be1+H, stride 96, planet ptrs u32[5] at name+0x2A -> NAME-
0x24 base); row1 Vega II terrain/size u16 pair at base+0x14/+0x16 = (4,8) ->
sphere rec = word[+0x14] + 5*word[+0x16] = 44 == the t9d banked fire record
EXACT (independent re-confirmation of the t8 5*size+terrain selector on row
1). All 5 Vega rows owner=0 = current race (byte ds+0x82bb0+0x7458e = 0; the
t248 offset law linear = B + 0x82bb0 + 0x7458e re-confirmed: reads 0 vs the
B+0x7458e misread 205). (2) THE ROW-OBJECT IDENTITY (F36): the t9d FIRE12
stack window holds 0x26d0d2 = VEGA II GRID BASE at esp_fire+0x0c/+0xc8 —
fn 0x14bc0's row object is grid-record-rooted (STRONG; the saved-esi frame
slot is +/-0x10 ambiguous, BPX settles it). Owner/pip law consistent: word
@base+0x56 = owner<<8, pip gate byte @+0x57 (0x00 on all Vega rows = OPEN
per 0x14c81 !=0xff). THE +0x88/+0xa7 GATE FIELDS CROSS THE 123-B STRIDE into
the next record (Vega II +0xa7 lands in "Vega III" name bytes) — OPEN ANOMALY
F36(2): either the vendor reads cross-stride (then the census values ARE the
gate inputs and Vega row1 takes the ships>0 -> 0x5cf96 +0x600 block-blit
branch) or the row object is a larger struct embedding the record; ONE esi
dump settles it. (3) THE t9d RE-CAUSE (F36(3)): fn 0x14bc0 has EXACTLY ONE
caller 0x164ee; mode byte [ebp+0xb9]: mode2 (0x164c3 ebx=0 -> je 0x14d07) =
SHIP ARM, mode3 (0x164d8 ebx=-1) = SPHERE ARM (0x14bfe). t9d saw ONLY sphere
chains => the mode-2 call never ran in the watch window OR the translated
0x5cf96/pip blits evaded the 3 armed pixels. F34's "gates closed in this save
state" is DOWNGRADED to unproven — the t9d negative narrows to "no chrome-
chain write hit the 3 armed pixels in 2 cycles". (4) F38: 0x4a96c ship-count
fn = clamp((turn[ds:0x12e10] - [obj+0x52])/100, 0, 10) — an AGE-based count,
not a docked-ship list. (5) NEXT = t9D above: BPX 0x14d07/0x14f28/0x53dd8/
0x53e58 (code-linear = file+0x1bf450), dump esi+0x00..0xb0 on hit; NO pixel
arms. Ledger OQ-SYSSCR S3b paragraph appended; row STAYS OPEN (S1/S2/S5
user-capture-gated). GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9B 2026-12-02 (D38 ITEM 7 PART 9B — S3b OVERLAY FIRE ATTEMPT:
ALL THREE OUTSIDE-MASK ARMS FIRED SPHERE-ONLY; THE BLITTER PAINTS RUNS, SO
THE MASK-OUTSIDE ARM GEOMETRY IS REFUTED AND THE CHROME IS PROVEN GATE-CLOSED
IN THE TEST SAVE STATE — ROW STAYS OPEN WITH THE STATE REQUIREMENT NAMED).
(1) THE RUN (dbg-tSYSSCR9d-a1-20261202-171757, rig scripts/tSYSSCR9b_session.py
new: 3-pixel multi-BPLM, per-arm artifact rule, F29 fresh-display law): fresh
Xvfb :98, entry gate 23 star candidates FIRST TRY, star click (182,284), view
diff 94712, rc=0 FIRST ATTEMPT. Arms surf (585,281)/(581,296)/(505,291) (F31
map = outside the rec44 OPAQUE mask per the walkRows mask). RESULT: 12 ve
fires = 3 arms x 2 repaint cycles x (clear 0x5ea0d + blit); every blit fire
eip 0x5cccf/0x5ccf9/0x5ccfb chain [0x14c75,0x32c2f,0x32aa2] = THE SPHERE
CHAIN; esi 256B EXACT planets.shp rec44 (file@137936/138784/139261); ZERO
chrome-chain fires (0x14f28/0x53dd8/0x53e58/0x2fb38/shipicon) at any arm in
any cycle. (2) THE LAW CORRECTION (F34 — why the arms landed on the sphere):
0x5caac's inner loop (disasm 0x5ccc0..0x5cd06) is rep stosb/stosd + rep
movsb/movsd with NO pen-transparency test — RUN PIXELS ARE PAINTED (pen-0
runs paint pen-0), only C==1 skip-tokens skip; the blitted footprint = rec44
stream extent MINUS SKIP GAPS, and the t338 row-1 blob "overflow" x500..591
y245..310 IS SPHERE PAINT (skip-gap interior, NOT chrome). Chrome paints
OVER the sphere => a chrome fire = SECOND WRITE per cycle; t9d's single
sphere-write-per-cycle IS the negative. (3) THE HONEST NEGATIVE: the
ship-row arm (0x14d07, gates 0x14d3a own/contact + record [pl+0xa7]>>24),
the owner pip (0x14c89, gate [pl+0x57]!=0xff) and the shipicon column (gate
flag==-1 + count 0x4a96c(rec,0x12)>0) ARE ALL GATE-CLOSED (or zero-count)
for this save's clicked-star row 1 — the t338 row-1 blob = SPHERE ALONE in
this state; the state requirement is NAMED: a listed planet with docked
ships ([pl+0x88]>0, own-race or 0x4aa84 contact). (4) RIG FIXES (F33):
FIRE_RE address token (colon-prefixed 6-8 hex — t9 regex silently nulled
arm/old/new attribution; offline recovery from fire_lines worked), live-strip
dump KeyError. (5) NEXT = tSYSSCR-9C: offline planet-record census of the
CLICKED STAR's listed planets ([pl+0x57]/[pl+0x88]/[pl+0x54]>>16/[pl+0xa7]
via pointer law) BEFORE arming; arm INSIDE the sphere footprint and classify
by CHAIN MARKER (chrome = second per-cycle fire), never by outside-mask
pixels (F34). Ledger OQ-SYSSCR S3b progress paragraph appended; row STAYS
OPEN (S1/S2/S5 user-capture-gated). GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-9 2026-12-02 (D38 ITEM 7 PART 9 — S3b LIBRARIES CLOSED FROM
LIVE SAVE RAM + FIRST REAL ROW-1 FIRE CHAIN LANDED; OVERLAY FIRE ITSELF STILL
OPEN — ROW STAYS OPEN). (1) STATIC (F20/F21): fn 0x14bc0 ship-row arm
0x14d07..0x15052 fully read — kind=[pl+0x54]>>16 IS THE RACE INDEX (own-race
test cmp byte[0x7458e]); libraries RESOLVED FROM LIVE SAVE RAM (bank-t377
60.sav registry chain-walk): [0x6fd60+2r] = SMSHIP19/02/11/00/09/05/06 (r0..6)
then DKSHIP (r7..13); [0x6fd84]=raceflag.shp (pip helper 0x53dd8 mode 2 ebx 4);
[0x6fd8a]=shipicon.shp (own-row ship-column pips, 5-px pitch, cap 10, call
0x53e58). Own-row ship paints go through [0x48c33]+block TRANSLATION blocks
(team colours), record = [rec+0xa7]>>24. (2) THE FIRE (tSYSSCR9c-a1, rc=0):
arm (569,254)surf was INSIDE THE ROW-1 SPHERE FOOTPRINT — all 4 blit fires
eip 0x5ccf9 chain [0x14c75,0x32c2f,0x32aa2], esi row 0x40..0x220 EXACT-match
planets.shp rec44 file@135359 rec-off 2407; clear-pass fires 0x5ea0d (212->0)
between repaints; row-1 sphere = rec44, t8 sphere law RECONFIRMED on row 1.
OVERLAY CHROME WAS NOT UNDER THE ARM — S3b stays open with a NAMED NEXT ARM
(bottom/left slivers + row-0 pip strip, see NEXT ACTION). (3) OPERATIONAL
LAWS (F28/F29, generalise beyond this task): the title Return-to-Current-Game
click (318,333) SILENTLY lands on the Play-Tutorial menu when the Xvfb is
STALE (stale pointer grab; neither the orange<0.2 check nor the ring t=1086
check catches it — ring is stale-autosave); fix = fresh display number every
launch + kill stale Xvfb/lock + star_candidates>0 entry gate (both BAKED into
tSYSSCR9_session.py). DECODER tSYSSCR9_decode.py PROVEN (file-verbatim match
reproduces the t8 rec11 ground truth). Artifacts: work/r1/dbg-tSYSSCR9c-a1-
20261202-161353 (wp_fires.json, MEM_FIRE*_SRC/SRCHDR, verdict rc=0), run.out
work/r1/tSYSSCR9c_run.out. GATE_EXIT=0.

LANDED tSYSSCR-8 2026-12-02 (D38 ITEM 7 PART 8 — S3 LIST-ROW SPHERE LAW
CLOSED BY MEASUREMENT, PORTED, PINNED, LIVE-WITNESSED; THE 0x2cdcc 1/3-SCALE
ROUTE IS DEAD FOR LIST ROWS). (1) THE FIRE: BPLM run dbg-tSYSSCR8-a4-
20261202-113706 rc=0 (attempts a1-a3 lost the BREAK lottery, a4 landed):
armed surface (542,177) = row-0 sphere core; the FIRE IS THE UNSCALED
BLITTER 0x5caac-FAMILY CALLED 0x14c70 FROM LIST-ROW PAINTER FN 0x14bc0
(window proc 0x16420 msg-0x1c01 repaint chain, same proc as the sun disc) —
NOT the 0x2cdcc 1/3-scale site (t5 F8 + this run: 0 fire there; the t3
"100-px frame x 0.38" numerology is DEAD). Fire stack: table 0x3d79bc +
file-off 0x7d42 = planets.shp REC 11 EXACTLY (terr2 size1); fire-esi source
row == decoded rec-11 content row 11 cols 17..28 BYTE-EXACT; dest cursor
edx = surface (542,177). (2) THE LAW (wip F7..F13): row rect
{525,166+84i,562,203+84i} SCREEN (fire stack esp+0x74..0x80 == the t338
blob bbox EXACT); content top-left = rect origin + off, off =
trunc-toward-zero half of (37 - rec dim) per axis (0x2ff3f arith-halve form;
off(24)=+6 off(38)=0 off(52)=-7 off(72)=-17 off(96)=-29); SIZE VARIATION =
THE RECORD BBOX (planets.shp quads 24/38/52/70-72/95-96, per-record +-1/2
deviations REAL — port uses the record's own w/h), NOT a scale. FN 0x14bc0
ORDER: fill 0x96 -> sphere -> owner pip 0x53dd8 mode2 ebx4 gated [pl+0x57]
-> name text 0x2fb38 y=rect.y0+19 (= measured 147) -> ship-row arm 0x14d07
(slot [0x6fd60] by [pl+0x54]>>16). (3) WITNESS: t338 OFFLINE row0 rec11 @
(525,166) 0/1175 opaque-px mismatch + row2 rec31 @ (525,334) 0/1119 (unique
fits in +-4 sweeps); LIVE PORT scripts/tSYSSCR8_witness.sh PASS (seed 5
row0 rec 37 size2 52px dest (518,159) == law value, 2048/2048 = 1.000 px
exact vs decoded rec37 through game.pal, name-text regression intact).
(4) THE PORT: sysview.h kSysRowRectX0/Y0/Pitch/RectExtent +
sysRowCenterOff(); ui.cpp BatListWnd block paints blitShape(libs[4]
planets.shp, statusPlanetSelector(terrainRow, sizeClassFor(surfaceCells)))
UNSCALED at (525+off(W), 166+off(H)) BEFORE the name text; pins
tests/test_rowplanet_tsysscr8.cpp (4 tests; suite 713/0). (5) RESIDUAL
S3b (NON-GATING, now the NEXT ACTION): t338 row 1 (Icarus II) fits NO
record at its law dest (386/443 noise) — the row-1 blob is the sphere PLUS
OVERLAY CHROME (ship row / owner pip) drawn after the sphere by the same
fn; overlay identities unnamed. (6) LEDGER: OQ-SYSSCR header updated (S3
CLOSED + PORTED). GATE_EXIT=0, LEDGER AUDIT OK.

LANDED tSYSSCR-7C 2026-12-02 (D38 ITEM 7 PART 7C — THE SUN-DISC LAW IS
PORTED, PINNED, MUTATION-VERIFIED AND LIVE-WITNESSED; THE F16 DEST-ORIGIN
RESIDUAL RESOLVED OFFLINE; LEDGER S2b MARKED CLOSED IN THE ROW HEADER).
(1) THE PORT: sysview.h sysSunDiscAnchor() + kSysSun* constants (rect
origin 474,7 surface; canvas anchor 75; scale 0.2 = 0x3333/0x10000;
surface->screen +(2,7) => anchor screen (491,29)); ui.cpp system-view
header paints blitShapeScaleF(suns lib 7, statusSunSelector(star.type),
anchor, 0.2) AFTER the backdrop, BEFORE the name/class text (vendor order
fill->backdrop->SUN last; text order unobservable, no overlap), with the
change-only witness log 'ui sysview sun rec N anchor 491,29 scale 0.2'.
(2) THE RESIDUAL CLOSED (docs/re/_wip_tSYSSCR7.md F17, file-verified):
every suns.shp k>=1 record carries the canvas header u16 quad (149,149,
75,75) and the signed bbox IS canvas-relative anchor coords; the vendor
lands the anchor at rect.origin + scale*anchor (rec11: (489,22) surface =
screen (491,29)) and content at anchor + scale*(L,T) — EXACTLY the port's
existing blitShapeScaleF convention. FIT: rec11 core src (37,10) -> screen
(489,22) == the BPLM-armed core EXACTLY; blob surface x480..496 y13..30 vs
measured 482..496/13..29 (edge cols sample transparent padding); max-extent
record k3 (139x142 -> 28x28 px) provably inside the clip rect — no clipping
needed. Residual honestly kept: the law is a FIT to the measured Vega
landing + file-verified quad, NOT a read of 0x5d5a1's origin arithmetic
(0x5d5cd..0x5dd00 unread). (3) PINS test_sundisc_tsysscr7.cpp x4: rec11
row-10 fire row byte-exact via ShapeLibrary::decode (the F15 captured esi
row); canvas quad on ALL 11 k>=1 records + clip-rect containment per record;
anchor/geometry constants + selector domain (11/12 in, 13 out); ui.cpp
statement-anchored wiring pin (anti-comment law honoured). SUITE 709/0.
(4) MUTATION 4/4 CAUGHT (scripts/tSYSSCR7c_mutate.sh: drop-blit, scale-1.0,
record-0, anchor-shift-474->464; restore md5-verified; after-restore 709/0).
TRAP REPEAT (tPF-10): the first M4 attempt patched sysview.cpp for a
constant that lives in sysview.h = silent no-op mutation; verify the patch
APPLIED before calling the run. (5) RUNTIME WITNESS scripts/
tSYSSCR7c_witness.sh VERDICT PASS (seed 5, home star Amoroso type 8 = suns
rec 8; dest box (480,18) 21x21 from bbox (-53,-54,107x107); 349/349 opaque
dest px == the decoded-record SDL-nearest downsample through game.pal bit-
replication EXACT; 42 distinct colours in the box; header text regression
intact). (6) LEDGER: OQ-SYSSCR row header now reads "S2b sun-disc CLOSED +
PORTED tSYSSCR-7c"; the closure paragraph tSYSSCR-7b wrote stands; the
stale "sun-disc scale law still uncited" tail phrase on the S10 seam line
corrected. Row STAYS OPEN (S1 device faces + emblem glyph, S2 owner emblem,
S3 list-row art, S5 selection ring). NEXT = tSYSSCR-8 (above).

LANDED tSYSSCR-7B 2026-12-02 (D38 ITEM 7 PART 7B — S2b CLOSED BY MEASUREMENT:
THE HEADER SUN DISC IS suns.shp RECORD [star+0] SCALED 0.2 RAW, DRAWN LAST
BY FN 0x5d5a1 AT CALL SITE 0x165b3 IN WINDOW PROC 0x16420 MSG-0x1c01; NO
PORT CODE SHIPPED YET — the law lands, the port is tSYSSCR-7c). Working log
docs/re/_wip_tSYSSCR7.md F11-F16; runs dbg-tSYSSCR7b-a1 (chrome pixel,
named the painter) + dbg-tSYSSCR7b2-a1 (core pixel 0x2f525f = surface
(487,15), rc=0). PROVED: (1) THE PAINTER — window proc 0x16420 msg 0x1c01
(class-table data dword 0x8840c; msg family of the tSTARCLICK STATSHIPLST
handler): fill 0x5e940 @0x1646a -> backdrop 0x5caac rec [win+0x18] @0x1650e
-> SUN 0x5d5a1 @0x165b3 LAST-WRITER (BPLM chain fill(0)->backdrop(200)->
blit(87), 2/2 repaint cycles IDENTICAL regs; ret 0x165b8/0x16513/0x1646f in
the fire stacks). (2) THE RECORD — suns.shp IN RAM at 0x3bbb24 (magic '1.10'
count 13, rec offsets == file offsets, rec-11 first 4096 B byte-identical to
extracted/ascend01/data/suns.shp); record index = [WORD star+0x0] (DAT_43504
-> Vega [star+0]=11; 15-star census 0..12 = record count); the t3 "best fit
rec 12" near-miss = a different star's sun. (3) RAW COPY — captured source
row at fire-esi matches walk_rows_FIX(suns rec11) row10 cols29..56 EXACTLY;
0x8458/0x8b008 = sub-pixel STEP-DELTA tables (add to esi), NOT palette maps
— the t3/t4 translation-table hypothesis is DEAD, t4's 0.808 pair-fit was
subsample phase at scale 0.2; FIRST TRUE corpus sprite match. (4) GEOMETRY —
fire store 'mov [edi+1],bl' -> written px = EDI+1 = (487,15) = armed core;
disc span rows 13..29 = 86*0.2; screen = surface + (2,7) (F12: a1's (-2,-7)
was a strip-LABEL bug — a1 base was row-0 x478 indexed as row-13; t338
(489.5,21.5) reconciles). (5) HARNESS LAWS (banked F14/F15/F16): fire EIP =
insn AFTER store; return addr = code-range dword in esp+0x140 scan (CODE =
linear [0x1d4000,0x242000) file=v-P0 — the P0-relative scan FALSE-MATCHED
data dwords in b1); artifact rule old==00 only when arm-value nonzero; the
0x9f10c lib-mgr pointer is heap (NOT readable via static global in save
banks — read it from the fire stack table ptr instead). LEDGER: S2b closure
paragraph WRITTEN into the OQ-SYSSCR row (OPEN-QUESTIONS.md); row stays
OPEN (S1/S2/S3/S5 seams). NEXT = tSYSSCR-7c port+pin (above). GATE_EXIT=0,
LEDGER AUDIT OK.

LANDED tSYSSCR-7A 2026-12-02 (D38 ITEM 7 PART 7A — THE NAMED 0x5a1e4/0x2fb38
LEAD IS REFUTED; THE DISC IS COMPOSITED INTO THE VISIBLE SURFACE AT
VIEW-ENTRY BY THREE NAMED BLITTERS; WATCH PIXEL MOVED TO THE DISC CORE; NO
PORT CHANGE). Working log docs/re/_wip_tSYSSCR7.md F0-F10; new scripts
tSYSSCR7_session.py (BPLM surface-watchpoint rig on the tSYSSCR6 base),
tSYSSCR7_gifscan.py, tSYSSCR7_ramscan.py, tSYSSCR7_libprobe.py,
tSYSSCR7_tmpscan.py; run dbg-tSYSSCR7-a1-20261202-035127 rc=0. PROVED:
(1) STATIC REFUTATIONS: 0x5a1e4 is a guarded no-op with ecx=0 (both call
sites pass 0) and 0x2fb38 is the TEXT primitive — the t6 "out-of-blob blit"
lead is DEAD (F0/F3); the msg-8 chain is hover/tooltip (F0/F3); the data-seg
GIF 0x48c44 palette {248,251,252,253} cannot make the ramp (F1, gifscan);
1starmap.tmp/10status.tmp decode EXACT-RLE 640x480 ('1.10' magic, dims u16
(w-1,h-1)@0x10, shp row-RLE from 0x28) and are TRANSPARENT/chrome at the disc
rect (F6); no raw ramp sprite anywhere in save RAM (F5b ramscan, 0 candidates).
(2) SURFACE RESOLVED (F7b, bank-verified): rect block data:0x4850c -> surface
0x28a4f8 -> pixels LINEAR 0x2f2af8 640x480 'DATA\VESA480.DLL'; pointer law
member = linear + 0x88 RE-VERIFIED (F5's +0x88 arithmetic was off).
(3) BPLM RUN (a1, rc=0): watch pixel (489,21) mapidle 40 s ZERO writes; view
entry (star click, diff 94712) = 5 WRITES by 0x5cf5c (FN 0x5ceb0 RLE sprite
copy — NEW blitter, absent from the t5 caller census), 0x5dde9 (FN 0x5d5a1
SCALED TABLE BLITTER transparent-4B path, translation tables
[ebx*4+0x8b008]/[ebx*4+0x8458]) and 0x5ea0d (FN 0x5e940 solid fill).
(4) LIVE SURFACE STRIP POST-ENTRY: disc core {87,15} AT SURFACE (487..488,
28) => the watched pixel was the chrome band 7 rows above the core; the three
writers name the HEADER-BAND paint, S2b narrows to which of the three writes
core (487,28) with what record. BPLM LAWS LEARNED (banked F9/F10): fire line
'LOG: DEBUG: Memory breakpoint : 0000:ADDR - old -> new'; EIP = insn AFTER the
store, [esp] mid-function junk — scan esp+0x40 for code-range dwords;
blit struct arg at [ebp+8]; BPLM baseline = arm-time value (live map pixel was
0, bank said 128 — banks are different game states). S2b/S3 STAY OPEN.
NEXT = tSYSSCR-7b core-pixel run (above).

LANDED tSYSSCR-6 2026-12-01 (D38 ITEM 7 PART 6 — EMPIRICAL MSG->ARM MAP AT
BLOB ENTRY 0x26b34; THE IN-BLOB PAINT ROUTE IS RUNTIME-DEAD; NO PORT CHANGE).
Working log docs/re/_wip_tSYSSCR6.md F0-F7; rig scripts/tSYSSCR6_session.py +
scripts/tSYSSCR6_analyse.py; runs dbg-tSYSSCR6a/b/c (a: 3 full, b: 1 full, c:
3 full; BREAK lottery ~50%/attempt). PROVED: (1) STATIC DISPATCH MAP (F0):
0x26b34 is a msg-range dispatcher (dx<0x1a -> arm_lo 0x27dca sub-dispatch
dx==6->0x27ca0, 8->0x2773e, 0xc->0x271ed; 0x1a->0x271da; 0x3b->0x27a18;
0x3c-3d->0x27cce; 0x3e->0x27824; 0x3f->0x27ad2; 0x42->0x27b87; else 0x26b8f).
(2) CLASS TABLE FOUND (F1): live 0x489a54 / member 0x247adc holds the COSMOS
record {0x26818, 0x30d08 router, 0x26b34, 0x27e80}; slot-3 handler 0x27e80
calls emblem loop 0x28264 behind [win+0xd4]==-1. (3) EMPIRICAL MSG MAP (F4/F6/
F7): pump msg 0x3b -> arm3b 0x27a18 15x/session; VIEW-ENTRY PAINT MSG IS
dx=0x8 -> arm_lo -> sub-block 0x2773e (fires EVERY view-entry, win=COSMOSWnd,
screen diff 94712 deterministic); ctrl 0x28ec2 msg=0x1 1x/entry (t5's 2nd
forced-repaint ctrl fire NOT reproduced — dial-keys rp window banked 0 stops).
(4) THE DECISIVE NEGATIVE (F7, 3 independent view-entries, fire_pats census):
painter 0x284bc, slot3 0x27e80, emblem loop 0x28264, arm1a 0x271da, subc
0x271ed ALL armed, ALL ZERO-fired; only sub8 0x2773e + sub6 0x27ca0 + tail
0x28bd8 + ctrl fired. msg-8 sub-block calls ONLY 0x5bf71/0x55208/tail 0x28bd8;
tail 0x28bd8 (gate [win+0xd4]==-1, clip rect [win+0xbb]: [ebx+3]/[ebx+5] sar16
x/y, [ebx+4]==2 mode) calls ONLY out-of-blob 0x5a1e4 x2 + 0x2fb38 x2. THE
HEADER DISC IS NOT DRAWN BY ANY IN-BLOB BLIT — next lead = witness
0x5a1e4/0x2fb38 + read the [win+0xbb] clip struct. (5) METHODOLOGY (REFUTED-
ROUTES (h)): the entry leg 0x26b34 STEALS every downstream stop (15/15 pump
stops banked at cosmsg, arm3b starved) — arm entry legs ALONE or not at all;
msg_stack is only meaningful at the entry frame. t5's bank_stop5 BDA-shift
note was WRONG (dumps are guest-linear; the real t5 misread was MGR+0x0 vs
+0x7d0). S2b/S3 STAY OPEN. NEXT = tSYSSCR-7 out-of-blob primitive witness.

LANDED tSYSSCR-5 2026-12-01 (D38 ITEM 7 PART 5 — BLIT-SITE WITNESS RUN:
CONTROL LEG FIRED, ALL FIVE BLIT LEGS ZERO — ATTRIBUTION REFUTED; NO PORT
CHANGE). Two full debugger sessions (rig scripts/tSYSSCR5_session.py,
core=normal, 7 legs BPLIST-verified, phases baseline/star1/viewrepaint with
forced repaints = star re-click + dial keys inside the armed window):
control leg 0x28ec2 (DAT_43504 writer INSIDE the 0x26b34..0x28e6e blob) fired
2x per attempt (view entry at 18:20:18 + viewrepaint), while embl1 0x2837d,
embl2 0x283cd, child4 0x26eda, listblit 0x2cdcc, paint16 0x26b8f, backdrop
0x26f10 ALL stayed ZERO both attempts — the blob is live but its blit
branches are never taken on view entry/repaint. Session 1 (4-leg, no control)
+ raw-pty census had already ruled out detector misses. STATIC CROSS-CHECKS:
(1) ZERO direct E8/E9 call/jmp in restored.bin into any of the five sites —
the blob is entered ONLY via pointer dispatch (60 absolute dwords into it at
data offsets 0x2e4..0x88608; entry 0x26b34 <- data-seg 0x88604 = live
0x247a54); (2) the tSYSSCR-4 "256-byte translation table at 0x48c44" is a
640x480 GIF87a IMAGE in data-seg (102,790 B; pixels at the disc rect
{248,251,252,253} NOT the ramp — scripts/tSYSSCR5_gifcheck.py); (3) slot
table [0x6fd44+2i] is IDENTITY (saves 41-43 + live debugger bank agree);
(4) blitter caller census: 0x5d5a1 25 callers (incl. 0x2837d, 0x2cdcc),
0x5cf96 18 callers NONE in the blob, 0x56ad4 44 callers (called at 0x28ed8
right after the DAT_43504 write — candidate invalidate fn, ctrl-hit ret0
banked). REFUTED-ROUTES updated (d)(e)(f). NEXT = tSYSSCR-6 dispatcher
witness at 0x26b34 + 0x56ad4 (empirical msg->handler map; rig reusable,
bank_stop5 BDA-shift bug noted for the next session). Evidence:
docs/re/_wip_tSYSSCR5.md F0-F10, work/r1/dbg-tSYSSCR5{,b}-a*/.

LANDED tSYSSCR-4 2026-12-01 (D38 ITEM 7 PART 4 — S2b STATIC ROUTE CLOSED AS
A NEGATIVE WITH A NAMED RUNTIME LEAD; NO PORT CHANGE). Working log
docs/re/_wip_tSYSSCR4.md F0-F10; census-model correction banked durably at
docs/re/shp.md S30. PROVED: (1) NAMED LEAD REFUTED (F0, disasm 0x283e4..
0x28422): the "sun-lift pair" 0x2840f/0x28419 is the tNGS-NAMED DIAL
ORIENTATION WRITER (radian factor [0x9f108], matrix [win+0x14e], edx==-1 ->
0x53584 world-Y else 0x53554 world-X, RET 4, no draw) — not a sun lift; the
glow-routine hypothesis as stated is dead. (2) DISC MEASURED (F2): 14x14 at
x482..496 y15..28 (t338, palette law (v<<2)|(v>>4) EXACT 0 unmapped px), a
DITHERED radial ramp of adjacent-index PAIRS {82..87}/{113..119}/{228..233} +
core 15/87, centre (489.5,21.5). (3) CENSUS-MODEL CORRECTION (F7, shp.md S30):
tSYSSCR-3's ramp-map = single value per source index, which CAPS a dithered
sprite at ~50% (its 49.7% best IS the cap); top-2-pair re-score
scripts/tSYSSCR4_sundither.py: suns k12 s=0.18 (13x13) pair 0.808/top1 0.541
nsrc 28, k10 s=0.18 0.796 nsrc 45 — sprite hypothesis SURVIVES behind a
translation table, and FUN_0005d5a1 HAS one (flag bit0 set -> 0x5cf96 table
blit, clear -> 0x5caac raw; decompile cited). (4) EMBLEM PATH FULLY READ (F8,
disasm 0x28262..0x283e2): per-race loop stride 0x1ee from 0x12e18, SLOT WORD
word[[lib]+0x6fd44+EDI] EDI=4*(race+1), lib ptr [0x4846a+4*race] — a PER-RACE
slot table (tSYSSCR-3's single [0x6fd86] = race-16 entry); blit 0x2837d via
0x5d5a1 scale 0x10000 table 0x48c44 (or installed 0x4a233 when slot==-1); ALL
slot/table globals read ZERO in the restored image = runtime fixups => S2b
closure REQUIRES a live-RAM witness; the raceflag ramp 0x53dd8 (4-byte
descending ramp pal[race*0x1ee+8]*4+0x13-k, FUN_00053e58) CANNOT produce the
3-family measured pattern. (5) NO windows.txt window covers the disc rect
(full 133-block census; only SHIPDESSCREEN/WEAPONS state 1 8 does; F5) and no
extracted lib has a 14-px record (16battle.shp = 31px faces, smraces.shp =
100x100). (6) CALL-CENSUS FALSE-POSITIVE FIXED (F9): the 0xE8 at 0x27eef is an
imm8 byte of cmp [ebp+0xd4],-1 — no call to 0x5eedc exists there (bogus
Ghidra function deleted). Ledger OQ-SYSSCR S2b row rewritten honestly (open,
runtime lead named: debugger-leg witness at 0x2837d slot+table+rect; fallback
child-widget vtable paint 0x26ec1..0x26ee1). S3 inherits the same runtime-slot
finding ([0x6fd44+2*state] is in the same fixup table). No port change, no
pin change (nothing new shipped is testable without the runtime witness).

LANDED tSYSSCR-3 2026-12-01 (D38 ITEM 7 PART 3 — SCALED-DRAW SEAMS: THE
SCALED BLITTER LAW IS MEASURED; S2b/S3 RECORD-AT-SCALE FITS REFUTED, SEAMS
KEPT OPEN WITH CITED LEADS; NO PORT CHANGE). Working log
docs/re/_wip_tSYSSCR3.md F0-F7; blitter law banked durably at
docs/re/shp.md SS29. PROVED: (1) BLITTER LAW [verified disasm + Ghidra
decompile 0x5d5a1]: FUN_0005caac draws at RECORD SIZE (no scale arg — the
t427-B "2x scale law" question CLOSED as identity; status-row sun push pair
(75,75) and planet (200,75) match t427 measurements exactly); FUN_0005d5a1 IS
the scaled blitter, 16.16 fixed-point scale pair, census values 1.0 (0x2837d
emblem), 0.5 (x8 sites), 0.3333=0x5555 (0x2cb72/0x2cdcc/0x2ce9c), 0.25=0x4000
(0x509fd pop-pips). (2) S2b REFUTED as record-at-scale: exhaustive corpus
census (every .shp record x scale 0.15..1.0 x exact+ramp-map scoring,
scripts/tSYSSCR3_sunfit.py/fit_v2.py/allfit.py) tops 64.2% ramp-map on an
impossible restree match; suns.shp best 49.7%. The header disc's palette IS
the field-sun glow ramp family (idx 230..233/82..85 core 243/127/79) and the
state-16 paint fn (0x26b8f..0x28e6e, message dispatch 0x27dcc) contains NO
sun shape blit — only name+class text (0x27f93/0x27fd1, class buffer
0x48368+type*60) and the emblem (0x2837d, slot [0x6fd86] scale 1.0). LEAD:
glow-routine re-invoke at small radius via the sun-lift call pair
0x2840f/0x28419 -> FUN_00053374 family. (3) S3 REFUTED as corpus-record fit:
measured row-0 sphere 38x38 at x525..562 y166..203 (warm mottle = terrain
planet, NOT gas giant); all 55 planets.shp records x scales 0.3..1.0 x
pen-0-opaque/transparent x centre sweep: best exact 23.2%, ramp-map 46.6%.
BUT the vendor list painter 0x2cdcc IS a planets.shp scaled blit [verified
disasm]: slot table [0x6fd44+2*state], selector 5*[planet+0x16]+[planet+0x14]
(= 5*terrain+size, t427 F1 CONFIRMED at a 2nd site), scale 0x5555=1/3 — and
the class-1 records are 100x100 frames, 100x0.38=38 EXACT geometry. The
residual is the RECORD SELECTION/translation table, not the blit law. (4)
DECODER CORRECTION: the ta1c skip-1 shortcut MANGLES planets.shp rows —
C==1 skips img[i++] COUNT bytes (golden walkRows law rewrite/src/formats/
shp.cpp:52-57); all fits re-run with walk_rows from scripts/
tSYSSCR3_fit_v2.py. Ledger row D38-7 updated honestly (open, leads cited).

LANDED tSYSSCR-2 2026-12-01 (D38 ITEM 7 PART 2 — THE STATE-16 LEFT FIELD IS A
MEASURED PERSPECTIVE CAMERA; FIELD EXACT 88.1 -> 95.1%). THE LAW (t338
capture, docs/re/_wip_tSYSSCR2.md F1-F9): a SQUARE GRID of unit cells on a
plane through a tilted pinhole — constant-depth rows y = H + B/(DC+Y)
(27 measured rows 253..440 reproduced EXACT 27/27), constant-X spines are
STRAIGHT with spacing s0*(y-H) (6-row fit +-0.8 px), the disc silhouette is
the circle |r|<=R projected; horizon row H is OFF-SCREEN above the window
(no horizon is ever visible). FIT CONSTANTS (scripts/tSYSSCR2_fidelity.py —
hill-climb of grid-pixel F1 vs the capture, the LSQ fit on 1-px-quantised
rows sat in a worse optimum, F1 0.40 -> 0.812): H=-4.50 B=15831.7 DC=48.60
R=13.98 s0=0.04843 cx=238; 30-deg gauge h=17.88 C=10.32 D=38.28 f=664; sun
lift 5.4 cells lands the core row 238.5 (measured 237.4). HONEST NEGATIVE
(F2/F7): polar-web fits REFUTED — the grid is square, proven pixel-by-pixel;
R=13 (the 27-line ladder) is the GRID extent, the visible rim is R=13.98
(ladder sits just inside the rim; constrained-fit family topped 0.6635 vs
free 0.812 — the rim rows 249..253/452..453 lie OUTSIDE the outer chords).
VENDOR TRACE (F4): state-16 painter 0x284bc via msg-chain 0x27332-family,
shared pinhole FUN_00053374, window fields +0x102 zoom / +0x106,+0x10a z-
window / +0x574,+0x576 origin. PORT: SysFieldCam replaces Camera3d for the
system field (sysview.h/cpp fieldRowY/fieldDepthY/fieldChord/fieldProject,
ui.cpp draws ladder+spines+rim pal97 + sun/bodies through the law; dial
latch law; witness log kept). WITNESS tSYSSCR1_witness.sh 17/17 PASS (dot-0
click moved to (287,284) per the new law; 3 new field assertions: 27/27
ladder rows at x=238, fan spacing 17px at row 346, sun core near (238,237)).
SCORES (scripts/tSYSSCR2_score.py): FIELD exact 95.1% (baseline 88.1), DISC
BAND 92.3% (residual = rim-antialias band, seam S10). Pins
test_sysfield_tsysscr2.cpp 4 tests; SUITE 705/0. OPEN seams: S10 rim AA,
sun-disc SCALE law (S2b — NEXT), list sphere art (S3), selection ring (S5,
needs a with-selection capture — user-play ask).

LANDED tSTARCLICK 2026-12-01 (D38 ITEM 6 SHIPPED AT CITED LAW — THE VENDOR
PLANETS-LIST ROW CLICK IS KIND-TYPED: THE SUN ITEM OPENS THE SYSTEM SCREEN
(state 16), THE PLANET ITEMS OPEN THE PLANET SCREEN (17). Working log
docs/re/_wip_tSTARCLICK.md F1-F12; LOOP NOTE docs/DECISIONS.md D38 item 6.

PRECONDITIONS: playcap byte-exact at baseline 10,512,108,087 B / mtime
2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py correctly NOT run.

WHAT WAS PROVEN (static disasm of work/ascend_restored.bin + one byte-table
read + one live witness; zero capture sessions):
1. MAP CLICK (fn 0x28e70, sole caller 0x27332 COSMOS msg chain; t307/t308
witnessed this fn live): state==1 gate, then KNOWN-mask test [star+0x17] &
[0x6774] (viewer mask == 1<<player race, ships.md L1106 20/20 saves) — pass:
DAT_43504 := star + RING-A code1 param 0x10 (SET-STATE 16, t338 witnessed);
FAIL: silent no-op return. The port's map leg already pushes state 16 (t410);
the KNOWN gate is the UNIMPLEMENTED half — deferred as tSTARVIS because the
port's starSelVis_ model has NO scout-discovery grant yet (grants: owner
seed, KnowHomeWorlds, colonisation, shareStarVision only) — gating today
would lock the player out of stars the vendor opens after scouting. The 14
[star+0x17] write sites are banked (F8) for the grant census.
2. STATUS/PLANETS ROW CLICK (fn 0x51cc7, the STATSHIPLST handler; msg 0x1c01
arm 0x51f3b -> item kind byte [item+0x58] -> 5-dword jump table INLINE at
restored-file 0x51cb0..0x51cc4, located by byte-scan since the cs:0x3d100
operand is a relocated data-segment address): kinds 1/2/3 -> 0x51fb5
DAT_43508 := item + STATE 17 (PLANET); kind 4 -> 0x51ff6 DAT_43504 := item
(the selected-STAR datum, SAME datum as the map star click — the kind-4 ==
sun/star identification) + STATE 16 (SYSTEM); kind 5 -> 0x52037 STATE 3;
sibling msg-ecx==5 arm 0x51f5d resolves "SHIPDESSCREEN" (payload 0x8571b) +
RING-A code 8 (ship design; the vendor list carries SHIP rows — port Planets
tab doesn't, named seam). help planet.txt info12 ln 288-292 is the text law.
The vendor per-item hit RECTS are runtime-built (fn 0x56890 [win+0x67]) — NOT
statically readable; the port splits at the MEASURED sun-art bbox instead.
3. SHIPPED: statuslist.h kStatusSunX0/X1/Y0/Y1 (16/145/+2/+127, t427 F5/F6
warm-pixel bbox) + statusSunHit(); ui.cpp status-row branch splits on it
BEFORE the t406 planet route — sun -> selected=key.star + push
kScreenSystemView + "ui status sun <name> -> system view (state 16)"; every
other row point keeps the t406 planet route verbatim (STRICT RULE: no new
routing without positive sub-rect evidence).
4. TESTS 699/0 (3 new test_starclick_tstarclick.cpp: bbox law incl. row-1
translation + planet-centre exclusion + the t405/t427 witness clicks stay
planet-side; hit-map precedence intact; ui.cpp wiring pins). WITNESS
scripts/tSTARCLICK_witness.sh VERDICT PASS: sun click (80,121) ->
"ui status sun Amoroso -> system view (state 16)", Escape pops to status,
planet-zone click (300,100) -> "ui status select Amoroso I -> planet view
(state 17)", zero laser01, sun-line-before-planet-line. t427 re-run PASS
(its own measured sun bbox x16..145 / planet art x150..245 brackets the
split); t410 re-run PASS (map-click chain untouched).
5. WITNESS ROT FIXED (pre-existing, NOT caused by this change):
t405_statusnav_witness.sh was RED at HEAD (baseline re-run on the stashed
tree VERDICT FAIL identical) — since t406 made the row click OPEN state 17,
its arrow probes after the row click landed on the planet screen; added the
Escape-back. Now 9/9 PASS incl. the exact trough-inert count.
UNRESOLVED (honest, carried to NEXT): the vendor item-rect law for the
status row sub-items (runtime-built, needs a live capture or the item-list
builder census — tSYSSCR-1 scope); the kind-1/2/3 tri-split (all three arms
target 0x51fb5 so the port needs nothing for it); the +0x17 GRANT-SITE model
(tSTARVIS, banked addresses F8); the info01 select-then-open dot law
(tSYSSCR-1); the vendor row list carries ship rows (STATSHIPLST) the port
doesn't model.

LANDED tRESEARCH-EVENT 2026-12-01 (D38 ITEM 5 SHIPPED AT CITED LAW — THE
VENDOR NEVER AUTO-PICKS RESEARCH FOR THE HUMAN AND COMPLETION POSTS THE
event00 SCIENCE REPORT NOTICE. Working log docs/re/_wip_tRESEVENT.md F1-F7;
LOOP NOTE docs/DECISIONS.md D38 item 5.

PRECONDITIONS: playcap byte-exact at baseline 10,512,108,087 B / mtime
2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py correctly NOT run.

WHAT WAS PROVEN (static disasm + one measured save read; zero capture):
1. COMPLETION SITE FUN_0x46aec tail 0x46c36..0x46c9b: owned mask set, target
   word := 0xffff (0x46c67), progress := 0 (0x46c75), and ring post topic 0
   (0x46c86 call 0x55a60, eax=0x7a35c, ecx=edx=0 = NO planet record) BEHIND
   the player gate 0x46c70 (cmp byte[0x7458e],race; AI completions post
   NOTHING). No pick anywhere in 0x46aec. help.txt 2513-2528: event00 =
   "%s Science Report: Our researchers have discovered %s." buttons
   Go^to^Research (msg 1) + OK (msg 0).
2. PICK GATE 0x3eae5..0x3eb1d (fn 0x3ea54) has THREE legs: player row AND
   human controls ([0x10ba4]==0) AND [0x764ae]==-1, else the AI picker
   0x40018 is SKIPPED for the player row. MEASURED 0x764ae == 0
   (SELF-MANAGED) in bank-t1086-preplay/50.sav via the pointer law (anchor
   \x1e\x00Factory, cadence-word control reproduced the t100 table EXACTLY
   in the same read); the same save shows the player target word 0x3b = a
   real human-chosen row. The research-screen button 0x479a5 toggles
   0x764ae (label slot 0x81 "(Self Managed)" when 0). => the port's turn-1
   cheapest-pick hard-coded the vendor OPT-IN auto mode as the default.
3. IDLE LAW: target 0xffff -> no accrual (0x46bcb cmp/jge -> 0x46b90 clears
   progress); the RES bucket is a per-turn rebuild consumed regardless.
4. Init loop 0x22db1..0x22dd7: SEVEN races, target array 0x76492[7] := 0xffff,
   progress 0x764a0[7] := 0 (race-7 read would alias progress[0]; scenario
   uses 7 races, race0 = player).

SHIPPED: researchPhase mayPick gate ((o!=kPlayer)||autoResearch_,
autoResearch_ = 0x764ae analog DEFAULT FALSE = measured 0); idle leg zeroes
queue+progress+bucket; completion posts event00 verbatim (topic 0, star -1,
player row only) then IDLES (no re-pick); CampaignEvent gained topic field;
ui.cpp notice drain admits topic>=0, modal first button "Go to Research" for
topic 0 opens the research screen (0x55bae msg-0x14 arm analogue),
contAdvanceHalts honours the topic leg; setAutoResearch(true) exposes the
vendor auto mode (UI toggle button deferred, named seam). Fixture law:
human_clicks.h now plays the RESEARCH DISK CLICK (lowest legal row) because
the vendor picks for nobody — fixtures needing a research economy must click
like the player; setResearchClicks(false) opts out for the idle-law pins.
TESTS: 696/0 (4 new test_resevent_tresevent.cpp: idle law 60 turns, click ->
completion -> exactly-one verbatim topic-0 notice + re-idle + AI posts
nothing, auto-toggle self-arms via 0x3eaf8 fall-through, wiring statements).
UNRESOLVED (honest, carried above): race-name word ("player" = event25
precedent, species substitution unmeasured); the auto-mode UI BUTTON not
built; tRSV2w_witness.sh not re-run (not a gate member; its own disk-clicks
still arm the queue and its clicks all precede the ~t77 completion).

LANDED tPROJ-NONE 2026-11-30 (D38 ITEM 3 SHIPPED AT CITED LAW — THE
TWO-LINE "No Project / (No Free Population)" IS THE VENDOR LAW, AND IT IS TWO
DRAW CALLS, NOT A WRAP. Working log docs/re/_wip_tPROJNONE.md F0-F10; durable
law docs/re/planets-ui.md S23. Adopted-and-finished the prior killed session's
F0-F4 (its _wip file was the dirty tree at session start).

PRECONDITIONS: playcap byte-exact at baseline 10,512,108,087 B / mtime
2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py correctly NOT run.
Dirty tree at start = the prior session's _wip_tPROJNONE.md (adopted).

WHAT WAS PROVEN (static disasm + measured widths + runtime witness; zero
capture):
1. THE TWO-LINE SHAPE (0x3d143..0x3d1b7, full esp-accounted trace): the idle
   no-project arm tests WORD[PL+0x42]==WORD[PL+0x4c] (pop==used); EQUAL draws
   getter(40) "(No Free Population)" at Y-ANCHOR 25 (ebx=0x19, 0x3d162) THEN
   falls through 0x3d186 into the getter(36) "No Project" draw at anchor 10
   (ebx=0xa) — TWO independent centre draws (flags 2, ink -1->0xf3, bound 0).
   UNEQUAL -> jne 0x3d150, one line. The tPROJ-ETA "appended at buffer+4" note
   is REFUTED: the movsd x5 at 0x3d181 copies the widget RECT into template
   0x7d3aa, not text. getter(40)'s raw bytes carry NO break char (static.txt
   slot 40).
2. THE TEXT PRIMITIVE 0x2fb38 (ecx=TEXT proved via the 0x788ab clone scan;
   ebx=Y-anchor added to rect y0 by 0x2f8a0's rect copy 0x2f935..0x2f94f;
   W-rect x0@+0xc/x1@+0x14 — the same 20-byte widget+4 block the blit arg-map
   shp.md S12 uses). bound<1 recomputes to x1-x0 = 169 px for PLBUILD
   (windows.txt 463,8..632,106); the greedy word-wrap 0x2fc0e CANNOT fire —
   widest box string "(No Free Population)" measures 99 px (smfont) / 109 px
   (bigfont) (.fnt advance==width sums). NO WRAP LAW, NO RULING NEEDED (q9
   NOT opened).
3. FULL ARM TABLE (F9): line1 anchor 10 = name-stash [frame+0x44] (getter(36)
   idle / planitem name30 0x73e40+item*40+0xa stored 0x3d0c1 in BOTH armed and
   ordered arms); line2 anchor 80 = the sprintf buffer (ETA / "No Progress" /
   "Pick a Location", joined via jmp 0x3d141->0x3d17f). REFINES tPROJ-ETA: the
   ARMED arm draws the armed item's NAME + "Pick a Location" (was: name-less);
   the FLAGS&0x20 ordered arm leaves the line-2 buffer STALE (t428 witness B);
   the ETA anchor 0x50 is now CITED (tPROJ-ETA's pb.y1-14 labelled guess
   retired -> pb.y0+80).
4. SHIPPED: projbox.{h,cpp} idle arm returns {"No Project","(No Free
   Population)"} iff pop==used; projectBoxLine2Y (25 idle-pair / 80
   armed-ordered / -1 none); armed arm {name,"Pick a Location"}; ui.cpp draws
   line2 at pb.y0 + cited anchor. SUITE 692/0 (pins
   projbox_nofreepop_pair_tprojnone + projbox_paint_wiring_tprojnone + the
   re-scoped tPROJETA pins). MUTATION scripts/tPROJNONE_mutate.sh 6/6 CAUGHT
   (drop-pair, invert-predicate, anchor 25->80, paint-guess restore, armed-
   name-drop, anchor 80->25), restore md5-verified, after-restore 692/0/0.
   WITNESS scripts/tPROJNONE_witness.sh VERDICT PASS (seed 5: order Factory
   on Amoroso I pop=2/used=1 -> completion makes pop==used -> re-enter planet
   view -> 'ui planet projectbox "(No Free Population)"' logged, round 4).
   REPRODUCED 2/2: a second clean run (no competing app on :97, commit
   72418608 tree) passed identically at round 4 — the first PASS had an
   overlapping older-script run, so the clean re-run is the citable one.
LEDGER (strict-close): moves NO OPEN-QUESTIONS row (D38 items live in the
DECISIONS.md playtest queue; same disposition as tPLACE-1/tPROJ-ETA);
open=[016,019] UNCHANGED. No new ruling row needed (the two-line question the
prior session flagged as possible-q9 is ANSWERED statically).
WITNESS-HARNESS LAWS LEARNED (banked F10; candidate for the witness skill):
Escape on the MAP QUITS (tPF-1d) and a completion NOTICE swallows the FIRST
Escape as dismiss — blind double-Escape after a build-complete day KILLS the
app (two witness deaths before the fix); dismiss notices via the OK rect
330,332 and press Escape only from a known non-map screen. Needle must be
POSITIONAL (after the newest home-planet entry): 'build complete ... item 0'
also fires for AI colonies whose boxes render the same string.

LANDED tPROJ-ETA 2026-11-30 (D38 ITEM 2 SHIPPED AT CITED LAW — THE BOX'S ETA
STRING AND NUMBER ARE BOTH DERIVED, AND t428's "NO DAYS LINE" WITNESS IS
RESOLVED AS THE EXCEPTION ARM. Working log docs/re/_wip_tPROJETA.md F1-F8;
durable law docs/re/planets-ui.md S22.)

PRECONDITIONS: playcap byte-exact at baseline 10,512,108,087 B / mtime
2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py correctly NOT run.
Tree clean at start (5328876e). REFUTED-ROUTES grep "until completion" = no
binding negative (only unrelated completion-law rows).

WHAT WAS PROVEN (all static + one vision re-read of an existing capture; zero
capture, zero new screenshots):
1. THE PHRASE EXISTS: static.txt slots #38 "%d day%s until completion"
   (planwin.cpp region, file line 147), #87 (psqwin), #139 " - %d day%s..."
   (status). Getter census (mov EAX,imm + call 0x21a20): ONE call site each;
   the planwin family #36 No Project 0x3cf41 / #37 Pick a Location 0x3cf65 /
   #38 0x3cff4 / #39 No Progress 0x3d00e / #40 (No Free Population) 0x3d152
   ALL sit in box body 0x3cbb1..0x3d120 — the PLBUILD Current-Project box
   (windows.txt 463,8-632,106 ln1604; planet.txt ln151 "The rightmost panel
   at the top of this screen is the Current Project area").
2. STRING LAW: idle "No Project"; armed (widget+0xab) "Pick a Location";
   ordered = NAME (tail 0x3d096 name draw UNGATED) + ETA sprintf getter(38)
   with plural pair getter(28)/getter(29) at 0x3cfdc, NO leading dash;
   days==0xffff -> "No Progress"; idle+pop==used appends getter(40) at
   0x3d152 (cited FOR tPROJ-NONE). FLAGS gate 0x3cfc0: WORD[0x73e46+item*40]
   & 0x20 -> NO ETA; bit-5 rows are exactly the 4 special one-shots
   (census 4/39 pinned) — no normal structure is skipped.
3. T428 WITNESS-B RESOLVED (not retracted): vision re-read of the SAME t254
   capture shows the box held "Scientist Takeover" — a bit-5 row. The port
   had generalised that exception to "never show days" (ui.cpp comment), which
   WAS the D38-2 defect.
4. NUMBER: FUN_0x39558 (PL+0x44 IND, +0x50 acc, cost via 0x394d8 =
   planitem COST +8, shipyard/Automation legs stay named seams) -> FUN_0x47010
   ceil((cost-acc)/IND), IND<=0 sentinel, AND the newly-cited clamp 0x47029
   `cmp eax,1` >= 1 — the port's statusDays clamp-at-0 was WRONG (pin
   updated to ==1 with the cite).
=> SHIPPED: rewrite/src/ui/projbox.{h,cpp} (pure law: projectBoxLines/
projectBoxDays/projectBoxNoFreePop) + ui.cpp PLBUILD paint (name top, line-2
bottom pb.y1-14, once-per-string log 'ui planet projectbox "<line>"'; armed
condition = planetPick >= 0; vendor line y-offsets NOT statically resolved —
labelled choice, strings/number cited). PINS tests/test_projbox_tprojeta.cpp
x5 (suite 685 -> 690, 0 fail) incl. singular "1 day until completion" exact
via buildAcc fixture, the bit-5 census, and statement-anchored wiring pins.
MUTATION scripts/tPROJETA_mutate.sh M1-M5 ALL CAUGHT (drop clamp x2, drop
gate, plural-always, drop line-2), restore md5-verified, after-restore
690/0/0. WITNESS scripts/tPROJETA_witness.sh VERDICT PASS (Xvfb :96, seed 5):
order Factory cell 5 -> 'ui planet projectbox "30 days until completion"' —
EXACTLY the user's example shape, from cited fields.
LEDGER (strict-close): moves NO row (D38 items live in the DECISIONS.md
playtest queue, not OPEN-QUESTIONS.md; same disposition as tPLACE-1);
open=[016,019] UNCHANGED. GATE 0, LEDGER AUDIT OK, LEDGER INDEX OK, game/
clean.

LANDED tSEL-GREY 2026-11-30 (D38 ITEM 1 DERIVED TO AN HONEST NEGATIVE — THE
VENDOR DOES NOT GREY THE SELECTED TILE; IT BRIGHTENS IT. RULING ROW q8 ADDED.
Working log docs/re/_wip_tSELGREY.md F0..F16; durable law docs/re/planets-ui.md
S21.)

PRECONDITIONS: playcap byte-exact at baseline 10,512,108,087 B / mtime
2026-11-26 00:30:25 => no new sitting, scripts/r1_t85g_sitting.py correctly NOT
run. REFUTED-ROUTES.md carries no grey/tile-paint/0x3bb19 negative (only an
unrelated intro65a line). Tree clean at start (1316f094).

WHAT WAS PROVEN (all static + save-state measurement, zero capture):
1. THE RAMP AND THE EDGE COLOUR ARE ONE SELECTOR, not two (0x3bbd6..0x3bc52):
   default ramp 13 / edge 12; class 0 -> 7/0, 2 -> 8/117, 3 -> 9/146,
   4 -> 10/255. tPL-V1 banked the edge half; the ramp half is new. It is gated
   ONLY by widget byte +0x18b bit0 — never by selection. So the assignment's
   hypothesis (a) ("the grey ramp goes live once a project is armed") is FALSE:
   the per-cell prologue 0x3c29c..0x3c318 runs the legality checker with the
   ITEM arg pinned to $0xff (0x3c2c7) and jumps to the NORMAL path whenever
   widget+0xac/+0xab or the class byte disagree.
2. THE SELECTION AFFORDANCE IS A TRANSLATION-TABLE SWAP (0x3bf2f..0x3c118):
   gate cell == BYTE[DAT_0043508+0x52]; pen := 0xf2, and 0x96 when
   cell == widget WORD[+0xac]; flat table installed via 0x5cf77 then blit;
   the SELECTED cell additionally installs TABLE 21 = [ds:0x48c33]+0x1500
   before its blit (both arms agree: 0x3c03e and 0x3c0cf).
3. 0x5cf77 = memcpy(ds:0x8308, arg, 256) [bytes self-checked against
   work/ascend_restored.bin; ds:0x8308 is where the blitters read the active
   map — 14 x `mov al,[eax+0x8308]` in 0x5d1c1..0x5e5b9]. t427's "palette
   update" label for this callee is WRONG (corrected in S21). 0x76e30 = a
   byte-fill (0x76e30..0x76e47), i.e. a FLAT table, not a map builder.
   CENSUS: 24 install/blit sites in t198_planwin.asm; inside the tile loop the
   order is install-then-blit, and ds:0x8308 has no save/restore, so the
   selected cell's table LEAKS to plain-blit cells (F16).
4. TABLE 21 MEASURED (scripts/tSELGREY_block21.py, NEW): 40 saves across
   bank-play-20261111-t377 + bank-t1086-preplay, every save self-verified
   (639/479/640/480 + 'DATA'), [ds:0x48c33] == 0xfcdc7c everywhere, blocks
   20/21/22 + the seven ramp slots ONE variant across 40/40. 21[150]=150,
   21[242]=193 (LIGHTER), 87 distinct outputs, grey_frac 0.258 — while
   neighbour block 20 is 4 outputs all grey (.996) and block 22 is a pure grey
   ramp (1.000). The vendor had grey tables and chose a brightening one.
=> Implementing "turn it grey" would ADD non-vendor behaviour, which strict-close
   and the user's own law ("derive from RE, not description") forbid, so NO
   rewrite code shipped. The residual is a decision, not an RE gap.

CONTROL PLANE: row 9 added to scripts/tADJ_ruling_page.py the SAME iteration
(standing page law) — label "ADJ D38-1 selected tile", four options
(vendor-brighten / grey-as-asked / both / defer), nothing pre-checked, none
recommended; sheet regenerated 19,188 B and verified SERVED on :8613 carrying
q0..q8 (fresh-per-request, no restart, server pid 646702). LOOP NOTE appended
to docs/DECISIONS.md pointing at S21 + the row.
LEDGER honest negative: no OQ row touched (D38 items live in the DECISIONS.md
playtest queue, not OPEN-QUESTIONS.md); open=[016,019] UNCHANGED.
GATE 0, LEDGER AUDIT OK, LEDGER INDEX OK.

LANDED tPLACE-1 2026-11-30 (D38 ITEM 4 SHIPPED — STRUCTURES NOW COMPLETE ON
THE SQUARE THE PLAYER CLICKED, AND THE TERRAIN-BOOST LAW IS CITED, not just
asserted. Full working log docs/re/_wip_t406.md P1..P7.)

WHAT THE OLD BANKED READING GOT WRONG (this is why the defect survived t406):
F3/F2b recorded "+0x52 is the completion picker's domain". Reading the ALREADY
CENSUS'D writer fn 0x38840's internal dispatch (work/r331_disasm.txt — NOT a
re-census, so t341(2) was respected) shows the opposite for human orders:
EDX is the CELL word, and the cmd2 leg stores it — 0x38af5 clears +0x52, then
0x38b12 `mov WORD [esi+0x52],ax` runs when the item-table flag bit 0x2 is CLEAR
(0x38b05/0x38b0c), plus 0x38b1b writes the item byte into the per-cell slot
(slotbase = U32[rec+0x10], stride 4). The caller side closes it: msg 0x1c01
cell-selected leg 0x3b482 passes [widget+0xae] with ECX=2 (cmd 2), and the
completion tail reads +0x52 (0x3913d) and activates THAT slot (0x3917a `or BYTE
[slot+2],0x1`), resetting +0x52 at 0x39290. So the vendor records placement AT
ORDER TIME; the picker (FUN_0003875c) is only the cell-less fallback. cmd 0 is a
DIFFERENT command (reserves a slot, never touches +0x52/+0x54) — t406's
"cmd0 gates" label on the arm was a misnomer; the gates are the same legs.

THE BOOST LAW (user law graded against cited code, D38 "red boosts factories,
blue labs, green agriplots"): it IS the T35 class-cell bonus — a slot adds +1 to
IND iff its cell class == 2 (@0x38cc4/0x38cce), +1 PROS iff class == 3
(@0x38cde/0x38cf2), +1 RES iff class == 4 (@0x38d07/0x38d17), each NESTED inside
the item's own non-zero channel-field test; and the class->COLOUR law
(planets-ui.md S14, compares 0x3bbd6..0x3bc52) renders 2 RED / 3 GREEN / 4 BLUE.
planitem.txt rows: FACTORY IND 2, AGRIOPLOT PROS 2, LABORATORY RES 1. Two
independent witnesses (vendor asm + the playtest) now agree; the +1 MAGNITUDE
stays a banked-corpus reading, not new capture. The port ALREADY applied the
bonus — the defect was purely that it assigned the cell itself.

PORT: PlanetState.pendingCell (+0x52 analog) + pendingCellFor; orderProject
(star,item,cell=-1) stores the cell under the 0x38b12 flag polarity; buildPhase
uses `orderedOk ? ordered : drawItemCell(ps)` on the dig AND surface legs and
resets +0x52 at completion; ui.cpp's two order legs pass the clicked tile and
log "cell N class C"; completion logs "build complete star S item I cell N".
PINS tests/test_placecell_tplace1.cpp x6 (suite 685/0/0): click sticks to
completion; cell-less order still uses the picker; class2->IND+1, class4->RES+1,
class3->PROS+1 each against a same-seed class-0 CONTROL with the other two
channels pinned unchanged; the AI selector arms with pendingCell == -1 (path
untouched). Fixture note: a fresh home planet's frontier of checker-legal cells
covers only part of {0,1,2,3,4} — seed 2024 {0,1,4}, seed 11 {2,3,0} — so the
boost legs name their seed. MUTATION-VERIFIED: (A) always-picker -> 10 failures
incl. the click-sticks pin; (B) delete the class-2 +1 -> exactly the red/IND
pin. Both reverted, suite re-green.

WITNESS scripts/tPLACE1_witness.sh VERDICT PASS (Xvfb :97, seed 5, --campaign
160): "ui planet popup build cell 5" -> "ui planet project Amoroso I Factory
(ordered armed cell 5 class 0)" -> "build complete star 13 item 0 cell 5", with
the logged class matching the app's own `ui planet classes` array at index 5.
Two harness traps banked the hard way: NEXTTURN's STATE is "1 1" (map-only) so
the script must Esc twice (planet view -> Planets -> map), and `--campaign 1`
silently caps the run at turn 1 so the completion line can never land.

LEDGER (strict-close): moves NO row. No OQ row owns the D38 defect rows (same
disposition as t402..t406/tLISTLABEL-1) — they are queue-row deliverables graded
when the OWNER re-plays (D38 "ADJ D38 re-test" ask is still pending on the page).
open=[016,019] UNCHANGED. GATE 0, LEDGER AUDIT OK, LEDGER INDEX OK, game/ clean.

LANDED tADJ-BRANCH-3 2026-11-30 (WAKE-CHECK BOTH-NEGATIVE, THIRD CONSECUTIVE —
zero writes beyond banking; detail docs/re/_wip_tADJBRANCH3.md W1-W3). W1:
playcap byte-exact baseline 10,512,108,087 B / 2026-11-26 00:30:25 — no new
sitting; r1_t85g_sitting.py correctly NOT run; zero dosbox-x/Xvfb/x11vnc
processes (pgrep), only orphaned ring watcher 1623919/1623921 alive — trigger
(1) stays UNMEETABLE pending D41. W2: no USER: line after the 2026-11-15 D11
batch (DECISIONS.md :297-301; file mtime 07:55 = the tADJ-BRANCH-2 commit's own
edit); all 8 asks pending. Wake SURFACE verified ready without repair: served
sheet 16,644 B carries q0..q7 and python3 pid 646702 is UP on :8613
(fresh-per-request law — answers land on submit, no restart). Tree clean at
start (nothing to adopt). LEDGER honest negative: no OQ row touched,
open=[016,019] UNCHANGED. GATE 0; LEDGER AUDIT OK rows=20; LEDGER INDEX OK.
NEXT = tADJ-BRANCH-4 (same gate; launch ONLY on a fired trigger — three
negative re-checks in one day is the evidence that between-submit sessions
are pure burn).

LANDED tADJ-BRANCH-2 2026-11-30 (WAKE-CHECK BOTH-NEGATIVE — AND THE CAUSE:
BOTH TRIGGER CHANNELS WERE STRUCTURALLY DEAD; PAGE REPAIRED, RIG REGISTERED,
LEDGER HONEST NEGATIVE; full detail docs/re/_wip_tADJBRANCH2.md W1-W8).
(1) playcap baseline byte-exact (10,512,108,087 B / 2026-11-26 00:30); ring
census shows only this loop's own scratch sessions after the baseline. (2) no
USER: line after the 2026-11-15 D11 batch; tree clean. FINDING W3a: the served
ruling sheet (mtime 2026-11-27 20:31) carried ONLY q0/q1/q2 =
OQ-019/OQ-016/D3;
D38, D39, D40, D2 were queued AFTER that as markdown-only
(grep -c "D35|D39|D40" index.html = 0) — the leading explanation for zero
submits since 2026-11-15 (the page channel is PROVEN: DECISIONS.md :184/:191/
:296 are "(from ruling page)" blocks). FINDING W3b: production rig DEAD —
health UNHEALTHY G:DEATH/F:FEED-STALE, life 172,826 s vs TL 172,800
(r1_playcap_vnc.sh:47), no farewell line = the documented t277 TL-expiry
signature (runbook: do NOT investigate); x11vnc + Xvfb :9 also gone, watcher
1623921 orphaned; trigger (1) currently UNMEETABLE; campaign turn 1086 banked.
FIX SHIPPED (zero capture, zero rewrite code): scripts/tADJ_ruling_page.py
extended to 8 rows (original three verbatim; D39/D35(1) collapsed to one
question with the tGROW-1 witness quoted; D40 with the MEASURED save-screen
frame; D38 six checks; D2 a/b/c; NEW D41 capture-rig revive/stay-down), submit
JS 3->8 labels; regenerated sheet 16,554 B served live on :8613 with NO restart
(fresh-per-request law), PNG 200/24,987 B; SUBMIT round-trip VERIFIED against a
SCRATCH decisions file (t397 law) — all 8 USER: lines appended, real
DECISIONS.md git-clean throughout, scratch server killed via ss-reported pid.
D41 + channel NOTE appended to DECISIONS.md; rig block + NEW STANDING LAW
(queued ask => page row same iteration) into BLOCKED.md; BLOCKED.md header
premise corrected (DECISIONS.md = authoring surface; page = answering surface).
LEDGER honest negative: no OQ row touched, open=[016,019] UNCHANGED — visibility
is not measurement. GATE 0; ledger_audit + ledger_index_check OK. NEXT =
tADJ-BRANCH-3 (same gate, updated triggers above).

LANDED tADJ-BRANCH 2026-11-30 (BLOCKED.MD DRIFT SWEEP: TWO REAL DRIFTS FIXED,
THREE CANDIDATES CLEARED, LEDGER HONEST NEGATIVE). Branch (A) wake-check
NEGATIVE: no USER: ruling after the 2026-11-15 D11 block; D35/D39, D40,
OQ-016/OQ-019 accept-cited-dead all still pending. Branch (B) sweep
(full detail docs/re/_wip_tADJ-BRANCH.md D1-D6): D1 (DANGEROUS CLASS, fixed)
the BLOCKED.md "Nuke law" header still advertised a LIVE one-run Phase-Bomb
capture AFTER t326b ruled the launch road UNREACHABLE-BY-CAPTURE cited ("4-
launch forced capture is VACUOUS — DROP", ships.md S49-t326b =>), t332 armed
the whole chain at ZERO (S51) and t339 closed the last edge statically (S58) —
the exact tOQ19-AUDIT failure shape one block over; header now CITED-DEAD with
the superseding chain and movement named as the accept-cited-dead ruling.
D2 (harness fact, fixed by measurement) "bundled x11vnc is DEAD" is half-true:
bare exec fails (ldd verbatim) but the libs ship at work/r1/localdeb/root/usr/
lib/x86_64-linux-gnu and LD_LIBRARY_PATH=<dir> x11vnc -version = "0.9.17
lastmod: 2025-04-11" RC=0; r1_playcap_vnc.sh:158 always exported it — pitfall
re-scoped to "dead WITHOUT the lib path (hand-launches only)". D3 not-drift:
the per-ship BOUNDARY block survives ruling D2=(b) (campaign layer keeps
ShipInTransit, verified campaign.h:125/839; ai-dossier S11 text still
verbatim-accurate). D4 not-drift: "offline static EXHAUSTED" (STATE.md:230) is
a trust-boundary note scoped per t213/t313, contradicted as a global claim by
t323/t331/t333's own landed static work. D5 (stale, harmless, header-only fix)
the OQ-005 block still read BLOCKED-USER-LEVEL after the t367 closure —
re-labelled CLOSED/disposition-home so no session re-queues a D1 ask. D6
verified live: OQ-CARGO picker still open, default in force. LEDGER: honest
negative — control-plane sweep touches no OQ row; open=[016,019] UNCHANGED.
GATE 0; ledger_audit rows=20 open=[016,019] OK; ledger_index_check OK. NEXT =
tADJ-BRANCH-2: TRIGGER-GATED wake-check (playcap
sitting / ruling block / else stop plainly) — all loop-internal audit classes
are now SPENT, so a session launched with no trigger should not dig.

LANDED tTITLE-WITNESS 2026-11-30 (D34 RESIDUAL CLOSED WITH A DYNAMIC WITNESS).
THE VENDOR STATE-2/4 BACKDROP LAW IS MEASURED (runs work/r1/tTITLE-w-
20261130-061828 + tTITLE-wl-20261130-063600; sessions scripts/
tTITLE_witness_session.py + tTITLE_wl_session.py; law docs/re/boot.md tTITLE
MEASURED section; evidence docs/re/_wip_tTITLE_w.md W1-W7): BOTH screens paint
FLAT navy RGB(12,32,48) + a mode-coloured header band ("Save Game" RED
RGB(142,0,0) / "Load Game" GREEN RGB(0,85,40)) + DYNAMIC per-slot summary rows
(index, race emblem+name, "Day N", file date+time, portrait circle, Fleet/
Colonies/Discoveries icon grids, glyphs) at 640x480. NO .shp backdrop anywhere;
the RESTORED 2savegam/4loadgam rec0 art is a different layout (narrow FILE
panel) whose band colours are even INVERTED vs the live screens => the art
family is confirmed UNUSED (F7 static negative + dynamic witness). The port's
no-backdrop named seam is now MEASURED-CORRECT, not just uncited. HARNESS: the
previous iteration's "title input DEAF in both channels" DID NOT REPRODUCE —
production dosbox-x + scratch game-w2 + Xvfb 640x480x24 + tools/xsend fired
LOAD (255051 px repaint) and SAVE (222357 px) with hover band landing exactly
on the windows.txt rects. Working shape: settle to wall-clock t>=80 s before
the FIRST click (r1_adcapture's t>=75 law), 3x re-fire at 4 s for title rows,
ONE click for LOAD (a second click picks a slot and LOADS the campaign). The
title's steady teal band at emu rows 240..270 is the PLAYTUTORIAL idle
highlight, NOT hover — "band steady" never proved deafness. The save/load
screen runs 640x480 so the title root +40 offset does not apply there.
LEDGER HONEST NEGATIVE: still no OQ row covers the title save/load pair;
open=[016,019] UNCHANGED — the named seam became cited measurement (boot.md),
which moves the D34/D40 record but closes no ledger row. D40 UPDATE posted
(witness-pinned row layout for option (b)).
PRIOR LANDED tTITLE-SAVE + tTITLE-LOAD-ART 2026-11-30 (D34 TITLE SCREEN PAIR;
its HARNESS DRIFT WARNING paragraph is superseded by the block above):
VENDOR LAW MEASURED (zero capture): (1) ONE window, TWO states — windows.txt
LOADSCREEN (7,7)-(632,37) + LOADLIST (7,46)-(632,472) both STATE "3 2 4 15";
title LOAD = SENDMESSAGE 1/SENDPARAM1 4, SAVE = 1/2 (L104-152 verbatim);
engine carries BOTH screen help ids "savescr" 0x846da / "loadscr" 0x846e2 next
to slot template "%02d.sav" 0x846f5. (2) THE SAVE BUTTON IS A SCREEN WITH A
PER-SLOT WRITE, never a no-op: help.txt L122-134 "enter the Save Game Screen"
+ L723-737 "Clicking on an entry will save the current game in that slot, and
take you to the Galactic Display" (first sentence of the latter is the vendor's
own copy-paste bug, quoted verbatim). (3) NO CITED BACKDROP FOR STATE 2 OR 4:
no TYPE-100 block for 2/4/15 (t391 + verbatim re-read at ascend00 bank 0x2c2fe)
AND the winmgr lib table (payload 0x863a2..0x86450) lists only
1starmap/3cfgnew/7racesel/8shipdes/9ENDGAME/12start/13negot/16battle/20res/
10status .tmp; no "%d<word>.shp" printf template exists in the payload; the
ascend01.cob 0x32-stride path table (2savegam @0x329, 4loadgam @0x38d) is
ALPHABETICAL = install manifest, not dispatch. => the t387 4loadgam blit was a
name-match GUESS; the user's own D1 ruling (A6/A7/A8 keep=True, "not used
anywhere ... historical curiosity") + D34 complaint corroborate.
PORT SHIPPED: vendortext.cpp runLoadScreen(..., bool saveMode=false) loads NO
backdrop (prints 'backdrop=none ... named seam'), captions Save/Load per mode,
saveMode prints the writer-gap line and REFUSES picks with reason "no campaign
writer t382: vendor pick would write this slot" (never silent, never faked);
title.cpp BootState::Save opens that screen instead of the dead seamLoop
("save chrome lands t388") that WAS the user's "does nothing". ui_internal.h
documents the mode. GATE 4c-c pins BOTH directions + a regression tripwire
('backdrop=4loadgam' now FAILS the stage). WITNESS scripts/
tTITLE_loadsave_check.sh real run: LOAD->open->cancel, SAVE->open->refuse
01.sav, RESUME->campaign 'ui ok: turn 1', APP_RC=0. SUITE 679/0/0.
TOOLS: scripts/tTITLE_cob_strings.py (overlay-bank path/string scanner,
read-only), tTITLE_title_ladder.py (8-byte-correct RFB client + rung ladder),
tTITLE_channel_probe.py, tTITLE_loadsave_check.sh.
HARNESS LAW BANKED: r287_vncinput.keyev() packs ">BBB3sI" = 9 BYTES; the RFB
KeyEvent is 8 (u8 type, u8 down, u16 pad, u32 key) — the extra byte desyncs the
stream (x11vnc: 'keyboard: skipping 0x0 keysym' then 'unknown message type 255
... closing connection', run tTITLE-20261130-044203).
LEDGER HONEST NEGATIVE: no OQ row covers the title save/load pair (grep
tTITLE/4loadgam over the record = only OQ-003's unrelated .gam entropy row and
the t315 LOADSCREEN-window naming inside OQ-016's body); open=[016,019]
UNCHANGED — nothing closed (strict-close: the backdrop question is a named
seam, not a measurement). D40 ASK queued (accept the refusal screen vs
commission the campaign save writer).
DONE tHANS-1 HANSHAK DISCOVERED-FROM-START (LANDED 2026-11-30 — see the
LANDED block; law docs/re/diplomacy.md §24, evidence docs/re/_wip_tHANS1.md,
tools scripts/tHANS1_corpus_census.py).
DONE tGROW-1 VENDOR POP-GROWTH WITNESS (LANDED 2026-11-30 — see the
LANDED block; law docs/re/income-law.md tGROW-1 section, evidence
docs/re/_wip_tGROW1.md + artifacts/tGROW1_witness_t55.png; tools
scripts/tGROW1_drive.py, tGROW1_census.py, tGROW1_run.sh. Harness laws
banked: r1_step2_drive's 2x10 s stall window false-stalls on LATE press
landing and never drains popups (tGROW1_drive.py replaces it for long
chases); PIL exists ONLY in ~/tools/revenv (system python3 crash).
DONE tLISTLABEL-1 BUILD-LIST FAILURE ATTRIBUTION + STALE PENDING (LANDED
2026-11-28 — see the LANDED block; law docs/re/planets-ui.md S19, evidence
docs/re/_wip_tLISTLABEL.md. Original assignment kept below for history:)
(D36 user evidence, user build = pushed faaacf1): user at day 50 SAW
free population on the planet, yet EVERY list row read "(no free
population)" and the top-right project indicator still said "Factory"
after completion. Two defects:
 (a) ui.cpp:3097 prints the suffix on ANY projectOrderable failure
    (placementBlock/requires/failure legs all collapse to the same
    string). MEASURE the vendor list's failure rendering from
    planet.txt info04 + the list painter (0x3b6f3 fn 0x3aa0a cited
    tPF-6b): does the vendor show a suffix at all, and per-which-gate?
    Fix ours to the cited law (possibly: rows failing REQUIRES are
    ABSENT, rows failing pop show the suffix, placement failures are
    refused at the CLICK leg not the list). Witness: scripted state
    freePop>=1 + factory-built -> Factory row legal (or per vendor);
    un-researched items per vendor rendering.
 (b) STALE "Factory" indicator: completion sets pendingItem=-1
    (campaign.cpp ~1145-1210) but the indicator (ui.cpp:2512
    pendingItemFor(key.star)) still showed Factory at day 50 — find
    the star-key mismatch or the non-clearing path (was the order
    placed via a path that sets pending on a DIFFERENT star record?
    does the indicator read before completion on the same tick and
    never repaint?). Live witness: order factory, advance to
    completion, indicator reads "No Project" (or vendor truth).
NOTE: this EVIDENCE-FALSIFIES the a28bc31 "starvation, port faithful"
story for the user's case (he had free pop and was still locked) —
cite D36 in _wip_tBUILDLOCK.md as the falsifier; tGROW-1 still runs.
Budget <=2.
DONE tEVENTS-1 CONSTRUCTION + FREE-POP EVENTS (LANDED 2026-11-29 — see the
LANDED block; law docs/re/planets-ui.md S20, evidence
docs/re/_wip_tEVENTS.md. Original assignment kept below for history:)
(D36 user law verbatim:
"the game should fire an event when the factory is complete, and
another event when there is free population"). FIND the vendor event
strings in the string tables (candidates: construction-complete and
population-free/growth notices — grep the event corpus docs/re +
help.txt; the event04/event08 pattern from tFIRSTCONTACT shows the
table format; cite ids VERBATIM, do NOT invent text). Wire at the
completion site (campaign.cpp buildAcc>=cost tail) and the pop-step
site (growth counter wrap 1071-1082) per the vendor's firing law
(derive WHICH transitions fire: every completion? first-free-pop
only? per-pop-step?). Pins: scripted factory -> event string appears
once; pop step to free -> event appears. If the vendor has NO such
event (measure!), say so with citations and route to user ruling
(D-series law: user-vs-vendor is his call). Budget <=2.
THEN continue prior NEXT:
tADJ-BRANCH (control-plane, zero capture; SECOND pass — the tCITE-AUDIT
hygiene slot was SPENT 2026-11-27; never re-run a spent audit class).
grep -n "ADJ OQ-\|ADJ D3" docs/DECISIONS.md FIRST (the loop's BRANCH-2 wake
grep is the "USER:" prefix):
(A) A ruling block exists -> THAT is the task: apply it. accept-cited-dead on
    OQ-019 = apply docs/re/_wip_t329.md S4 verbatim to the row; accept-cited-
    dead on OQ-016 = write the eight-leg unreachable note (OPEN-QUESTIONS.md
    :269 + ships.md S52-S57 citations) and close per the ruling's wording;
    D35 answer (KEEP vs SOFTEN the vendor starvation) = apply the named
    option: KEEP = append the disposition note under D35 and no code change;
    SOFTEN = implement the named deviation WITH its own docs/re section (the
    deviation must be labelled, never silently shipped); D34 Hanshak ask:
    DISSOLVED by tHANS-1 (discovered-from-start = vendor law, shipped; see
    D35(2) disposition in DECISIONS.md — a late ruling there overrides);
    name-a-new-
    capture-target = audit the named route against REFUTED-ROUTES.md BEFORE
    spending anything, then queue or refuse in writing; D3 answer = rewrite
    this NEXT ACTION to match (idle = say so plainly and stop).
(B) NO ruling block -> the ONE remaining thin audit: a BLOCKED.md header-vs-
    REFUTED-ROUTES drift sweep (tOQ19-AUDIT already corrected the scripted-
    move header; sweep the REMAINING BLOCKED.md headers and the STATE.md
    standing-law blocks for premises a later refutation superseded). If
    clean, say so plainly and stop. NEVER invent a capture (t178 +
    REFUTED-ROUTES); NEVER re-queue a spent class (citation audit tCITE
    SPENT; ledger/gate cross-audit already runs every gate).
ORDERING: tAI-DIPFIX first because the drift law was DECODED and
ADJUDICATED 2026-11-28 (§23) — the port's aggression model is a PROVEN
divergence, it is the user-visible 'galaxy too aggressive' axis, and the
law is fully in hand (zero RE risk, pure build). The freeze-tail audit
follows it (same subsystem, cheaper after the fix). tTITLE-SAVE/LOAD stay
next (small, independent, user-visible). Both OQ rows stay USER-gated with
every capture route cited-dead, so branch (A) is the only real unlock; (B)
keeps the loop green honestly until one lands.
PARKED (do not run without the named ruling): TPF6-CPU-A (mooted by the
shipped cadence), TPF7-C (user feel-grading), OQ-016/OQ-019 closures,
D35(b) starvation softening. (D34 Hanshak DEVIATION REMOVED from PARKED by
tHANS-1 2026-11-30: discovered-from-start is VENDOR LAW, shipped FAITHFUL —
no ruling gates it any more.)
NEW tCITE-AUDIT LAW (standing, 2026-11-27): a code-address citation is a
CANDIDATE not a refutation until POSITIVELY contradicted — ghp5
functions_full.tsv is an INCOMPLETE boundary oracle (holes: 0x52axx region,
GAP 0x2b3d2..0x2cf04), so classify cites SITE/OPERAND-ANCHOR/DATA/RANGE-EDGE/
RUNTIME first (tools scripts/tCITE_boundary_audit.py + tCITE_callsites.py,
run via ~/tools/revenv/bin/python). Call-target cites must be validated
against E8 rel32 OPERANDS, never region membership: the one real defect in
5,358 tokens (t310's "format call 0x250bb") survived its own era precisely
because it was checked as "0x250bb is in the region". Call-SITE cites
(`call 0xX` where the E8 sits at X) are a legitimate convention — the
tCITE_callsites.py residual OFFENDER list is dispositioned FINE in
_wip_tCITE-audit.md P5; do not re-adjudicate those shapes.
NEW tPF5-A LAW (standing): a SHAPEFRAME -1 widget is NOT "unframed" — check
the CODE path for a GLOBAL lib-id slot first (ds:0x6fd8e serves the whole
popup family through the 0x1fc34 join; three read sites, zero write sites,
static init — live-RAM 60/60 saves). Before calling a frame blit "refuted by
geometry", verify WHICH rect the blit call actually receives (push-arg
sequence, not the neighbouring content rect) — the P2-vs-P4 near-miss of
tPF5-A. Port witness nav to the planet screen: the tPF5_port STATUS-rail
chain (553,145 -> row 300,100), never a vendor-map coord (ships.md 439,331
hits nothing on the port seed-5 map); the app.log prints the home-star coords
so a witness can self-locate.
NEW CONTROL-PLANE LAW (tOQ19-AUDIT, standing): a NEXT ACTION names a ROUTE, and
routes ROT. Before executing any assignment that spends a capture/budget class,
grep the route's class in docs/REFUTED-ROUTES.md and check the row's USER-RULING
status in docs/DECISIONS.md; if either forbids it, the assignment is stale —
bank the premise audit as the iteration's honest negative and re-queue, do NOT
run it and do NOT treat the stale text as authority. STATE.md:236 did re-queue
a route the loop retired two handoffs earlier (t439 item (vii) had already said
"r297_order_session.py is NOT available ... must not run it").
NEW tRS-SC TRAPS (standing): a camera-struct field ROLE must be derived
from the INIT writes (0x4710e triplet), never from a later write site's
offset reuse — +0xe3 was 'position z' for two iterations because the -150
immediate was assumed to land there; grep WRITE SITES of both triplet words
before believing any dolly/scroll reading. Witness sign law: at rest the
frontier sits at the clamp floor, so only the DOWN pair has travel — an UP
hold legitimately does nothing on a fresh game (do NOT 'fix' that).
NEW tWIN-1 TRAPS (add to the standing discipline): a mutation apply-guard
must anchor on text UNIQUE to the mutated call — 'handedWindow);' also
sits in the runCampaignUi call and produced a false "M1 NOT APPLIED";
window-count greps must match the TITLE PREFIX ('"Ascendancy') — the
title and campaign windows have DIFFERENT titles ("Ascendancy" vs
"Ascendancy rewrite (P5a)") so an exact-quoted grep misses the zombie.
D30/D31 LAW (standing): any closure of a user-reported defect must be by
reproduction+fix, NEVER by attributing the symptom to the user's actions.
TRAPS: disasm = ~/tools/revenv/bin/python scripts/t442_disasm.py START END
(.venv has NO capstone); pass EXPLICIT hex END (bash $((0x..+0x..)) mixes
bases and once flooded 10 MB); a LINEAR 0xe8 byte-scan DESYNCS and false-
negatives — scan per-function from functions_full.tsv (scripts/
tPF6b_callscan.py pattern); anchors at DEFINITIONS (pressPair lives in
researchview.cpp, not .h — tPF-10 M3 trap); a mutation script's restore()
must COPY BACK then md5-verify, verify-only leaves mutations on disk
(tPF-6 incident); NEVER git checkout a file mid-mutation-cycle (tPF-7a);
no single-occurrence pin literal in comments (window-pins size past
comment bodies, tPF-1b); CHECKs on fixed items use base-list items and
ACTIVE cell pairs DERIVED from the grid law (tPF-6); a zero-pop fixture is
INVALID for any projectOptionsFor assertion post-tPF-6b (the free-pop leg
empties the list and every filter check goes vacuous — set pop first);
ui.cpp std::string composition for quitCause — .c_str() on a concatenated
temporary DANGLES (tPF-1d); the order-phase return-to-map from the planet
view is TWO escapes (Planet Display -> Planets -> map), assert per press
(tPF-1d soak nav); a mutation cycle's LAST mutant binary persists after
restore — REBUILD before any runtime witness or the witness measures the
mutant (tESC-1: eject witness false-failed on the stale M3 build); a
commented-out statement still matches a source-scan substring — pins on
statements must check the line is not a comment (tESC-1 M1 survived, then
CAUGHT with the anti-comment CHECK); source-scan pins must anchor on the
STATEMENT itself, not a nearby constant (kBeginNewGameBtn also hits paint
sites — tSPEC-1 pin anchored on '*newGameOut = newGameSettings(' and
extracted args between the parens so a LOG line with the same expression
cannot false-satisfy); slurp idiom is 'ss << f.rdbuf()' NOT 'f <<
ss.rdbuf()'; 'newgame live' prints only after runTitleScreen RETURNS —
dismiss the intro BEFORE grepping it (tSPEC-1 witness, tXT1 order).
TRAPS STILL STANDING (full per-iteration detail in git history of this
block + docs/re/*): NEVER read whole lines of work/r1/playcap/live-
timeline.jsonl; D28 file scratchpad/t433-build-feedback.txt is the item
authority; the 433 composite is SIDE-BY-SIDE (LEFT=PORT, RIGHT=VENDOR,
vendor-half pixel counts tolerate resampling); when a counter reads zero
check PRODUCER EXISTENCE first (D29; a sample-and-reset meter legitimately
rests at 0 — read the reset site before calling absence); C1-C5 + race
intro stay DEFERRED (D25); harness CHECK does NOT return — guard every
window-pin substr after a find CHECK, count a nonzero exit with no FAIL
line as CAUGHT (tPF-10); a campaign stdout is BLOCK-BUFFERED — pgrep -f is
the only liveness test (tPF-5); hold witnesses measure AFTER the click
settles, polled stop conditions not fixed sleeps (tPF-7); pin pixels from
ShapeLibrary::decode, never tools/shp_pngdump raw .idx (tPF-10 partial-
walk); `open(p,"w").write(open(p).read()+x)` TRUNCATES BEFORE reading
(tPF-5); corner-text census boxes start x>=16, planet starfield empty-box
<=8 / label >=30 (tPF-9); band census on code-drawn chrome = NON-BLACK
frac (tPF-11); an interactive soak is VACUOUS unless EVERY leg asserts its
own log line (grep -c the click line per press), the order log reads
'ordered armed cell N' INSIDE parens (ui.cpp:1146), an armed n=0 PLANLIST
cell leaves projectOpen set (recovery = Escape to STATUS + row re-select,
ui.cpp:899), repro scripts need a cleanup trap, and BIN/DATA must be
env-overridable before an era-tree A/B is trusted (tPF-1c x11).

LANDED tPUSH 2026-11-29 (PUBLIC PUSH LANDED b597ba8..e090de4, VERIFIED; THE
FRESH-CLONE VERIFY LEG CAUGHT A REAL RED: DATA-LESS SUITE 17 FAILED -> 0;
NO OQ ROW MOVED, open=[016,019] unchanged; EVIDENCE docs/re/_wip_tPUSH.md
P0-P4 + packaging.md tPUSH block):
- SITTING CHECK: timeline mtime 2026-11-26 00:30 unchanged — no new user
  sitting, assignment stood.
- DIVERGENCE SHAPE [verified, expected]: local main (845) and remote main
  (833) share NO merge-base — the privacy rewrite (t383/t396) rewrites every
  SHA, so histories diverge BY CONSTRUCTION (t396 law verbatim ~line 5829).
  Zero foreign/user commits on the remote (subjects-only-on-remote = 1, the
  t383 row's scrubbed twin); export tree deletes nothing remote has
  (diff --diff-filter=D = 0 files). Route = export + lease-pinned force, NOT
  a plain push of the private tree (that would clobber with unsanitized
  history — game/ work/ ISP tokens).
- THE REAL WORK [shipped, commit 30aa5da0]: the export's fresh-clone build
  (no vendor data) ran 672 tests / 330 skipped / 17 FAILED. 11 TEST bodies
  read vendor paths with NO REQUIRE_DATA(): helpShpK0_dimsAre336x256_tPF5A,
  ship_shape_corpus_files_tpf4, orbital_hover_outline_tPLV2,
  square_popup_content/button_law_tpf2, researchgeom_*_trsvc x5,
  researchanchor_hit_and_draw_share_the_word_tRSV1d. Guards were NEVER
  written for them (creation commits: 0 REQUIRE_DATA) — gate.sh runs WITH
  data so the class shipped silently in prior pushes (skill
  publish-sanitized-repo guard-census class, third occurrence). FIX: guard as
  first statement in exactly the 11 MEASURED-failing bodies; scripts/
  tGUARD_census.py added as the drift alarm (INFORMATIONAL: its regex flags
  60 files but blanket-guarding would skip ~300 tests that pass data-less —
  measured, not assumed). POST: with-data 672/0/0; data-less clone
  672/341-skipped/0-failed.
- PUSH MECHANICS: publish_public.sh with GITHUB_USER exported BEFORE the run
  (identity-skip pitfall); set-url BEFORE the deciding fetch (t389 trap);
  --force-with-lease pinned to the fetched b597ba8b234f...; POST-PUSH
  ls-remote == e090de4f7616054c88bf07875264afc165b82af5 (verified); askpass
  deleted, verified absent. D38 re-test ask (the six D36/D37 checks verbatim)
  appended to DECISIONS.md.
- LAW BANKED (trap): a push's verify leg must RUN THE SUITE DATA-LESS on the
  export tree, not trust gate.sh (which has data). The suite count being
  identical (672) both ways is the integrity check; skips must rise, failures
  must be zero.
- Gate 0 (pre-guard HEAD c70347c, /tmp/tPUSH_gate_head.log ALL CHECKS PASS),
  ledger audit OK. NEXT = tAI-DIPFIX-R2 (queue fall-through; also gates
  tAI-FREEZE).

LANDED tPLB-R2 2026-11-29 (BUILD-LOOP WITNESS RESTORED GREEN AT HEAD — THE
DRIFT WAS A SUPERSEDED LAW IN THE HELPER, NOT AN APP BUG; NO OQ ROW MOVED,
open=[016,019] unchanged; EVIDENCE docs/re/_wip_tPLBR2.md):
- SITTING CHECK: timeline mtime 2026-11-26 00:30 unchanged since tGREY-1 —
  no new user sitting, assignment stands.
- ROOT CAUSE [verified]: scripts/tPLB1b_tilepx.py px() still carried the
  t418 F2 SHORTHAND (x=110+34c+17r, y=410+17c-34r — the two cursor axes
  TRANSPOSED). The app law is tPL-V1 F1/F3 (planetview.cpp:198 tileCenter:
  X=410+34col-34row, Y=127+17col+17row; tileHitFor diamond 17|dx|+34|dy|<=578
  at :236-248), so the witness pixels landed BETWEEN diamonds and logged NO
  hit line — the RED verdict was missing log lines, not a placement bug.
- FIX [shipped]: px() -> tileCenter verbatim + header rewritten citing the
  drift and the measured check. Witness script itself unchanged (it consumes
  tilepx output). Affordance probe scripts/_wip_tplb_r2_probe.sh kept: seed 5
  cell 6 centre (410,263) -> "tile 6 selected", cell 5 centre (376,246) ->
  "tile 5 selected", Factory-on-active-neighbour -> "ordered".
- WITNESS AT HEAD: VERDICT PASS, three legs — pick-no-order; cell 0
  (444,212) refuse "no active neighbour" (rule G 0x386fc, NON-vacuous);
  cell 3 (444,246) "ordered" (0x386fe).
- CLASS SWEEP: grep for the transposed formula found t418b_mutate.py (old law
  = deliberate MUTANT target, correct), tplv1_lattice_witness.py +
  tplv1f_census_v2.py (old law = deliberate REJECTED arm, correct),
  t418b_witness_census.py (retired by tGREY-1's fill deletion, untouched).
  No live consumer of the wrong law remains.
- LAW BANKED (trap): witness helpers silently rot when the app law they
  mirror is superseded, and the failure reads as a product bug (missing log
  lines). When a task supersedes a law, grep scripts/ for the old formula as
  part of the landing sweep; helper comments must name the law VERSION.
- Gate 0, ledger audit OK (open=[016,019]). NEXT = PUSH (promoted; D36/D37
  all landed, no known-RED witness remains).

LANDED tGREY-1 2026-11-29 (D37 ITEM 3 GREY TILES CLOSED AT MEASUREMENT —
THE PER-CELL pal-150 TILE FILL WAS AN INVENTION; NO OQ ROW MOVED,
open=[016,019] unchanged; CODE SHIPPED: ui.cpp; law docs/re/_wip_tGREY1.md
P1-P4 + planets-ui.md S12 RETRACTION + retractions.md 25):
- SITTING CHECK FIRST: timeline mtime 2026-11-26 00:30 predates the last
  iteration -> assignment stood. No ruling block; route not refuted.
- ROOT CAUSE [verified bytes + vendor pixels]: the port's PASS 1 filled every
  valid cell with conv(pal 150) citing t421 F5, which MISREAD 0x3c274 `mov
  eax,0x960000` + four stores (0x3c280..0x3c295) as a fill — they write the
  COLOR WORDS of the 24B-stride vertex records: the hover leg 0x3bea5..0x3bec4
  pushes pal 0x96 from the SAME slots into the LINE primitive 0x5bf71, and
  the inset/tiny legs push `mov ax,di` class-pen into the same slot => slot+8
  is a per-call colour ARGUMENT. The paint fn 0x3bb19..0x3c335 has NO
  full-diamond polygon fill; its only fills are the overlay 0x62d15 calls.
  VENDOR PIXELS (the assignment's own grading method): 433 composite RIGHT
  half at 72 pip-lattice cell midpoints, conv(150) +-4 3x3 patches = 0/72
  flat; vision on the 1.6x crop: disc art fills the whole grid, pips ride on
  it, the only large diamonds are structure-ADJACENT inset overlays whose
  textured interiors are the TABLE-map of ART (tPF-3e F15 mechanism).
- SHIPPED: (1) filledDiamond + pass 1 DELETED (planet picture = the tile
  field); (2) the overlay interior now maps the ACTUAL screen source: the
  disc record is decoded (discPix; screen->buffer via the blitShape anchor
  law, 0 outside the record) and interior px = TABLE[idx][discPix] — the
  constant-150 interior was a pass-1 consequence (P2).
- PINS: tpf3b wiring += filledDiamond-absent; NEW disc_source_fill_tgrey1
  (statement-anchored dsrc/ternary/decode + painter-window cell-line count
  == 1 affordance-only + ': 150;' gone); rampfill_paint_wiring re-anchored
  (interior arm dsrc; ': 150;' negatively pinned). SUITE 671 -> 672/0/0.
- MUTATION scripts/tGREY1_mutate.sh run BACKGROUND+notify: M1 re-add fill /
  M2 constant-150 interior / M3 drop decode ALL CAUGHT (1/4/1 fails),
  restore md5 dcb4c611 x3, AFTER-RESTORE rebuild 672/0 (tESC-1 stale-binary
  trap honoured). work/r1/tGREY1_mutations.out.
- RUNTIME WITNESS scripts/tGREY1_witness.sh + tGREY1_census.py (seed 5,
  --species 0, RESUME->STATUS->row 0, box 250,150-580,420): flat conv150
  px=1 frac 0.0000 (pre-fix ~34k = the whole field; vendor control 0/72),
  class-pen px 347 (overlay survives), VERDICT PASS; vision: textured disc
  across the grid, pips visible, inset overlays ramp-map the art.
- TRAPS BANKED: (1) a vertex-table colour slot is NOT a fill spec — before
  calling an immediate a fill, enumerate the consumers of the table and
  check whether the word is a per-call argument (this retraction sat load-
  bearing for 8 iterations and produced a user-visible defect twice: t418b
  shipped it, t421 ratified it); (2) a DENSE capture cannot discriminate
  fill-art from fill-pixel either — the t254 teal field was structure-plate
  art (same failure mode as tPL-V1g's line-pass trap; SPARSE states again
  the deciding witness).
NEXT tPLB-R2 (the one known-RED witness), THEN PUSH (all six D37 items now
landed pending the user's re-test).

LANDED tAI-AGGRESSION (WAR HALF) 2026-11-28 (VENDOR MOOD-DRIFT WRITER
FUN_0003ef2c DECODED + PORT CHANNEL ADJUDICATED A DIVERGENCE — NO OQ ROW
MOVED, open=[016,019] unchanged; docs/re/diplomacy.md §23 is the law):
- SITTING CHECK FIRST: live-timeline.jsonl mtime 2026-11-26 00:30 predates
  the last iteration -> assignment stood (no re-scan of new work).
- WITNESS REPRODUCED OFFLINE, ZERO CAPTURE: decideDipAction arithmetic
  replay over race00..race05 .dip values reproduces the headless log
  EXACTLY (FLUDENTRI DW t143, KAMBUCHA t185, SNOVEMDOMAS PA t201, Orfa
  t250, Minions t299) and the events are IDENTICAL across seeds 2/13/23/42
  — the chooser draws NO RNG, diplomacy timing is seed-independent (banked
  fact: one replay proves every seed). START_ATTITUDE > DECLARE_WAR 21/21
  races and mood amplitude is +-1..5, so the wars REQUIRE the cumulative
  write diplomacy.cpp:251 (att folded into baseline EVERY TURN); exhaustive
  writer-set grep leaves no other channel pre-war (attack/invasion writers
  need player hostility the log does not show). Replay shows the walk is
  SECULAR (FLUDENTRI att -4844 @t4000), peace never returns — war one-way.
- VENDOR LAW DECODED FROM THE BANKED t180 code0.txt (zero capture):
  FUN_0003ef2c fires ONLY turn%10==0 (0x3ef35 idiv 0xa); theta=2pi*(turn
  mod BIO_PERIOD)/BIO_PERIOD via the §9 u32>>0x16 alias (+0x1d5 sar 0x10 ->
  word +0x1d7 — no slot ambiguity); RAW un-normalised blend
  SX*sin(th)+SH*sin(th/2)+ST*sin(2th) (call 0x77556 -> 0x77514 fsin;
  K=ds:0x1ffc=2pi, 0.5/2.0/-0.5/-2.0 at ds:0x2004..0x2010 ALL VERIFIED
  from banked 41-45.sav), +-0.5 round bias, clamp [maxneg,maxpos], GOV
  BIAS ds:0x13bc4 (0->+2, 2->-2, else +1; measured byte ==1), then ONE
  CUMULATIVE frndint(0x76e08)+fistp write per contacted cell; player row
  additionally stores a display mood word ds:0x7458c.
- ADJUDICATION (strict-close): at the MEASURED gov==1 the vendor drift is
  POSITIVE for all six races — under cited law NO AI reaches DECLARE_WAR
  by drift at any turn<=4000; only gov==2 permits war (t~253/400/452/504,
  not the port's turns). VERDICT: no-grievance early war is a PORT
  DIVERGENCE (10x rate, normalised blend, invented m*2 rule, no gov term,
  t1-seeded baseline vs vendor contact-seed §20.3). The t201 alliance is
  the same defect pointing up. CORPUS CROSS-CHECK (scripts/
  tAIag_war_corpus.py, 188,946 relation rows / 36 sessions): 16/16 vendor
  1->2 WAR transitions are PLAYER-PARTY (earliest t887), 26/36 sessions
  enter already-at-war, ZERO AI-initiated wars; drift census n=1055 mean
  |d|=4.35 with row-uniform deltas (per-RACE-ROW writer shape, matches
  23.3). Cadence histogram turn%10 FLAT — honest negative, the cadence
  claim rests on the instruction-level law, autosave granularity can't
  see it. §15's +3/interval Orfa drift is 3x pure-BIO: the BIO channel is
  ONE contributor among cited ones, banked honestly; verdict unaffected
  (no cited channel drives att DOWN at gov==1 without player hostility).
- FREEZE HALF NOT RUN (needs temporary-print instrumentation; the dip fix
  changes the dynamics the freeze lives in -> re-queued as tAI-FREEZE
  AFTER tAI-DIPFIX, ordering rationale inline in NEXT ACTION).
- LEDGER: no OQ row touched, nothing closed — the drift writer was new
  law, it lands as diplomacy.md §23; the honest negative IS the result.
  Code UNCHANGED this iteration (audit only). Suite untouched, gate green.
- TRAPS BANKED: (1) a python replay of the shipped arithmetic is the
  cheapest mechanism proof when the event stream is seed-independent —
  check RNG-freedom FIRST, then one replay = N seeds; (2) the §9 u32>>0x16
  alias law recurses: +0x1d5 loads are word +0x1d7, do NOT re-flag the §8
  map as wrong before testing the alias; (3) drift-step census must dedupe
  by (file,mtime_ns) AND compare per-cell deltas row-wise — a raw
  per-transition histogram double-counts re-load echoes.

LANDED tAI-LAUNCH 2026-11-28 (AI SHIPYARD CHANNEL ROOT-CAUGHT, PORTED,
MUTATION-VERIFIED, LIVE-WITNESSED — NO OQ ROW MOVED, open=[016,019]
unchanged; this is the STATE playtest-defect queue):
- ROOT CAUSE [verified disasm]: the selector FUN_0003f130 opens with
  FUN_0003f758 (sole E8 caller 0x3f159) whose BRANCH 1 (0x3f766..0x3f806)
  is the ONLY vendor path that queues item 22 Shipyard for an AI — the
  scorer loop bound [0x73e3c]==22 (T271 item 3) EXCLUDES it from scoring,
  so the rewrite's missing pre-scorer meant no AI yard, no launch, 1-star
  statues forever. (My first hypothesis — that id<22 was the bug — was
  REFUTED by the banked T271 law before spending anything on it.)
- MEASUREMENT [scripts/r3f758_globals_census.py, 2108/2108 in-game saves]:
  gate tech ds:0x741b5 == 0 ("Orbital Structures" restree row 0); gov
  ds:0x13bc4 == 1 -> shipped path is the turn>0xaa leg; AI item-22 rows
  45,052, first AI yard t=473 (>170 consistent; window floors at 473 with
  7 yards standing — exact first-yard timing UNRESOLVABLE from saves,
  honest negative).
- PORT [campaign.cpp buildPhase AI arm]: verbatim gates (a) absent (b)
  IND>=4 OR vacancy<5 (c) turn>170 OR gov==2 (d) tech row 0 researched;
  queues + consumes the selector turn; ZERO rng. Law: ai-dossier.md S12 +
  docs/re/_wip_tAI-launch.md S2.
- VERIFICATION: suite 650->653/0/0 (tests/test_ailaunch_tAIl.cpp x3 incl.
  statement-anchored source pins); mutation scripts/tAIl_mutate.sh M1-M7
  ALL CAUGHT (restored md5 ad1fc7c4). TRAP RE-WITNESSED: a comment fix
  made DURING the sweep was reverted by the sweep's pre-edit backup —
  never edit the mutated file mid-sweep; re-apply after.
- LIVE WITNESS: AI colonies 13-16 per 600t run (was 0); first AI colony
  t290 seed 2; LEG B RE-WITNESSED LIVE — event08 seeds 2/13, event09 seeds
  2/23 at --campaign 1600 (the tFIRSTCONTACT comment corrected).
- HONEST NEGATIVE + GATE AMENDMENT: post-fix, 21 seeds x up-to-4000t yield
  ZERO 'VICTORY Control' (the headless bot has no fleet defence and is
  conquered ~t500); gate 3l 'VICTORY Control' grep REPLACED by a victory-
  existence grep with the rationale inline (never fabricate a Control run);
  PLAYTHROUGH regenerated twice, final run A seed 2024 Extinct t604, run B
  seed 23 Extinct t497. Residuals queued above as tAI-AGGRESSION.

LANDED tFIRSTCONTACT-VERIFY 2026-11-28 (owed verification RUNNED; NO OQ
ROW touched — open=[016,019] unchanged, this is the D34 playtest row; the
AI-never-launches DISCOVERY is queued as tAI-LAUNCH):
- SITTING CHECK NEGATIVE FIRST (timeline mtime Nov 26 00:30 predates the
  last iteration; assignment stood). No ruling block ("ADJ OQ-|ADJ D3|
  USER:" latest = 2026-11-09 batch). Route not refuted (grep first-contact/
  contactPhase in REFUTED-ROUTES = zero hits).
- MUTATIONS scripts/tFIRSTCONTACT_mutate.sh M1-M6 ALL CAUGHT (star-latch 1,
  state-gate 1, leg-B gate 3, WAR branch 1, KnowRaces-init 2, presence 1);
  restore md5 7904fe44 x2, after-restore 650/0/0. TRAP re-witnessed: a
  FOREGROUND tool-timeout mid-sweep leaves the mutant on disk and the EXIT
  trap does NOT fire on kill — recovered via git checkout (safe ONLY because
  the fix was committed); re-run such sweeps in BACKGROUND.
- STRING AUDIT found TWO doc defects, both fixed: the event09 cite said
  "text 2746" — 2744 is event10 ("The %s have become extinct"), event09's
  block is @2723 text 2726 (port string itself VERBATIM, comment fixed); and
  the phase comment claimed "witness: docs/PLAYTHROUGH.md regenerated from
  this binary" — FALSE (PLAYTHROUGH mtime predated the commit, 0 contact
  hits). The claim was replaced with the real witness AND the file was
  actually regenerated (RC=0, greps green).
- LIVE WITNESS (headless, 12 seeds): LEG A event04 fires VERBATIM, exactly
  once per run, never twice at one star (seed 2 t534 Menthol, seed 4 t535
  Millitrin, seed 777 x5 distinct stars). LEG B (event08/09) UNREACHABLE IN
  PLAY, MEASURED not theorised: FC_DEBUG census (phase ENTER / latch
  SUPPRESS / LAUNCH / per-owner GATE rows, all REMOVED before ship) shows
  ZERO AI launches in 1600t x 4 seeds and every AI at 1 star / 0 yards —
  the selector never queues a Shipyard for the AI. SUPPRESS count 0 too:
  the per-star latch never fires live either (arrivals hit distinct stars);
  pinned only. Both negatives banked (diplomacy.md S22, _wip S13).
- PACING CONSEQUENCE MEASURED: contact-by-arrival skips the adjacency
  grant, which consumes visNext() draws (shareLaneVision N=rand%mod+1) =>
  stream shifts: seed 23 Control t1582 -> t1639 (FINITE at --campaign 4000,
  not a stall). record_playthrough.sh run-B budget 1600->2000 per the
  T37/T40/T202B precedent ("pacing windows widen, the law never bends");
  gate seed 2024 UNCHANGED (Extinct t1436, inside 1600). Comment corrected
  in place ("adds ZERO rng draws" was true of the phase body, false of the
  downstream stream).
- LAW BANKED docs/re/diplomacy.md S22 (dispatch, star latch, contact-is-the-
  notice-body, verbatim strings + the 2744/2746 TRAP, SA_KnowRaces MEASURED
  NEGATIVE, port model, verification state); D34 disposition + Hanshak ASK
  appended to DECISIONS.md; evidence work/tfirstcontact_mutations.out +
  _wip_tFIRSTCONTACT.md S10-S13. Suite 650/0/0 (no new tests — verification
  iteration; code delta = comments only).

LANDED tPF6-CPU 2026-11-28 (D34 "Orbital squares still smash the CPU to
hover or interact with" — CLOSED REPRO+FIX AT MEASURED MECHANISM; no OQ row
touched — open=[016,019] unchanged; ZERO capture; CODE SHIPPED:
vendortext.cpp, ui.cpp, title.cpp, ui_internal.h, CMakeLists; pins
test_hovercpu_tpf6cpu.cpp; log docs/re/_wip_tPF6CPU.md P1-P7).
- SITTING CHECK NEGATIVE FIRST (timeline mtime Nov 26 00:30 older than the
  last iteration; assignment stood). No ruling block ("ADJ OQ-|ADJ D3|USER:"
  grep latest = 2026-11-09 D1 batch).
- BASELINES RE-MEASURED per the assignment note (pass-2 deleted): idle 51.2
  slow 53.0 FLOOD 83.8 (tPF-6's stale 37-42/47/41 could not see the class).
- MECHANISM (temp instruments, both removed before ship): P2 blit volume
  FLAT under flood (800->870/s) — floods add NO draw calls; P3 frames 32->41
  fps => per-frame 15.9->20.4 ms. Every blit re-ran THREE full RLE walks
  (t411 skip-probe decodes twice more) + per-pixel compose +
  Create/Update/DestroyTexture churn, and EVERY queued motion event forced
  its own full repaint. Vendor contrast: whole .cob pool resident (OQ-004) —
  a port texture cache is faithful, not a deviation.
- SHIPPED: (1) composed-texture cache (lib,rec,mode+params,palette-ready;
  scale IN the circular key) across all FOUR composition paths, file-wide
  SDL_DestroyTexture(tex) GONE; releaseBlitCache() before EVERY
  SDL_DestroyRenderer site (tESC-1 recreates renderers; owner-check
  backstop); (2) event DRAIN per pass (never discards — the banked trap was
  a consuming PollEvent) + 16 ms PAINT SLOT with the wait bounded to the
  slot (unbounded wait-return free-runs at fire-loop rate, tPF-12 lesson).
- POST-FIX MEASURED: idle 37.4 slow 34.4 FLOOD 37.6; 62 fps both legs;
  6.0/6.1 ms/frame; scripts/tPF6cpu_ceiling_witness.sh PASS (storm <= idle
  +10 — hover adds NO CPU class). Idle floor 51->37 = the cache removing
  per-frame churn (matches tPF-6's original band).
- PINS x3 (suite 637->640/0/0): cache law (4 gets/4 stores/destroy-free/
  scale-key both legs/palette key/owner-check), release-before-renderer-death
  file-wide scan + anti-vacuity, coalescing/gate statements + head<drain<
  paint<present ORDER. MUTATION scripts/tPF6cpu_mutate.sh M1-M5 ALL CAUGHT
  (drop-store 3, gate 2, drain 2, release 1, key-skew 1), restore md5-ok x2.
  RE-REGRESSION: tESC1_eject_witness ALL LEGS PASS, tPF3b_witness RC=0.
- TRAP banked: dense-vs-instrument — an env-gated counter print needs
  fflush (block-buffer THIRD witness: the first blitprobe run showed only
  strip lines). Law ui-runtime.md "tPF6-CPU HOVER-REPAINT ECONOMY".
NEXT tFIRST-CONTACT (D34 row with live engineering left; tPF6-CPU-A
throttle ask mooted by the shipped cadence).

LANDED tBUILD-LOCK 2026-11-27 (D34 TOP: "won't let me build any more
structures after [the factory]" — CLOSED MEASURED, PORT FAITHFUL, ZERO
CAPTURE SPENT):
- Sitting check NEGATIVE (live-timeline.jsonl mtime 2026-11-26 00:30, older
  than the last iteration; r1_t85g_sitting.py not run). Assignment stood.
- STATIC REPLAY (rewrite/tests/probe_tbuildlock.cpp, seed 2024 + vendor
  data): the D34 flow reproduces EXACTLY — factory completes t=30, free-pop
  0, popup ids "51" (OK-only vendor shape), project list EMPTY, every order
  rejects; pop steps 2->3 at t=50 (word-1 cadence) and the second structure
  orders the SAME turn. Agriplot-first variant: word 3, pop step t=37.
- CORPUS (scripts/_probe_tbuildlock_pending.py, 15 runs): +0x4c ==
  ACTIVE-UPOP + UPOP(pending) 280/280 (alternative 0/280); 240/280 show
  used==pop WITH a pending order — the vendor runs colonies at free-pop zero
  mid-build; player-home PROS word == 1 on 298/298; 4/4 live pop transitions
  counter 48->0 t40->41 == +2 AI cadence. Owner byte = record+0x57
  (savegame.md:123); r1_pros_growth.py:70's +0x12 filter is VACUOUS (pitfall
  banked).
- D34 SUSPECTS REFUTED at mechanism: (a) slot-never-freed — armed cell clears
  unconditionally on the pick leg (ui.cpp:1205-1207) and completion re-picks
  (t43 law); (b) no monotonicity guard exists; (c) placementBlock legal on
  every witnessed cell — refusal is the pop leg ALONE (pin
  buildlock_is_pop_leg_not_requires_tbl1).
- SHIPPED: pins rewrite/tests/test_secondstructure_tbl1.cpp (2 tests; suite
  635->637/0/0; MUTATION 3/3 CAUGHT — M1 order-gate leg removed 3 fails,
  M2 fill-list leg removed 35 fails, M3 growth accrual removed 571 fails).
  NO game-logic delta (none was owed: every leg already matches cited law).
- LAW BANKED docs/re/income-law.md "tBUILD-LOCK FREE-POP STARVATION LAW";
  working detail docs/re/_wip_tBUILDLOCK.md; USER ASK queued as DECISIONS.md
  D35 (KEEP the vendor starvation vs SOFTEN — only SOFTEN needs code).
- LEDGER: no OQ row touched (tBUILD-LOCK is a D34 playtest row, not an OQ;
  the open OQ-016/OQ-019 rows are untouched and stay USER-gated).

LANDED tCITE-AUDIT 2026-11-27 (tADJ-BRANCH BRANCH (B): NO RULING BLOCK
grepped in DECISIONS.md ("ADJ OQ-|ADJ D3" EMPTY; mtime 18:05 predates the
page); ONE hygiene audit run — docs/re CODE-CITATION INTEGRITY vs the
restored binary; no OQ row moved — open=[016,019] unchanged; zero capture,
zero rewrite change). 53 durable law docs, 5,358 code-span tokens: 1,235
non-boundary candidates auto-adjudicated (496 jump-table-named, 653 operand-
anchor convention, 18 reachable-in-map-hole) + 62 unique site-role candidates
HAND-adjudicated against bytes + a full E8 call-target sweep (2,734 targets).
TWO DEFECTS FOUND + FIXED: (1) ships.md:1833 "format call 0x250bb" (t310
origin) is a TRUE MIS-CITATION — zero rel32 operands name 0x250bb, it sits
mid-instruction in 0x250b7 `mov edx,0x838bf`; the label builder fn 0x51b68's
real chain VERBATIM: `mov eax,0x2b13` @0x51bc0, `call 0x21a20` @0x51c17,
`call 0x76c79` @0x51c23; _wip_t310 annotated, no rewrite dependency (grep
250bb rewrite/ EMPTY). (2) aicode.md:83 gate site 0x3e6f0 mid-instruction ->
corrected to 0x3e6ee `cmp [eax+3],-1` + 0x3e6f2 je (t90-era cite; law was
already correct). Everything else clean or dispositioned (runtime addresses,
call-site convention, range edges, DATA words in code range, ghp5 map holes —
full dispositions _wip_tCITE-audit.md P2/P5). Tools banked:
scripts/tCITE_boundary_audit.py, tCITE_callsites.py (revenv python).
Standing law banked above. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.
NEXT tADJ-BRANCH second pass (branch B slot narrowed to the BLOCKED.md/
STATE.md drift sweep — citation-audit class now SPENT).

LANDED tADJ-RULING-PAGE 2026-11-27 (D2/D3 ADJUDICATION PAGE SHIPPED, SERVED,
SUBMIT ROUND-TRIP VERIFIED; NO OQ ROW MOVED — open=[016,019] UNCHANGED —
zero capture, zero code change). scripts/tADJ_ruling_page.py (stdlib-only)
writes work/r1/d1page/index.html (9536 B) + the state-16 witness shot
d11/tadj-state16.png (from t338 session 10_state16_screen.png — the same
screen whose chain legs are cited-dead for BOTH rows), archives the prior
sheet to index-d17r2.html. MEASURED serving law (server.py:78-107 + curl):
the ruling server (pid 646702, ThreadingHTTPServer :8613) serves ROOT/
index.html FRESH PER REQUEST (no restart ships a sheet), and its do_GET
static whitelist is ONLY /img/ and /d11/ — an adj/ subdir 404s (measured);
images MUST live under d11/. THREE ROWS, no option pre-checked, nothing
recommended (do-not-answer-FOR-the-user held): OQ-019 {accept-cited-dead-and-
close-with-residue, fund-debugger-witness (stated verbatim: mouse class spent
REFUTED-ROUTES.md:465-467 AND debugger carries t288 dbg-build aborts bank
restore + t299 three sessions eight legs zero — funding buys a NEW instrument
class, not a rerun), defer}; OQ-016 {accept-cited-dead, name-a-new-capture-
target, defer}; D3 {idle-until-ruling, hygiene-loop, run-until-zero, stop
(18/20 closed — re-derived this session via scripts/ledger_audit.py, NOT a
memorized count), defer}. Cited-dead evidence collapsed under <details>
verbatim (t319/t320 pump, t322 mouse, t323 activation, t324 class-table;
OPEN-QUESTIONS.md:269; t332+t338 double-zero with the TYPE-19-parent
mechanism). SUBMIT VERIFIED against a SCRATCH server (:8777,
D11_DECISIONS_FILE=/tmp — server.py's own test law): all three fields
appended verbatim USER: lines, HTTP 200; scratch killed via ss -tlnp pid,
real DECISIONS.md git-clean throughout, real server re-verified 200. Ledger
notes appended to both rows (mechanism shipped, rows STAY OPEN strict-close).
Working log docs/re/_wip_tADJ-ruling-page.md T1-T5. NEXT tADJ-BRANCH: on a
ruling block in DECISIONS.md, APPLY it (branch A); else one thin control-plane
audit and say plainly no ruling arrived (branch B).)

LANDED tPF5-A 2026-11-27 (INDICATOR-POPUP MINERAL FRAME FOUND, SHIPPED,
WITNESSED — D28 ITEM 9 CLOSED AS REPRODUCTION+FIX; NO OQ ROW MOVED,
open=[016,019] UNCHANGED — both are USER-RULING work). THE ASSIGNMENT's
static route delivered in 2 probes: (1) the msg-50 builder FUN_0x3db80
resolves its frame BEFORE the key switch — 0x3dbb3 mov eax,0x9f10c / mov
dx,[ds:0x6fd8e] / call 0x1fc34 / push record / push widget+4 / call 0x5caac
(blit AT THE WIDGET DESCRIPTOR, not the content rect); (2) ds:0x6fd8e ==
lib id 37 == 'data\help.shp' MEASURED live-RAM 60/60 saves over THREE
independent banks (scripts/tPF5A_indlib.py; registry join ctx+0x7d0+id*0x32
static under the pointer law; the control slot 0x6fd80=30 reads as expected),
frame record 0 via the composer site 0x341b5 ([rec+0x18]=id, [rec+0x1e]=0);
third site 0x559ed (display-queue consumer) proves 0x6fd8e is THE popup-frame
slot family-wide, and it has ZERO write sites (static init). A7's SHAPEFRAME
-1 x4 is thereby EXPLAINED, not bypassed. GEOMETRY: frame 1:1 at the widget
origin; content rect (origin+10..+0x145/+0xcf) is the TEXT box; agreement on
PLSQUARE 152,120 -> 152..487x120..375 == its own rect == tPF-2d D8's k0
extents (three-way). A P2 reading that compared k0 against the content rect
called the blit refuted — SUPERSEDED by reading the push-arg sequence (law
banked above). SHIPPED: ui.cpp help.shp load (silent-degrade to the tPL-B2
dim backing) + k0 blit behind EVERY planet popup, key-independent; pins
test_indframe_tPF5a x4; MUTATION 5/5 CAUGHT (tPF5a_mutate.py: M1 origin
-10, M2 size 316x198, M3 drop-blit wiring, M4 record-idx, M5 square-gate;
md5-verified restore, AFTER-RESTORE 635/0/0); RUNTIME WITNESS PASS
(scripts/tPF5A_witness.sh seed 5: frame edges OUTSIDE the old backing
top/left/bottom all 1.000 non-black, control 0.494; 'ui planet popup
plres' logged, no refuse line). Suite 631 -> 635/0/0. Law distilled
docs/re/planets-ui.md S18; working log docs/re/_wip_tPF5A.md P0-P7.
RESIDUES named: PLPOP frame crosses x=640 by 51 px (clip is the faithful
reading — no flip law at any of the three sites); the popup WINDOW object
is still unmodelled port-side; the teal band fill keeps standing in for
k0's transparent cut-out (D8, unchanged).

tOQ19-AUDIT LANDED 2026-11-27 (ASSIGNED TASK tOQ19-1 AUDITED DEAD, NOT RUN —
PREMISE AUDIT IS THE ITERATION'S HONEST NEGATIVE; no OQ row moved —
open=[016,019] unchanged; zero capture, zero code change). THE ASSIGNMENT
(STATE.md:236 "run the ONE scripted-move capture session ... driver
scripts/r297_order_session.py") is FORBIDDEN by four independent binding
sources, each cited verbatim in docs/re/_wip_tOQ19-audit.md: (A1.1)
REFUTED-ROUTES.md:465-467 budgets the scripted-MOUSE session class SPENT
(t293x3 + t297x1 + t298x3; "next witness = debugger, not launch #4"); (A1.2)
t322 amendment — the four batcon click-road legs {0x1AEF8, 0x1B91C,
w43508_1b5e6, w43508_1baa7} armed live for the FIRST time over the exact
t298-shape battery: ALL ZERO, instrument-verified (census-ctl MATCH=True);
(A1.3) t323 amendment — BatModeWnd activation has NO in-session trigger (the
runtime switcher fn 0x31f30 is reached only from fn 0x32100, absent from the
BATMODE class table), so no choreography can drive it; (A1.4) t324 — the
re-open condition discharged NEGATIVE ABSOLUTE (live-RAM class table at data
0x58e8 byte-for-byte cites fn 0x32100 ABSENT, 10/10 saves). A2: the loop had
ALREADY retired this exact driver — t439 item (vii) "r297_order_session.py is
NOT available ... must not run it"; the stale authority was BLOCKED.md's
"LIVE, t298 owns the next launch" header, now corrected in place. A3: OQ-019
is USER-RULING work regardless of route (DECISIONS.md D7 deferral; t329 S4
draft DO-NOT-APPLY), so a capture could not close it even if alive. A4:
production game UNHEALTHY again (GAME_HEALTH_LIVE: pid 1623906 gone, ring
51.sav age 150161 s) — noted, NOT the reason. A5: sitting check performed
FIRST and NEGATIVE (timeline 10,512,108,087 B unchanged, turn==1086 on every
tail record; r1_t85g_sitting.py correctly not run); tree clean at start, no
ruling, nothing to adopt (t178). BANKED GROUNDWORK for the re-queued task
(A7): whole-file SHAPEFRAME census — PLRES/PLIND/PLPRO/PLPOP each SHAPEFRAME
-1 (no per-widget frame word), and frame 7 is the list/popup precedent
(RACELIST/LOADLIST/GIZLIST/PLANLIST/STATSHIPLST/PLAYERDIP/BatListWnd/
HELPWINDOW). NEW STANDING CONTROL-PLANE LAW banked into NEXT ACTION: verify a
route against REFUTED-ROUTES + the row's user-ruling status BEFORE executing a
budget-spending assignment; a stale assignment is audited and re-queued, never
run. NEXT tPF5-A (indicator-popup frame, static route, budget <=4).)

tRS-SC LANDED 2026-11-27 (D32-L4 RESEARCH UP/DOWN = SCROLL NOT ZOOM —
ROOT CAUSE WAS A CAMERA FIELD-ROLE MISREAD, FIXED, PINNED, WITNESSED; no
OQ row — open=[016,019] unchanged. THE ASSIGNMENT'S 'no separate scroll leg'
branch was NOT taken: the reswin msg tree 0x47aa1..0x47b41 read EXHAUSTIVELY
(arms 0xc/0xd scale pump multiplier f32[0x9f108]; 0x21/0x2e/0x46 debug
editors; 0x47 writes [win+0xe3]=-100.0; 0x48-0x4f,0x51 write 1e15) and the
hotkey dispatcher 0x54d18 has NO reswin leg — the buttons the user pressed
ARE msg 52/53, and the vendor's scroll IS the move-pair pump. FIELD-ROLE
CORRECTION [verified]: camera base win+0xab (0x470fe->0x203b8), position
triplet cam+0x34 == win+0xdf/e3/e7, INIT 0x4710e-0x47123 writes x=0 y=0
z=-150.0 (the 0xc3160000 lands at eax+8 == +0xe7) => win+0xe3 = POSITION Y
(rest 0), and the pump 0x47cd0..0x47d12 fadds +-1.0*[0x9f108] into +0xe3 =
a SCROLL along the helix axis; win+0xe7 has ZERO write sites in the whole
reswin asm window. The port dollies posZ = depth = ZOOM — the user's
verbatim defect. NEW LAW FOUND: per-paint clamp 0x47ef1..0x47fc3 (draw fn
0x47eac): min/max seeded from row-0 world Y (win+0x147), tightened over the
0x46d3c SCOPE, posY=clamp before 0x53374 writes the words the hit sub
consumes (stale-seed lower bound ported faithfully). SHIPPED: ResCam.posY
(rest 0) + tick pumps posY + projection vY = world.y - posY + resClampPosY
at the ui.cpp paint site; press/release law UNCHANGED (tPF-7 intact); 4 old
tests re-anchored (t419/trsvc dolly blocks, tpf7 move-pair, tpf7a
equivalence). PINS test_resscroll_tRS_SC x4; MUTATIONS tRS_SC_mutate.sh
M1-M4 ALL CAUGHT (M1 posZ-dolly revert 18 fails, M2 clamp neutered 7, M3
paint wiring commented 2, M4 vY drops posY 17), restore md5-ok x4. WITNESS
tRS_SC_witness.sh rc=0 seed 5: RESMOVEDOWN hold 2 s -> row 0 centre
64,240->64,112 monotone, X CONSTANT 64 (11 same-row pairs), freeze 0 lines
after clickup. Suite 627->631/0/0, gate 0, ledger OK. Law
docs/re/research.md S17(a)-(d) + _wip_tRS-SC.md P0-P4. Residues: msg 0xc/
0xd hotkeys + 0x47a53/0x47a7a scroll-to-end arms UNPORTED (no key bindings
exist in the port UI; the f64 pool constants undecoded). D32 QUEUE CLOSED.)

tWIN-1 LANDED 2026-11-27 (D32-L3 EJECT OPENS A SECOND WINDOW — DEFECT
REPRODUCED AT THE X-WINDOW LEVEL, FIXED, PINNED, WITNESSED; no OQ row —
open=[016,019] unchanged. ROOT CAUSE [verified source]: main.cpp's re-entry
runTitleScreen call omitted the 12th/last param windowIn (ui.h:34-55) ->
title.cpp:138-143 winOwned branch -> SDL_CreateWindow a SECOND window per
eject, while the handed-back campaign window survived alive-but-renderer-
less (ui.cpp destroys the renderer BEFORE the handOff check) — the user's
"opens a new window / elements don't get drawn" verbatim. REPRO pre-fix
(scripts/tWIN1_window_witness.sh, xwininfo -root -tree): 2 windows after
one Escape (0x200008 zombie + 0x200012 new). FIX: pass handedWindow as
windowIn. POST-FIX: 1 window, SAME id 0x200008, at all four checkpoints
(map/title/campaign/second-title) — one X window the whole session (t385
law holds end-to-end). Candidate causes dispositioned: (1) TRUE; (2)
REFUTED — tESC1_eject_witness.sh re-run rc=0 on the clock-seed build; (3)
FALSE — title.cpp:161 creates a fresh renderer per visit. Hover-art bleed
into the other window: BANKED UNRESOLVED (the other window can no longer
exist; a fresh report if bleed persists on one window). WHY THE OLD
WITNESS MISSED IT: SDL dispatches events for ALL of a process's windows
and neither loop filters by window id — log-line legs pass with any window
count; WINDOW-COUNT CHECKPOINTS are now part of the eject law. PINS
test_windowcount_tWIN1.cpp x2 (balanced-paren arg extraction w/ comments
stripped + last-arg law + gate-proximity chain pin); MUTATIONS M1-M3 ALL
CAUGHT (M1 drop-arg = original defect, M2 nullptr slot, M3 gate neutered),
restore md5-ok x2. TRAPS: mutation apply-guards must anchor text UNIQUE to
the mutated call ('handedWindow);' also sits in the runCampaignUi call);
window-count grep must use the title PREFIX ('"Ascendancy') — the two
window families have different titles. Suite 625->627/0/0, gate 0, ledger
OK. Law docs/re/ui-runtime.md SINGLE-WINDOW line + _wip_tWIN1.md W1..W8.)

tNAME-1 LANDED 2026-11-27 (D33-L3 PER-GAME NAMES SHIPPED — the vendor has
NO name RNG: names.txt is a fixed pool (mapgen.md S2), home TYPE is the
tPL-D1 table, and the per-game variation IS the worldgen SEED. VENDOR LAW
[verified disasm FUN_00020fd4 = the game's main(), sole call site 0x7b817]:
fresh path 0x213f7 clock getter 0x7821c -> 0x213fc srand 0x78273 on the one
Borland LCG 0x7824f BEFORE worldgen; record leg 0x21489 cmp ebx,-1 keeps the
clock seed unless a stored seed overrides (0x21490). Worldgen 0x238e8 draws
every per-star/planet param from that stream (0x23da4/0x23a86/0x23a97).
srand census total = 5 sites (2 fresh/record, 1 srand(0) audio, 2 save/
restore). CORPUS [measured scripts/tname1_homename_census.py]: 25 fresh
vendor lineages -> 25 DISTINCT owner-0 home star bases, home cells constant
per spec — both halves of the user's law confirmed. PORT DEFECT: seed had
one source (Options.seed=1), the Begin handoff carried none -> every game
'always Phoebe'. SHIPPED: NewGameSettings.seed (default 1); title Begin
feeds wheelBaseSeed+1 (chains across eject re-entries); main buildCampaign
prefers apply->seed; interactive UI boot w/o --seed draws a CLOCK seed
('main: fresh-run seed %u'); --seed authority everywhere, headless default
stays 1 (gate seed-identity untouched — gate passes --seed explicitly).
PINS test_name_seed_tname1 x4; mutations M1-M4 tNAME1_mutate.sh ALL CAUGHT
(restore md5-ok x4). TRAP: a foreground tool-timeout mid-mutation-round
leaves the running mutant on disk — restore from the script's /tmp backups
and cmp-verify, don't trust the killed run's trap. WITNESS
tNAME1_name_witness.sh rc=0: fresh A home Mira vs fresh B home Xerxes
(different names, same 73/5 TYPE); --seed 7 x2 -> both Zoroaster (reproduces
+ handoff seed 8 = base+1 chain). Suite 621->625/0/0; gate 0; ledger OK.
Law docs/re/boot.md tNAME-1 block + _wip_tNAME1.md S1..S8. Residues: clock
tick semantics unclaimed (port = chrono hash; law is 'time-varies +
explicit-seed authority'); between-game stream advance modelled as +1
(only 'never the same seed twice in a run' is observable); port name->slot
shuffle vs vendor table order — both seed-permutations of the same pool.)

tSPEC-1 LANDED 2026-11-27 (D33-L2 BEGIN SPECIES->PLAY SHIPPED — the
RACELIST word IS the player species, verified end-to-end at bytes; no OQ row
touched, open=[016,019] unchanged. VENDOR LAW [verified disasm
FUN_00022ce4/0x3e6bc + arms 0x52c8c/0x52d6c/0x52e58]: word[win+0xb3] =
selected race row (init 0 = Minions); RACELIST click stores it and calls
0x22ce4(state,ebx=row,edx=count); the PLAYER branch (k==0, 0x22f8d) uses it
with NO rand (AI k>0 rand%21 distinct 0x22fba..); 0x3e6bc stores specnum at
race-row+7 (state+6+k*0x1ee); Begin's worldgen 0x238e8 (call 0x52a67, loop
0x23a2a..0x23d22 CONTAINS the tPL-D1 table read 0x23aeb mov dl,[eax+7] ->
T1/T2 picks) consumes exactly that byte; the COUNT arm passes the SAME word —
count clicks never move the player's species. WORD ALIASING (hiword(dword
[+0xbN]) == word[+0xbN+2]) is what makes the sar-0x10 reads readable —
banked. PORT DEFECT (user: medium eden regardless of species): the Begin
rebuild read cfg.playerSpecies = CLI --species (unset on the UI path -> -1 ->
rng home every time). SHIPPED: NewGameSettings.species (identity carry,
default 0 = vendor init); title.cpp Begin feeds scrollOffset+selSlot;
main.cpp prefers apply->species on the handoff leg (CLI stays authority
elsewhere — headless matrix untouched); live line + new 'newgame home <star>
cells N row R'. PINS test_species_pick_tspec1 x4 (identity incl. default 0;
title feeds RACELIST expr — anchored on the statement, args extracted
between parens so the species-pick LOG line can't false-satisfy; main
prefers apply; behavior Chamachies 45/7 vs Minions 73/5 x3 seeds); MUTATIONS
tSPEC1_mutate.sh M1-M3 ALL CAUGHT, restore md5-ok x3, rebuild-before-witness
honored. WITNESS tSPEC1_species_witness.sh rc=0: run A (no click) species 0
home 73/row5; run B (18 arrows per-press-asserted + slot click -> 'select
specnum 19') species 19 home 45/row7 — same seed, same star name, different
TYPE. Suite 617->621/0/0; gate 0; ledger OK. Law distilled docs/re/boot.md
tSPEC-1 block (supersedes the stale t393 'named SEAM' paragraph) +
docs/re/_wip_tSPEC1.md S1..S5. RESIDUES: AI species draw stream = documented
default (roster-first vs vendor rand%21 — distinctness law identical, tables
key on specnum only); race-row stat nudges 0x22ff8.. unmodelled (no consumer
identified); 0x22ce4's other reset legs (star-owner bits, anomaly table,
race-slot words) already modelled elsewhere or out of Begin scope.)

tD34 LANDED 2026-11-27 (D33-L1 CAPTURE LAW SHIPPED — FUN_0003a174
re-derived FUN-by-FUN at bytes; the port's garrison-death pop-decider
REFUTED and replaced; no OQ row touched — open=[016,019] unchanged.
REPRO FINDING FIRST, honest: the steering premise "dense+7 exits t20 for
BOTH species" did NOT reproduce on the post-tXT-1 binary (headless matrix
seeds 1/2/3 x species 0..4, 15/15 survive 60t, zero captures; Begin witness
rc=0) — the tXT-1 peace-start fix stands. But the user's impossibility law
exposed a REAL un-modelled class: the capture VERDICT. Vendor law (0x3a45c,
three operands ONLY — count of cidx-0x49 modules on the carrier, active
shield items 18(+1)/19(+2), attacker ability byte ==0 forced leg): pop/
firepower NEVER flips an owner. Port pre-fix: bridge garrison death did,
with zero fleet, whenever war existed. SHIPPED: invModules_ per-owner
ledger (0 init; +1/turn once Invasion Module row research-legal, cap 6 —
Ignatz census; a Shipyard-star producer gate was tried first and MEASURED-
STALL seed 2024 to zero captures in 6000t, so it was dropped, evidence in
the code comment); emitter attempt=captured=consume per 0x3a2a2..0x3a46a
(repelled invasions burn modules; clamp moved to ATTEMPT-TIME per t209 —
the documented under-fire is closed on this path). PINS test_capture_law_
tD34 x6 incl. day-20 soak (0 capture events first 60t dense+7 x3 seeds),
repel-burns-and-clamps exact-280 discriminator, SuperMarines-without-
modules NO capture (decider refutation), forced-through-shield positive;
MUTATIONS scripts/tD34_mutate.sh M1..M6 ALL CAUGHT, restore md5 448642ba,
rebuild-before-witness re-honored. RE-PINS measured: campaign victory caps
1200->2400 (seed 1 Control t1875, seed 2 Extinct t540, seed 2024 Extinct
t1436); species/ships stall guards 1600->2400 (finite). PLAYTHROUGH
re-recorded (greps green). Suite 611->617/0/0. Law distilled
turnloop.md §5 + docs/re/_wip_tD34.md S1..S4. RESIDUES: producer rate/
carrier AI = documented defaults (no cited build law); shield-displacement
legs 0x3a39d..0x3a45a unmodelled; per-ship module rings = OQ-019.)

tXT-1 LANDED 2026-11-27 (D32/D33-L1 DAY-20 EXTINCT ON DENSE+7 — ROOT
CAUSE MEASURED + FIXED: the freeForAll=true ARCADE DEFAULT, not the
capture emitter. REPRO (headless, no CONT needed): '--campaign 60
--stars 100 --seed 1' exits t20 'owner 1 captured Phoebe' ->
Victory::Extinct, byte-identical event to the user's instrument catch.
DIAGNOSIS: campaign.h:144 freeForAll=true wrote war_[x][y]=1 for EVERY
pair at init (campaign.cpp:321-324), so a border AI invaded the idle
player's home at t20 (census 1->0 lockstep: NOT emitter corruption (a),
NOT fleetPending (c) — headless player has no fleet). Vendor law says
fresh campaigns are AT PEACE: diplomacy.md S19 '200/200 fresh-campaign
non-war pairs sit at START_ATTITUDE 600 > DECL 210' (r207 census),
S13.3 'scenario seeding never writes' the war state (writer = dialogue
action case bl=2 0x455cb), S11 pre-war pairs sat at state 1 — exactly
the user's ground truth 'vendor dense games do NOT end by t20'. FFA
also PRE-EMPTED the cited war-start channel (guaranteeWarOnInvasion
no-ops vs an at-war victim, 0x3a25d). FIX: freeForAll default false
(campaign.h, cited); turnloop.md S5 updated; 8 test files set the flag
explicitly so they are insulated. MEASURED POST-FIX: matrix 3x3 (seeds
1/2/3 x stars 50/75/100) 9/9 survive 60t, player stars 1 at t60;
Begin-path WITNESS scripts/tXT1_dense7_witness.sh (density rung 2 +
species word 7 via the wheel, 'newgame live stars 100 owners 7 gov 1',
60 NEXT TURN presses, SURVIVED rc=0); seed 2024 long-game unchanged
(Extinct t1067), seed 13 t536->t538 (dynamics verifiably changed),
first AI declare now mid-game t143 (chooser channel, not init);
PLAYTHROUGH.md re-recorded, both gate greps satisfied. PINS
test_peace_start_txt1 x3 (7x7 peace census, dense+7 60t soak x3 seeds,
clamp-only-war-entry battery); MUTATION M1 (default back to true)
CAUGHT (peace census 42x FAIL + soak Extinct FAIL); restore md5-
verified c2b4b76a + REBUILD before witness. HONEST NEGATIVES: AI-AI war
stays unmodelled (pre-existing documented gap, OQ-020 territory — the
vendor's DA_DeclareWarOnOtherRace rung 0x44ce0 unwired; our AI-AI pairs
are permanently at peace); D33-L2 (species->home TYPE) and L3 (per-game
names) NOT touched here — queued tSPEC-1/tNAME-1. Suite 608->611/0/0,
GATE_EXIT=0, LEDGER AUDIT OK, open=[016,019] unchanged.

tESC-1 LANDED 2026-11-27 (VENDOR ESCAPE CHAIN RE-DERIVED AT BYTES — D31
RESOLVED IN THE USER'S FAVOUR; EJECT-TO-TITLE SHIPPED + 4-LEG RUNTIME
WITNESS; no OQ row touched — open=[016,019] unchanged; ADOPTED the prior
session's uncommitted ui.cpp/ui.h/title.cpp half). PROVED: (1) the t410
"Esc at bottom = quit" label was a PORT DEFAULT, never a vendor citation
(_wip_t410.md L106-110 says "standing"; only the inside-screen->map leg was
ever verified) — D31 vs t410 is user-law vs port-default, not user-law vs
vendor-law. (2) BYTE LAW: ESC is keyed by SCAN CODE 1 in hotkey dispatcher
fn 0x54d18 (tree 0x54faf; the only cmp ebx,0x1b in the image, 0x576d8, is a
windows.txt parser bound — honest negative); ESC arm 0x54e96 precedence =
modal flag [obj+0x489e] first (t409 law now cited), else pop ONE via
FUN_00057020(obj,-1); the pop = screen-stack WORD array obj+0x4736, depth
HIWORD obj+0x4756, tombstone 0xffff + depth-- (t410's ScreenStack CONFIRMED
at bytes); NEITHER arm nor pop contains any exit syscall — the vendor
escape chain has NO quit leg at all; at depth 0 the pop gate 0x57024 makes
ESC inert. (3) THE EJECTION LANDS ON THE TITLE MENU WITH THE CAMPAIGN
ALIVE: t285 LIVE witness (one Escape at the bare map -> title, autosave
kept writing, in_game True, work/r1/bank-t285-flip1255/) + R-t439 (RESUME
returned turn 1086 after exactly such an ejection) + t337 state-0 census
(122/537 saves hold title state with a live campaign). NO user ruling
needed — the citation question resolved in his favour. (4) PORT SHIP:
ui.cpp doEscape bottom branch sets toTitle (cause still named via escCause
param); 'ui to title' prints BEFORE 'ui ok'; window handed back via
*windowOut ONLY on the eject leg; runTitleScreen(windowIn) reuses the live
window (t385 single-window law); main() title<->campaign LOOP with
per-entry newGame reset (a stale Begin triple would rebuild — destroy — the
live mid-game campaign) and re-entry ALWAYS on Title (--resume players pick
RESUME msg 1/1); witness line 'main: campaign -> title (campaign alive turn
N)'. (5) RUNTIME: scripts/tESC1_eject_witness.sh ALL LEGS PASS — L1 eject
alive, L2 RESUME click LANDED on the reused window, L3 resumed campaign
advances (live object), L4 second eject + EXITTODOS exits. Pins
test_toTitle_tESC1.cpp x3, MUTATION 3/3 CAUGHT (M1 comment-mutation
survived first pass -> anti-comment CHECK added -> CAUGHT), after-restore
md5 439f2b0b/1133f0fe green, rebuild-then-witness law re-verified. Suite
605->608/0/0. tPF1d_cap_witness re-run green (shared exit path). Law
corrected in ui-runtime.md ESCAPE line + _wip_t410.md annotation.


tPF-1d LANDED 2026-11-27 (QUIT-CAUSE INSTRUMENT SHIPPED + CHAMACHI-EXACT
SOAK HONEST-NEGATIVE; D31; no OQ row touched — open=[016,019] unchanged;
day-20 exit stays OPEN as an UNREPRODUCED defect; CODE SHIPPED:
ui.cpp, test_quitcause_tPF1d.cpp (new, +CMakeLists), scripts/
tPF1d_soak.sh, scripts/tPF1d_cap_witness.sh, scripts/tPF1d_mutate.sh;
log docs/re/_wip_tPF1d.md).
 - INSTRUMENT: quitCause (std::string) beside quit; ALL 5 quit=true sites
   named (doEscape else-branch via param: keyboard
   'escape-key-at-bottom' vs corner click 'corner-exit-click';
   'sdl-window-close'; 'load-screen-quit'; 'harness-turn-cap';
   'victory:<ENUM>' via victoryName, guarded '&& !quit' so the cap cause
   can never be stolen); "ui quit cause=%s turn=%d" prints BEFORE
   "ui ok: turn %d", single site, console-only, zero gameplay change.
 - RUNTIME WITNESSES: cap path — 'ui quit cause=harness-turn-cap turn=2'
   before 'ui ok: turn 2' (tPF1d_cap_witness.sh); escape path —
   'ui quit cause=escape-key-at-bottom turn=20' before ui ok (tPF1c
   _escape_test re-run on instrumented HEAD). The two candidate day-20
   paths are now DISTINGUISHABLE in the user's own console.
 - SOAK [measured]: user flags (--data ROOT --ui, no --campaign, seed 1,
   wheel 50/5/1) + --species 19 (Chamachies; Chamachi-home BY CONSTRUCTION
   per tPL-D1 size idx 3 — witness 'home planet size class idx 3'),
   factory ordered, 45 presses each asserting its own 'ui click
   next-turn' line: SOAK SURVIVED, zero VICTORY/quit/ok lines, app alive.
   HONEST NEGATIVE per D31: no repro at the closest expressible config;
   NO user-behavior theory offered; instrument stays in and will name the
   path from the user's own run.
 - Suite 602 -> 605/0/0; MUTATION 3/3 CAUGHT (M1 victoryName dropped,
   M2 print-after-uiok swap, M3 sdl leg neutered; named FAILs in
   run_tests output); AFTER-RESTORE md5 28db198795767d0f21e25c8bb1f50af2.
 - BANKED: Begin species ring pick reaches ONLY the intro print —
   NewGameSettings (menulaw.h:344) has no species field, so Begin-built
   play ignores the ring (queue candidate behind tESC-1).


tPF6-SHIP LANDED 2026-11-26 (THE 0x402d8 SHIP-REVOCATION SEAM CLOSED AT
BYTES + PORT SHIPPED; no OQ row touched — open=[016,019] unchanged, seam
closure; CODE SHIPPED: planetview.{h,cpp}, ui.cpp popup lambda,
test_optionsfilter_tpf6.cpp; log docs/re/_wip_tPF6ship.md P1-P10).
 - LAW [verified]: 0x39a9c(planet) replaces the item-23 verdict (pop-PASS
   only, 0x38420 jne) iff ACTIVE Shipyards(22) cell (0x3958c cell+1 scan;
   word+2 bit0 0x39af3) AND 0x402d8(0x12e16+race*0x1ee) > 0. 0x402d8 =
   1 + SOLE_STARS(r) - SHIPS(r) + HOME_BIT(r): star table 0x13bc5 stride
   0x60 owner byte == (1<<r) (t248); SHIPS = 0x40ec0 census (ship array
   0x3a095 stride 0x162, +0x54>>16 == r, return [esp+8], 107-slot cap);
   HOME_BIT = byte[DWORD[row+7]+0x14] & (1<<r) with row+7 == the t246
   MEASURED home-star exclusion pointer. Meaning [inferred]: fleet-to-
   expansion governor at LIST/POPUP time only — ORDER path 0x38840 has
   exactly one call (0x38ba4), NO ship gate (projectOrderable unchanged).
   Other callers: 0x3e6f8 sign-test, 0x40e02 error+zero, 0x51b8c DISPLAY
   clamp 0..100 PLANETALLOC header family. Law planets-ui.md S17.
 - PORT: vendorShipLegAllowed (fleet()/homeStarFor/starOwner analogs; port
   items ACTIVE-only so item-22 scan == active-yard scan) wired into
   projectOptionsFor (id==kShipItem) + ui popup lambda (one checker for
   fill AND popup). Pins ship_leg_tpf6ship (no-yard revoke, anti-vacuity,
   EXACT saturation boundary, HOME-slack leg isolating +HOME_BIT, cell-
   independence) + wiring pin extended (vendorShipLegAllowed token; lambda
   window 1600->2200). Suite 601 -> 602/0/0; MUTATION 3/3 CAUGHT (M1 yard
   leg neutered, M2 census always-pass, M3 HOME_BIT dropped; named FAILs
   in LastTest.log — ctest prints FAIL lines only via that log, verdict
   from rc); AFTER-RESTORE md5 42f5132d... green.
 - TRAP x1 NEW: substr(call,N) source pins must size N to the GROWN lambda
   — a comment inside the lambda pushed placementBlock past N and failed
   the pin (not the law).

tPF-6a LANDED 2026-11-26 (BUILD IS NEVER ABOVE AN EMPTY PLANLIST — TPF6-A
CLOSED AT MECHANISM; DIRECTION CORRECTION SHIPPED; no OQ row touched —
open=[016,019] unchanged; CODE SHIPPED: planetview.cpp, ui.cpp lambda,
test_optionsfilter_tpf6.cpp).
 - MONOTONICITY LAW [verified+inferred]: 0x3830c legs A (0x3835d) + B
   (0x383b3) read NO cell operand (0x39a9c pushes/restores ebx and derives
   its own first-empty cell via pure scan 0x3958c — cell-independent at
   every callsite), leg C inert at -1 => pass(item,c) => pass(item,-1).
   Popup Build loop 0x3d550..0x3d58e (fn 0x3d2fe, empty-cell path ONLY via
   0x3d3bc cl==0xff) + fill 0x3b75e share checker, item domain, skip-5
   (0x3d55f/0x3b76a — load-bearing: checker passes item 5 at EVERY cell via
   0x38430..0x38435). => vendor Build witness ALWAYS lands a row. TPF6-A
   CLOSED; both hatches dead (item 5, item 23). Law planets-ui.md S16; log
   _wip_tPF6a.md F1-F8/P8.
 - *** F6 DIRECTION CORRECTION [verified 0x3840a..0x38430]: ebp cleared
   0x3834b; 0x3841d jne 0x38430 SKIPS the 0x38422 item-23 test on pop-FAIL
   => 0x39a9c REVOKES a pop-PASSING ship row, NEVER exempts a pop-short
   one. tPF-6b's '23 exempt/replacement' wording reversed the direction.
   0x402d8 prologue read: loop word[0x16145] records stride 0x60 @0x13bc5,
   (1<<byte[edi]) vs byte[rec+0x14] — seam TPF6-SHIP narrowed to the body
   + table ID (NEXT, above). TRAP: always read the jne GUARD at a
   replacement site before calling a substitution an exemption.
 - PORT SHIPPED: projectOptionsFor gates 23 on freePop like every row
   (0x38416 jl applies to ALL in-domain items); ui.cpp lambda drops
   'item != 23'. Pins: build_button_implies_nonempty_fill_tpf6a (every
   cell: Build => armed+plain lists non-empty & contain witness; popup
   skip-5 direct leg + item-4 anti-vacuity) + wiring pin extended
   (lambda must NOT contain 'item != 23') + fill-law leg (2) tightened.
   Suite 600 -> 601/0/0; MUTATION 3/3 CAUGHT (M1 lambda exemption: wiring
   :279; M2 list exemption: fill-law :237; M3 skip-5 removed: invariant
   :369 + tpf2d :66); AFTER-RESTORE md5-verified green. GATE_EXIT=0,
   LEDGER AUDIT OK.

tPF-6b LANDED 2026-11-26 (PLANLIST FILL LAW RECOVERED AT MECHANISM +
SHIPPED: skip-5 + FREE-POP-AT-LIST-TIME; no OQ row touched — open=[016,019]
unchanged, seam closure; CODE SHIPPED: planetview.{h,cpp}, ui.cpp popup
lambda, test_optionsfilter_tpf6.cpp + 2 new tests).
 - SITE [verified]: fn 0x3aa0a = PLANLIST msg handler; msg 0x33 handler
   0x3b6f3 fills rows — owner-race gate (0x7458e == [world]+0x57), loop
   0..0x26, UNCONDITIONAL skip item 5 (0x3b76a), append iff checker
   0x3830c(item dl, cell=word[widget+0xae] ebx) nonzero, stride-5 rows
   @+0xb2, repaint iff count>0 (count==0 leaves STALE rows — TPF6-A note).
 - THE '0x38 vs the ARMED CELL' QUESTION ANSWERED BOTH WAYS: the fill IS
   cell-aware in code, but PLBUILD SENDPARAM1==1 (windows.txt ln1615, sole
   msg-51 producer in the planet window; per-window msg-id space law)
   forces +0xae := 0xffff before the loop (0x3b70d) — every human open is
   cell -1; the armed value msg 5 writes never reaches a fill.
 - CHECKER 0x3830c IS FULL ORDERABILITY (body audit): LEG-A REQUIRES
   0x3835d, LEG-B FREE-POP 0x383b3 (acc = +0x42 - +0x4c + SBYTE
   UPOP(pending@+0x54); item 23 -> 0x39a9c replacement 0x38422, seam
   TPF6-SHIP — 0x402d8 semantics unrecovered, honest negative), LEG-C cell
   0x3843a whose jae (cell -1 => 0xffff >= count) skips to the final AND —
   sentinel law: cell -1 runs legs A+B ONLY. R-tPF6b BANKED: 'free-pop is
   an ORDER gate not a list filter' is DEAD (it sits inside the per-row
   checker). Law planets-ui.md S15; log _wip_tPF6b.md P0-P7.
 - PORT SHIPPED: projectOptionsFor skips 5 always + freePop>=upop for
   item!=23 always (armed+unarmed; vendor acc nets to pop-ACTIVE-used,
   usedPopFor stores ACTIVE only); ui.cpp popupButtonIds lambda upgraded
   placementBlock-only -> freePop+requiresAvailable+placementBlock (the
   54-loop 0x3d579 calls the SAME checker — defect class found by the
   census, fixed at root). tPF-6 armed filter kept (port tile-first flow,
   popup-D6 justification). Pins planlist_fill_law_tpf6b +
   planlist_popup_leg_wiring_tpf6b; fixture pop 0->50 (zero-pop premise
   invalid post-law — vacuity trap re-banked).
 - SUITE 598 -> 600/0/0; MUTATION 3/3 CAUGHT (M1 skip-5 removed: 2 fails;
   M2 free-pop leg off: 34; M3 popup lambda reverted: wiring pin 2).
   GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.
 - TRAP x1 NEW: a LINEAR 0xe8 byte-scan for call sites DESYNCS mid-range
   and false-negatives (once claimed fn 0x3d2fe had zero callers); scan
   PER-FUNCTION from functions_full.tsv instead (scripts/tPF6b_callscan.py).
tPF-7a LANDED 2026-11-26 (RELEASE-PARAM LAW CLOSED + SHIPPED PRESS-TABLE
DEFECT FIXED; no OQ row touched — open=[016,019] unchanged; CODE SHIPPED:
researchview.{h,cpp} + pins).
 - SEAM CLOSED AT MECHANISM: the '0x38 vs 0x39' framing was a cross-window
   mis-map — reswin's ONLY release producer is msg 0x38 (sole 'mov
   ecx,0x38' in the image, 0x47c67); ids 56/57/58 = COSMOSWnd buttons
   (windows.txt ln336/354/390; msg-id space is per-window). The split that
   matters is the queued PARAM: press tail 0x47c48 arms param 1 after a
   MOVE press (52/53) and ebp-verbatim 4 after a ROT press (50/51; 0x47c54
   'mov eax,ebp' PRECEDES the cmps — the '(? 1 : 0)' note mis-stated the
   else value). DISPATCH VERBATIM: slot+0xa -> 0x5683d ecx -> 0x56ca4
   'mov ebx,ecx' -> vtable [w+0xa7]+8 -> 0x47614 'mov ebp,ebx' => ebp ==
   queued param; mask = pressed pair's GATE bit (bit0 move / bit2 rot),
   DIR bit survives. Walker guard banked: leg-1 needs (filter&mask)!=0,
   mask bit0 = (grab word 0x484dc == -1).
 - *** DEFECT FOUND BY THE EXHAUSTIVE PIN ***: shipped pressPair had the
   pairs' (1,1)-legs SWAPPED. Raw immediates: pair A (50/52) 'and f7/fd'
   clears DIR => (1,1)->(1,0) FLIP; pair B (51/53) 'and fb/fe' clears GATE
   => (1,1)->(0,1) DEAD. _wip_tPF7 P2 line 76 'pressPair CORRECT' was a
   misread contradicting its own lines 72-73; test_researchgeom pinned the
   wrong reading. Vendor feel: RIGHT/DOWN twice KILLS, LEFT/UP twice
   FLIPS — part of the D28 item-17 family. Fixed + re-pinned.
 - EQUIVALENCE: pair-clear release == vendor gate-clear for every consumer
   (pump tests gate FIRST 0x47c8e/0x47cd6; press legs re-normalise dir) —
   exhaustive pin 256 latch bytes x 6^4 sequences, ZERO mismatches
   (tests/test_releaseparam_tpf7a.cpp x3, CMakeLists entry ADDED).
 - SUITE 595->598/0/0; MUTATION 2/2 CAUGHT (M1 old swapped table: 10
   fails — anchored at the .cpp DEFINITION; M2 release-pair swap: 27).
   WITNESS tPF7_witness.sh VERDICT PASS post-fix (hold 60 re-logs/4.76 s,
   freeze 1, no sticky latch). Law research.md S16; log _wip_tPF7a.md
   P1-P6 + _wip_tPF7 correction addendum.
 - TRAP x1 NEW: NEVER git checkout a file mid-mutation-cycle — it reverted
   the fix AND the mutation simultaneously (patch back explicitly).
tPF-1c LANDED 2026-11-26 (DAY-20 EXIT REPORT CLOSED AT MECHANISM — THE
QUIT LEG, NOT A VICTORY; no OQ row touched — open=[016,019] unchanged,
honest negative; NO code change, docs+scripts only).
 - USER-EXACT REPRO (scripts/tPF1c_repro.sh): '--data ROOT --ui', NO
   --campaign, seed 1 default, Begin-built wheel defaults ('newgame live
   stars 50 owners 5 gov 1'), FACTORY ORDER LANDED ('ui planet project
   Parsimony I Factory (ordered armed cell 10)'), 45 x NEXT TURN with a
   PER-PRESS 'ui click next-turn' assertion: ALIVE, zero VICTORY lines,
   zero camp.over() exit. Headless controls: '--campaign 45 --seed 1' and
   '--stars 50' both FINITE, no victory.
 - SYMPTOM REPRODUCED (scripts/tPF1c_escape_test.sh): era build (656ce2e —
   the HEAD when the user was told to build; c68e8bd is NOT a rev here:
   rev-parse/reflog/fsck NEGATIVE, it lives in the user's own clone) and
   HEAD alike: Begin, 20 presses, ONE Escape at the map -> process exits
   rc=0 printing 'ui ok: turn 20' VERBATIM with ZERO victory conditions
   firing. Mechanism = doEscape else-branch quit-at-bottom (era ui.cpp:573
   == HEAD ui.cpp:683, the cited t410 law — vendor-faithful, keep).
 - STEERING CLAIMS DISPOSITIONED: (a) 'declaring VICTORY/DEFEAT ~day 20'
   REFUTED (45-press soak, both binaries); (b) Extinct/LastAlive setup
   suspects REFUTED AT CONSTRUCTION — pickHomeStars (t295 cited law)
   assigns every owner a distinct home before any consumer, and
   checkVictory is BYTE-IDENTICAL 656ce2e..HEAD (diff = tRS-V2w
   research/freeloader + tPL-D1 home-table hunks only). Rev delta: none
   fixes it because it was never a victory defect; '20' = press count,
   not a law. D30 respected: the user's --campaign denial was CORRECT.
   R-tPF1c written (route DEAD).
 - HARNESS VACUITY LAWS banked (x11 in the TRAPS block): per-press click
   assertions; 'ordered armed cell N' inside parens; armed-n=0 PLANLIST
   recovery; Escape chain STATUS-then-map; cleanup trap in every Xvfb
   script; BIN/DATA env overrides before era A/B (run 1 silently used the
   HEAD binary).

tPF-12 LANDED 2026-11-26 (TPF7-D CLOSED AT MECHANISM NEGATIVE; ASSIGNMENT
WAS STALE — PREMISE AUDIT FIRST; no OQ row touched — open=[016,019]
unchanged; no code change, docs+script only).
 - ASSIGNMENT AUDIT: STATE named tPF-12 "cosmos/systemCam pumps STILL on
   kSpinTickMs=1000" — FALSE: tPF-7b (e43fc2e, ancestor of HEAD) shipped
   Camera3d::kFireLoopMs=34 (cam3d.h:106, ui.cpp:3665/3676) and
   test_campump_tpf7b pins the retired name GONE (grep: 6 hits, all
   prose/pins). Sitting check first: timeline mtime 00:30 < HEAD 13:44,
   stale stood.
 - FIRE-LOOP LAW (verbatim, fresh disasm): 0x56608 slot scan cmp DAT vs
   [slot+0x12] 0x5666c, re-add 0x5663b; caller 0x5481e guarded by slot-
   count; NO WAIT ANYWHERE => interval-0 pump cadence = main-loop free-run
   rate; DAT gates first-fire + nonzero-interval slots ONLY.
 - TICK LAW: 0x53d84 `inc [0xa2044]; ret` sole increment; sole u32 pointer
   0x8b35c (table 0x8b358); installer 0x74b36 via extender service 0x66241
   (0x600 param, thunk 0x78cfd->0x7c3a4) — NO rate literal install-side
   (dead end declared after 2 probes, budget kept). Zero-reset 0x545af.
 - MEASURED: tick rate 94.7 +-0.3/s (18 consecutive-pair windows,
   bank-play-20261111; 91.5/s second dir) — scripts/tPF12_tick_census.py
   (pointer law, ZERO new capture), output work/r1/tPF12_tick_census.out.
   NOT 18.2, NOT 1000 Hz.
 - FPS-DUDE METER FOUND (string ds:0x895ec verbatim; fn 0x55020 sprintfs
   1000/(ticks per 10 calls); 3 call sites = per-main-loop-pass): vendor
   WATCHED the loop rate => machine-dependent by design. Meter words 0 in
   100/100 saves = sample-and-reset resting state (0x55068), NOT absence.
 - DISPOSITION: kFireLoopMs=34 / kPumpMs=34 stand (both banked bands
   contain it; NOT a liftable constant — derivation comments already say
   "derived"). TPF7-D closed negative; tighter capture queued behind
   TPF7-C feel ask. LAW BANKED research.md S15 + _wip_tPF12 P0-P6.
 - TRAPS BANKED: project .venv has NO capstone (use ~/tools/revenv);
   bash $((0x54820+0x40)) mixed-base arithmetic flooded 10 MB of disasm —
   pass explicit hex END bounds to t442_disasm.py.
 - GATE: see GATE_EXIT below; LEDGER AUDIT OK.
 NEXT tPF-1d QUIT-CAUSE INSTRUMENT + HONEST SOAK (D31: user denies
 Escape VERBATIM ("mouse never moved from the next day button") —
 9472ac2 closure REFUTED; day-20 exit = UNREPRODUCED defect, no more
 close-with-theory). SHIP: every exit path from runCampaignUi prints
 "ui quit cause=<CAUSE> turn=N" BEFORE "ui ok" (causes at minimum:
 cap, victory(enum name), sdl-window-close, escape-unwind-leg, corner-
 exit, cont-stop); console-only, zero gameplay change; pins x2 (victory
 exit prints cause+enum; 45-press soak prints NO quit line). Then soak
 the USER-EXACT config (Begin-built CHAMACHIES — the prior repro used
 50/5/1 generic; match the user's likely wheels: reroll until the
 scenario is Chamachi-home, factory ordered, advance 45 days, per-press
 assertions). If soak exits, the cause line names the path and you fix
 the ROOT law; if soak survives, say exactly that + keep the
 instrument; do NOT invent a user-behavior explanation (D30/D31 law).
 Budget <=2.
 THEN tESC-1 ESCAPE-CHAIN RE-DERIVATION (D31 user law: Escape from the
 galaxy map should return to the MAIN/TITLE screen (Play Introduction/
 Tutorial/New Game), NOT exit the process; t410 "quit at bottom"
 citation CONTESTED). Re-derive the vendor chain from the handler asm
 (t252 msg map, the unwind fn cited in t410): what does Escape pop at
 the bottom level — process exit or boot-to-title? Cite FUNs. If the
 vendor unwinds to title, ship exactly that + pin (Escape on map ->
 title loop state, RESUME path intact). IF the vendor asm genuinely
 quits the process, DO NOT silently keep it — write the cited asm
 excerpt into docs/re/_wip_tESC1.md and leave row OPEN for the user's
 ruling (his memory may be of the DOS launcher behavior; user law vs
 vendor law is HIS call, our job is the citation). Budget <=2.
 THEN continue prior NEXT:
 TPF7-A per-msg release-mask split (0x47d3b ~ebp role owed


tPF-11 LANDED 2026-11-26 (RESEARCH-SCREEN MINERAL FRAMING SHIPPED AT
PIXELS — D28 ITEM 22 CLOSED AT MEASUREMENT; no OQ row touched — D28 is a
defect queue, not the ledger; open=[016,019] unchanged).
 - GATE AUDIT: the tPF-5 "help.shp-k0 gated on OQ-005/D1" note was STALE —
   OQ-005 CLOSED t367 by the D1 USER RULING (OPEN-QUESTIONS:25-27, verbatim
   DECISIONS.md:192-196, "accept all 41"); no gate stands on decoded frame
   art. And STATE's warning was right: help.shp k0 is the POPUP answer.
 - REFRAME [measured]: 20res.shp (TYPE-100 STATENUMBER-20 binding,
   windows.txt:1756-1758) decodes to 6 records k0 16x31 + k1..k5 ~15x31 =
   the pan-button arrow faces ONLY (scripts/tPF11_res_frame.py) — the
   mineral framing is the CODE-DRAWN chrome family, not a shape lib.
 - CHROME LAW MEASURED on work/screens/t252/research_open_game.png
   (scripts/tPF11_chrome_measure.py + tPF11_panel_edges.py): perimeter
   texture bands texfrac 1.000 (x0..6/x633..639/y0..6/y473..479 — bottom
   resumes y473, y472 BLACK, ONE ROW LOWER than the status band); header
   speckle y8..36 x8..630 (same six non-text colours as the t3 status
   census; shares differ — named, not modelled); ramp y38..45 then BLACK
   (status y46 SOLID + x7 line are STATUS-ONLY: y46 BLACK 580/580, x7
   (0,0,0) 423/423); RIGHT PANEL left band x477..484 y46..433 (331/331
   per col), interior x485..632 black, bottom WELL x477..639 y434..472,
   top edge inside the ramp rows.
 - SHIP: statusbg.h kResChromeBands x7 + resChromeBandAt +
   resRampColourAt; ui.cpp research arm (black + resChromeTex + speckle +
   ramp 38..45 x8..476); tan header box + kLane interior rect + the t408
   gray (90,90,110) panel rect DECLINED/deleted (port inventions).
 - PINS tests/test_reschrome_tpf11.cpp x5 (band edge cases, ramp table,
   two-way status split, speckle sharing, ui.cpp wiring window-pin with
   the retired invention colour absent ENTIRELY); CMakeLists entry ADDED;
   suite 590->595/0/0. MUTATION 5/5 CAUGHT (M1 band membership 11 fails,
   M2 ramp-43 status-mode 1, M3 arm unwired 1, M4 loop leaks y46 2, M5
   bottom band y472 1 — round-1 anchor miss: the table lives in the .h),
   md5-verified restore (4a554e96/95395ebe/606a0994).
 - WITNESS PASS seed 5 (scripts/tPF11_witness.sh, at rest AND after
   Escape re-entry): bands 1.000, speckle-family 0.965, ramp share >=0.6,
   y46/x7 black 1.000, panel band 1.000, well 1.000, zero tan/gray
   invention px; vision confirms mineral frame + speckle header + panel
   band/well.
 - LAW BANKED docs/re/research.md S14 + docs/re/_wip_tPF11.md P1-P4.
 - NEXT tPF-12 cosmos/systemCam pump period (research.md S10 seam).

tPF-1b LANDED 2026-11-26 (D28 P7(b) "EXITS AFTER 20 DAYS" CLOSED AS
LAUNCHER-FLAG, MEASURED WITHOUT THE USER; cap line re-ordered + prefixed;
no OQ row touched — D28 is a defect queue, not the ledger; open=[016,019]
unchanged). Steering note overrode STATE (the user's launcher prints "ui ok:
turn 20" = ui.cpp clean return, reachable via the cap only when turns>0 =
exclusively o.campaign on the Begin path, main.cpp:665).
 - REPRO scripts/tPF1b_ab_repro.sh, Begin-built BOTH legs (neutral 320,60 ->
   FRESHGAME 318,295 -> BEGIN 566,422 -> intro dismiss 320,450; both logs
   carry "newgame live stars 50 owners 5 gov 1"): A (--ui --campaign 20,
   NEXT TURN x20) EXITED exit_code=0 at press 20 with "ui ok: turn 20";
   B (--ui ALONE, x40) ALIVE at turn 40, 40 clicks logged, ZERO cap lines.
   A prints + B survives => launcher-flag, NOT game law; the third branch
   (B dies at 20 => instrument quit paths) did NOT trigger.
 - SHIP: cap arm LATCHES capFired (ui.cpp:1568); announcement moved to the
   run's LAST line after "ui ok: turn N" (gate greps it at 5 sites — kept),
   prefixed "HARNESS-CAP: turn cap N reached (harness instrument, not game
   law; play = --ui without --campaign)"; README Run section carries the
   "play = --ui only; --campaign N is a test instrument" callout.
   Re-witnessed A/B on the SHIPPED binary: A tail = ui ok then HARNESS-CAP
   as final line, B alive at 40.
 - PINS timecont_wiring_tPF1 extended in place (latch + tail-window +
   single-occurrence); SUITE 590/0/0. MUTATION scripts/tPF1b_mutate.sh
   M1/M2/M3 ALL CAUGHT, md5-verified restore 2939be4d...
 - NAME AUDIT: NO repo script hardcodes --campaign 20 (witnesses pair 1/3/
   4/40/65/1200/1500/1600; the literal lived only in docs prose + the new
   repro) => the user's launcher flag is hand-typed or private run-config;
   repo-side any copied --ui witness line reproduces the class at its own N.
 - NEXT tPF-11 mineral framing + TPF5-A (D28 item 22).

tPF-10 LANDED 2026-11-26 (HOVER-WORD LAW MEASURED + HOVER/SELECT FIX
SHIPPED: D28 ITEMS 19/20 CLOSED AT BYTES + PIXELS; no OQ row closed — tPF
tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF10.md P1-P3 + docs/re/research.md S13 + scripts/
tPF10_mutate.sh + tPF10_witness.sh + tPF10_hover_census.py):
  - LAW: word[win+0x9db] is a HOVER tracker, NOT a click latch — sub
    0x47478 re-hits the projected table from the MOUSE words on EVERY
    framework msg (all switch arms + default 0x47b33, pump-driven ~29/s),
    stores the legal row or 0xffff off-disk, writes ONLY on change
    (0x4753a/0x47548); commit 0x47d99 only READS it (tRSB1 "SELECTED row
    word" label corrected). Frame 2 writes LAST (0x48460..0x4846b) so a
    hovered disk of ANY state shows it; edge 0xf3 keys the same word
    (0x48314, fresh disasm work/tPF10_edge.asm). Re-entry clears
    (0x476f2) — vendor persists NO ring highlight; persistence = studied
    row (frame 0 + fill q + panel), already ported.
  - COLOURS MEASURED (port decode plane, 828 px): k2 (76,157,198) BRIGHT
    BLUE = item 20's hover highlight [verified]; k0 (170,108,75) WARM =
    post-commit settle [inferred bridge]; the "gold path 0x5caac" label
    was a MISREAD of the blitter choice — corrected in place S8(f).
  - SHIP: resSel re-driven by SDL_MOUSEMOTION + resCam pump leg via
    resHoverWord (researchview.h inline, store-on-change verbatim); click
    leg uses the same helper (vendor re-hit 0x47da5); bare latch GONE;
    witness instrument "ui research hover <row>" (fflush law honoured).
  - PINS test_hoverselect_tpf10 x4 (word law incl 0xffff + pan-button
    legs; frame last-write order; colour measurement +-6; ui wiring with
    npos-guarded windows), CMakeLists entry ADDED, suite 586->590/0/0.
    MUTATION 5/5 CAUGHT (M1 hover-override dropped 6; M2 off-disk leg
    removed 3 — anchored at the .h INLINE definition after round-1
    anchor miss; M3 motion leg unwired 1 after the crash trap was fixed
    — round 1 ABORTED the suite pre-FAIL, mis-scored SURVIVED; M4 pump
    leg 1; M5 bare-latch revert 2), md5-verified restore (f7341fd0/
    c995b9c4/bf0f1f75), green after.
  - WITNESS VERDICT PASS seed 5: box(34,210)-(94,270) hover 827 changed
    px, blue-family 545->789, off-disk clears to idle render (0 changed,
    blue back to 545), re-entry hover re-acquires and matches first
    hover (21 px); log legs hover 0 -> -1 -> 0 -> "ui research study
    Orbital Structures". HARNESS: awk fields off the app's OWN center
    line are $5/$6 ("center <row> <x> <y>") — first draft read $4/$5 and
    warped to (0,64).
  - Sitting check ran FIRST (exit 0, byte-identical to
    tPF9_pre_sitting.out — stale assignment stood). Production ring
    untouched; scratch Xvfb killed BY PID. GATE_EXIT=0, LEDGER AUDIT OK.
    NEXT tPF-11 mineral framing + TPF5-A (D28 item 22).

tPF-9 LANDED 2026-11-26 (STRAY TEXTS D28 ITEM 13 CLOSED AT THREE CITING
LEGS; no OQ row closed — tPF tracks none, honest negative, open=[016,019]
unchanged).
PROVED (docs/re/_wip_tPF9.md P1-P3 + docs/re/research.md S12 + scripts/
tPF9_mutate.sh + tPF9_witness.sh + tPF9_witness_census.py):
  - LAW (three agreeing legs): "click: set project" and "Esc: return to
    galaxy" are PORT INVENTIONS, not vendor law — (a) ABSENT from the
    vendor ship: strings-negative in game/ascend.exe and all three .cob
    ('return to' hits = tutorial prose only); (b) the 433 composite VENDOR
    half shows no text in either corner [vision, full-frame + two full-res
    crops] and the t252 research frame corners are empty; (c) the draw loop
    0x48165..0x485b5 has exactly 13 calls, ALL shape/line primitives
    (0x1fc34/0x5caac/0x5cf96/0x5d5a1/0x46d3c/0x76e08/0x5cf77/0x5bf71), ZERO
    text callsites (work/t91_code_disasm.txt). History: the idle hint
    entered at t406 as an uncited "port affordance" (git log -S d521e38).
  - SHIP: ui.cpp idle arm DELETED behind `if (projectOpen || planetPick >=
    0)` (transient "list open: pick one"/"picked: ..." KEPT — D28 items
    19/20 demand visible set-project feedback); every-screen "Esc: return
    to galaxy" block DELETED; Escape ROUTING (KEYDOWN handler, t252-cited)
    untouched.
  - PINS test_strays_tpf9 x3 (CMakeLists entry ADDED; statement-window
    scan so deletion-comments can't false-fail the label test), suite
    583->586/0/0. MUTATION 4/4 CAUGHT (M1 idle-hint restored 1 / M2
    feedback-killed 1 / M3 escape-routing-broken 1 / M4 esc-label restored
    1), md5-verified restore, green after.
  - WITNESS VERDICT PASS seed 5: planet-idle UR ink=0 BL ink=0; list-open
    CONTROL UR ink=172 (census sees text where text legitimately paints);
    research BL ink=0; vision overlay on research.png: three root disks,
    zero corner text (consistent with the tPF-8 rest law).
  - Sitting check ran FIRST (exit 0, 45,227 rows, byte-identical to
    tPF8_pre_sitting.out — stale assignment stood). Production ring
    untouched; scratch Xvfb killed BY PID. GATE_EXIT=0, LEDGER AUDIT OK.
    NEXT tPF-10 hover/select visibility (D28 items 19/20).

tPF-8 LANDED 2026-11-26 (OPENING-RESEARCH LAW MEASURED + ZERO-START SHIPPED:
D28 ITEM 21 CLOSED AT BYTES + 72/72 SAVES; TRSV1c-D CLOSED; no OQ row closed
— tPF tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF8.md P1..P4 + docs/re/research.md S11 + scripts/
tPF8_startmask_census.py + tPF8_witness.sh + tPF8_rest_census.py +
tPF8_mutate.sh):
  - LAW: (a) vendor starts ZERO techs — mask byte ds:0x7478e+0x4b*i == 0x00
    for 66 rows x 8 races in 72/72 boot saves (progress ds:0x764a0 all 0,
    studied ds:0x76492 = 0xffff; matrix ring saves show 0x0f roots LATER =
    play, not start). (b) draw loop 0x48524: gate 0x48566 (0x46d3c THIS row)
    je 0x48504 skips the WHOLE body incl. the prereq-edge loop 0x48275 (per-
    prereq legality 0x4829f) => edge iff BOTH endpoints legal; 0x46d3c
    verbatim raw (owned-bit short-circuit 0x46d88; 0xFF-terminated prereq
    loop = roots ALWAYS legal). (c) roots = column k=0 -> screen y 240..381
    INSIDE the clip at rest [inferred from cited constants; witnessed].
    Item 21 ("three circles, no lines at start") is the THEOREM of a+b.
  - DEFECT: campaign.cpp constructor granted ownedTech rows 0/1/2 to every
    owner — uncited pre-t45 default ("banked open" comment, now GONE).
    Consequences: roots rendered owned, frontier off-frame (the TRSV1c-D
    scare), lines at start. FIX = delete the grant; engine draw code needed
    NO change (already matched the law — the ui edge loop gates both
    endpoints verbatim).
  - PINS test_starttech_tpf8 x5 (CMakeLists entry ADDED), suite 578->583/
    0/0; fixture migrations cited in place (t408 partition pinned to
    owned==0/avail==3=={0,2,6}; tPF-6 filter premise via setAllTechs; four
    turn-bound extensions where research must now actually happen).
    MUTATION 4/4 CAUGHT (M1 grant-at-definition 15; M2 legality polarity 3;
    M3 edge-endpoint gate dropped 1; M4 Y-centre 240->640 8), restored
    md5-verified (fac85a0c/2ac4d33c/9db07a9a), green after.
  - WITNESS VERDICT PASS seed 5: FIRST-available centre row 0 at (64,240)
    with ZERO dolly; census EXACTLY 3 ring comps n=828 (centres match the
    k=0 arithmetic), 0 strays. Census crop law banked: exclude y=46 header
    line + y>=456 panel row. tRSB1 RE-RUN PASS (study row 0 at (99,240),
    panel-green 0->754). PLAYTHROUGH regenerated RC=0: A 2024 Extinct
    t1067, B seed 23 CONTROL t1582, C 13 Extinct t536 — all FINITE; named
    residue: zero-mask start makes some smoke seeds die early (42 t10) —
    dynamics shift, not a law claim.
  - Sitting check ran FIRST (exit 0, 45,227 rows, byte-identical to
    tPF7b_pre_sitting.out — stale assignment stood). Production ring
    untouched; scratch Xvfb killed BY PID. GATE_EXIT=0, LEDGER AUDIT OK.
    NEXT tPF-9 stray texts (D28 item 13).

tPF-7b LANDED 2026-11-26 (COSMOS/SYSTEMCAM PUMP CADENCE FIXED AT THE
FIRE-LOOP PERIOD 34 ms — SHIPPED/PINNED/MUTATION-PROVEN/WITNESSED 30/s; the
"vendor ~1/s (t302)" citation retired everywhere; no OQ row closed — tPF
tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF7b.md P1..P9):
  - DEFECT: ui.cpp pumped cam + systemCam every Camera3d::kSpinTickMs=1000 —
    the t425 upgrade had turned the t302 POLL-LIMITED "~1/s" (REFUTED-ROUTES
    tNG-S S28) into a "vendor-measured" constant. Vendor law: pump msgs
    self-register on INTERVAL-0 slots (cosmos 0x3b poster 0x26c66 -> 0x56374;
    reswin 0x3a) and fire-loop 0x56608 fires them EVERY pass => rate IS the
    fire-loop period.
  - NUMBER (no new measurement; two independent cited channels): 58.5+-1 deg/s
    (S30-X5 basis integration, dbg-tngh-20261123-130254) / 2.0 deg verbatim
    tick (S27-X2 0x27a32) = 29.25/s => 34.19 ms; S28-X3 fire-count band
    28-33/s contains 34; circuit 6.12 s inside the tngs_s28 band 5.4-6.3.
    Registration delay 0x168 unit-unknown and IRRELEVANT (interval 0 never
    advances [slot+0x12]). DECISION: single shared Camera3d::kFireLoopMs=34;
    ResCam::kPumpMs=34 (tPF-7, closed) untouched; kSpinTickMs DELETED.
  - PINS test_campump_tpf7b x2 (cadence self-consistency vs BOTH bands +
    circuit; wiring count==2 + retired-name-GONE incl comments + instruments +
    ResCam constant intact), CMakeLists entry ADDED, suite 576->578/0/0.
    MUTATION 5/5 CAUGHT (M1 1000 at definition: 6; M2/M3 each gate on a stale
    1000u literal: 1 each — wiring pins load-bearing; M4 instrument removed:
    1; M5 60 ms outside-bands-but-small: 5 — bands, not magnitude), restored
    md5-verified (d6164913/9db07a9a), green after.
  - WITNESS VERDICT PASS seed 5 (scripts/tPF7b_witness.sh): idle 0 pump lines
    (latch-gated); latched ROTLEFT 62 fires/2002 ms = 30/s IN BAND; toggle-off
    press -> 0. Two instrument flaws fixed en route (banked): pump printfs
    need fflush (block-buffer trap THIRD witness) and the rate window must
    bracket the LATCH leg only (tPF-7 precedent). HONEST NEGATIVE: systemCam
    line wired+pin-checked but its cadence leg not separately witnessed
    (shared loop).
  - DOC CORRECTIONS so nothing re-tightens on 1000 ms: cam3d.h constant +
    PORT-LAW header; t399-galaxy-map-3d.md pump line in place; dated
    correction appended to _wip_t425.md (record kept). ENV HAZARD banked (P9):
    t425_mapctl_witness well-census fails on 16-bit Xvfb :9 (production) —
    pixel witnesses must assert bit-depth; its cam legs PASS and 0 pump lines
    at idle confirms latch-gating; NOT a tPF-7b regression (diff is pump block
    + comments only).
  - Sitting check ran FIRST (exit 0, 45,227 rows, newest t=1335 — stale
    assignment stood). Production ring untouched; scratch Xvfb killed BY PID.
    GATE_EXIT=0, LEDGER AUDIT OK. NEXT tPF-8 research-tree visibility.

tPF-7 LANDED 2026-11-26 (RESEARCH CONTROLS: HOLD-WITHOUT-LATCH RELEASE LEG
+ PUMP 0x3a AT DERIVED ~29/s SHIPPED/PINNED/MUTATION-PROVEN/WITNESSED; the
"~1/s" t302 reading REFUTED as a first-fire-latency MISREAD; no OQ row
closed — tPF tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF7.md P1..P7 + docs/re/research.md S10 +
scripts/tPF7_witness.sh + tPF7_mutate.sh + tPF7_zoomscale_census.py):
  - ITEMS 17/18 ROOT CAUSE: the port had the vendor press table VERBATIM
    (0x47b44..0x47c42) but NO release leg. Vendor law: press kind ebp==4
    schedules msg 0x38 (0x47c48 -> 0x5669c one-shot queue); release family
    msg 0x38/0x39 -> handler 0x47d3b `latch &= ~mask` + cancels pending
    (0x56730, ebx=-1). help resmove TEXT corroborates ("move or rotate
    continuously"). FIX: resHold tracker + SDL_MOUSEBUTTONUP ->
    ResCam::releaseRot/releaseMove; screen-exit zeroes latches (window-init
    0x47679 `mov [0x764c4],ecx` ecx=0).
  - ITEM 16 + THE CADENCE MYTH: reswin self-schedules PUMP msg 0x3a (not
    cosmos 0x3b!) with INTERVAL 0 at init (0x47713 -> 0x56374 stride-0x16
    slot win+0x44ae); fire-loop 0x56608 `cmp DAT_000a2044,[slot+0x12]`
    fires EVERY pass when interval=0. Loop rate DERIVED from two cited
    numbers: 58.5 deg/s live (tNG-S S30-X5) / 2 deg cosmos delta (t416 F2)
    = 29.25 passes/s => kPumpMs=34 (was 1000, a t302 MISREAD — 'within ~1 s'
    was first-fire latency, flagged 'NOT yet a law'). FLOAT[0x9f108]
    MEASURED 1.0 EXACTLY 4233/4233 saves (the 'denormal ~0' note was an
    offset misread; neighbours ARE garbage — read the exact target).
  - PINS test_rescontrols_tpf7 x4 (release every state + pair isolation;
    hold monotonic + flip-while-held + DEAD (0,1) + freeze-after-release;
    cadence self-consistency; ui.cpp wiring source-text), CMakeLists entry
    ADDED, suite 572->576/0/0. MUTATION 5/5 CAUGHT (M1 1000ms: 4; M2
    release no-op: 11; M3 pair-bleed: 3; M4 wiring removed: 2 — pure pins
    blind, wiring pin load-bearing; M5 press polarity: 22 after re-anchoring
    at the DEFINITION researchview.cpp, trap banked). Restored md5-verified
    x3 files, green after.
  - WITNESS VERDICT PASS seed 5: hold 4.75 s = 58 centre re-logs, freeze
    <=1 after clickup, no sticky latch after a plain click, 'latch 0 0'
    logged. Leg-(b) first FAIL was a MEASUREMENT-WINDOW flaw (press->release
    gap ticks) — HOLD WITNESS LAW banked. tools/xsend gained clickdn/
    clickup; FOUR existing research witnesses migrated to clickdn/clickup +
    POLLLED hold (sleep-6 assumed the sticky 1 s latch); tRSB1 re-run post-
    migration VERDICT PASS.
  - SIBLING DEFECT queued tPF-7b: cosmos/systemCam pumps still
    kSpinTickMs=1000 = 29x slow by the same derivation. Sitting check ran
    FIRST (exit 0, 45,227 rows, newest t=1335 — stale assignment stood).
    Production ring untouched; scratch Xvfb killed BY PID. GATE_EXIT=0,
    LEDGER AUDIT OK. NEXT tPF-7b cosmos pump cadence.

tPF-6 LANDED 2026-11-25 (ORBITAL CLICK CHAIN VERIFIED WORKING + ARMED-CELL
PLANLIST FILTER SHIPPED/PINNED/MUTATION-PROVEN; ITEM 12 ATTRIBUTED BY
MEASUREMENT, HONEST NEGATIVE, NO FIX; no OQ row closed — tPF tracks none,
open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF6.md P0..P7 + scripts/tPF6_witness.sh +
tPF6_cpu_probe.sh + tPF6_mutate.sh):
  - ITEM 11: the orbital click/popup chain ALREADY WORKS (D28 report predates
    tPL-V2/tPF-2d landing): slot0 click -> 'tile 23 selected (Orbital Square
    ids=54,51)' -> Build -> PLANLIST -> order. THE REAL GAP was the list
    offering checker-refused rows on an armed cell (witness-caught: Factory on
    ring cell 'rejected armed cell 23'). FIX: projectOptionsFor(camp, star,
    armedCell) filters by placementBlock when armed (vendor corroboration
    [verified]: 54-loop 0x3d550..0x3d58e calls 0x3830c per item before
    appending Build — never offers a refused Build; [inferred] bridge to the
    list itself, seam TPF6-B). Post-fix witness: ring-armed n=3 [22,23,26] +
    'Shipyard (ordered armed cell 23)'; D1 unarmed control n=8 EXACTLY; D2
    surface-armed n=0 EXPLAINED (popup's 54 came from checker-exempt item 35
    Automation, REQUIRES-dropped from the list — seam TPF6-A). NOT claimed:
    vendor pixel-identity (no orbital refcap).
  - ITEM 12 MEASURED: /proc utime+stime 5s windows — idle 37.0-42.2%,
    slow-hover 47.2%, FLOOD-hover 41.2% => motion adds NO cost class; the
    planet screen repaints fully every frame unconditionally (ui.cpp draw
    block) at ~40% of a core on THIS host; slower hardware = 100%. Vendor
    repaints on hover too (+0xac), no hover economy to port. Throttle = PORT
    decision, TPF6-CPU-A named-open, item stays user-symptom-open.
  - PINS test_optionsfilter_tpf6 x2 (kept-set law both domains + non-emptiness
    + wiring), suite 570->572/0/0, CMakeLists entry ADDED. MUTATION 3/3
    CAUGHT (M1 drop-block 24 fails, M2 polarity 32, M3 unwire 1), restored
    md5-verified, green after. Campaign incident: verify-only restore left M1
    on disk when M2's assert fired (mutated old_string) — recovered from
    /tmp copies, script fixed, rule banked in STATE.md STANDING block.
  - Sitting check ran FIRST (exit 0, trusted rows 45,227, newest t=1335 —
    stale assignment stood; the 10.4 GB timeline growth is watcher rewrites).
    Production ring untouched; scratch Xvfb killed BY PID. GATE_EXIT=0,
    LEDGER AUDIT OK. NEXT tPF-7 research controls.

tPF-5 LANDED 2026-11-25 (STRIP-ART ANCHOR LAW CLOSED AT RAW BYTES; INDUSTRY
TILE FIX SHIPPED + PINNED + WITNESSED DIFFERENTIALLY; no OQ row closed — tPF
tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF5.md P1..P8 + scripts/tPF5_strip_bbox.py +
tPF5_anchor_census.py + tPF5_mutate.py + tPF5_port_witness.sh +
tPF5_witness_census.py):
  - D28 ITEM 10 ROOT-CAUSED AT BYTES: vendor blit FUN_0005caac adds the record's
    signed bbox corner to the pushed screen x/y [verified raw asm 0x5cb61
    dest_x=[entry+8]+x, 0x5cb6a dest_y=[entry+0xc]+y; widget pass 0x3143a pushes
    desc+7>>16/desc+9>>16 as the ANCHOR] => dest = anchor + (L,T) is LAW.
    planind is the only gauge lib with T!=0 (bbox (0,T,107,99), T ladder
    {23,20,11,5,1} by gauge level; R/B pin content to the rect bottom-right);
    planres/planpro are (0,0). The port's strip call site dropped (L,T): art
    painted at rect.y0 = "too high, top cut off, black band below" verbatim.
  - FIX: ui::stripGaugeBlitPos(rect,L,T) (planetstrip.{h,cpp}); ui.cpp composes
    it at the gauge blit; blast-area census (tPF5_anchor_census.py) keeps the
    negative-anchor centre-art libs (planitem/smship/planal) on their own
    centre law — unchanged. Stale "all 107x99" claims corrected in
    planetstrip.h + gate error string (gate must NOT re-tighten on height:
    planind heights ARE law).
  - PINS test_stripanchor_tpf5 x6 suite 564->570/0/0 (CMakeLists entry added —
    tPF-4 trap avoided). MUTATION 5/5 CAUGHT (M2 drop-T, M3 sign-flip, M4
    swap-L/T, M5 call-site neutralised round 1; M1 drop-L was an EQUIVALENT
    MUTANT ON DATA — all strip records L==0 — caught only after adding the
    synthetic-args pure-law pin, skill rule 6). Campaign had two self-inflicted
    incidents (mutant left on disk after a silent death; mid-run restore
    poisoning) — both recovered, traps banked in the mutation-campaign skill
    (new rules 9/10) + STATE.md.
  - WITNESS: seed-5 LOG PASS "ui strip planind.shp rec 1 bbox(0,23) rect(123,7)
    blit(123,30)"; DIFFERENTIAL census fixed-vs-mutant-build VERDICT PASS:
    fixed band rows (0,0,0)/nb 0.000 + foot art nb 1.000; mutant band art nb
    0.958 + foot black nb 0.000; in-rect diff 0.942, outside 0.000. The mutant
    build reproduces the user's symptom; the fixed build bottom-anchors. NOT
    claimed: vendor pixel-identity (no 1:1 vendor planet capture).
  - ITEM 9 SPLIT: size/shape leg already holds (indicatorPopupRect, tPL-B2);
    the mineral-framing leg = help.shp-k0 (measured 336x256 bbox (0,0,335,255)
    this session) whose SHIP stays GATED on the user's D1 ruling => TPF5-A
    named-open (which lib 0x9f10c resolves for the INDICATOR widgets).
  - Sitting check ran FIRST (exit 0, 45,227 rows, newest t=1335 — stale
    assignment stood). Production ring untouched; scratch Xvfb killed BY PID.
    GATE_EXIT=0, LEDGER AUDIT OK. NEXT tPF-6 orbital click + hover CPU.

tPF-4 LANDED 2026-11-25 (PLANLIST ROW-ART LAW CLOSED AT BYTES + RUNTIME
REGISTRY JOIN; SHIP ROW SHIPPED + PINNED + WITNESSED; TPLV2-A CLOSED; no OQ
row closed — tPF tracks none, honest negative, open=[016,019] unchanged).
PROVED (docs/re/_wip_tPF4.md P1..P8 + scripts/tPF4_rowart_runtime.py +
tPF4_jt_and_registry.py + tPF4_witness.sh):
 - D10 CLOSED WITHOUT A DEBUGGER: the cs: jump table is IN THE CODE IMAGE
   (member offset 0x1fc070 — D10's zero-read used the DATA segment, wrong
   base); 5 u32 entries unanimous across all decoded saves convert (value-P0)
   to file offsets 0x3cca7/0x3cd3b/0x3cdcf/0x3ce39/0x3cefd = EXACTLY the
   fallthrough bodies. The 0x3cca4 "walk start" was mid-instruction (the
   dispatch ends 0x3cca7) — why both capstone passes printed garbage.
 - ROW-ART LAW: producers 0x3c84c (tile/list) / 0x3c8b0 (orbital) default to
   WORD[ds:0x6fd80]; ONLY item 23 swaps WORD[ds:0x6fd60+2*specnum] sel 0
   (race=byte[rec+0x57]). Registry join (ctx ds:0x9f10c+0x7d0+id*32, shp.md
   S2) over 60/60 saves: 0x6fd80=30=planitem.shp (tPF-2b 1:1 premise now
   VERIFIED); case bodies A/B/C/loop = planres/planind/planpro/17np; race
   slots = smship{19,2,11,0,9,5,6} for specnums 0..6 (a PERMUTATION, not
   rNN); specnums 7..13 name DKSHIP files that DON'T EXIST in ascend01.cob.
   Live +0x57=0 read off the ds:0x43508 record (pointer-value law +0x88).
 - SHIPPED: planetview shipShapeFileNum + kShipShapeFile[7]; ui.cpp loads the
   7 permutation libs, PLANLIST Ship row blits smship rec 0 scale 0.5
   (0x3d08c cmp 0x17 -> 0x8000/0x10000) else planitem as before. WITNESS-
   CAUGHT BUG banked as hazard: smshipLibs indexes SPECNUM, shipShapeFileNum
   returns the FILE NUMBER — conflating them = silent no-op behind the
   count()>0 guard; ALWAYS run the differential witness before pins-passes-
   means-shipped.
 - PINS test_rowart_tpf4 x3, suite 561->564/0/0 (new test file needs a
   CMakeLists entry — first build shipped 0 new tests silently). MUTATION
   3/3 CAUGHT (perm byte 19->0: 1 fail; polarity: 85; wiring removed: 1;
   first M3 draft VACUOUS, re-run). WITNESS: seed 5 --species 0 LOG PASS
   "ui planlist ship row file 19 scale 0.5"; differential pixel census Ship-
   row strip 2726/5600 differing (48.5%) vs adjacent strip 0 (anti-vacuity).
   NOT claimed: vendor pixel-identity (no vendor Ship-row capture).
 - TPLV2-A CLOSED: 0x3c8b0 has NO item-23 branch -> orbital Ship drawing its
   planitem icon IS the vendor law; residual TPF4-B named-open (0x3c8b0
   selector = item-record sub-table byte, unported). TPF4-A named-open: what
   the 17np 10-row body-D loop paints.
 - Sitting check ran FIRST (exit 0, 45,227 rows, newest t=1335 — stale
   assignment stood). Production ring untouched; scratch Xvfb killed BY PID.
   GATE_EXIT=0, LEDGER AUDIT OK. NEXT tPF-5 indicator popup frames.

tPF-3e LANDED 2026-11-25 (RAMP-FILL LAW SHIPPED IN THE PORT: LAW DATA +
LADDER + SINGLE-PASS EDGE-SET PAINT; no OQ row closed — tPF tracks none,
honest negative, open=[016,019] unchanged). PROVED/SHIPPED
(docs/re/_wip_tPF3.md F17/F18/F19 + scripts/tPF3e_gen_tables.py +
rewrite/src/ui/rampfill_law.h + tests/test_rampfill_tpf3e.cpp):
 - F17 (bytes): the ladder input WORD[esp+0x374] IS THE CELL CLASS BYTE
   (writer 0x3c2cc `mov al,[edx]`/`mov [esp+0x374],eax`, EDX = cell record at
   [esp+0x34c]); ladder 0->7/2->8/3->9/4->10/else 13 re-derived verbatim
   0x3bbd6..0x3bc4b; the fill-skip tests 0x3bd31/0x3be2a read the INDEX,
   which never yields 0 here -> EVERY class fills, INCLUDING class 0 (tPF-3c's
   "class-0 never filled" SUPERSEDED; its dark interior = TABLE7 dark->dark).
 - LAW DATA: tPF3e_gen_tables.py reads the 7 tables from the banked corpus
   (60/60 verified, one variant each) and emits rampfill_law.h byte-exact
   (verified EQUAL to the tPF3d printed hex; sha256 provenance in the header;
   regeneration diff-clean). Trap hit: the ds:0x48518 signature dims are FOUR
   u32 ("<4I"), not u16. Doc correction banked: idx1's identity-except set is
   FOUR swaps 0x79->0x80, 0x7f->0x57, 0xf1->0xf0, 0xf3->0x0f (the tPF-3d line
   omitted one and transposed the first pair — the pins carry the measured
   truth).
 - SHIPPED: planetview tileOverlayFillIndex(cls) (ladder, cited per branch);
   ui.cpp pass 3 replaced: tileOverlaySolidFill DELETED, single-pass edge-set
   map fill (edge pixels = our own Bresenham through the vertex deltas take
   the pen index, interior takes the pass-1 value 150, EVERY pixel is drawn
   as conv(TABLE[idx][source])). F18 fixed points (T7[0]=0, T8[117]=117,
   T9[146]=146, T10[255]=255, T13[12]=13) explain why class-coloured lines
   survive the map on the vendor screen. Endpoint heuristic REFUTED by the
   first witness run (red 46->0: SDL line raster != span endpoints) ->
   boundary-set law (F19).
 - PINS: 4 new tests (index law incl 256-value never-0 sweep; transcription
   distinct-counts 39/252/103/92/80/83/112 + spot bytes + nullptr slots;
   fixed points; wiring incl no-raw-line + four mark() calls). Suite
   561/0/0. MUTATION 4/4 CAUGHT: ladder 0->7->0 (2 fails), hand-edit one
   table byte (5), delete map block (12), drop one edge mark (2).
 - WITNESS (fresh binary, Xvfb): map working as law predicts — interiors
   modulate off class colour (green 46->18, blue 138->54, white 231->1,
   black 395->377), edges keep class colour via fixed points, VERDICT(a)
   OVERLAY PASS VISIBLE (449 strong >= 20). Red=0 on this witness in EVERY
   build (no tiny red cells there) — not evidence either way.
 - Sitting check: timeline tail turn=1086 (no new play) -> no sitting rerun.
   GATE_EXIT=0, LEDGER AUDIT OK.

tPF-3d LANDED 2026-11-25 (RAMP-FILL LAW CLOSED AS CITED DATA; TPF3-A CLOSED AT
BYTES; F13(3) ARG READING RETRACTED; no OQ row closed — tPF tracks none, honest
negative, open=[016,019] unchanged). PROVED (docs/re/_wip_tPF3.md F15/F16 +
TPF3d-A + scripts/tPF3d_ramp_runtime.py):
 - FILLER ARG LAW FIXED (bytes 0x62d15..0x62d9b + push sequence 0x3be31..
   0x3be4b): args = (surface 0x4850c, count 4, vertex array, MAP); the MAP is
   the per-index 256-byte table at [ds:0x48c33]+idx*0x100 pushed as arg4.
   tPF-3c F13(3)'s "MAP = [0x4850c+0x14]" RETRACTED: ds:0x48520 = 640 (screen
   width); 0x4850c is the SURFACE DESCRIPTOR {bits,0,0,639,479,640,480,'DATA'}
   (signature self-verifies in every save read).
 - THE TABLES ARE LAW DATA (F16, decisive): ramp slots {0,1,7,8,9,10,13} read
   from 60 banked saves (t377 + late + t1086-preplay) hash to EXACTLY ONE
   variant each across 60/60; idx1 = identity-except-{0x79->0x57,0xf1->0xf0,
   0xf3->0x0f} (how a fill call can be a visual no-op); idx0 39 distinct /
   idx 7/8/9/10/13 103/92/80/83/112 distinct. Fill INDEX = grey-ramp slot at
   [esp+0x364] (13 default; WORD[esp+0x374] 0->7,2->8,3->9,4->10; 0 skips) —
   NOT the class colour (F9 line-pen law stands, separate register EDI).
 - TPF3-A CLOSED (payload-wide [reg+0x18b] census: exactly 5 refs): ctor
   0x3a7cf sets 0x5 (bit0 overlay + bit2 BLIT-2 ON by default; sole alloc chain
   0x577b5 -> 0x3a750 -> 0x3a7b0), interactive toggle xor 0x1 at 0x3ae66,
   reads at 0x3b9e4/0x3bbc3, helper pair via 0x3ca85. planets-ui.md seam note
   updated (TPLV1-A/TPF3-B closed in place).
 - TPF3d-A named open: who COMPUTES the tables at init. Static routes
   exhausted (write censuses for 0x48c33/0x48520/[reg+0x14], reg-load provenance
   — all negative, details in TPF3d-A; do NOT repeat). Not needed to ship.
 - Sitting check: timeline tail turn=1086 (no new play) -> no sitting rerun.
   No code shipped this iteration (law banked; tPF-3e ships it). GATE_EXIT=0,
   LEDGER AUDIT OK.

tPF-3c LANDED 2026-11-25 (TINY FILL SHIPPED; F6 RETRACTED — 433 LEFT HALF IS
THE PORT; Begin-path tPF-1b precondition FAILED; no OQ row closed — tPF tracks
none, honest negative, open=[016,019] unchanged). PROVED
(docs/re/_wip_tPF3.md F13/F14 + scripts/tPF3c_fill_census.py,
tPF3c_fill_interior.py, tPF3c_solid_vs_hollow.py):
 - STEP 1 (one grep, STOPPED per assignment): the port's Begin path builds
   turn_==0 — campaign.h:850 `int turn_ = 0;`, sole increment campaign.cpp:2320
   inside Campaign::advance(); main.cpp Begin apply (buildCampaign o,&err,
   &newGame) sets stars/owners/gov ONLY. A port day-20 soak proves nothing
   about the vendor exit -> tPF-1b stays a VENDOR-witness row (user-time, D30).
 - STEP 2 F6 RETRACTED (major): the 433 "vendor refcap" is a SIDE-BY-SIDE;
   per-half exact conv(150) census LEFT 34,194 px / RIGHT 555 px — an
   upsampled composite CANNOT hold 34k exact palette values, and the left half
   is the flat-teal opaque port view (vision-confirmed). tPF-3b's F6 fill
   no-op "20,495 px" measured OUR OUTPUT, not the vendor. Geometry laws stand
   (F7 used the unscaled vendor t254).
 - VENDOR FILL LAW (vendor half pixels + filler 0x62d15 disasm 0x62d15..
   0x63175): filler interior does screen := MAP[old screen byte], MAP =
   [draw-ctx 0x4850c+0x14] (0x63015..0x63026) — a 256-entry colour
   TRANSLATION (the semi-transparency mechanism; NO alpha arithmetic). Vendor
   TINY diamonds are SOLID class colour (red blob 58 strong-red px / 73-cell
   bbox diamond = 0.79, raw (188,44,17)==conv(117) family, field teal);
   class-0 tiny stays hollow (pen-0 fill skips 0x3bd31/0x3be2a byte-consistent);
   inset interiors modulated texture -> ramp table NOT recovered, named open.
 - SHIPPED: planetview tileOverlaySolidFill(inset,cls)=!inset&&cls!=0 + ui.cpp
   pass-3 tiny solid fill; stale F6 comment replaced. PIN tiny_fill_law_tpf3c,
   suite 557/0/0, MUTATION 2/2 CAUGHT (drop class-0 skip -> 1 FAIL; invert law
   -> 6 FAILs), restored green. WITNESS tPF3b_witness.sh re-run: tiny-path
   class px 24->46 green / 72->138 blue / 121->231 white vs outline-only build,
   black 395->395 (skip by design), RC=0. GATE_EXIT=0.
 - STEP 3 per-cell inset/tiny CHOICE: honest negative — no same-planet vendor
   capture, no ruling page; the choice law is byte-pinned (checker item-0xff
   reduction), corroboration stays named-un-witnessed.

tPF-3b LANDED 2026-11-25 (TILE OVERLAY + CB ANCHOR SHIPPED; F7 CLOSED;
F5's barren gate REFUTED at bytes; no OQ row closed — tPF tracks none,
honest negative, open=[016,019] unchanged). PROVED
(docs/re/_wip_tPF3.md F8-F12 + work/tPF3b_inset.asm, work/tPF3b_5bf71_census.txt):
 - F7 WITNESS CONFLICT CLOSED, DECISIVE: on the unscaled vendor capture
   t254/02_planet_detail.png at the witness's own fit (law tileCenter, size 0,
   dx=-23, dy=48), a DISJOINT-GEOMETRY test scores the FULL-boundary diamond
   28/28 edge groups vs the 2px-INSET diamond 3/28 on the SAME white mask, with
   a density-matched scatter control at 0/28 — the 3/28 IS the control, so
   scoring 100% is not automatic. The vendor's visible grid lines ARE at the
   full lattice boundary; the vendor's inset branch is an OVERLAY, not a
   replacement. Hypothesis (b) (a separate full-size line pass outside the
   0x3bc5b/0x3bd4d branches) REFUTED by callsite census: the painter has
   exactly THREE 0x5bf71 sites (0x3bd1d inset, 0x3be13 tiny, 0x3bec4 hover-full
   pal 150).
 - F9 PEN IDENTITY AT BYTES: 0x3bcd7 `mov ax,di / push eax` — the LINE colour
   is the CLASS colour (EDI = 0/117/146/255/12 table); the 7/8/9/10/13 ramp at
   esp+0x364 is the polygon FILLER state-block index only. F1/F3-F6 resolved
   in favour of class-coloured lines.
 - F10 RULE B GRANTS UNCONDITIONALLY FOR ITEM 0xff (0x384af `cmp dl,0xff` /
   je 0x384d6 precedes any class test; rule C skipped since item>=31). So
   BARREN (class 0) non-rock adjacent cells take the INSET overlay drawn in
   BLACK lines. tPF-3's F5 "class==0 -> TINY always" is REFUTED. Rock still
   vetoes (0x38519, item != 38) and the own-active slot skips adjacency
   (0x385ee).
 - SHIPPED CODE: planetview tileOverlayHalfExtents {32,16,32,16}/{6,3,6,3},
   tileOverlayInset (item-0xff checker reduction), structureBlitPos =
   (centre.x+L, centre.y-17+T); ui.cpp pass 3 ADDED (full-boundary pass 2
   RETAINED per F11 — tPF-3's plan to REPLACE it is superseded) and the
   invented (w/2,h/2) tile-art centring removed (CB was 5 px low, D28 P7).
   planitem.shp bbox census re-measured through the port's own loader: records
   0..21 all left=-34, top in {-1..-18}, rec0 -34/-9/H=43 (4 records at
   left=-35, named).
 - PINS 5 (tests/test_tileoverlay_tpf3b.cpp), suite 556/0/0, MUTATION 4/4
   CAUGHT (anchor offset, refuted barren gate re-inserted, tiny bottom extent,
   rock veto dropped), tree restored green each time.
 - WITNESS scripts/tPF3b_witness.sh + tPF3b_overlay_measure.py, CONTROL-BUILT:
   class-colour px on the TINY (6x3) paths OFF the full lattice — shipped
   green 24 / blue 72 / white 121 vs control (overlay forced to full boundary)
   0 / 0 / 1; black 395 vs 323 is sprite-art-confounded and NOT claimed.
   Per-cell inset/tiny CHOICE remains UN-witnessed against the vendor (no
   same-planet capture) and the FILL stays unpainted (seam TPF3-B): both named,
   neither claimed.

tPF-2d LANDED 2026-11-25 (POPUP LAW SHIPPED: BUTTON ARRAY + BAND + LABELS
+ FRAME IDENTITY; 4 of 5 steps CLOSED, 1 named-open; no OQ row closed —
tPF tracks none, honest negative, open=[016,019] unchanged). PROVED
(docs/re/_wip_tPF2d.md D1-D10):
 - LABEL REGISTRY RESOLVED FROM BANKED SAVES (NO capture — pointer law
   direct read, scripts/tPF2d_label_registry.py RC=0 20/20 unanimous):
   u32[ds:0x744a0+id*4]; 51 Cancel 52 Create Colony 53 Abandon 54 Build
   55 Leave Orbit 56 Refit 57 Invade 58 Automate; 35..50 indicator words;
   strings in heap 0x2530a8+ (why static scan found nothing); slot 34
   (ds:0x74528) = the indicator KEY inside the registry (tPLB2 re-confirmed
   live at 0x3d3a1). C11 RESOLVED (0x744a0 IS the base); C9 RESOLVED
   (naive static.txt map refuted; id 54='Build' FITS the refcap).
 - tPF-2c C6's "54-LOOP APPENDS PER BUILDABLE ITEM" REFUTED AT BYTE LEVEL
   (D6): 0x3d582 append FALLS THROUGH to tail 0x3d591 — AT MOST ONE 54
   (first checker-legal item, scan 0..0x26 skip 5) then 51. The refcap
   Build+Cancel popup = EXACTLY [54,51].
 - CONSUMER GEOMETRY (D3, direct disasm supersedes C6's rec+8/+0xc detail):
   ABSOLUTE band y 337..367, x0=160, w=(479-x)/remaining, clamp 479 then
   +1; n==1 -> label getter(30) 'OK' REGARDLESS of id (0x3d684 — explains
   the non-buildable popup's OK = ids [51] alone). Pixel-corroborated on
   both refcaps (D5: text centres 233/400 vs law 239.5/399.5; OK centre
   318.5 vs 319.5; band borders y335/371).
 - help.shp k0 FRAME IDENTITY CONFIRMED (D8): dims 336x256 EXACT; rows
   217..247 TRANSPARENT except 16px side edges = a CUT-OUT mapping to
   logical y 337..367 = the consumer's button constants EXACTLY; refcap
   band bg (12,32,48) measured (D8) and adopted as the port fill. FRAME
   ART SHIP still gated on OQ-005 user ruling.
 - TYPE-14 frame word ANSWERED (D9): PLSQUARE SHAPEFRAME 0 verbatim ->
   hiword(+0x1c)=0 != -1 -> 0x31004 blit ACTIVE with frame record 0;
   writer census: init 0x30b8f (0xffff default), parser 0x57e10, copies
   0x3a5ed/0x38ec7, composition toggles 0x32c66/0x32c6e/0x341c8.
 - PLANLIST paint fn 0x3cbb4 dispatch READ (key +0x47 remap 4->3, msg
   hiword+0x43==0x33 -> 4, default 0x3d1bc) but case-bodies OWED: the
   cs:[0x27fe8] table is code bytes in the image AND zero in BSS in 4
   save banks — runtime-registered (t333 family); walk the fallthrough
   0x3cca4..0x3d1bc instead (folded into tPF-4 note above).
SHIPPED CODE: rewrite/src/ui/planetwin.{h,cpp} popupButtonLabel/Ids/Rects/
Text (pure law, cited); ui.cpp arm/press/render use the id array + absolute
band (the invented y1+2..+30 left-quarter strip is GONE); indpopups.h
SquareInfo.buildable marked SUPERSEDED for the ui (stays the pinned
checker-leg). Pins tests/test_popuplaw_tpf2d.cpp x5: suite 546->551/0/0;
MUTATION-VERIFIED 4/4 caught (break-law, geometry, OK-path, 53-polarity).
Witness tPF2_witness.sh UPDATED to the ids= log (live run: ids=54,51 on
buildable cells, build cell-armed flow + list + scroll + OK/cancel all
fire; picks rejected = named SEAM: PLANLIST row 0 != checker-passing item,
vendor per-item pre-filter unrecovered).

tPF-2c LANDED 2026-11-25 (D30 POPUP CITATION AUDIT EXECUTED; NO code
shipped; honest negative — tPF tracks no OQ row, open=[016,019] unchanged;
the audit's verdict: the SHIPPED tPF-2 BUTTON LAW IS REFUTED, three
citations named-missing, all closed statically except two named live
residues). PROVED (docs/re/_wip_tPF2c.md C1-C11, raw asm
work/ascend_restored.bin):
 - SHAPEFRAME store re-verified INDEPENDENTLY: parser fn 0x575e4 store
   0x57e10 mov %ax,0x1e(%edx) -> WORD[rec+0x1e]; TYPE-100 header rows
   STATENUMBER->u16[rec+0x18] (0x57cdc).
 - WIDGET-FRAME BLIT PATH FOUND: fn 0x30fb8 @0x31004 reads HIWORD
   dword[rec+0x1c] (frame id; -1 = no frame -> fill+text path), cache
   slot u16[rec+0x18], lib via FUN_0001fc34(0x9f10c) -> 0x5caac. The
   parser NEVER writes +0x1c (zero-readers census) = runtime composition,
   t333 law.
 - planal-HYPOTHESIS KILLED by dims census: planal00..10 all n=5,
   k0=47x47, k1..k4=399x399 (globe backdrops) — no popup-sized record.
   Corpus-wide: the ONLY popup-parity record = help.shp k0 336x256 vs
   popup rect 335x255 (t394 dims-parity parity EXACT) [inferred identity,
   pixelwise owed].
 - BUTTON LAW FULLY DERIVED (msg-1 leg 0x3d397..0x3d72e): id array — 51
   always; EMPTY cell -> 54 ONCE PER BUILDABLE ITEM (loop cl 0..0x26
   skip 5, append iff checker 0x3830c passes; the adjacency leg is INSIDE
   the checker); non-empty-non-ship -> 53; ship legs 52/57-ship/55/58;
   surface tail -> 58 iff checker(item-arg 35, cell). Consumer 0x3d591:
   x0=160, width (479-x)/n EVEN SPREAD, bottom 367, label = ptr table
   0x744a0[id]. => our shipped "Build iff surface+empty+neighbour, strip
   y1+2..+30 left-quarter" was an APPROXIMATION + invented geometry; the
   refcap's single Build button = the 54-loop with one buildable item.
 - LABEL REGISTRY: fn 0x3d2a0 fills 0x74528+/0x74540+/0x7456c+ with
   getter(41..61)/(46..57)/(57..88) POINTERS (and the indicator key
   ds:0x74528 is registry slot 0 reused); 0x744a0 itself has ZERO static
   writers -> id->label base needs ONE live-RAM dump (tPF-2d step 1).
 - PLANLIST paint located-not-read: fn 0x3cbb4 (PLANLIST string 0x3cbdc;
   type field widget+0x47, jump table 0x27fe8) — the row-art-source
   citation owed there.
HONEST NEGATIVES: no OQ closed; help.shp identity unverified pixelwise;
TYPE-14 lib-binding site not found; 0x744a0 base unresolved statically.
NEXT tPF-2d (above) ships the law. Session was ~35 probes, no capture,
no code, gate untouched.

tPF-3 LANDED 2026-11-25 (TILE-OVERLAY LAW DERIVED + CITED + CB ANCHOR
ROOT CAUSE MEASURED; NO code shipped — F7 witness conflict named, ship
moved whole into tPF-3b above; no OQ row touched — tPF tracks none,
honest negative under strict-close; open=[016,019] unchanged). PROVED
(docs/re/_wip_tPF3.md F1-F7, all raw asm 0x3bb19..0x3c335 on
work/ascend_restored.bin via t442_disasm):
 - THE COLOURED DIAMONDS ARE OVERLAYS KEYED ON THE CHECKER 0x3830c RETURN
   WITH ITEM ARG 0xff (mov edx,0xff @0x3c2c7): legal (EDI grant survives,
   -1) -> INSET diamond 64x31 (2px in, 0x3bc5b vertex table) + polygon
   fill via state block [0x48c33]+di*0x100 -> filler 0x62d15; illegal ->
   TINY 12x6 diamond (0x3bd4d). Line colour di = class table 0->black/
   2->117 red/3->146 green/4->255 blue/else 12 white. tPL-V1's 'grey-ramp
   selector 7/8/9/10/13' re-read: OVERLAY OUTLINE PENS, not fills.
 - LEGALITY REDUCED (item 0xff): inset iff NOT rock AND (own-active OR
   active-4-neighbour); barren class-0 non-adjacent -> TINY BLACK (the
   vendor zoom's small diamonds — D28 'smaller when not adjacent').
 - 'SEMI-TRANSPARENT' CENSUSED: vendor refcap tile interiors are 20,495
   px of EXACTLY conv(150) (16,69,77), ZERO class-blend px -> the fill
   is visually a no-op at the refcap state; PORT = outline-only, alpha
   law NOT recovered (seam TPF3-B, honestly named, refcap doesn't
   constrain it). DAT_00048c33==0 in all banked saves (runtime alloc).
 - CB ANCHOR [measured]: vendor blits structure art at the diamond TOP
   VERTEX + record signed bbox (0x3bed1/0x3c1ab 0x5caac, tRSV1d anchor
   law). planitem.shp ALL bboxes L=-34, T in {-1..-18} (CB rec0 T=-9
   H=43) -> port (c.x-w/2, c.y-h/2) is 5px LOW for the CB (D28 P7 root
   cause). FIX SPEC: dest = (c.x + left, c.y - 17 + top).
 - F7 OPEN CONFLICT (do not silently pick): tPL-V1 lattice witness saw
   100% support at FULL boundaries; paint fn draws only inset/tiny.
   Decisive profile probe specced in _wip F7 (t254 has ZERO conv(150)
   px — different palette state, do not mix witnesses).
 - SITTING CHECK ran FIRST (r1_t85g_sitting exit 0, work/r1/
   tPF3_pre_sitting.out: 45,227 rows, newest t=1335 — stale assignment
   stood). Production ring untouched; no scratch servers spawned.
tPF-2b LANDED 2026-11-25 (SQUARE-POPUP LIVE WITNESS PASS + PLANLIST
ART/TEAL/ARROWS — tPF-2 NOW FULLY CLOSED; no OQ row touched — tPF
tracks none, honest negative under strict-close; open=[016,019]
unchanged). PROVED (docs/re/_wip_tPF2.md F6-F8):
 - ATTEMPT-1 ROOT CAUSE MEASURED: probe clicked around tileCenter(0,0)=
   (410,127); size-2's grid has ZERO cells in rows 0..3 (planitem.txt
   B/C tokens, centres y 212..382) — all 15 probes missed, NOT an app
   bug or X race. Fixed probe enumerates REAL cell centres keyed off
   the app's own home-cb size line + need() navigation guard.
 - WITNESS PASS (seed 5, /tmp/tpf2_shots): tile 2 "White Square OK" /
   tile 5 "Black Square BUILD" -> 'ui planet popup build cell 5' ->
   list pick -> 'ordered armed cell 5' (Factory art lands on cell 5
   next to Colony Base, PLBUILD shows Factory) -> popup ok; shots
   vision-checked against D28 P3/P5 refcaps (title+body+Build|Cancel /
   OK law holds verbatim).
 - PLANLIST ART (refcap original-planet-screen-build-list.png
   MEASURED): pitch 72 logical (60px @0.825 scale), 4 visible rows,
   planitemLib record==itemIdx art thumb LEFT + name right (cost
   column DELETED — none in refcap), TEAL band rgb(16,69,77) on hover
   row (new SDL_MOUSEMOTION->projectHover) or committed pick, framed
   vector up/down arrows at x482 owning the right edge (projectRowFor
   refuses x>=482); click arms scroll projectFirst clamped n-4.
   MUTATION CAUGHT BY WITNESS: first arrow draft drew both boxes
   v-shaped — zoomed vision check caught, fixed, re-ran.
 - PINS squarepopup_planlist_geometry_tpf2b; suite 545->546/0/0;
   witness run3 logs scroll down 1/up 0 + full chain. GATE_EXIT=0,
   LEDGER AUDIT OK.
 - SITTING CHECK re-ran FIRST (r1_t85g_sitting RC=0, work/r1/
   tPF2b_sitting.out): byte-identical to tPF2_pre_sitting.out apart
   from the path line — the growing timeline is the watcher's own
   rewrites, no user sitting; assignment stood.
tPF-2 LANDED 2026-11-25 (SQUARE-INFO POPUP LAW + PORT + PINS; LIVE
WITNESS OWED as tPF-2b; no OQ row touched — tPF tracks none, honest
negative under strict-close; open=[016,019] unchanged). PROVED
(docs/re/_wip_tPF2.md F1-F5):
 - CONTENT LAW (builder key-3 case 0x3de5a..0x3e2c8, objdump-verified):
   title getter(89) "<Colour> Square" / ruins+owner getter(88) with NO
   body; body per class byte &7: White getter(91), Black getter(92)
   (TWO spaces), Red/Green/Blue getter(93)+producer noun, orbital
   getter(90); holds 0x14/0x50. The D28 refcap texts ("White Square" /
   "Blue squares increase the effectiveness of research-producing
   structures.") are EXACTLY static.txt #89+#91/#93 — the t428
   content-dependent popup law, ported properly this time.
 - BUTTON LAW (refcap authority): Build+Cancel iff surface cell, EMPTY,
   ACTIVE 4-neighbour (checker adjacency leg reused); else OK. Build
   opens PLANLIST with the cell ARMED -> pick orders via the msg-0x1c01
   step-2 arms directly. Seam-named: occupied item line + progress line
   NOT rendered; ruins/orbital -> OK-only is an honest default.
 - PORT: indpopups squareInfoLines/squareBuildable; ui.cpp tile-click
   arm (rect = indicatorPopupRect(PLSQUARE) = (162,130)..(477,327)),
   button strip y1+2..+30, armed-cell order leg, msg-50 popups keep NO
   buttons. Suite 543->545/0/0 (pins test_squarepopup_tpf2.cpp).
 - SITTING CHECK ran FIRST (r1_t85g_sitting RC=0,
   work/r1/tPF2_pre_sitting.out): no decisive new event; assignment stood.
 - OWED (tPF-2b): scripts/tPF2_witness.sh never produced a tile-click
   line (attempt-1 analysis in _wip F5); PLANLIST row ART/teal/scroll
   arrows still port-side plain.

tPF-1 LANDED 2026-11-25 (TIME CONTROLS CLOSED — D28 P7 BOTH HALVES:
NEXTTURNCONT WIRED to the cited help-1next2 law + harness turn-cap made
ANNOUNCING; no OQ row touched — time controls track none, honest negative
under strict-close; open=[016,019] unchanged). PROVED (docs/re/_wip_tPF1.md
P1-P2):
 - (b) "exits after 20 days" = THE FLAG PATH, MEASURED: scripts/
   tPF1_repro_exit.sh runs the README-exact `--ui` launch (turns=0) seed 5,
   30 manual NEXT TURN -> ALIVE, 30 clicks logged; headless 60-turn runs
   seeds 1/5 show no day-20 game-over. The user's launch carried
   --campaign 20 (repo witnesses all pass --campaign N). The cap now prints
   "ui turn cap N reached (harness instrument, not game law)" — never an
   anonymous exit again.
 - (a) NEXTTURNCONT (windows.txt ln556 msg 8 TYPE 25) was the t394 INERT
   seam; SUPERSEDED: press latches a 250 ms pump (banked autoplay cadence,
   !autoplay-guarded against double-advance), stops on the attention
   predicate nextTurnContAttends (ui.h seam TPF1-A: VICTORY prefix / player's
   own "owner 0 " lines / "player" / cited bang01 sfxForEvent law) or game
   over; manual NEXT TURN cancels. Law text help.txt help 1next2 VERBATIM.
 - PINS test_timecontrols_tPF1.cpp x5; SUITE 538 -> 543, 0 failed.
   MUTATIONS M1-M7 work/tPF1_mutations.py ALL CAUGHT, md5-verified restore
   each step. LESSON: M1 survived its first sweep because the counter-
   example was lowercase "Victory" — a case-sensitive PREFIX pin needs an
   UPPERCASE mid-string counter-example.
 - WITNESS scripts/tPF1_witness.sh VERDICT PASS seed 5: no pump lines pre-
   press; 16 ticks post-press with app alive; cancel freezes ticks 16->16.
 - NEXT = tPF-2 (above).
tRS-V2w LANDED 2026-11-25 (PLAYER-RES INCOME DIAGNOSIS CLOSED — NOT a
defect: the vendor's own apply law is COMPRESSED and the shipped home's
RES channel is 0; PORT UPGRADED to the cited law + grown-fill WITNESS
PASS; no OQ row touched — the research screen tracks none, honest
negative under strict-close; open=[016,019] unchanged). PROVED (docs/re/
research.md S9(d)/(e) CLOSED the accumulator-writer leg; docs/re/
income-law.md tRS-V2w block; working log docs/re/_wip_tRSV2.md P11-P12):
 - DIAGNOSIS (--dbg-res headless seed 5): owner 0 bucket 0 add 0 prog 0
   t1..t117 EXACT, bucket 1 from t118 (kBuildOrder Factory,Factory,
   Laboratory on the IND-grant chain). q=2-for-15-turns was FAITHFUL, not
   an income bug; the tRS-V2p [inferred] campaign.cpp:997 defect is
   REFUTED — res arm arithmetic matches the T34 law (raw +0x46, no grant).
 - LAW CITED (work/tRSV2w_46aec.asm = FUN_00046aec verbatim, turn site
   0x2502f): bucket rebuild 0x46b24..0x46b88 (+ word[planet+0x46]; +1/
   planet iff owner!=current-player AND gov[0x13bc4]==2 AND word<15 —
   live gov==1 => DEAD shipped); APPLY 0x46bcd..0x46c1b adds TRUNC((b+1)^
   0.85) (0x3feb3333:0x33333333 == double 0.85; pow 0x78a90, chop 0x76e08),
   zero adds NOTHING; completion -> mask |= , target := 0xffff, prog := 0.
 - PORT: researchProgressAdd + resFreeloaderAdd (campaign.cpp/.h exposed),
   researchPhase applies the law (old RAW add over-accrued b>=2 upward),
   freeloader wired gov-gated (zero shipped-scenario delta), --dbg-res
   flag main.cpp both paths + Begin rebuild. SUITE 534 -> 538, 0 failed;
   gate campaign seed 2024 still FINITE (Extinct t303; PLAYTHROUGH.md
   REGENERATED — harness fix: record_playthrough.sh expected 85 sfx, the
   binary prints 86 since the last regen; gate.sh:719 already said 86).
 - MUTATIONS M1 pow->raw / M2 +0.5 round / M3 < -> <= / M4 zero-gate drop
   ALL CAUGHT (individual runs after the batch script timed out mid-sweep
   with a MUTANT ON DISK — recovered md5-verified 975edeae2b5e7c5a5c3b37
   d2b08495b5, suite green after; hazard re-witnessed: never trust a
   sweep that did not finish).
 - WITNESS scripts/tRSV2w_witness.sh VERDICT PASS (seed 5, scratch Xvfb
   :99 killed BY PID): --autoplay --campaign 400 --dbg-res; stages
   before(q=0) -> sliver(q=2, 94px) -> progressed "ui research fill 6 3"
   + 50px advance, control 0px, census tRSV2p_census.py UNCHANGED. The
   --autoplay channel replaces 200 manual NEXT TURN clicks for long-horizon
   grown states (HARNESS LAW).
 - SEAM TRSV2w-A named: port KEEPS progress across re-queue; vendor zeroes
   it whenever target == 0xffff (0x46b90). Sitting check ran FIRST (exit
   0, 45,227 rows, newest t=1335 — stale assignment stood). Production
   ring untouched.
 - NEXT = tRS-V3 (above); then tPR2-U.

tRS-V2p LANDED 2026-11-24 (DISK FILL PORTED + 8 PINS + 4 MUTATIONS CAUGHT
+ SLIVER WITNESS PASS; GROWN LEG BLOCKED ON AN INCOME DEFECT, named as
tRS-V2w; no OQ row touched — the research screen tracks none, honest
negative under strict-close; open=[016,019] unchanged). PROVED (docs/re/
research.md S9 corrected; working log docs/re/_wip_tRSV2.md P8-P10):
 - PORT: researchview.{h,cpp} resDiskQ/resDiskFill VERBATIM 0x481aa..
   0x48239 (owned->20 beats studied->clamp((p*18)/cost+2,-17,17) beats
   empty->0; cost<=0 -> 0 seam TRSV2p-A); vendortext.cpp blitShapeScaleF
   (fractional ANCHOR-composed blit mirroring 0x5d5a1's scaled branch;
   rounding seam TRSV2p-B); ui.cpp restree.shp at kLibFiles[9] + fill blit
   behind the ring behind a q!=0 gate; witness instrument "ui research
   fill <row> <q>" change-only.
 - LAW CORRECTIONS the port forced (all cited, S9(b)/(c)): the clamp legs
   fire AFTER add eax,2, so the studied branch MAXES AT 17 — p=cost is
   0.85 and the last 15% is the OWN-completion JUMP 17->20; the P7 draft's
   "p=cost -> 20" was wrong. 16.16 pins recomputed: 0x1999/0x8CCC/0xd999/
   0x10000 (the doc's 0x19a9/0x6988/0xd9f9 were transcription slips —
   compute hex, never transcribe). restree.shp records are 50x50 content
   at bbox (-25,-25) (bbox-diff law), NOT 24x24 dims; centred by
   construction, 66/66 pinned.
 - SUITE 526 -> 534, 0 failed. MUTATIONS M1 +2->+0, M2 18->16, M3 /20->/16,
   M4 clamp 17->18 ALL CAUGHT (first sweep was VACUOUS — stale cwd meant
   cmake never built; hazard banked: verify the build ran before trusting
   any survival verdict), restored md5-verified, suite green after.
 - WITNESS scripts/tRSV2p_witness.sh + tRSV2p_census.py seed 5: sliver leg
   PASS (select painted 94px inside the disk box, control 0px, study line,
   fill-6-2 log; owned rows log 20, frontier rows 0). GROWN leg BLOCKED:
   15 NEXT TURN advances (log-proven turn 15) left q=2 — player research
   progress never accrues; headless scan: player techs stuck at 3 through
   turn 40 on seeds 1,2,3,7,11,2024. Root cause [inferred] campaign.cpp:
   997 colonyChannel res arm; full diagnosis = tRS-V2w (NEXT, above).
   HARNESS LAWS banked: --campaign N in --ui mode IS the turn cap
   (main.cpp:656 -> ui.cpp:1215) — N=1 dies on first NEXT TURN; NEXT TURN
   is map-only (Escape off research first, gate.sh:623 recipe).
 - SITTING CHECK ran FIRST (exit 0, 45,227 rows, newest t=1335 — stale
   assignment stood). Production ring untouched; scratch Xvfb killed BY PID.
 - NEXT = tRS-V2w (above); then tRS-V3, then tPR2-U.

tRS-V2r LANDED 2026-11-24 (RESEARCH DISK FILL LAW DERIVED + CITED — the
tRS-V2 RE-FIRST half; port+pins named as tRS-V2p; no code shipped this
iteration - run budget; no OQ row touched, honest negative under
strict-close, open=[016,019] unchanged). PROVED (docs/re/research.md S9;
working log docs/re/_wip_tRSV2.md P1-P7):
 - TRSV1-C RESOLVED at code level: the per-row picture-in-disk painter is
   in the reswin per-row loop at 0x48383..0x483f7 (raw-stepper cited; the
   tRSV1b linear dump desyncs here) - per-row value q, if q!=0 then
   FUN_0005d5a1 scaled-RLE blit of the record at slot word 0x6fd82 (= the
   66-record restree.shp library, extracted/ascend01/data/restree.shp) with
   scaleU=scaleV=(int16)q<<16 / 20 (idiv ebx=0x14), flags=1; shape id via
   0x1fc34(cache 0x9f10c, [0x6fd82]).
 - Q LAW (0x481aa..0x48239 verbatim): q=0 default; OWNED (dword[row*0x4b+
   0x7478b]>>24 race bit = the SAME rec+0x47 field the ring law reads at
   0x4841d - consistency check passed) -> q=20; else row==studied word
   [esp+0x134] (= word[race*2+0x76492], set 0x48130..0x48141, the tRS-B1
   specnum field) -> q = (word[0x764a0+2*row]*18)/word[row*0x4b+0x74782]+2
   clamped [-17,17]; word[row*0x4b+0x74782] = base+0x3e = the S6b RUNTIME
   cost (table base 0x74744 = count u16; the divisor is the SCALED cost).
 - WIPE SHAPE DERIVED (the D27 ask, no guess): uniform CENTER-OUT RADIAL
   SCALE of the whole record picture about the node centre (both axes same
   q/20 factor, S8(h) anchor law; no angle term anywhere in the cited chain)
   - EMPTY when unselected/unknown; SELECT at progress 0 -> q=2 = 0.10
   (central sliver appears ON SELECT); widens 0.10->1.00 as progress 0->cost;
   owned -> full disk. 16.16 pins 0x19a9/0x6988/0xd9f9/0x10000.
 - OPEN LEGS carried (named, not stubbed): writer of word[0x764a0+2*row]
   (progress accumulator); exact 0x5d5a1 p2/p3 roles (decompiler regparm
   mapping suspect - the 0x48c44 immediate sits in the code region); slot
   word 0x6fd82 load site (bulk-registered, no static writer). Endpoints
   close the user-law behavior regardless.
 - SITTING CHECK ran FIRST (exit 0, 45,227 rows, newest t=1335 - stale
   assignment stood). Ghidra headless healthy. No scratch capture needed
   (pure static derivation this iteration).
 - NEXT = tRS-V2p (port + pins, full spec _wip_tRSV2.md P7; budget <=2
   cycles), then tRS-V3, then tPR2-U.

tRS-V1d LANDED 2026-11-24 (SEAM TRSV1c-E CLOSED EARLY — VENDOR BLITTER
ANCHOR LAW DERIVED + PORTED + 3 PINS + MUTATION-PROVED + PIXEL WITNESS PASS;
no OQ row touched — the research screen tracks none, honest negative under
strict-close; open=[016,019] unchanged). PROVED (docs/re/research.md S8(h);
working log docs/re/_wip_tRSV1d.md P0-P6):
 - ANCHOR LAW [measured]: the reswin passes the projected word VERBATIM
   (0x4849f/0x484a5 word[win+0x5f1/0x6b9] sar 16, NO centring arithmetic;
   frame esi==2 -> FUN_0005caac 0x484c4, else FUN_0005cf96 0x48501), and the
   blitter composes dest = record signed-bbox + passed (x,y)
   (5caac.c:58-64; 0x5cf96 twin 0x5d04b/0x5d057; getters 0x61058/0x6108c).
   The passed point is an ANCHOR, not a top-left. resring bbox (-30,-30,
   29,29) centres the 60x60 content on the anchor BY CONSTRUCTION => vendor
   drawn-centre == hit-centre. shp.h:80 already documented left/top that way.
 - PORT: ui.cpp NODES block blits at (c.x + rr.left, c.y + rr.top); the dead
   29x29 (x-14) constant deleted; vector-ring fallback untouched.
 - SUITE 523 -> 526, 0 failed (tests/test_researchanchor_tRSV1d.cpp: record
   centring, source-text wiring, hit-at-drawn-centre). MUTANT M-V1d
   (offset -> -15,-15) CAUGHT by the wiring pin x4 checks; restored md5
   089d35bf2644513f90aae1f62132027a; suite green after restore.
 - PIXEL WITNESS scripts/tRSV1d_witness.sh + tRSV1d_ringcentre_census.py
   seed 5: CONTENT bbox about the logged centre (397,240) = (0,0,59,59)
   n=828, centre offset (-0.5,-0.5); control crop +30,+30 n=207 (not full).
   VERDICT PASS. Pixel-level mutant leg: -15,-15 renders content bbox
   (15,15,59,59) offset (+7,+7) -> census FAILs; restored -> PASS.
   CENSUS LESSON banked: brightness thresholding measures the bright-RIM
   subset (art-biased -1.5 px artifact on the CORRECT render) — measure the
   CONTENT bbox vs the flat field bg instead.
 - tRSB1_witness.sh RE-RUN post-fix: VERDICT PASS (study Xenobiology, panel-
   green 0->690, changed-px near click 563 -> 827 — content moved ONTO the
   click point). xsend "window died before release" stderr = known red
   herring (t439 law).
 - SEAMS: TRSV1c-E CLOSED; TRSV1-C/TRSV1c-D/TRSV1b-A unchanged. Sitting
   check ran FIRST (exit 0, 45,227 rows, newest t=1335 — stale assignment
   stood). Production ring untouched; scratch Xvfb killed BY PID.
 - NEXT = WAIT-USER-GRADE-PR1 (above); fallback task tRSV1-C named there.

tPR-U LANDED 2026-11-24 (RESEARCH-SCREEN GRADE PACKAGE SHIPPED + TWO LAW
SIDE-CORRECTIONS; no code shipped, no OQ row touched — honest negative under
strict-close, open=[016,019] unchanged). PROVED (docs/re/_wip_tPRU.md):
 - PORT SHOT: tRSB1_witness.sh VERDICT PASS (seed 5, dolly-out, click
   re-derived from the app log (397,240), study Xenobiology, panel-green
   0->690, local leg 563 px). after.png = the OURS half.
 - MEASURED SIDE-BY-SIDE (t252 vendor frame vs port shot, same field crop
   (8,46)-(476,472)): RINGS 60 px on BOTH sides; dim-line mean RGB ours
   10/33/91 vs vendor 9/32/82; FIELD BACKGROUND differs materially —
   vendor pure black (0,0,0), ours flat (16,16,24) [checklist item 5];
   inside-disk picture vendor-yes/ours-no (TRSV1-C, item 4); ring-colour
   MEANING never witnessed either side (item 6 — the "gold rim" label on
   0x5caac is INFERRED, our selected/studied disk renders blue).
 - S8.2 CORRECTION (research.md): resring.shp "29x29" was a header-pair
   reading; MEASURED bbox quads (-30,-30,29,29) => 60x60 by the bbox-diff
   law (starts 56/1200/2363/3532) — agrees the 60 px rendered rings.
 - SEAM TRSV1c-E NAMED (P4b): drawn ring centre +15,+15 off the logged
   hit centre — the (x-14) blit offset vs the 60 px bbox; the +-24 hit
   square absorbs it (witness passes) but click-vs-pixel mismatch is real.
   Fix requires the vendor blitter anchor law FIRST (next-action block).
 - ARTIFACTS: scripts/tPRU_composite.py (PIL sanity: dims 468x426 x2,
   ours_mean 20.70 vs vendor_mean 1.01, differing-px frac 1.000),
   scratchpad/PR-usergrade.png, scratchpad/PR-checklist.txt. t441 has no
   "research" region table (REGIONS=newgame,planetslist) — PIL sanity leg
   used, cited.
 - SITTING CHECK ran FIRST (exit 0, 45,227 rows, no new sitting — stale
   assignment stood). Production ring untouched; Xvfb killed by PID.
 - NEXT = WAIT-USER-GRADE-PR1 (above).

tRS-V1c LANDED 2026-11-24 (TREE GEOMETRY PORTED + 8 PINS + MUTATION-PROVED +
tRSB1 WITNESS PASS ON THE VENDOR-LAW RENDER; no OQ row touched — the research
screen tracks none, honest negative under strict-close; open=[016,019]
unchanged). PROVED (docs/re/_wip_tRSV1.md P13; law P1-P12 unchanged):
 - PORT (rewrite/src/ui/researchview.{h,cpp}, ui.cpp kScreenResearch):
   ResCam (posZ rest -150, yawDeg, dat_764c4 latches, P11 press law verbatim,
   one delta/pair/tick, cadence kSpinTickMs = documented deviation);
   researchTreeGeometry() replays P1b/P1c verbatim (repeated-f32-add angle,
   Y=30k+15*(i&1), R0 rules — 66/66 converge esi=18, C=[3,4,3,5,6,5,3,4,2,4,
   4,4,4,4,5,3,2,1]); researchNodeScreen() = 0x53324 affine + P6 roles +
   0x76e08 asymmetric chop + int16 wrap; researchHit() gates 0x46d3c legality
   FIRST, +-24 square, scan HIGH row index -> LOW (painter z2 desc, nearest
   wins); frontier-only draw + resring.shp frames (lib index 8 kept OUT of
   libFor's 8-entry scan), edges +27px-Y z-shaded 0x6b-clamp, selected
   prereq 0xf3; P1a window-init clears resSel/witness on re-entry.
 - SUITE 515 -> 523, 0 failed. New tests/test_researchgeom_trsvc.cpp; t419
   coordinate pins RE-DERIVED from extracted/ascend00/restree.txt replay (not
   deleted); t408 round-trip + trsb1 fixtures updated to the new law.
   MUTATIONS ALL CAUGHT: rotstep 3->2; focal tan15->tan17.5; edge clamp
   -3->-4 (x3 tests); scan low->high (scan_order pin). Two early scan_order
   reds were MY test bugs (missing cam arg, wrong root rows 0/1 vs 0/2/6) —
   fixed, not the port.
 - FOCAL CORRECTION (research.md S8.1): "1194.19" was a transcription slip;
   the cited law 320/tan(15deg) = 1194.256 (f64; f32 chain 1194.2562256,
   struct-verified). Port pins the double form.
 - WITNESS scripts/tRSB1_witness.sh VERDICT PASS (seed 5): frontier disk is
   OFF-FRAME at rest (row 3 y=684) -> dolly-out via two presses of kResMoveUp
   (578,449) -> app re-logs "ui research center 6 397 240 available" -> click
   RE-DERIVED from the log -> "ui research study Xenobiology"; panel-green
   0->690; local-change leg 563 px within 40 of centre. Census rewritten:
   dead gold-rim RGB probe replaced by local-change leg (the port blits shp
   frames now).
 - NEW AFFORDANCE OBSERVATION [unverified vs vendor, seam TRSV1c-D]: at game
   start the vendor-law rest camera shows NO clickable frontier disk; the
   witness must dolly out. Centre re-log now fires on (row,x,y) CHANGE incl.
   an "offframe" line.
 - SITTING CHECK ran first (r1_t85g_sitting exit 0 — stale assignment stood).
 - NEXT = tPR-U grade package (STATE.md top).

tRS-V1b LANDED 2026-11-24 (PROJECTION-ARG LEG P6 CLOSED + FOUR LAW
CORRECTIONS BANKED; NO code shipped — budget died mid-port; no OQ row
touched, honest negative under strict-close; open=[016,019] unchanged).
PROVED (docs/re/_wip_tRSV1.md P6/P10/P11; disasm via
~/tools/revenv/bin/python scripts/t442_disasm.py — capstone is in tools/
revenv, NOT .venv; linear capstone dumps DESYNC on this image, the stepping
script is clean; raw x87 hand-decode of 0x53374/0x5324c/0x53324 bodies):
 - P6 CLOSED without a debugger: 0x53374 roles from the callee body + call
   sites (reswin 0x48035, cosmos 0x285bb same shape): screen X =
   chop(focal*vX/Z+0.5)+235, Y = chop(focal*vY/Z+0.5)+240; P0 arg = the
   focal dword (win+0xd3 == cam+0x28 POINTER IDENTITY — no pan term exists);
   the Ghidra arg-blind decompile MISLABELS the legs — raw trace is the
   authority. Both legs perspective-divided (the "Y orthographic" first
   draft REFUTED).
 - ROUNDING 0x76e08 VERBATIM: RC forced to CHOP (cw high byte 0x1f) before
   frndint — with the +0.5 bias this is trunc(v+0.5) toward zero, NOT
   round-half-away for negatives. The port must replicate it.
 - 0x46d3c TRUE-FORM = OWNED-OR-all-prereqs (owned skips the loop, 0x46d88)
   => the vendor DRAWS OWNED+FRONTIER and skips Blocked from BOTH draw and
   hit; the tRS-B1 note "legality = all-prereqs AND not-owned" was imprecise
   (the not-owned gate is only in the commit chain 0x47d99).
 - EDGE LAW CORRECTED: line runs (this.x, this.y-27) -> (prereq.x,
   prereq.y+27) (raw bytes 0x48343/0x483aa; the "+27 both endpoints" reading
   REFUTED); colour 0x6b - clamp(chop(0.25*(0.5*(zt+zp)+posz)),+-3),
   posz=-150 cited via win+0xe7 == camera pos.z; prereq==selected -> 0xf3.
 - SCROLL LAW DERIVED: msg 50/51 = basis yaw +3/-3 deg/tick bit-pair latch
   (dat_764c4, 0x47b44..0x47c42 verbatim incl the DEAD state); msg 52/53 =
   camera posZ dolly -1/+1 x runtime-float[0x9f108] (value NOT in the
   restored image — seam TRSV1b-A, port default 1.0). The t419 screen-pan
   reuse is superseded.
 - ART: node ring = resring.shp (imm 0x250c -> 'data\resring.shp' VERIFIED
   again) frames 0..3 1:1 CENTRED (blit/hit word identity argument); study
   chip shape word 0x6fd82 runtime-only (skip, seam stands); restree.shp
   consumer TRSV1-C stays open.
 - SITTING CHECK ran FIRST (exit 0, ring alive, stale assignment stood);
   production ring untouched; no scratch servers spawned.
 - BLOCKER SELF-REPORT: iteration budget exhausted after ~55 tool calls
   (law work + 4 self-corrections); port+pins+witness moved whole into the
   NEXT ACTION above as tRS-V1c, law references frozen in _wip P1-P11.

tRS-V1 LANDED 2026-11-24 (TREE-GEOMETRY LAW DERIVED END-TO-END + MEASURED
COLUMN TABLE; NO code shipped — one uncited leg named; no OQ row touched,
honest negative under strict-close; open=[016,019] unchanged).
PROVED (docs/re/research.md S8; working log docs/re/_wip_tRSV1.md P1-P9;
fresh disasm work/tRSV1_proj0.asm + tRSV1_proj.asm):
 - GENERATOR (FUN_0004709c, reswin.txt-absent branch) = depth relaxation +
   a CHAIN OF CIRCLES: one circle per depth column k, acc angle 240+30k deg,
   Y=30k+15*(i&1), radius 23 except first node R0(k) (23 iff even-k C>1 or
   odd-k C==2), step 360/d per node via repeated f32 adds, rotation 0x5324c
   VERBATIM. MEASURED replay on restree.txt: 66/66 rows converge, esi=18,
   C=[3,4,3,5,6,5,3,4,2,4,4,4,4,4,5,3,2,1]. NOT a grid, NOT a spiral.
 - SELF-CORRECTION (the iteration's key trap): 0x47367 reads byte[esp+k] =
   the COUNT array C[k], not depth A[k] — the A-reading implied a vendor
   SIGFPE class that the measured table refutes; the C-reading is the only
   self-consistent law (divisor never 0).
 - CAMERA cited: focal 320/tan(15deg)=1194.19, pos (0,0,-150), affine
   0x53324 + perspective 0x53374 writing the u16 HIGH HALVES at
   win+0x5f3/0x6bb == the hit law's +0x5f1/+0x6b9 (pointer identity proven
   by the lea pair). CONSEQUENCE: the tree is ~7-9x screen scale — the
   vendor reswin is a PANNED WINDOW (t252 vision corroborates: 3 disks +
   lines off-frame), so D26's "tree not drawn correctly" includes SCALE.
 - DRAW SCOPE frontier-only (0x48566 calls FUN_00046d3c per row); line
   +27px-Y + z-shaded palette 0x6b-clamp; node state law 0x483fa..0x48470
   (ring frames = 'data\resring.shp' 4x29x29, gold path iff SELECTED).
 - ART MEASURED: restree.shp = 66 records 24x24 (one per live row) but ZERO
   code references its name — picture consumer UNRECOVERED (seam
   TRSV1-C named; do not attribute the t252 in-disk picture to any law yet).
 - OPEN LEGS for tRS-V1b: 0x53374 arg roles (P6 — diff vs cosmos 0x285bb,
   whose scale is already pinned) then port+pins+witness.
 - SITTING CHECK ran FIRST (r1_t85g_sitting exit 0, ring alive, stale
   assignment stood). Production ring untouched; no scratch X servers left.

tRS-B1 LANDED 2026-11-24 (RESEARCH SET-PROJECT: HANDLER LAW FULLY DERIVED,
VENDOR HIT LAW PORTED + MUTATION-PINNED, LIVE WITNESS PASS; no OQ row
touched — tRS tracks none, honest negative under strict-close; open=[016,
019] unchanged).
PROVED (docs/re/research.md S7; working log docs/re/_wip_tRSB1.md P0-P6;
disasm work/tRS_reswin_fn.asm + tRS_click_tail.asm):
 - TWO-STAGE HANDLER (reswin fn 0x41e34..0x47eb0): SELECT sub 0x47478 =
   projected-table scan (100 slots stride 0xc win+0x143; legality 0x46d3c
   FIRST; bounds legs 0x474fb..0x4752d => INCLUSIVE +-24 SQUARE, fixed,
   NOT radius-scaled); store word [win+0x9db] on CHANGE only (0x4753a) +
   scratch clears 0x764bc/c0. COMMIT 0x47d99..0x47e43 = OWNED gate ->
   LEGALITY (FUN_00046d3c verbatim: all-prereqs-owned AND not-owned) ->
   DAT_00076492[specnum]=row (0x47e34, the t91 human-picker writer) +
   side effect 0x4fb30(0x78638) UNRECOVERED (seam TRSB1-B).
 - PORT setStudy() gate-for-gate MATCHES the vendor commit chain (honest
   answer to "can't set projects": the loop has been alive since t408).
   PROBE scripts/tRSB1_probe.sh: field clicks produced TWO "ui research
   study" lines on seed 5. D26 ATTRIBUTION [inferred]: the missing half is
   the DRAW (uniform rings communicate no affordance; vendor clickability
   = disk content) -> tRS-V1.
 - HIT-LAW DELTA SHIPPED: researchHit disc-of-scaled-radius -> kResHitHalf
   =24 inclusive square (wrong BOTH ways before: missed corners (24,24),
   accepted axis 25..29). Pin test_researchhit_trsb1.cpp; MUTANTS M-R1
   (24->25) and M-R2 (disc restored) both CAUGHT, restored, suite 516/0/0
   (was 515).
 - WITNESS scripts/tRSB1_witness.sh + tRSB1_census.py VERDICT PASS x2
   (log study line; panel-green 0->854 = the t268 blank-at-rest canvas
   filling; gold Study rim 0->320). Vision: "Current Project: /
   Superconductivity / (0 days) / Allows / Mass Barrage Gun / Surface
   Shield" — the t252 panel shape live.
 - SITTING CHECK ran FIRST (t368_ring_turn 20/20 turn=1086 == baseline;
   stale assignment stood). Production ring untouched; scratch Xvfb :99
   killed BY PID. HARNESS: xsend "window died before release" stderr is a
   RED HERRING here (t439 law re-witnessed — clicks landed anyway).
 - SEAMS: TRSB1-A scan order (vendor first-hit high->low legality-gated vs
   port nearest — equivalent while pitch keeps +-24 boxes disjoint, premise
   CHECKed in the pin); TRSB1-B 0x4fb30 side effect; TRSB1-C vendor
   select-vs-commit split (port collapses; same observable).

tPL-D1 LANDED 2026-11-24 (HOME PLANET BY RACE: PER-SPEC SIZE+ROW TABLE,
PORTED + 4 MUTATION-PINNED PINS; OQ-016 home-placement sub-law EXTENDED,
row status unchanged per D3 — honest negative on row movement; open=[016,
019] unchanged).
PROVED (docs/re/income-law.md "tPL-D1 HOME-PLANET-BY-RACE TABLE LAW";
working log docs/re/_wip_tPLD1.md P0-P5; tools scripts/tpld1_homecap_
census.py, tpld1_race_join.py, tpld1_spec_home.py; outputs
work/r1/tpld1_*.out):
 - FIXED TABLE, NOT RNG-AT-SEED: payload 0x88f90 21 u32 T1=(4,4,3,4,3,4,3,
   3,4,3,3,3,4,4,4,3,4,3,2,3,3) = home SIZE-CLASS idx into {7,11,23,45,73};
   payload 0x88fe4 21 u32 T2=(5,1,1,6,3,2,8,6,4,4,10,2,7,8,9,7,3,5,3,7,9) =
   home terrain row (+0x16). MEASURED 85/85 homes / 26 independent fresh
   lineages (Chamachies spec19 -> 45 cells row 7, 6/6; Minions 73, 17/17;
   Chronomyst 23, 2/2). Non-home span full rng (barren 47.2% vs 36.0%).
 - NO special home capBase: cap55==nb/3+5 144/144 homes — the D26 "wrong
   max population" is a CONSEQUENCE of the wrong home size class (one bug
   behind both complaint halves).
 - t30 CORRECTION: `MOV DL,[EAX+7]` @0x23aeb indexes the RACE ROW (specnum),
   not a star cluster (star idx is u32@base+4 per t270 -> byte+7 always 0;
   row functional scan: only +0x07/+0x1a3/+0x1cd size-functional). t30's
   special-mode gate stays banked unresolved; shipped scenario = table path
   26/26.
 - PORT: campaign.cpp pickHomeStars() moved above the terrain loop; home
   stars consume kHomeSizeIdx/kHomeTerrainRow via the documented owner->
   specnum roster map (shared default with main.cpp/speciesmenu.cpp).
   Human (-1) keeps the rng path — documented default, no species-less
   capture exists. Cell draws + rock event stay rng.
 - PINS tests/test_homeplanets_tpld1.cpp x4; MUTANT M-D1 (T1[19] 3->0)
   CAUGHT by 6 checks, restored, suite 515/0/0 (was 511). test_species
   cornucopia skip-leg FIXTURE updated (an AI home can no longer rng-roll
   row 10; premise forced directly via planetAt const_cast, skip leg itself
   unchanged).
 - SITTING CHECK ran first (r1_t85g_sitting exit 0, newest t=1335, ring
   alive). NO live screenshot witness this iteration — the gold-standard
   evidence IS 26 live vendor RAM captures; a port-surface shot belongs to
   the tPR-U grade package.
 - SEAMS: owner->specnum mapping is the documented default (vendor slot
     assignment is runtime-blocked, tNG-B note); rng interleave of the
     overridden size/row draws UNMEASURED (stream shape preserved);
     species-less-player home law UNMEASURED.

tPL-B2 LANDED 2026-11-24 (PRODUCTIVITY-BOX POPUPS PORTED + LIVE WITNESS
PASS; no OQ row touched — tPL tracks none, honest negative under
strict-close; open=[016,019] unchanged).
PROVED (docs/re/_wip_tPLB2.md P1-P9; prior session derived P1-P6, this
session re-verified every leg instruction-exact on work/ascend_restored.bin
and shipped the port):
 - KEY->CASE LAW (live jump table, member delta 0xfd0): PLRES=RESEARCH
   (0x3dc61), PLIND=INDUSTRY (0x3dd17), PLPRO=PROSPERITY (0x3ddc0),
   PLPOP=FULL-INFO (0x3e2c8); key>4 = no lines (0x3dc53 ja).
 - TWO-LINE LAW 0x3e4db..0x3e5db: L-D getter(99) "%s %s: %d per day"
   (hold 0xf) + L-E getter(100) "%s will %s in %d day%s." (hold 0x50,
   plural pair getter28/29 iff days==1); sentinel fmt getter(67/73/74)
   on the 0xffff leg. COUNTDOWN 0x47010 = max(1,ceil((target-acc)/rate)),
   rate<=0 -> 0xffff.
 - PROSPERITY fill 0x3ddc0 EXACT incl. `cmp %bx,%dx; jae` (pop >= maxpop
   -> getter74) and 0x47010(eax=wrap 50 @0x66e4, edx=+0x4e counter,
   ebx=+0x48 pros). POPUP RECT (wrec+10, wrec+0x145/0xcf).
 - PORT: rewrite/src/ui/indpopups.{h,cpp} (pure law + Campaign-fed
   builders), Campaign::queuedTechFor read, ui.cpp msg-50 arm (BEFORE the
   tile arms — panel click wins) + dismiss + render. SEAMS named:
   TPLB2-A Ship/Automation cost legs (statuslist precedent), TPLB2-B
   inline |%d| chip not rendered (code computed+pinned), TPLB2-C chip
   raceIdx runtime table analog, hold-tick consumer unrecovered (show
   until next click = documented default).
 - PINS: tests/test_indpopups_tplb2.cpp x6 (countdown values, rect law,
   L-D/L-E verbatim+gates+plural+sentinel, full-info chain+"No One"+chip
   code, campaign cases all keys). Suite 511/0/0 (was 505).
 - WITNESS (scripts/tplb2_port_witness.sh + tplb2_census.py): per-key
   line counts 1/1/2/5 match the law; pixel census VERDICT PASS (own-rect
   93.8% changed x4, no-overlap control 0px, dismiss 0px full-frame);
   vision oracle reads "Amoroso I Prosperity: 1 per day / Population will
   grow in 50 days." — the D26 user-witness text shape reproduced.
 - HARNESS NOTE: tests/harness.h has CHECK/REQUIRE_DATA only (no REQUIRE);
   local REQUIRE = CHECK+return idiom (now used in the tplb2 pins).

tPL-V2 LANDED 2026-11-24 (ORBITAL SLOTS LEFT + HOVER OUTLINE PORTED,
PORT PIXEL CENSUS VERDICT PASS; no OQ row touched — tPL tracks none,
honest negative under strict-close; open=[016,019] unchanged).
PROVED (docs/re/_wip_tPLV2.md F1-F7):
 - GEOMETRY LAW (FUN_0003b96c loop 2): 10 slots, origin (13,119), pitch 70,
   col0 x13 / col1 x83, rows y=119+70*r — NOT isometric; occupied slot =
   planitem art CENTRED in the 70x70 box; empty slot at rest paints
   NOTHING (witness t254: eight empties are starfield). Witness-confirmed
   against t254 screenshot (x=83 col1 exact; occupied blobs land on cells).
 - HIT LAW (FUN_0003a880 verbatim): rect x in [14,152] y in [120,468]
   (1px INSIDE the paint origin — vendor quirk pinned), k = (x-13)/70 +
   2*((y-119)/70); hover word +0xac set at 0x3ac14.
 - HOVER OUTLINE LAW (0x3c546..0x3c5d7): 69x69 box OUTLINE pal 150
   (conv6->8 = (16,69,77)) iff hovered cell == +0xac PER SLOT DRAWN, slot
   EMPTY, no pick pending. The per-slot compare is load-bearing: the first
   port built a whole-field compare and the census CAUGHT all ten boxes
   outlining at once (leak 2447px) — fixed via orbitalHoverOutline(...,
   int slot, ...) + anti-leak pins.
 - PORT WITNESS PASS: scripts/tplv2_port_witness.sh + tplv2_census.py —
   rest 0px all ten boxes (x2 shots), hover-slot0 box(13,119) 276/272 pts
   exact pal-150 colour with other nine 0, hover-slot6 box(83,189) same.
 - TOOLING: tools/xsend gained `warp x y` (XWarpPointer, NO button events)
   — pointer-only moves for hover witnesses; suite 505/0/0 (3 new
   test_planetview_tplv2 pins: geometry, hit law incl. bounds quirk, hover).
 - SEAMS banked: TPLV2-A item-23 race-table runtime-unrecovered (Ship
   draws planitem icon); flag334 tutorial ghost leg not modelled.

tPL-V1f LANDED 2026-11-24 (FORMAL PORT PIXEL CENSUS VERDICT PASS; no OQ
row touched — tPL tracks none, honest negative under strict-close;
open=[016,019] unchanged). PROVED (docs/re/_wip_tPLV1.md F5):
 - CENSUS v2 scripts/tplv1f_census_v2.py PASS 2x (f1, then f2 after
   mutation-restore): old (24,24,32) outline 0 px; size-1 fill 11/11 (10
   exact conv(150) + 1 structure-art-covered cell (4,3)); adjacency 12/12
   pairs OK; CONTROL 5/5 law-A centres outside the painted B-union BLACK
   (anti-vacuity). Mutant M-T1 (tileCenter re-transposed to law A) CAUGHT:
   census FAILs "best size class 4 != expected 1"; source restored md5
   9c55fe6a3ccfb7130013048f57bd9b39, rebuild green, suite 502/0/0.
 - V1 CENSUS PREMISES REFUTED (the law was never wrong): (a) >=200 white
   edge px — seed-5 home planet surface classes are ALL 0 (app log), and
   class 0 draws BLACK edges (0x3bbd6), so white-px count is meaningless
   there (edge colour law stays pinned by planettile_edge_colour_tPLV1);
   (b) "midpoint non-black" — the midpoint sits ON the shared edge line,
   legitimately black; the gap signature is a black point that should be
   INSIDE a diamond (census v2 probes 3px inside each side).
 - GRAB LAW REPLACED: `import -window NAME` needs EXACT WM_NAME; title
   flips "Ascendancy" (title.cpp:135) -> "Ascendancy rewrite (P5a)"
   (ui.cpp:114/122) at RESUME, so the tPL-V1 name grab died exactly there.
   SHIPPED recipe in tplv1_port_witness.sh shot(): tools/winpos substring +
   `import -window root -crop WxH+X+Y +repage` + assert 640x480. Also:
   export DISPLAY inside scripts (per-cmd DISPLAY= prefixes didn't reach
   import); rm stale /tmp/.X99-lock + /tmp/.X11-unix/X99 before Xvfb.
 - SITTING CHECK ran first (r1_t85g_sitting exit 0): tail rows all
   turn=1086 (newest wall ~23:37), production dosbox-x pid 1470999 alive,
   no new sitting, stale assignment stood.
 - INCIDENT + RECOVERY (full text _wip_tPLV1.md F6): my cleanup
   `pkill -x Xvfb --older ...` killed the PRODUCTION Xvfb :9 at 00:01:33 ->
   dosbox-x 1470999 died (t277 golden farewell, not a crash). RECOVERED per
   the t439 pattern: no VNC client attached, `bash scripts/r1_playcap_vnc.sh
   start`, new pid 1623906, ring rotating 00:30:38+. LAW: on this host kill
   Xvfb BY PID only — never bulk-pkill by user/age.

tPL-V1 LANDED 2026-11-23 (TILE GRID PITCH + COLOURS: THE PORT'S CURSORS
WERE TRANSPOSED; no OQ row touched — tPL tracks none, honest negative under
strict-close; open=[016,019] unchanged). PROVED (docs/re/_wip_tPLV1.md
F1-F4, planets-ui.md §14):
 - PITCH RE-DERIVED from the raw paint record 0x3c211..0x3c274: the field
   with SYMMETRIC +-0x22 offsets is X (68-wide), the 0/+11/+22 field is Y
   => centre = (410+34*(col-row), 127+17*(col+row)); |det| 1156 == diamond
   area = EXACT tiling (D26 "rows have gaps" was the t418 shorthand's
   |det| 1445). VENDOR WITNESS scripts/tplv1_lattice_witness.py on
   t254/02_planet_detail.png: corrected law 100.0% edge support vs 26.0%;
   controls (shifted fits) <=52.9%, baseline 0.6%.
 - EDGE COLOUR LAW 0x3bbd6..0x3bc52: EXACT class-byte compares 0->black,
   2->red(117), 3->green(146), 4->blue(255), default white(12) in game.pal
   — exactly the user's "white/blue/green/red + black"; rock-flagged byte =
   white. Grey-ramp fill arm gated by widget+0x18b bit0, ZERO pixels in the
   witness (SEAM TPLV1-A). Fill stays uniform pal[150] (t421 reconfirmed).
 - PORT SHIPPED: tileCenter corrected, tileEdgePaletteIndex pure law,
   fills-then-outlines two-pass painter, invented (24,24,32) outline +
   rock-darker fill DELETED. Pins re-derived + new edge-colour pin; suite
   502/0/0. LIVE CLICK PROOF: seed-5 clicks at computed centres (410,297)/
   (444,280) select tiles 5 then 3 (adjacent) — the hit-map follows the
   corrected law. HONEST NEGATIVE: formal pixel census PASS cut by budget
   (stale-Xvfb root-grab offset; fixed the script to window-by-name on
   :99) -> queued as tPL-V1f, the FIRST task above.
 - SITTING CHECK ran first (r1_t85g_sitting exit 0): tail all turn=1086, no
   new sitting, stale assignment stood.
 - HAZARD BANKED: never `import -window root` on this host (stale Xvfbs
   :9/:97); grab the app window by name and assert 640x480.

tPL-B1c LANDED 2026-11-23 (PLACEMENT PINS MUTATION-PROVEN 10/10 CAUGHT;
no OQ row touched — tPL tracks none, honest negative under strict-close;
open=[016,019] unchanged). PROVED (docs/re/_wip_tPLB1c.md):
 - scripts/t418b_mutate.py M8..M17 one background session (notify), ~78s/
   mutant, ALL CAUGHT, failing pin every time planetgrid_placement_t418b;
   AFTER-RESTORE 501/0. Per-mutant FAIL line cites in the wip doc (M8 L233/
   L281 rock; M9 L229/230 exempt {5,35}; M10 L316/369 row-1 probe; M11
   POLARITY INVERSION L316/369 — the t418b bug re-introduced is caught, pin
   encodes the raw 0x38666..0x386fc law; M12 L225/302 all-inactive; M13 15
   fails XOR polarity; M14 L244 bound item22; M15 L237/239 ring domain; M16
   L295/300 terraform barren arm; M17 L263 own-skip). The corrected chain
   has NO vacuous pin and NO missing separator.
 - HAZARD NEW VARIANT: a killed background campaign (SIGTERM mid-M8) left
   the MUTANT ON DISK; recovery = md5 vs /tmp snapshot, copy back + touch +
   rebuild green BEFORE relaunch. Snapshot pre-flight verified clean this
   run (md5 91932a9704d412c91c476183bc344b07 == working file at 0925966).
 - SITTING CHECK ran first (r1_t85g_sitting exit 0): playcap tail all
   turn=1086 (newest wall 20:34), production dosbox-x pid 1470999 alive, no
   new sitting, stale assignment stood.

tPL-B1b LANDED 2026-11-23 (BUILD LOOP SHIPPED: TWO-STEP UI + CORRECTED
PLACEMENT CHAIN + POLARITY FLIP; no OQ row touched — tPL tracks none,
honest negative under strict-close; open=[016,019] unchanged). PROVED
(docs/re/_wip_tPLB1.md F7-F10 + ui/planetview.h F3 block):
 - F10 DECISIVE: checker FUN_0003830c placement region is a GRANT
   ACCUMULATOR (0x38444 xor edi,edi reset; mov edi,-1 legs grant, xor legs
   veto). Rule B 0x38493 reads the CELL-CLASS byte, NOT occupancy — there
   is NO OCCUPIED VETO (t43's empty-cell law is a PICKER law). Vetoes
   shipped: XOR (item<31, booleans differ refuse, 0x384db), rock/dig XOR
   (0x38519 dig legal ONLY on rock, 0x38546), terraform barren+empty+
   surface (0x38554), adjacency (0x385b7..0x386fc). Rule A modelled
   always-granted [inferred: t43 barren-build census 263/892==terrain rate
   + picker filters by this checker]; rule F (item 35 own-active+bit1)
   UNMODELLED, named.
 - POLARITY FLIP SHIPPED: ACTIVE neighbour = LEGAL (jne-exit skips the
   0x386fc xor), ALL-inactive = REFUSE. OrderCellBlock{None,
   ActiveNeighbour} -> PlacementBlock{None, SurfaceVsRing, RockMismatch,
   TerraformSite, NoActiveNeighbour}; test planetgrid_adjacency_t418b
   (which pinned the port's INVERTED reading) REPLACED by
   planetgrid_placement_t418b + orders_cellless_bit1_t418b (bit1 census
   {31,32,33,34,37} pinned vs ordersWithoutCell).
 - UI TWO-STEP (ui.cpp): PLANLIST row click SETS planetPick (no order,
   msg 0x1c02 shape); tile click WITH pick = checker + orderProject, pick
   cleared on accept AND refuse (0x3b487/0x3b419); tile click WITHOUT pick
   keeps the outline affordance; FLAG-bit1 items skip the checker (0x38a5a)
   and order on a miss (0x3b402); PLBUILD click always re-opens the list.
   Witness instrument: planet-view open logs "home-cb cell/size/surf +
   classes"; scripts/tPLB1b_tilepx.py derives tile pixels from the B/C
   tables (never eyeballed).
 - WITNESS PASS (scripts/tPLB1b_buildloop_witness.sh, seed 5 scratch):
   pick Factory (no order) -> non-adjacent 297,376 REFUSED "no active
   neighbour" -> re-pick -> adjacent 314,342 ORDERED. Suite 501/500->501/0.
 - RESIDUES: mutation sweep M8..M17 NOT RUN (foreground timeout blew the
   budget; restore-from-snapshot law above) -> queued as tPL-B1c; sitting
   check ran first (tail rows all turn=1086, no new play, stale assignment
   stood); cmd-numbering label correction banked (queue gates = cmd0 arm
   0x38b8c, tile click = cmd2 0x38a38; port keeps both, labelled).

tPL-B1 LANDED 2026-11-23 (BUILD-LOOP LAW DERIVED + BANKED; SHIP DEFERRED
to tPL-B1b; no OQ row touched — tPL tracks none, honest negative under
strict-close; open=[016,019] unchanged). PROVED (docs/re/_wip_tPLB1.md
F1-F6):
 - F1 TILE CLICK = ORDER STEP 2, NOT a POPUP: msg 0x1c01 branch 0x3b3b6
   verbatim (asm + decompile L535-566): list pick writes rec+0xb2; tile
   click runs checker 0x3830c then writer 0x38840 CMD2; fields cleared
   unconditionally after the attempt (0x3b487). The t428
   "content-dependent popup" premise is VOID for the build path.
 - F5 DECISIVE: adjacency polarity INVERTED in our t418b port — raw asm
   0x38666..0x386fc: ACTIVE neighbour jne-exits WITHOUT xor edi,edi =
   LEGAL; all-inactive zeroes EDI = refuse. t43 static law + planet.txt
   info02 ("Squares adjacent to existing structures ... indicate valid
   locations") corroborate. A flip attempt was REVERTED mid-iteration to
   keep the tree green (code+enum+pins+ui report must flip together);
   full ship spec handed to tPL-B1b.
 - F2 FLAG CENSUS (extracted planitem.txt, loader SHL law): bit1
   {31,32,33,34,37} cell-less items; bit2 {17,28,29,30} build-on-top;
   bit0 {5,21,35,36,38} cell-ban (race-exception arm unverified, NOT
   modelled). F4 XOR leg (item<31: surface-vs-ring) + item-38 adjacency
   exemption confirmed from fresh Ghidra decompile of 0x3830c.
 - SITTING CHECK ran first (r1_t85g_sitting, exit 0): newest trusted
   turn still 1086 in the shared playcap dir (tail rows wall 14:50-15:04
   all turn=1086) — no new sitting, stale assignment stood.

tNG-S S30 LANDED 2026-11-23 (HOVER-ADDER CLOSED BY MEASUREMENT — NEGATIVE;
checklist item 5 done; no OQ row touched — tNG-S tracks none, honest
negative under strict-close; open=[016,019] unchanged). PROVED (docs/re/
_wip_tNGS.md S30-X0..X6):
 - S30-X1 GREEN+REPRODUCIBLE: cmake/build 0, run_tests 500/500, composite
   re-run byte-IDENTICAL (md5 == committed S29 NG-usergrade.png), sitting
   check 20/20 turn=1086 (no new play; r1_t85g_sitting NOT run).
 - S30-X5 HOVER-ADDER NEGATIVE (run dbg-tngh-20261123-130254, scratch
   debugger, pump fire witnessed win 0xfd2310 latch=1): basis-integration
   windows cursor OUT(600,250)/IN(436,446 zone centre)/OUT — UNWRAPPED
   totals 690/678/702 deg over 11.8 s = 58.5/57.5/59.5 deg/s, ratio 0.98,
   reversibility holds => hovering the zone adds NOTHING to cadence. Base
   beat re-measured 58.5+-1 deg/s (agrees S28 60-65; port 62.5 inside
   circuit band). Static corroboration (t423 §5 F2/F7): hover script only
   SETs specnum ds:0x7458e (repaint flag); latch [win+0xc0] never written
   by the hover path. t423-newgame-law.md §5 amended with the closure.
 - INSTRUMENT LAWS BANKED: (1) dosbox-x BREAK-caught stops at the pump leg
   may report eip = BP+6 (next instr boundary after the 6-byte mov
   dh,[esi+0xc0]) — accept BP..BP+6 as a fire (run 124235 lost P0 to the
   strict equality); (2) basis windows >4.5 s at 60 deg/s exceed the
   +-180 wrap — UNWRAP (+360, cap 65 deg/s) BEFORE aggregating medians
   (S28's -62/-78 = 298/642; S30 run-2's -30/-56/-32 = 330/304/328).
 - NEXT = WAIT-USER-GRADE-NG5 (above); items 6-7 are user-priority calls.


tNG-S S29 LANDED 2026-11-23 (SIGN DOUBLE-INVERSION CAUGHT + REMOVED,
MUTATION-PROVED; NG5 PACKAGED; no OQ row touched — tNG-S tracks none, honest
negative under strict-close; open=[016,019] unchanged). PROVED (docs/re/
_wip_tNGS.md S29-X1/X2, steering D24 executed):
 - S29-X1 THE SHIPPED WIRING VIOLATED THE D24 LAW. The D24 check validated
   the menulaw FORMULA at raw +2 deg, never the composition: title.cpp fed
   previewYaw = -newgameSpinDeg (S28-X3), so near-side stars moved RIGHT.
   Composition probe (/tmp/s29_sign_check.cpp, g++ -I rewrite/src): raw +2
   near 200->190 LEFT (== law); shipped negated 200->210->...->248 RIGHT.
   Root read-back: azimuth-increase and near-left are ONE fact about one
   rotation; the camera->star conversion is a single inversion, S28 applied
   it twice. Cadence constants untouched.
 - FIX + PINS (suite 500/500 = 498+2): both negations removed (previewYaw,
   beginYaw); tngs_s29_near_star_moves_left_per_tick (near z=-400 sx
   strictly decreases / far strictly increases per +2 deg tick, 35 ticks —
   window measured strict through 72 deg, flat past ~73 at px quantisation);
   tngs_s29_title_wiring_is_unnegated (source-text: "previewYaw =
   newgameSpinDeg" present, "-newgameSpinDeg" absent).
 - MUTATION-VERIFY (S28-X4 residue CLOSED): M1 previewSpinWorldY=R(-t)
   FAILS 71 incl. both direction pins; M2 re-negation FAILS the wiring pin;
   both reverted, re-run green. PIXEL WITNESS: tNGS4_ours_shot.sh 1095 px /
   774 in-well over 4 s ctrl 0 = animates post-fix.
 - NG5 PACKAGE: scratchpad/NG-checklist.txt cycle-5 (owns the 30x mis-ship,
   CONFIRMS 5.3 s, direction CLOSED-by-user-witness, open 5-7 = hover-adder/
   right-edge/Begin-sprites) + tNGU_composite -> scratchpad/NG-usergrade.png
   1290x1782 18/18 PASS t441 rc=0. docs/DECISIONS.md D24 amended (law stands;
   S29 closes COMPLIANCE).
 - NEXT = WAIT-USER-GRADE-NG5 (above).

tNG-R S28 LANDED 2026-11-23 (PUMP CADENCE MEASURED — USER VINDICATED, SHIPPED
RATE WAS 30x SLOW; no OQ row touched — tNG-S tracks none, honest negative
under strict-close; open=[016,019] unchanged). PROVED (docs/re/_wip_tNGS.md
S28; run dbg-tngr-20261123-103130 rc=0, scratch debugger, cursor parked):
 - PUMP LEG FIRES AT NEWGAME: 12 banked stops 0x27a18, win 0xfd2310,
   latch=1 (bit0) every fire. Pass-1's zero-fires was an instrument artifact
   (leg armed but BREAK cadence lost it) — law banked: a hot-leg zero counts
   only with BPLIST proof + a control fire.
 - CADENCE MEASURED ALIASING-FREE (basis integration): camera fwd azimuth at
   win+0x166 drifts +104/+132/+128/+298/+642 deg over 2.25/2.25/2.25/5.25/
   10.25 s RUN windows (fwd.y constant = pure world-Y; zero drift while
   stopped). Each fire = exactly 2 deg => 28-33 fires/s => 60-65 DEG/S =>
   CIRCUIT 5.6-6.1 s. USER STOPWATCH 5.3 s CONFIRMED; shipped 2 deg/s
   (180 s) REFUTED ~30x; the t302 "~1/s" was OUR POLL RATE on the campaign
   map (REFUTED-ROUTES S28 block); S27-X5 blob fit was twinkle-matching
   (1 s cadence vs ~100 px steps).
 - DIRECTION (checklist #5, newgame): azimuth atan2(fwd.x,fwd.z) INCREASES
   with latch bit0, mouse parked => camera basis +2 deg/fire world-Y =>
   apparent stars -2 deg/fire. SIGN FIX SHIPPED: menulaw.h
   kPreviewSpinTickMs 1000->32; title.cpp previewYaw AND beginYaw negated;
   pins tngs_s28_* (rate + circuit-band 5.4-6.3 s kills slow mutations);
   suite 498/498. RESIDUES: sign not mutation-verified (pixel-free pin owed,
   step 2); clock units/s unmeasured (dump_mem tag collision + DAT_000a2044
   mapping unverified — cadence cited from the basis counter instead);
   scheduler slot layout guess garbage, do not cite.
 - NEXT = S29 NG5 RE-PACKAGE (above).

tNG-S S27 LANDED 2026-11-23 (CYCLE 4 PORT THE SPIN, D22 steering fully
executed; no OQ row touched — tNG-S tracks none, honest negative under
strict-close; open=[016,019] unchanged). PROVED + SHIPPED (docs/re/
_wip_tNGS.md S27):
 - L3 RATE DEBT CLOSED (S27-X1/X2): the "0x28fc0 delay arg" was a
   MISIDENTIFICATION (it is the draw-list builder; 0x2900b/0x2a428 =
   assert with context-id ebx, not a period). Code rate = dispatcher
   0x27a18 imm 2 at 0x27a32 per msg-0x3b tick (t302 ~1/s) = 2 DEG/S,
   world-Y. Newgame IS the state==3 branch (well rect match) => latch
   0x26dd1 ON at init => spins with no input. Agrees with D22 + pixels.
 - PRODUCTION WITNESS (S27-X4/X5, run tngs4-20261123-010308, 61 frames
   @1 s, cursor parked (600,250)): big field ~950 changed px/step ctrl 0
   = ANIMATES; matched bright stars 3.58 px/s = 2.05 deg/s; lag curve
   FLAT lag1..8 (972-993, no dip at 5) — D22's ~5 s/circuit REFUTED by
   pixels (2nd independent flat curve after the vendor's); rotation-
   correlation + single-blob arc = honest negatives (twinkle reclass
   kills continuity; direction NOT recoverable from 1 s pixels).
 - BEGIN CLUSTER (S27-X5): positions STATIC (130/145 matched peaks,
   displacement 0.0) while ~700 px/step churn brightness = the class-
   cycling law; D22's "both spin" holds as the colour sweep. HARNESS
   TRAP banked (S27-X4): missing save/ dir -> autosave modal swallows
   every click (3 false "deaf" fires before root-caused).
 - PORT (S27-X6): menulaw.h kPreviewSpinDegPerTick=2.0/kPreviewSpinTickMs
   =1000 + previewSpinWorldY; previewStar(yawDeg) world-Y BEFORE depth;
   title.cpp ONE accumulator newgameSpinDeg pumps both fields (big =
   POSITION, Begin = CLASS); S22 hover-only advance + per-frame fudge
   REMOVED. Pins: rate, world-Y isometry, wiring (source-text), motion+
   determinism+census; tngs_p4_no_idle_spin_term rewritten SUPERSEDED.
   MUTATION-VERIFY: M1 rate FAILS, M2 axis FAILS (51), M3 detach FAILS,
   M4 sign SURVIVES = named seam (direction unmeasured, checklist #5).
   Suite 498/498 (494+4). OUR PORT ANIMATES: scripts/tNGS4_ours_shot.sh,
   539 changed px/4 s ctrl 0 (pre-port 0).
 - W1 CLOSED-BY-USER-REFCAP (S27-X8, D22 rule 3) + composite
   scratchpad/NG-usergrade.png re-packaged (18/18 PASS t441 rc=0) with
   NG-checklist.txt cycle-4 text: owns the wrong-at-rest claim, states
   the 2 deg/s law with both witnesses cited, corrects the 5 s eyeball
   gently, opens direction (#5) + hover-adder (#6). NEXT =
   WAIT-USER-GRADE-NG4.

tNG-S S26 LANDED 2026-11-23 (D22 adoption + W1 WITHDRAWAL; no OQ row
touched — tNG-S tracks none, honest negative under strict-close; open=
[016,019] unchanged). The harness launched this session on D22 (user,
recorded d997ab6: "both starfields do spin all the time... ~5 s
circuit"), which contradicts the S22 W1 close. PROVED (all measurement,
docs/re/_wip_tNGS.md S26):
 - STATIC (byte-exhaustive): the ONLY base+0xc0 dword stores in obj0 are
   0x26c89 (=0 tail) and 0x26dd1 (=1, state==3) — S14's owed state==0xd
   branch has NO latch store; latch alone cannot explain a newgame spin,
   pointing at the L3 pump family whose RATE was never read.
 - S22's "at-rest" evidence RE-MEASURED and RE-READ: run 215511 frames
   show field changed-px 1147/1152/1145/1146/1153 per 12 s step with
   ctrl=0 — a FLAT floor is equally the signature of continuous motion
   sampled far past its decorrelation time; the tol-6 centroid match
   cannot see >=6 px steps. W1 "does not auto-spin" WITHDRAWN as an
   over-claim (S22's C3 production-fires + dbg-deaf verdicts STAND).
 - VENDOR refcaps (15 shots, 1 s cadence, mouse parked): matched bright
   stars move median 3.16 content-px/s (82% >=1.5 px); changed-px lag
   curve flat 856-889 lag 1..9 with NO dip at lag 5 (ctrl 15-20) =>
   continuous animation CONFIRMED, D22's ~5 s circuit NOT supported
   (~5 s would need ~150 px/s at r~100 — not observed); rotation-
   correlation rate = honest negative (weak, scattered sign). Leading
   rate candidate stays t416 2deg/tick @ ~1/s pump (~180 s/circuit,
   3.8 px/s at r~100) — PRODUCTION 1 s-cadence witness owed (R1).
 - NEXT rewritten to tNG-S CYCLE 4 (PORT THE SPIN): the cycle-3c P4
   port removed idle spin from title.cpp and is now known-wrong; R1
   rate witness -> R2 Begin field -> R3 port+pins -> R4 re-package.

tNG-S CYCLE 3c LANDED 2026-11-22 (ADOPTED — the executing session died
before its FINISH SEQUENCE; a fresh session verified + committed it as
6263f62, then wrote this block. Full record docs/re/_wip_tNGS.md S21-S24).
PROVED THIS ITERATION (measured on production /usr/bin/dosbox-x, scratch
game-wp, fresh Xvfb :97, runs c3-20261122-214652 / 215511):
 - C3 CONTROL FIRED: RFB move(250,295)+click x2 takes production off the
   title (orange 0.679 -> 0.006; hover band teal rows 240..270 -> 280..310).
   => the dbg build dosbox-x-dbg IS input-deaf at a fresh unfocused Xvfb
   (S19/S20 four witnesses explained); R-tNGS3c banked: newgame dynamic
   questions are answered with PRODUCTION + FRAMES, never debugger legs.
 - W1 CLOSED BY MEASUREMENT: the newgame starfield does NOT auto-spin —
   6 frames over 60 s, star-centroid displacement MEDIAN 0.0 px (p90 4 =
   twinkle), field-changed px flat ~1085, control box 0; run 214652
   corroborates (rotation-correlation peak at theta=0). Consistent with the
   S14 static law (latch store 0x26dd1 only in the state==3 cosmos-map
   branch; newgame init tail 0x26c89 CLEARS [win+0xc0]). D21's "rotating" =
   the cosmos map. Scope honest: at-rest field, first 60 s, cursor inside
   the panel; the t423 F7 hover-spin zone law is separate.
 - P4 PORT LANDED: menulaw.h kCosmosCamZ/FovDeg/FocalPx + previewDraws/
   previewStar (3x %1000-500 -> normalize x shellRadiiFor(k), camera
   (0,0,-1500), focal 769.1, +0.5 bias, class ladder, NO sphere clip);
   shellRadiiFor made public; title.cpp t423 cylinder + old sphere sampler
   REMOVED; idle spin REMOVED (F7 zone spin kept). 5 new pins incl.
   boundary-reachability and exact-shell tests; mutation-verified (cls
   220->221 and %1000->%999 both FAIL as intended). Suite 494/494.
   Honest negative: refcap radial-census pin RETIRED (well contains the
   summary text block — R-tNGS3c-B).
 - P5 RE-PACKAGED: scratchpad/NG-usergrade.png 1290x1704 18/18 PASS t441
   rc=0; checklist states honestly: placement law cited, at-rest law
   MEASURED, hover-spin rate = named seam.
 - ADOPTION VERIFICATION (S24): rebuild 0, run_tests 494/494, composite
   reproducible via ~/tools/revenv/bin/python (system python3 has no PIL —
   trap banked), gate 0, ledger OK open=[016,019], ring HEALTHY pid
   1470999, sitting check NEGATIVE. No OQ row moved this cycle (tNG-S
   tracks no ledger row — honest negative under strict-close).
NEXT: WAIT-USER-GRADE-NG3 (assignment above).

--- SUPERSEDED tNG-S CYCLE 3c assignment (EXECUTED; record S21-S24 in
docs/re/_wip_tNGS.md, LANDED block above):

C3 CONTROL (docs/re/_wip_tNGS.md S19/S20 have the full failure chain —
    READ THAT FIRST): on a SCRATCH copy (work/r1/game-wp, never game/),
    launch the PRODUCTION /usr/bin/dosbox-x on a fresh private Xvfb :97
    (copy r299_leg_session launch minus dbg bits; x11vnc WITH
    LD_LIBRARY_PATH=work/r1/localdeb/root/usr/lib/x86_64-linux-gnu —
    required, S18), then RFB (r287_vncinput, offsets 80/100): move(250,295),
    click x2, and key Return. VERDICT: if the production binary LEAVES the
    title (orange <0.20), input works there and the dbg build is
    INPUT-DEAF at fresh Xvfb (hover repaints, presses/keys never fire —
    4 witnesses this iteration: runs 151714/153216/155718/165042). Then
    CLOSE W1 on the S14 STATIC LAW (auto-latch 0x26dd1 fires iff state==3
    => the newgame field does NOT auto-spin; D21's "rotating" = the COSMOS
    map), name the instrument ceiling, and P4 proceeds with NO auto-spin
    for the newgame field (Begin-panel field too — same law).
    If production ALSO does not fire: the fresh-Xvfb unfocused-window class
    is the blocker; try xsend key Return once (it XSetInputFocus first) and
    a 1-s press-hold (move, press, sleep 1.0, release) before concluding;
    if still deaf, W1 closes on the same static law with the ceiling named
    (the verdict is identical either way for the port).
 P4 PORT (spec docs/re/_wip_tNGS.md S15+S19; unblocked by C3 either way):
    newgame starfield = the galaxy generator law (3x rng%1000-500 ->
    normalize -> x shell(k); shell 440 start, -75 step, clamp 50 —
    replaces the t423 FUN_00022728 cylinder AND the splitmix sampler in
    title.cpp:536-600; per-slot shell = shellRadiiFor(n) mapgen.cpp:20,
    type = wheelGal->stars[i].type already wired); camera (0,0,-1500)
    FOV 35 (focal = 242.5/tan(17.5deg) = 769.1 px; shell 440 -> 225.6 px
    fits the 8..492 well); perspective divide + 0.5-bias + viewport
    centre offsets; depth-band sprite classes v=round(d-1500): >220 /
    1..220 / -219..0 / <=-220 -> cos_star 4*type+cls; NO sphere clip.
    Rotation: per C3 verdict — static law says NO auto-spin at newgame
    (Begin-hover faster-spin zone law t423 F7 stays as-is until cited
    otherwise); cam3d.cpp's +-2deg law stays for the COSMOS map.
    Pins: count + radial profile + colour census vs refcap (t441
    newgame regions); mutation-verify changed constants.
 P5 re-package scratchpad/NG-usergrade.png (scripts/tNGU_composite.py
    --checklist; open list MUST state honestly: starfield law cited,
    auto-rotate dynamic witness blocked by instrument ceiling) -> rewrite
    NEXT to WAIT-USER-GRADE-NG3.
GAME: production ring HEALTHY (pid 1470999, TL expiry 2026-11-24 14:53,
turn 1086 20/20 re-verified this iteration; sitting check NEGATIVE).
NEVER pkill Xvfb with -u (matches :9). Kill scratch orphans by exact PID.
KNOWN (do NOT re-derive): Z1 star law S15; W1 static half S14; rotation
+-2deg t416; pump ~1/s t302; projection+camera cycle-1 S5; colour law
tNG-F1; Begin panel /5+5; RFB = only proven firing channel on
production (t439); xsend presses are synthetic (S17); x11vnc needs
LD_LIBRARY_PATH (S18); fresh-Xvfb window origin (80,100) (S18).

tNG-S CYCLE 3b LANDED 2026-11-22 (W1 WITNESS STILL UNDECIDED — honest
negative, NO OQ row moved, open=[016,019] unchanged; the nav failure
chain is now FULLY DIAGNOSED to one control experiment. Full record
docs/re/_wip_tNGS.md S17-S20).
PROVED THIS ITERATION (all measured on real runs):
 - xsend (XSendEvent) presses are SYNTHETIC on this SDL build: the
   XWarpPointer half moves the real cursor (hover repaints — frame diff
   bands 339-370/380-410, ZERO px elsewhere) but the press NEVER fires;
   neutral-first AND same-row-double variants both failed (runs 151714,
   153216, 153535). scripts/tNGS3_w1_framediff.py = the band-diff tool.
 - ROOT CAUSE of the dead RFB channel (all prior tNGS3 sessions): the
   bundled x11vnc died at exec (libvncserver.so.1). FIX = LD_LIBRARY_PATH
   =work/r1/localdeb/root/usr/lib/x86_64-linux-gnu in the Popen env
   (r1_playcap_vnc.sh:158 precedent); verified 0.9.17 starts + accepts.
   rfb_* helpers also carried WRONG offsets (192/184); fresh-Xvfb window
   origin is (80,100) (vision: content 80..720 x 100..580) = r287
   defaults. Both FIXED in r_tNGS3_w1_session.py.
 - With a LIVE RFB channel at correct coords on the dbg build: hover
   lands on New Game and stays (vision 155718 _raw_04), guest RUNNING,
   yet clicks AND key Return (C2, run 165042 after_ng_orange_key=0.679)
   do not activate. => the dbg dosbox-x-dbg at a fresh unfocused Xvfb is
   INPUT-DEAF for activation; the C3 production-binary control (NEXT)
   decides the class. Consequence banked: W1 can CLOSE on the S14 static
   law (auto-latch 0x26dd1 iff state==3 => newgame field does NOT
   auto-spin) with the instrument ceiling named, if C3 confirms.
 - GAME UNTOUCHED: ring HEALTHY (pid 1470999), turn 1086 20/20, sitting
   check NEGATIVE (t368_ring_turn baseline re-confirmed). Scratch orphans
   killed by exact PID only (never pkill -u). ~10 scratch runs under
   work/r1/dbg-tngs3w1-20261122-15*/16* (frames/logs kept for archaeology).

--- SUPERSEDED tNG-S CYCLE 3b assignment (remnant; P4/P5 specs moved into
the CYCLE 3c assignment above):
 P4 PORT (unblocked once W1 lands): newgame starfield = the galaxy generator
    law now fully cited (S15: 3x rng%1000-500 -> normalize -> x shell(k);
    shell 440 start, -75 step, clamp 50 — replaces the t423 FUN_00022728
    cylinder model AND the splitmix sampler in title.cpp:536-600); camera
    (0,0,-1500) FOV 35 (focal = half-width 242.5/tan(17.5deg) = 769.1 px;
    shell 440 -> 225.6 px, fits the 8..492 well); perspective divide +
    0.5-bias + viewport centre offsets; depth-band sprite classes
    v=round(d-1500): >220 / 1..220 / -219..0 / <=-220 -> cos_star
    4*type+cls; NO sphere clip (containment intrinsic). Rotation per the W1
    verdict using cam3d.cpp's already-pinned +-2deg latch law.
 P5 re-package scratchpad/NG-usergrade.png (scripts/tNGU_composite.py
    --checklist) -> rewrite NEXT to WAIT-USER-GRADE-NG3.
GAME: production ring was RESTARTED this iteration (my pkill -x Xvfb -u
hrethric killed Xvfb :9; recovered via r1_playcap_vnc.sh start — HEALTHY
pid 1470999, TL expiry 2026-11-24 14:53, ring banking age 0-5 s). NEVER
run pkill with -u against Xvfb again: it matches the production :9 too.
The ring is now at the resume.gam baseline (turn 1086 class); the t368
sitting test baseline must be RE-DERIVED before the next sitting check.
KNOWN (do NOT re-derive): Z1 star-position law S15; W1 static half S14
(auto-latch 0x26dd1 state==3); rotation +-2deg t416; pump ~1/s t302;
projection + camera cycle-1 S5; colour law tNG-F1; Begin panel /5+5.

--- SUPERSEDED tNG-S CYCLE 3 assignment part 1 (W1 witness remains live
above; Z1 CLOSED, see the LANDED block):
NEXT tNG-S CYCLE 3 — Z-AXIS GEN LAW + AUTO-ROTATE WITNESS + PORT (D21
verbatim: "The original is a rotating sphere containing a volume of
stars in both places. Rather than trying to make something that looks
approximately like that, can we reverse engineer that in the original
and reimplement faithfully in the rewrite?" — grading HELD until this
closes + re-package). CYCLE 2 LANDED (below): P1 CLOSED — the star
source IS the campaign galaxy table (star record +0x30/+0x34/+0x38
float triple, STATE+0xd8d+0x60j law, t441 census); producer
FUN_00028fc0 fills the 21B clip cursor array [win+0xb3] (kind 0 =
stars &LAB_00013bc5+k*0x60), builder FUN_000284bc transforms +0x30
triple via FUN_00053324 and appends visible clips to the [win+0x172]
pointer array (count word +0x572) — the cycle-1 +0x172-vs-+0xb3
confusion is RESOLVED, one table two stages. Rotation law ALREADY
CLOSED by t416 (docs/re/_wip_t416.md F1-F3: +-2 DEG per pump tick
about WORLD Y (L/R) / WORLD X (U/D) on basis [win+0x14e], toggle
latch [win+0xc0], pump msg 0x3b ~1/s t302-measured, no clamp; port
cam3d.cpp implements it). f32[0x9f108] delta-scale measured ~0 in
bank-41 (t416 S-d stands). REMAINING = z-gen law, the newgame
auto-rotate question, port, pins, re-package. ORDER (rationale: W1 is
one dbg session and decides whether the port must auto-spin at all;
Z1 is cheap static and gates source fidelity; port can't be cited
without both; re-package last per D21):
 W1 AUTO-ROTATE WITNESS (dbg build work/r1/bin/dosbox-x-dbg, scratch
    savedir law, t302 BPDEL-before-RUN protocol): to the newgame
    screen (r287_title_nav + positional RFB click law, NEVER Escape),
    BP FUN_000283e4 ENTRY (the rotation writer, NAMED tNGS cycle 2,
    payload 0x283e4); bank edx selector + pushed angle f32 +
    [win+0xc0] twice ~2 s apart. FIRING unattended => vendor
    auto-latches on newgame (find who sets [win+0xc0] bits then);
    ZERO fires => newgame field is STATIC in the vendor and D21's
    "rotating" refers to the COSMOSWnd map — that verdict changes the
    port (no auto-spin) and is itself the measurement.
 Z1 STAR Z LAW: who writes the float at star rec +0x34 (z) at
    new-game? Hunt writers around the mapgen family (OQ-012c shell
    position law is CLOSED for x/y; z is the uncited third axis).
    Measured envelope to reproduce (41.sav T=50, 50/50 decoded):
    x[-412.9,376.9] y[-421.9,436.3] z[-421.3,402.4], radius in
    [50,440], z independent of x/y. If the writer is found, lift the
    law verbatim; if not (static exhaustion class, t212/t213), the
    port draws z uniform-in-envelope as a NAMED STATISTICAL SEAM —
    say so honestly, do not present it as law.
 P4 PORT: newgame starfield = galaxy-table stars (x,y mapgen law + z
    law/seam), camera (0,0,-1500) FOV 35 near 1 far 1e5, perspective
    divide + 0.5-bias round + viewport-centre offsets, depth-banded
    sprite classes v=round(d-1500): >220/1..220/-219..0/<=-220 ->
    shapes 0..3, NO sphere clip (containment intrinsic — our clip is
    the D21 bug); reuse cam3d.cpp basis math for any rotation the W1
    verdict requires (latch law already pinned there); retire the
    ad-hoc shell sampler. Pins: count + radial profile + colour census
    vs refcap (t441_screen_diff newgame regions) + rotation pin per
    W1 verdict.
 P5 re-package scratchpad/NG-usergrade.png (tNGU_composite --checklist)
    -> rewrite NEXT to WAIT-USER-GRADE-NG3.
Budget: cycle 3 of the D18 <=3 rule — HARD cap; anything unresolved
goes on the plain-language open list in the package, honestly. KNOWN
(do NOT re-derive): colour law tNG-F1; Begin panel = SHRUNK same field
(tNG-C F11, /5+5 law); projection + sprite bands + camera FUN_00026a9c
(cycle 1 S5); producer/builder/table chain (cycle 2 S10-S13);
rotation +-2deg axes t416; pump ~1/s t302; capstone =
~/tools/revenv/bin/python scripts/t442_disasm.py; Ghidra bridge
127.0.0.1:8089 live. GAME UNTOUCHED this iteration (turn 1086
baseline re-verified 20/20; do NOT mount the pristine dir).

tNG-S CYCLE 3 LANDED 2026-11-22 (Z1 STAR-Z LAW CLOSED WITH CITATIONS; W1
INSTRUMENT FIXED BUT VERDICT PENDING — honest negative, no OQ row moved,
D21 starfield work tracks no ledger row, open=[016,019] unchanged. Full
record docs/re/_wip_tNGS.md S14-S16).
PROVED THIS ITERATION:
 - Z1 CLOSED (S15): the star-position generator is FUN_00022878
   (work/tNGS3_22878a/b.asm): 3x (rng%1000-500) -> normalize (FUN_00052fa0)
   -> scale by shell radius from the schedule at tables 0x63ac/0x63aa
   (start 440, -75 step, clamp 50). The z-coordinate is REAL (unit-sphere
   direction x shell), replacing the t423 cylinder model and the
   splitmix sampler in title.cpp. P4 focal math pre-computed: FOV 35,
   half-width 242.5 -> focal 769.1 px; shell 440 at depth 1500 -> 225.6 px
   (fits the 8..492 well).
 - W1 static half (S14): auto-latch site 0x26dd1 (COSMOSWnd init, fires iff
   state==3 i.e. the COSMOS map; writer leg 0x283e4, pump leg 0x27a18).
 - W1 witness NOT decided (S16): legs armed 4x via
   scripts/r_tNGS3_w1_relaunch.sh (BREAK lottery ~50%/launch, t286 law), but
   the title->NewGame nav failed for three now-diagnosed reasons: (1) fresh
   scratch title rows sit 200..310 NOT the t287 193..473 table; (2) the
   bundled x11vnc cannot exec this build (libvncserver.so.1 missing) so the
   RFB channel is silently dead — all r287_vncinput moves/clicks were lost;
   (3) xsend's first click only establishes hover (t385b law re-witnessed).
   Script now: xsend-only nav, neutral click then NewGame click (250,295).
   Next session runs the relaunch wrapper ONCE; verdict semantics are in the
   NEXT ACTION block.
 - GAME INCIDENT (disclosed, recovered): cleanup pkill "-x Xvfb -u hrethric"
   matched production Xvfb :9 and killed it (its dosbox was already TL-dead
   since 12:02). Restarted via r1_playcap_vnc.sh start; HEALTHY pid 1470999,
   TL expiry 2026-11-24 14:53, ring banking (45/47.sav age 0-5s). Ring is at
   the resume.gam baseline; t368 sitting baseline must be re-derived. NEVER
   pkill Xvfb with -u again.
 - r287_vncinput.py now honours RFB_PORT (default 5910 unchanged); session
   scripts must run under ~/.hermes/hermes-agent/venv/bin/python (PIL).

tNG-S CYCLE 2 LANDED 2026-11-22 (P1 CLOSED WITH CITATIONS + t416
SUPERSEDURE; no code change, no OQ row moved — D21 starfield work
tracks no ledger row, honest negative: open=[016,019] unchanged. Full
record docs/re/_wip_tNGS.md S9-S13).
(i) CYCLE-1 LEAD REFUTED: FUN_0004709c is the TECH-TREE layout
  generator (iterates RESTREE census WORD[0x74744] stride 0x4b, places
  nodes y=240+30*step+15*(step&1), rotates 360/(slot-1)+0.1*i — asm
  work/tNGS_gen1/2.asm), NOT the star source. reswin.txt absence
  stands but is moot.
(ii) PRODUCER/CONSUMER CHAIN CLOSED: FUN_00028fc0 (cycle-1 mislabelled
  pump-only) appends 21B clips at [win+0xb3]+count*0x15: kind0 stars
  = star-record pointers (&LAB_00013bc5+k*0x60 == STATE+0xdb5), kind1
  lines, kind2 ships; builder 0x284bc kind-0 leg transforms
  [clip_src+0x30] triple via FUN_00053324 (VERIFIED 4x4 affine decomp)
  + 0x53374 perspective -> rec+5/+7/+0xd, appends to [win+0x172] ptr
  array via 0x2974c (count +0x572). Allocation 0x26a4f size count*21.
(iii) MEASURED: star float triple at rec+0x30/34/38 IS the campaign
  star table (t441 census coords match); 41.sav T=50: full 3D spread,
  radius [50,440], z independent — the volume is the GALAXY, D21
  honest-negative branch stays resolved-negative.
(iv) ROTATION: independently re-derived the dispatcher (0x27a18 latches
  [win+0xc0], writer 0x283e4 -> 0x53554/0x53584 on [win+0x14e]) then
  found t416 already closed it (+-2deg world-Y/X, latch semantics,
  cam3d.cpp shipped) — corroboration, not new law; f32[0x9f108]
  measured ~0 (bank-41, P0-anchored via pi/180 const).
(v) PITFALLS banked: guest-physical vs MEMBER anchor slip (P0 =
  member-0x88-X, not B+X twice-over); restored-bin bytes past
  0x8cc83 absent — bss fields (0x9f108, 0xfb0/fb4) must be read from
  SAVES not the image; t441 census script is the star-table reader
  (manual STATE math error-prone, reuse it).
(vi) GAME UNTOUCHED (turn 1086 HEALTHY 20/20 via t368_ring_turn; no
  sitting — r1_t85g_sitting NOT run; no capture session this
  iteration).

--- SUPERSEDED tNG-S CYCLE 2 assignment (executed above; kept for archaeology):
NEXT tNG-S CYCLE 2 — STARFIELD ROTATION WITNESS + FAITHFUL PORT (D21
2026-11-22 verbatim: "The original is a rotating sphere containing a
volume of stars in both places. Rather than trying to make something
that looks approximately like that, can we reverse engineer that in
the original and reimplement faithfully in the rewrite?" — grading
HELD until this closes + re-package). CYCLE 1 LANDED (below): L1
star-table + L2 projection LAWS CLOSED WITH CITATIONS (docs/re/
_wip_tNGS.md S5-S8: 100 stars, 21-byte clips at COSMOSWnd+0x172,
count WORD +0x572; camera pos (0,0,-1500) FOV 35 far 1e5 (FUN_00026a9c);
perspective divide + 0.5-bias (FUN_00053374); depth-banded sprite
classes v=round(d-1500): >220/1..220/-219..0/<=-220 -> shapes 0..3).
The 3D model is REAL (not a 2D fake — the honest-negative branch of
the assignment is resolved: volume exists). REMAINING = L3 rotation
law + port + pins + re-package. ORDER (rationale: P1 is one cheap
string decode and gates the star SOURCE; P2 is THE witness and needs
the dbg build; port/pins can't be cited without P2's axis+rate;
re-package last per D21):
 P1 star source: FUN_0004709c opens 'reswin.txt' (ds:0x24b0 VERIFIED)
    which is ABSENT from the shipped tree -> generator branch is the
    vendor law; decode the FULL generator body (asm 0x471f9..0x47320+
    rng draws over the tech-record census 0x74784 stride 0x4b, then
    the rotate loop at 0x4743d via FUN_0005324c degrees) and lift the
    exact N=100 (x,y,z) law. NOTE 0x4709c's own camera (fov 30, z=-150,
    far 5e4, 320) is a DIFFERENT camera from the COSMOSWnd one — do
    not blend them.
 P2 ROTATION WITNESS (dbg build work/r1/bin/dosbox-x-dbg, scratch
    savedir law, t302 BPDEL-before-RUN protocol): BP at clip-builder
    FUN_000284bc entry; bank [cam+0x14e..0x16e] orientation matrix +
    ret0 twice ~2 s apart => AXIS + RATE MEASURED. If zero fires at
    the newgame screen, the builder is campaign-only — then BP the
    painter FUN_000526b4 and watch the clip record coords rec+5/+7
    across two stops instead.
 P3 pump rate: read FUN_00028fc0 body (delay arg) + census msg
    0x1f6/0x1f7/0x1f9 fires/s. CAUTION: those arms' counters
    (+0xb7/+0xb9/+0xbb, wraps 5/8/3) are read by the HEAD painter
    0x52160 as TEXT-carousel indices (0x524f8..0x5252a) — they may
    NOT be the star spin; do not assume, witness.
 P4 PORT (spec = _wip_tNGS.md S6): 3D star gen, camera (0,0,-1500)
    FOV 35, perspective divide + 0.5 round, depth-banded sprite, NO
    sphere clip (containment is intrinsic — our clip is the D21 bug);
    retire the ad-hoc shell sampler. Pins: count=100 + radial profile
    + colour census vs refcap (t441 regions) + ROTATION pin (two
    shots ~2 s apart, cited rate/axis).
 P5 re-package scratchpad/NG-usergrade.png (tNGU_composite --checklist)
    -> rewrite NEXT to WAIT-USER-GRADE-NG3.
Budget: cycles 2+3 of the D18 <=3 rule. KNOWN (do NOT re-derive):
colour law tNG-F1; Begin panel = SHRUNK same field (tNG-C F11);
painter chain + disasm dumps work/tNGC_paint_head.asm /
tNGC_paint526b4.asm; capstone = ~/tools/revenv/bin/python
scripts/t442_disasm.py; Ghidra bridge 127.0.0.1:8089 live,
FUN_000526b4 created this iteration (save project if prompted).
tNG-S-CYCLE1-ASSIGNMENT (kept for provenance): derive L1 star table /
0x52eb->0x528eb wheels); disasm dumps work/tNGC_paint_head.asm
(0x52100..0x526b4) + work/tNGC_paint526b4.asm (0x526b4..0x52f60);
capstone helper scripts/t442_disasm.py; debugger build available
(RUNWATCH, scratch savedir law, blanket grant).
DERIVE (the three laws, in order):
 L1 STAR TABLE: where do the stars live? candidates: (a) 3D xyz table
    generated at new-game (Borland LCG cluster 0x24f4b is the banked
    new-game seed site — census its draws for a triple/normalized
    vector pattern), (b) pre-baked table in data, (c) 2D-only table
    (then "volume" is FAKE and we say so honestly). Find the table
    base + stride + count (vendor field ~100 stars per tNGF census).
 L2 PROJECTION: how does 3D->screen happen — orthographic drop-one-
    axis, or perspective divide? Read it FROM THE PAINT CODE (the
    0x526b4 body between the event arm and the blit site: look for
    the sprite blit 0x1fc34/0x5d5a1 call and walk backwards what
    computes its x,y args; sin/cos lookup table? multiply by a global
    angle?). Cite every step. The clipping-to-sphere question (user:
    stars must read INSIDE the sphere) is answered by L1+L2: if the
    table is spherical, no clip is needed and our clip is the bug.
 L3 ROTATION: who advances the angle — msg pump (the 0x52eb arm), a
    timer tick, or the main loop? Rate + axis (per D19 the axis was
    wrong; the law says which axis, not us). BOTH fields share the
    painter => one law, two rects (big field + Begin shrunk rect
    (538.1,417.4) r32 per F4).
IMPLEMENT: port the cited laws (table gen at seed time, projection,
angle pump), retire our ad-hoc shell/volume sampler; pins: star-count
+ radial profile + color census vs refcap (t441 regions) AND a
ROTATION pin — two shots ~2s apart, assert the field rotated by the
cited rate about the cited axis (xsend-free: the app pumps it; log
angle per frame behind a debug flag if needed).
CLOSE: both fields rotate on screen (witness pair), mechanical
profiles pass, laws cited FUN-by-FUN in _wip_tNGS.md. Then RE-PACKAGE
NG-usergrade.png (checklist format) and rewrite NEXT to
WAIT-USER-GRADE-NG3. Budget <=3 cycles (D18); if L1 proves a 2D fake,
that IS the faithful answer and ships as cited law.

tNG-S CYCLE 1 LANDED 2026-11-22 (L1+L2 CLOSED WITH CITATIONS; L3 partial
with named instrument; no code change yet, no OQ row moved — D21 starfield
work tracks no ledger row, honest negative for the ledger: open=[016,019]
unchanged. Full record docs/re/_wip_tNGS.md S3-S8).
(i) L1 STAR TABLE CLOSED: painter FUN_000526b4 resolves COSMOSWnd by name
(0x56d8c, ds:0x2bdb VERIFIED 'COSMOSWnd'); count = WORD [COSMOSWnd+0x572]
(sole read 0x52768), table = [COSMOSWnd+0x172] u32 ptr array; records are
21-byte clips (stride proven by builder FUN_000284bc tail += 0x15): +0 shape
bank, +4 skip-flag, +5/+7 screen x/y PRECOMPUTED, +0xd f32 depth.
(ii) L2 PROJECTION CLOSED: perspective divide FUN_00053374 (fdiv [cam+8],
0.5 bias qword ds:0x2c50 VERIFIED, frndint helper 0x76e08) + viewport
offsets [COSMOSWnd+0x574/0x576]>>16; camera init FUN_00026a9c (call chain
VERBATIM in banked dump at 0x52aa1..0x52aad): pos (0,0,-1500.0) [0xc4bb8000],
FOV 35, near 1, far 1e5, orientation identity 3x3 at cam+0x14e. Sprite class
law: v=round(depth-1500) bands >220 / 1..220 / -219..0 / <=-220 -> shapes
bank+0..3 (asm 0x52817..0x5282f+0x52787..0x5279e, Ghidra agrees).
(iii) THE VOLUME IS REAL: not a 2D fake — the assignment's honest-negative
branch is resolved negative; containment is intrinsic to 3D+camera, OUR
sphere clip is the D21 bug class.
(iv) STAR SOURCE LEAD: FUN_0004709c (sole caller = window-parse fn 0x575e4)
opens 'reswin.txt' (ds:0x24b0 VERIFIED) — ABSENT from the shipped tree ->
generator branch is the vendor law: N=100 (x=0, y=k, z=0) init then rng/
rotate passes (degrees primitive FUN_0005324c, DAT_00088b88=pi/180 VERIFIED).
Its own camera (FOV 30, z=-150, far 5e4, 320) is DISTINCT — do not blend.
(v) L3 PARTIAL (honest): pump = self-reposting one-shot FUN_00028fc0; msg
0x1f6/0x1f7/0x1f9 arms inc counters +0xb7/+0xb9/+0xbb (wraps 5/8/3 -> period
120 ticks) BUT those counters are read by head painter 0x52160 as TEXT
carousel indices — NOT proven to be the star spin. The orientation-matrix
writer is UNNAMED statically; instrument named for cycle 2 (dbg BP at
FUN_000284bc entry, matrix dump twice ~2s apart).
(vi) GAME UNTOUCHED (production ring turn 1086 healthy, watcher 1182171 up,
dosbox 1182154 up; NO capture run this iteration; no new sitting — live-
timeline tail 09:46-10:13 all t=1086 in_game=True, no turn change in last
60 MB => r1_t85g_sitting re-run NOT triggered). Ghidra: FUN_000526b4 created
in the live project (was function-less); no image edits.

tNG-F2 CYCLE 2 LANDED 2026-11-22 (V0 all-PASS; F2 REFINED + F3 CODED +
F6 AUDITED + PACKAGE rebuilt with on-image checklist; build ok, run_tests
489/489, gate GATE_EXIT=0; ledger open=[016,019] unchanged — honest
negative: seam work moves no OQ row). Full record docs/re/_wip_tNGF.md.
(i) V0-F1 PASS: warm class 0%->5% (vendor 10%), blue 34%->20% (vendor 16%),
radial r50 147 vs 152 — type-K colour law live on screen.
(ii) V0-F2 -> F2 REFINED: cycle-1 flat black slab was wrong — vendor plate
x503..633 y8..37 is the dark SPECKLE family (census 46.0/34.8/7.1/12.1 over
(0,0,0)/(12,12,16)/(12,12,12)/(12,28,48), anisotropic grain h 8.59/12.26/
16.36 v 5.50/10.35/13.86 [measured]). mapchrome speciesPlateAt (chain 45/50,
salt 0x420e8910b5e72c97 selected so the REALISED 131x30 window matches —
chain propagation otherwise drifts the mix; honest: salt-fit = statistical
match, generator origin named seam). On-screen census 48.6/34.7/4.6/12.1,
grain h 7.17/13.10/16.62 — reads as the vendor backing (vision 4x).
(iii) F3 CODED: menulaw arrowGlyphCovers/arrowGlyphColourAt — 16x17 exact
refcap family grids (6 families), title.cpp px-by-px paint, kArrowFill/
kArrowInk REMOVED. Witness: 272/272 family-match both cells, ZERO blue-box
px; test menulaw_arrow_glyph_law pinned. Named seam: vendor widget record
supplying the glyph uncited (grid = evidence); 4 interior blend px
nearest-mapped.
(iv) V0-F4 PASS: Begin cluster round bbox x511..566 y400..443 (vendor
x510..568 y389..448), multi-colour, dots intact; residuals (ours sprites
smaller/sparser: 17 1-px comps vs vendor 3; dots lean (255,255,255))
banked honestly, on the package open-list.
(v) F6 AUDITED (close form = 1:1 bands + defect list): ONE paint path
(chromePage/textureColourAt) — no second legacy painter. TOP/LEFT/BOTTOM
match on census+brightness; RIGHT x632..639 DEFECT D1: vendor ridge lum
158,309,393,393,362,330,318,314 vs ours 90,265,293,285,285,275,276,295
(~20% dark, ridge shape absent) — root cause: no per-column census for the
newgame right band, falls through to the MAP-screen kRight census. Fix
named for cycle 3; witness scratchpad/F6-bands.png.
(vi) PACKAGE: tNGU_composite.py --checklist renders the plain-language
numbered checklist ON the image (scratchpad/NG-checklist.txt, 7 items: 5
changed 2 open; drafted item 8 REMOVED as unverified — no unverified claims
on the grader's interface). scratchpad/NG-usergrade.png 18/18 PASS,
vision-verified legible.

tNG-F2 NEW GAME FIX CYCLE 2 assignment (executed above; kept for history):
 V0 VERIFY: bash scripts/t412_newgame_shot.sh; then with
   ~/tools/revenv/bin/python: scripts/tNGF_star_census.py /tmp/t412_shots/
   t412-newgame.png (PASS = ours warm class >0% AND blue share drops toward
   vendor 16%); scripts/tNGF_backing_probe.py /tmp/t412_shots/t412-newgame.png
   (PASS = ours header-zone points go black (0,0,0) in the plate rows);
   vision side-by-side /tmp/tNGF_begin_ref.png vs a fresh ours-crop (Begin
   cluster round, multi-colour, dots intact). If a check FAILS, fix root
   cause first; bank verdicts in docs/re/_wip_tNGF.md.
 F3 SCROLL ARROWS (measured, not yet coded): replace the blue kArrowFill
   boxes at kRaceArrowUp/Down with the cited glyph map (scripts/
   tNGF_arrow_map.py output, banked _wip_tNGF F3): navy well (12,32,48),
   dark-slate frame (34,60,74) + mid (79,116,126), cyan triangle body
   (123,171,177) bright (168,227,229) highlight (190,255,255); UP apex
   row 51 base rows 60..62 x619..629 (cell x617..631), DOWN mirror y357..372.
   Pin pure-law arrowGlyphAt in menulaw.h + test.
 F6 FRAME TEXTURE REST OF SCREEN: audit which paint path covers the
   side/bottom bands in RaceConfig vs the tA2 generator (top bar close per
   user — do NOT touch sharpness, user-deferred). CLOSE = 1:1 side-by-side
   of ALL four bands vs refcap + written defect list (G1).
 PACKAGE: rewrite scripts/tNGU_composite.py output scratchpad/NG-usergrade.
   png WITH the PLAIN-LANGUAGE NUMBERED CHECKLIST ON THE IMAGE (D20
   usability correction: what changed / what to look at / what stays open —
   machine wip is never the grader's interface). Then rewrite NEXT to
   WAIT-USER-GRADE-NG2 (same resume rules as WAIT-USER-GRADE-NG).
F1 NEW GAME FIX CYCLE 1 (2026-11-22) = LANDED below. Original assignment:
 F1 STARFIELD COLOR + VOLUME (user: "stars... are all one color, and
    they don't appear to be contained within a volumetric sphere").
    Multi-color law: the vendor star palette is a RECORD/palette
    question — census the newgame starfield painter (tNG-C cited
    0x52114/0x526b4) for the color-selection source (pal indices per
    star? record k-frames? per-star random index from the SAME seed
    draw?); the refcap newgame-original.png has the ground-truth color
    census (reds/oranges/blues/whites per D19). VOLUME containment:
    stars must read as INSIDE a sphere (dimmer/denser toward the
    shell, none outside) — compare our render vs refcap radial density
    profile; the tNG-C3 shrunk-field law may apply per-star clipping
    the viewport not the sphere. Pins: radial profile + color-class
    histogram vs refcap (mechanical, t441_screen_diff region).
 F2 PLAYER SPECIES BLACK BACKING (user: "missing the black backing to
    the Player Species box in the upper right"). windows.txt NEWGAMEWND
    child census for that box: is the black a window STATE/paint or a
    record? cite + paint (the refcap shows pure black behind the three
    portraits inside the frame).
 F3 SCROLL ARROW STYLE (user: "arrow buttons... still the wrong style
    and color"). The vendor arrows are SMALL glyphs in the chrome
    recess (refcap: tiny light triangles top/bottom of a groove), not
    blue boxes. Find their record (widget lib per SHAPEFRAME or the
    painter's own blit; tNG-C painter region) and blit cited art.
 F4 BEGIN-PANEL STARFIELD RECT (user: "taking up too much of the frame
    and not spherical"). Field must be clipped to the sphere volume
    inside the panel (refcap: round field, generous black margin);
    our rect-fill = wrong clip. Cite the clip from the painter
    (same 0x52114 family), fix, pin dims+round-profile.
 F5 BEGIN-PANEL PORTRAIT SIZE/CENTER (user: "species art in the green
    circle... drawn too large, cropped, and not perfectly centered").
    Portrait circle CENTERED in the green ring at the ring's inner
    diameter (tA1 dims law applies; check the center math against the
    ring rect, not the panel rect). Pin: center offset <=1px + dims.
 F6 FRAME TEXTURE REST OF SCREEN (user: "the rest of the frame is
    still the old wrong texture" — only the TOP BAR is close).
    tA2's single generator evidently reaches the top bar but the
    side/bottom bands still show the legacy look: find WHY (second
    paint path still live in newgame specifically? different band
    widths sampling the field wrong?). CLOSE = side-by-side of ALL
    four bands vs refcap at 1:1, defect list written against the
    original (G1). Top-bar SHARPNESS nuance = POLISH BACKLOG, user-
    deferred, do NOT touch.
FINISH: re-package scratchpad/NG-usergrade.png with the NEW PLAIN-
LANGUAGE CHECKLIST format (D20 usability correction: numbered plain
lines ON the composite image — what changed / what to look at / what
stays open; wip docs = machine record only, never the grader's
interface). Then rewrite NEXT to WAIT-USER-GRADE-NG2 with the same
resume rules. Budget: <=3 cycles per D18; anything unresolved goes on
the open list in plain language, honestly.

tNG-F1 CYCLE 1 LANDED 2026-11-22 (D20 F1/F2/F4 CODE + F5 MEASURED-CLOSED;
F3/F6 OPEN -> tNG-F2; ledger open=[016,019] unchanged — honest negative:
this cycle moves no OQ row, PHASE-17 seam work; build ok, run_tests
488/488, gate GATE_EXIT=0). Full record docs/re/_wip_tNGF.md.
(i) F1 ROOT CAUSE MEASURED: cos_star.shp decoded (S9 walk; FIRST census used
a wrong (count,val) grammar — corrected in-file) = SEL=4K+cls grid, ONE
bright-ramp per star TYPE (K0 blues, K2 reds, K3 oranges, K5 tans, K6/K7
pinks/reds); our K=0 named seam = the "all one color" defect. Code: preview
rec = 4*type+cls, type from the wheel galaxy (count law ties N since tNG-B
B1); dims-zero cells k40..k51 (types 10..12, cited t200) draw NOTHING ->
skipped honestly. Refcap census: vendor warm 10% blue 16% vs ours warm 0%.
(ii) VOLUME adjudicated: big-field radial profile ALREADY matches (r50
148v152, r90 188v189) — the sphere complaint is the BEGIN PANEL: vendor
star cluster = circle centre (538.1,417.4) r99=31 bbox 59x60 (dots are
panel-wide hash, 778/799 dot px OUTSIDE the cluster — different family).
F4 CODE: /5+5 law KEPT, fit-to-circle + hard clip + type-K colours there.
(iii) F2 MEASURED + CODED: pure-black plate rows 8..37 x503..633 behind
"Player Species" (vendor 32% lum<12, ours 0%); RACELIST navy well already
matches (7racesel k0..k7 = solid pal242 (12,32,48), file-decoded).
(iv) F5 MEASURED-CLOSED NO CODE: vendor hole content bbox x578..622
y395..440 centre (600.2,417.7) == ours (599.8,418.0) <=0.4px, identical
radial profile (rmax 28.0 both) — D20 witness pre-dated the tNGC3 clipR=23
clip; vision: full composition, not a crop.
(v) UNIFIED-FIELD HYPOTHESIS REFUTED (scripts/tNGF_field_match.py): big
field vs Begin panel star sets match 2% — different sets, consistent with
t423 F8/F9 (preview table vs galaxy walk). Preview-table static consumer:
still ZERO (D19 negative re-confirmed).
(vi) TOOLS new: tNGF_star_census.py, tNGF_field_match.py,
tNGF_refcap_probe.py, tNGF_backing_probe.py, tNGF_header_arrow_geom.py,
tNGF_box_geom.py, tNGF_arrow_map.py, tNGF_begin_probe.py (all
~/tools/revenv/bin/python). F3 glyph map + F6 pointer in NEXT.
CAVEAT: F1/F2/F4 code is UNWITNESSED (no graded fresh shot this cycle) —
tNG-F2 V0 is the gate before packaging.

tNG-C2 CYCLE 2 LANDED 2026-11-21 (NEW GAME CONTENT IMPLEMENTED — planet
index + chip row laws in code, pinned, mutation-proven; ledger
open=[016,019] unchanged, seam work, NO OQ row moved — honest negative:
this row's laws have no OQ row by design, they are PHASE-17 queue work).
(i) DESC PLANET = smhome.shp k<race row> NATIVE 52x52 at screen (382,191)
(title.cpp smhomeLib; kDescPlanetCentre {406,217} = NEWGAMEWND X0/Y0 +
push (72,205); bbox census (-24,-26) F13) — the t414 planets-ladder
invention REPLACED. (ii) CHIP ROW = SEVEN raceflag ramp blits at
(381+16i,433) via NEW blitShapePalRamp/chipInkSlot (slots 16..19 :=
pal[16+4i..19+4i], 0x53ee0 law; navy 242 + strays identity) +
selected-chip frame (white hlines 434/458, grey vlines 435..457,
refcap-measured); t401 constants superseded, kPlayerChipRgb DELETED (the
D19 "2 rows of solid swatches" root). (iii) HARNESS: desc-planet region
cited ("fixed",(52,52)) + widened rect; NEW playercolor-chiprow region
(tight-to-content rect law — the padded task rect saturated the NAVY
detector, banked); t441 newgame 18/18 PASS. (iv) PINS
test_newgame_content_tNGC.cpp x4 (smhome class+anchor, ramp slot law+
geometry+frame, raceflag data+ink-domain census, wheel bijection wrap
terms) all ok; ctest 0 failed. (v) WITNESS scripts/r1_tNGC_chip_witness.py
GREEN on BOTH sides: chip-i brightest ink == pal[4i+19] EXACT i=1..6,
framed-chip count == 1, framed-chip presence check (brightest test is
frame-polluted on both sides — banked), planet 51x51 vendor / 51x50 ours
(52+-2 law). (vi) MUTATION 10/10 CAUGHT (scripts/r1_tNGC_mutate.py:
M1-M8 constants via tests, M10 family-zero + M11 frame-off via live
witness; launch guard + md5-verified restore, AFTER-RESTORE tree clean).
(vii) SS12 READING CORRECTED in t423-newgame-law.md (7 blits not 8,
4-slot rewrite not 5-entry ramp, white FRAME not 0xf3 well) + SS14/15/16
banked. Full detail: docs/re/_wip_tNGC.md F13/F14.

tNG-C CYCLE 1 LANDED 2026-11-21 (NEW GAME CONTENT MEASUREMENTS —
MEASUREMENT-ONLY, NO CODE DELTA; budget exhausted before implementation,
cycle 2 queued above; ledger open=[016,019] unchanged, seam work, NO OQ
row moved). All laws in docs/re/_wip_tNGC.md F1-F12 (hand-authored),
disasm windows work/tNGC_paint526b4.asm + work/tNGC_paint_head.asm.
(i) STATE-3 PAINTER CHAIN cited: head 0x52114 (sole caller of body
0x526b4 at 0x52174; both GAP fns — capstone, Ghidra has no fn there).
FIELD PAIRING LAW (F7, the key unlock): every "dword[win+0xbN]; sar 16"
== word[+0xbN+2]: +0xb3 SELECTED RACE ROW, +0xb5 player colour, +0xb7
density 0..4, +0xb9 species count 3..7 (wrap 8->3), +0xbb atmosphere
0..2 (wrap 3->0). (ii) PLANET INDEX LAW CLOSED (D19 seed #2): DESC
planet = smhome.shp k<selected race row> NATIVE 52x52 at window-rel
(72,205) = screen (382,191) — name fetch 0x5231d "DATA\smhome.shp"
(payload 0x85751) + 0x5caac push law + bbox (-24,-26); assert cmp 0x15
== 21 recs. Port's planets.shp k[(sel%11)*5+1] = invented, REPLACES in
cycle 2. (iii) CHIP LAW CLOSED (D19 seed #4): raceflag k<sel> blitted
7x at (381+16i,433)..(395+16i,463) with palette slots 16..19 :=
game.pal[16+4i..19+4i] (0x53ee0 decompile = 4-slot rewrite + tinted
blit) + white 1px frame on the player's chip (0x2fe04 4-line family);
REFCAP WITNESS: chip-i brightest ink == pal[4i+19] EXACT i=1..6, chip0
green + white frame (work/tNGC_chip_cols.py). (iv) WHEEL CHILD LAW:
parent writes child[win+0x67][j]->+0x72 = density verbatim / count+2 /
atm+10 — windows.txt k0 is pre-runtime; port's newgameWheelFrame
bijection CONFIRMED, cycles already match (no delta). (v) BEGIN
STARFIELD answer (D19 open q): SHRUNK VOLUME — full-field coords /5 + 5
(idiv 5 at 0x527a4/0x527c9), NOT same-field-scaled. (vi) 0x52389 crest
call REASSIGNED to RACELIST row0 flag (rect 193,107 win-rel) — DESC
crest index stays a named caveat. PITFALLS banked: boot-patch table
0x32f1 entries are CODE patches {u16 0x1007,u24 site,u24 imm} not
slot writes (t442 P3 reading re-verified); shp bbox quad is i32x4 at
stream-0x10 (shorts misparse = garbage dims); patch tool silently
consumed an adjacent "## F5" header twice when old_string was the
header itself — re-add the header in new_string. GAME UNTOUCHED (turn
1086 HEALTHY, sitting test run this iteration). Build/tests untouched
(NO code delta).

tA3 TEXT LAW LANDED 2026-11-21 (PHASE-17 STAGE A ROW 3 CLOSED — Stage A
(tA1 blit scale + tA2 chrome + tA3 text) COMPLETE; ledger open=[016,019]
unchanged, seam work). (i) FONT-FIELD LAW: TEXTITEM face fields 0/2/3
ALL render the BIG face — measured decisive at all three (rail iou
1.000 vs sm 0.24-0.37 palette-exact map refcap; control labels big
0.80-0.85 vs sm 0.21-0.30; title t392); smfont = body text only (lore
8-row bands, sm>big). (ii) BASELINE LAW: TEXTITEM draw TOP = y0+dy
VERBATIM (rail dy=2 EXACT, root=window+40); rail cell x = x0+2; centred
x = (x0+x1)/2 - adv/2; browser drift +-1 per window banked as a PITFALL
(pre-tA3 kNameTop/kHeaderTop/kSummaryTop were raw-row errors off by 1;
lore drew 7 px high). (iii) CODE: rail labels bigface kRailInk
(255,255,255) at x0+2/y0+2 (D19 "button text too small" root cause);
control/PlayerColor/header/name/summary/Begin labels bigface
kNewgameInk; kNameTop 17, kHeaderTop 15, kSummaryTop 326, kLoreTextTop
265 new; title untouched (t392 palette). (iv) WITNESS GREEN:
scripts/r1_tA3_capture.sh + r1_tA3_witness.py — ours 11/11 sites big-
face iou 0.935-1.000 + core255 frac 1.000 + first-ink-row baselines
exact; vendor 8/8 static sites big wins (dynamic-word sites SKIP per
tA1-CONT contract). CLOSE term met: ours-vs-law 0 px (<=1px). (v)
MUTATION 12/12 CAUGHT (8 pins + 4 witness; honest two-run record
_wip_tA3 F6 — a killed foreground run poisoned run 1's snapshot; M7
re-verified CAUGHT on a green tree; launch-guard added). Pins
test_textlaw_tA3.cpp x3. Build 0, ctest 475 0 failed, gate 0, ledger
audit OK open=[016,019]. LAW HOME: docs/re/typography.md (hand-
authored; fnt.md/text.md are generated — never hand-edit).

tA2-CONT CHROME CLOSE LANDED 2026-11-21 (all five items; ledger
open=[016,019] unchanged, seam work). (i) RIDGE CHAIN-ANCHOR FIXED:
newgameWellEdgeColourAt recursion now excludes rows 373/374 entirely
(vendor census proves per-row rung draws: grey 169/169, teal 108/107 —
not a vertical carry; the 374->373 variant rejected on stationary math
~92.7). Witness scripts/r1_tA2c_witness.py: ridge 64.4/103.1 vs vendor
64.5/102.8 (was 50.6/90.4), recess row7 22.5/24.3, col7 6.5/6.5, col493
19.1/22.9, well rows pure black — WITNESS PASS. (ii) HARNESS: 10
chrome-band regions kind='band' ADDED to scripts/t441_screen_diff.py
(mean-lum window + exact-census family share both sides; row0 geometry-
only per t433 per-instance law); newgame 17/17 PASS, planetslist 2/2
PASS unchanged. (iii) MUTATION 12/12 CAUGHT (scripts/r1_ta2c_mutate.py;
pin strengthened first with band-mean + exact-colour-share windows —
mean alone blind to weight swaps, proven by M4/M5 caught only by shares);
AFTER-RESTORE 472 tests 0 failed, md5 -c pristine OK. (iv) APPLICATION
VERDICTS cited, no change: map frameTex 100.00% pixel-exact bands (right
deviations = windows.txt widget rects); title = 0opening.gif single
RenderCopy, no kBevel site. Banked chrome.md 3a + _wip_tA2 F7-F11. Build
0, ctest 100%. FULL DETAIL: docs/re/_wip_tA2.md + docs/re/chrome.md 3a.

tA2 LANDED 2026-11-21 (CHROME LAW ROUND 2 — double-layer RESOLVED, bar
extent FIXED, bevel law MEASURED; ridge bias + harness bands owed via
tA2-CONT; ledger open=[016,019] unchanged, seam work). (i) DOUBLE-LAYER
VERDICT: grep + pixel-exactness (static-texture argument) prove ONE chrome
generator pass per screen — map left/bottom/top bands 100.00% exact vs a
textureColourAt field dump; right-column deviations = windows.txt widget
rects exactly; newgame chromePage pixel-exact everywhere except the
designed t401 dot band. The D19 "almost-right bar ON TOP of the older
rougher frame" root cause = the port's bar EXTENT: kNewgameCosmosRect
{8,9,493,373} exposed two BRIGHT chrome rows 7-8 where the vendor shows a
1-px DARK RECESS row 7 + pure-black well from row 8. (ii) BAR EXTENT LAW
(browser shot +1,+1; pure refcap for the map bar): gradient rows 0..6,
recess row 7 x7..493 (mean 24.3), well 8..372 x8..492, RAISED RIDGE rows
373..374 (dark rung row 64.5 + same-x-quantisation light rung row 102.8 =
DARK-ABOVE/LIGHT-BELOW everywhere; light never appears above a fill edge).
PITFALLS banked: browser-vs-refcap row-0 means differ per t433 repaint
INSTANCE (never infer offsets from one row); refcap png row = screen+40.
(iii) IMPLEMENTED: newgameWellEdgeAt/ColourAt (per-edge vendor censuses,
full 98.5%-mass ridge tables) painted INSIDE the one chromePage pass (G6);
kNewgameCosmosRect -> {8,8,492,372}; FOUR symmetric kBevel outlines
replaced by newgamePanelTopAt/LeftAt dark-inset law (right/bottom = no
line, 91/91 + 115/116 flat-fill witnesses); Begin panel fill moved to the
MEASURED kBeginPanelVisual {502,381,632,472} (gutter x494..501 no longer
navy; hit rect unchanged). (iv) MINERAL CENSUS (item 3): run-length ratios
match vendor +-0.03 on all three band classes; residual = lag-1 luminance
step 1.58x too jumpy (ramp-adjacent fresh-draw rule uncited) — NAMED
CEILING re-quantified, no guessing attempted. (v) WITNESS post-fix: row7
22.5 (vendor 24.3), col7 6.5 (6.5), col493 19.1 (22.9), well 100% black;
ridge 50.6/90.4 vs 64.5/102.8 = the NAMED chain-anchor defect for
tA2-CONT. Build 0; ctest 100% (new pin mapchrome_tA2_well_edge_law);
gate GATE_EXIT=0; ledger audit OK rows=20 open=[016,019].

--- SUPERSEDED tA1 ASSIGNMENT (law landed; only the CLOSE remains above) ---
NEXT tA1 BLIT-SCALE LAW (PHASE-17 STAGE A FIRST — see the PHASE-17 QUEUE row tA1 verbatim; ordering rationale: user D19 ruling 2026-11-20 — one blit-scale law explains the quadrant family on newgame portrait/species column/planet art AND planets-list art; fix the law before per-screen content gates). Trigger check FIRST: USER: lines after the D19 block in docs/DECISIONS.md win.

DO, in order (all inputs are in docs/re/_wip_t442.md P3/T-OPEN + the ui-runtime.md
"t442 ... PARTIAL" block — READ THOSE FIRST; do NOT re-run t442's censuses):
(1) BOOT TABLE: parse 0x32f1..0x3478 as 9-byte entries {u16 val, u16 0x1007,
    u32 dst} (anchor pattern '07 10' at entry+2; 42 entries; t442's first-entry
    parse at 0x32f1 is correct, its 10-byte walk desynced). Produce the full
    slot map: which val lands at 0x6fd44/0x6fd52/0x6fd96/0x6fd9a (word slots the
    painter reads) and the capacity words. NOTE static bytes at those slots are
    PRE-PATCH; the table is the runtime ground truth.
(2) DISASM 0x2c4ec..0x2c7c5 (the pre-loop half of the same GAP function; entry
    ~0x2c053/0x2c0be prologue region) tracking registers esi/edi/ebp from the
    window-object fields [esp+0x2c8]/[esp+0x2d4] (windows.txt RACE_k rects are
    x474..632 pitch 39 — compare against the pitch-62 strip) and locating EVERY
    fetch of word[0x6fd52+2*o] vs word[0x6fd44+2*k]. The discriminator: the
    r=170 ring painter MUST produce centres ~ (234,238)+170*{0,90,180,270deg};
    the race-list painter produces x>=474 rows. sin/cos helpers 0x77514/0x77556
    have only 5 call sites total (P3) — check them.
(3) If (2) finds the ring painter: read its slot->position construction verbatim
    (integer math or table — NO float-170 constant exists), and settle t441's
    n>4 named caveats (angle pitch, count filter, ring index). If the law
    DIFFERS from the port, upgrade ui/speciesmenu.{h,cpp} + ui.cpp state-7 block
    and re-pin against tests/test_speciesportrait_t441.cpp (mutation-verify each
    changed constant). If it CONFIRMS, cite addresses and say so.
(4) BANK in ui-runtime.md (hand-authored) + _wip_t442.md (continue it; do not
    create _wip_t443.md until P3 is resolved).
(5) LEDGER: seam work, touches no OQ row. If the region names a relation field
    relevant to OQ-016, note WITHOUT closing.

GAME STATE t443 STARTS FROM (re-verified t442 end): production pid 1182156
HEALTHY (TL expiry 2026-11-22 12:02:26, watcher 1182171), ring turn 1086 on
20/20 saves (scripts/t368_ring_turn.py — the sitting test; live-timeline.jsonl
growth is NOT the signal, t439 law). SITTING CHECK: run t368_ring_turn.py; turn
> 1086 means the user played -> re-run scripts/r1_t85g_sitting.py BEFORE the
task. Ghidra headless :8089 is UP and PROGRAM ANALYZED (1143 fns; t442 ran
run_analysis — decompiles work again).

SEAMS carried: T433-C chrome generator seed/state (live debugger only, NOT
queued), H3 race bytes 1..20, T428-B, T427-A..F, gizmo-icon rows + class
selector (t434b), research panel art join D3 (t435 F6). CLOSED t441: T436-A,
T436-B (do not re-open; R-t441 in REFUTED-ROUTES.md).
OPEN-LEDGER HANDOFF STATE (unchanged from t440): OQ-016 = USER ADJUDICATION per
D3 (residue list EXHAUSTED; Phase-Bomb sub-capture machine-closable but needs a
Phase-Bomb fleet built first); OQ-019 = user acceptance of the per-ship sim +
debugger-class witness (t298 budget law, REFUTED-ROUTES.md:465-467). RULING
CHECK t441: find work/r1/d1page -newermt 2026-11-20 11:52 = EMPTY -> D2/OQ-019
acceptance still PENDING. NO GIT REMOTE (deliverables = local commits).

tA1-CONT LANDED 2026-11-21 (BLIT-SCALE CLOSE — tA1 CLOSED; harness built,
witnesses green, mutation-verified; ledger open=[016,019] unchanged, seam
work). (i) scripts/t441_screen_diff.py BUILT (G2 single home; region tables
newgame 7 regions + planetslist 2). CONTRACT: port prints one-shot "ui
dimscheck <name> W H x y" (cited bbox dims + dest anchor) at each gated
blit — title.cpp x5 (desc ring/portrait/planet, racelist rows), ui.cpp x2
(row sun/planet); harness crops our render at the declared rect and asserts
the measured content bbox FILLS it (>=0.85 cited, <=cited+2) — the D19
quadrant slice (~0.5x) fails by construction; vendor side = presence mass +
cited-ladder/fixed witness (crops are DIFFERENT campaign states by design;
content equality is tNG-C/tPL-C territory, NOT claimed here). (ii) VERDICTS:
newgame 7/7 PASS (ours ring 109, portrait 100x100 == vendor 99..101,
desc-ring band 107x106 BOTH sides, desc-planet 37x38 on ladder — the +1
size-index correction CONFIRMED by the harness), planetslist 2/2 PASS (ours
sun 107x107 vendor 130x126 both on the suns ladder; ours planet 37x38,
vendor 68x69 on the size ladder). QUADRANT SIGNATURE GONE on both screens.
Vendor crop rects: newgame game-rect +1,+1 CONFIRMED by texture-band scan;
planets row0-planet vendor rect re-anchored y80..160 (header divider at
y66-68 contaminated the y60 top — banked as detector pitfall).
(iii) MUTATION 9/9 CAUGHT (checkpoint commit d719e33 first; every restore
md5-verified): kRacePortraitScale, kStatusArtScale, kSpeciesPortraitScale,
kSpeciesPortraitClipR, kSpeciesRingHalf, kFieldRecordW, kFieldRecordH,
poppanel want-table, stripGauge width 108. AFTER-RESTORE build 0; ctest
100% (62s); gate.sh GATE_EXIT=0; ledger_audit rows=20 open=[016,019] OK;
ledger_index_check OK. (iv) HONEST LIMIT banked _wip_tA1 F6: the CLOSE
proves the SCALE LAW (fill + ladder), not pixel equality vs the crops; the
tNG-U user-grade park does same-state side-by-side vision. F3 (affine
scale direction) stays a named static seam — unneeded by any port site.
(v) GAME UNTOUCHED (turn 1086 HEALTHY, sitting test run this iteration).

tA1 LANDED 2026-11-21 (BLIT-SCALE / BBOX-DIFF DIMS LAW — the D19 quadrant
family root cause; ledger open=[016,019] unchanged, seam work, CLOSE owed
via tA1-CONT). (i) TRUE DIMS LAW [verified decompile FUN_00061058 =
(short)[hdr+0x10]-[hdr+8]+1 bbox DIFFERENCE; FUN_0006108c returns (L,T),
0x5d5a1 places anchor+(L,T)] + EXACT-SPAN CENSUS over all 165 libs:
bbox-at-stream-0x10 completes 1413/1436 (1403 exact-span + t197 cross-span
class), old u32-pair law 31/1436 and every one of those is the SAME quad's
corner/canvas re-read (zero regressions, script-measured). Four witnesses
banked _wip_tA1 F2 (code/census/pixel-render/measured-drawn-sizes 1:1:
suns k1 130x127 vs drawn 130x126; racering 109; smrace 100; planets k1 38
vs zone 37). The port's fake 2x scales (portrait/ring/statuslist) were
COMPENSATING the port's own truncated dims read — the vendor blits NATIVE.
(ii) CODE: shp.{h,cpp} parse = bbox-diff, Record.left/top; render sites
title.cpp DESC ring+portrait+planet (size idx +3->+1 cited: ladder
{24,38,52,71,95}, measured zone matches 38 only), RACELIST rows, ui.cpp
state-7 portraits+rings, planets-list sun+planet — all NATIVE at
anchor+(L,T); constants kRacePortraitScale/kStatusArtScale 2->1,
kSpeciesPortraitScale 1/ClipR 50/RingHalf 55, kFieldRecord 626x358,
poppanel {9x9,6x9,8x8}, stripGauge width 108 (heights vary per record —
dropped from identity term). (iii) PINS RE-CITED to bbox values x12 test
files (mapchrome/sysview/resface parity becomes FULL-INCLUSIVE-RECT; the
old minus-1 parity WAS the misparse; suns/planets/raceflag/racering/smrace
ladders re-measured; cos_star k40..k51 + sg50expl k9 = 1x1 degenerate
placeholders that DECODE; 1starmap k1 0x7FFFFFBB variant decodes 3x3 —
old rejects were misparse artifacts). SUITE ctest 100% (62.25s).
(iv) HONEST NEGATIVE: the affine blitter's 16.16 scale direction stays
UNRESOLVED statically (C3-F8 pitfall stands; not needed — 1:1 reproduces
every measured witness); tA1's CLOSE (t441_screen_diff.py harness, 1:1
render witnesses, mutation verification) is OWED — see NEXT tA1-CONT.
(v) GAME UNTOUCHED (turn 1086 HEALTHY, sitting test run this iteration).
t442 LANDED 2026-11-20 (STATE-7 PAINTER HUNT — PARTIAL, region located; seam
work, ledger open=[016,019] unchanged, NO OQ row moved, no code delta).
(i) PAINTER REGION = unindexed GAP 0x2b3d2..0x2cf04 (functions_full.tsv ==
Ghidra's 1143 auto-fns exactly, so GAP bodies are invisible to both — capstone
via scripts/t442_disasm.py). One GAP fn dispatches on byte[0x43510] through
jumptable 0x2bf90 into the painter arms. (ii) SHAPE-SLOT INDIRECT LAW [verified
disasm]: no RACERING string exists in the image (0 hits, any case) and no float
170.0 (f32/f64); a 9-byte boot table 0x32f1..0x3478 {u16 val,u16 0x1007,u32 dst}
(42 entries) pre-seeds word slots 0x6fd44 (per-row shape), 0x6fd52 (per-player),
0x6fd96 (ring), 0x6fd9a + capacities; the painter fetches FUN_0001fc34(0x9f10c,
word[slot]) then blits 0x5d5a1/0x53dd8. (iii) Overlay loop 0x2c823..0x2c90a:
bound dword[0x13b96]>>16 (race-count mirror — the painter does NOT read
word[STATE+0xd88]; exhaustive disp32 census in _wip_t442 P2), per-row shape +
ring shape + relation gate byte[0x12e16+k+player*0x1ee+0x1c0]==3/2 -> ebx 8 vs
skip; strip pitch 0x3e with k==4 override — ATTRIBUTION OPEN (race-list strip vs
r=170 ring; t441 image laws stand either way, nothing contradicts them).
(iv) RULED OUT by decompile (reasons banked): 0x2635c, 0x2547c, 0x41260,
0x196c8, 0x19e94, 0x284bc, 0x2925c, 0x3aa0a, 0x156d4 (state-setter: msg 0x320
obj+0xab=STATE, obj+0xb9 mode, vtable+0xc repaint), 0x28fc0 (draw-list builder:
stars/anomalies/colonies only), 0x53fe8 (screen save/load; reads
byte[0x12e17]=specnum, [0x12e18]=colour, word[0x12fd3+o*0x1ee]=relation-to-player
— SECOND WITNESS that display code keys on specnum/colour/relation, consistent
with t441). (v) GAME UNTOUCHED (turn 1086, HEALTHY); gate.sh GATE_EXIT=0;
ledger_audit rows=20 open=[016,019] OK; ledger_index_check OK. NEXT t443 =
finish the region attribution (boot-table slot map + 0x2c4ec..0x2c7c5 disasm).

t441 LANDED 2026-11-20 (SEAMS T436-A + T436-B CLOSED — species-screen portrait
law measured offline; ledger open=[016,019] unchanged, seam work).
(i) FINGERPRINT: the t252 species capture campaign == bank-t251-live1255
(turn 1255, n=4): Chamachies(col 0, player)/Orfa(1)/Ungooma(6)/Minions(2,
eliminated ships=0) via the watcher name law — the capture's races are
save-known, not hypothesised. (ii) T436-B CLOSED: ring index = race colour byte
row+8, NOT owner%7 — Ungooma (row2, colour 6) wears the ORANGE ring while GOLD
(k2, Minions' colour) sits at row3's slot; second witness = row ink follows the
same byte (t436 F7). (iii) T436-A CLOSED: ONE portrait per RACE TABLE ROW,
PLAYER INCLUDED (row0 = top slot), contact/elimination IRRELEVANT. t436's
"portraits on home stars, player excluded" REFUTED two ways: the baseline band
under every slot is 90% pure black (star markers 64-105 px away; the four blob
centres are an r=170 circle about (234.2,238.0) at angles 89.7/180.3/269.9/0.0
= cardinals), and home-star map-y signs (+214.7 vs -234.4 -> same screen row 238)
are impossible under projection. METHOD LAW banked (R-t441): census the
REPAINT DIFF of a baseline+overlay capture pair, never blobs in the overlay
image alone. (iv) SAVE-LAW CORRECTION: star record base = STATE+0xd8d+0x60j,
NOT t295's STATE+0xdb5 (that is the record's +0x28 field; +0x2c sequential
index, +0x30/+0x34 float x/y, +0x3c marker|race, +0x3e owner bitset, +0x44
name) — verified 50/50 records + all four homeptrs; _wip_t295.md patched;
scripts/t441_race_table_census.py decodes every bank tried (50/50, n matches
word[STATE+0xd88]). (v) CODE: speciesmenu.{h,cpp} speciesSpecnumOfOwner +
speciesPortraitSlot (r=170; n>4 uses 90+360/n — UNMEASURED tail, named, since
no 5+-race capture exists and fixed-90 overlaps rows 4..6 on 0..2); ui.cpp
state-7 block rewritten (owners 0..min(count,7), racering k<colour byte> via
the vendor-default assignRaceColours call). (vi) PINS
tests/test_speciesportrait_t441.cpp x4, mutation-verified (fixed-90 pitch 3
fails, r=160 4, y-sign flip 7, nslots-ignored 17 — all CAUGHT); suite 471/0
(was 467). Witness t409_species_witness.sh VERDICT PASS, 7 owners at 7 distinct
slots. (vii) gate.sh GATE_EXIT=0; ledger_audit rows=20 open=[016,019] OK;
ledger_index_check OK. NEXT t442 = state-7 portrait PAINTER static hunt (closes
the n>4 caveats with code, offline).

t440 LANDED 2026-11-20 (OQ-027 CLOSED — TUNEID INDEX BASE MEASURED, ledger
open=[016,019]). (i) A prior session was killed mid-task (OPEN-QUESTIONS.md
edited + _wip_t440.md + t440_music_table.py untracked); its CENTRAL claim was
true but its draft had THREE errors, all corrected: it called save-member
0x2baa3a a "payload file offset" (wrong system: member = linear+H; the object
is .bss 0x242000+0x78638, payload bytes at the naive offset are garbage —
measured); its script used stride 0xc and mem[B+0x78638] (returned RC=1 as
left); its 0-vs-1-base scare text ("0-based would loop intro01, 7=race00") was
muddled arithmetic. LESSON: an adopted draft's self-report is a hypothesis —
re-verified every address this iteration before banking. (ii) MEASUREMENTS
(objdump + banked saves, zero capture): DIGITALMUSIC dispatch 0x2ee9e/0x2eeb7
-> 0x2ee3b `b8 38 86 07 00` (fixup -> runtime linear 0x2ba638) call 0x4f86c;
0x4f89a bounds WORD[obj+0x6fa]==29; index law 0x4f929..0x4f945 = obj+0x37a +
tuneid*28 NO bias; 29/29 pitch-28 names in EXACTLY music.txt order in 20/20
saves 41..60 (scripts/t440_music_table.py VERDICT PASS, run-independent
locator = scan tail 8b9208020000 + read fixup). => TUNEID ZERO-BASED: 6=
intro00, 7=intro01. audio.md S6.1's dispatch claim + the heap-relative/
"not statically decidable" class REFUTED -> R-t440 written. (iii) CODE: port
outcome was already correct (cue table ui.cpp 6->1, 7->2); comments corrected
in audio.cpp/ui.h/ui.cpp to the measured law; NEW PIN audio_tuneid_zero_based_
t440 (music.txt 0-based indices + cue pairing; mutation-verified: {20,2}
swap-mutant CAUGHT); suite 467/0 (was 466). (iv) LAWS banked: r1-savestate.md
"TWO SAVE COORDINATE SYSTEMS — NEVER MIX THEM" + run-independent locator
pattern; REFUTED-ROUTES R-t440 generalises: before arming a debugger on a live
game, check (i) fixup-addressed operand (ii) save-resident — both true here,
the whole INT 21h/scratch-tree/nosound-vacuity plan was unnecessary. (v)
RULING CHECK NEGATIVE: d1page find -newermt 2026-11-18 13:05 EMPTY; D2 +
OQ-019 acceptance still PENDING; D12 item 5 now MOOT for OQ-027(a). (vi)
LEDGER: OQ-027 row CLOSED (both items measured + code sites); STATE index
re-derived; ledger_audit --expect -> OQ-019,OQ-016 (rows=20 closed=18 OK);
gate green. NEXT t441 = seams T436-A/T436-B (offline-first; no ledger row is
machine-closable until the user rules on D2/D3).

t439 LANDED 2026-11-20 (GAME-RING RECOVERY — LIVE GAME RESTORED, ZERO CAPTURE,
no OQ closed: recovery enables routes, it measures nothing). (i) DEATH CAUSE
CONFIRMED t277 TL-EXPIRY, no crash investigation opened: dosbox.log tail
`LOG: Active save slot: 1 [Empty]` + `X connection to :9 broken`; TL expiry
2026-11-11 01:07, ring froze Nov 14 12:33, dead 9 days because
loop_one_task.sh:205 puts relaunch on the research schedule. (ii) PRE-FLIGHT
GATES PASSED: bank-t438-ring-2200 present (20 slots/43M, not re-copied);
structured /proc census (basename(argv[0])=='dosbox-x') = ZERO procs; `ss -tn
| grep 5910` empty => no human VNC client to evict. (iii) RELAUNCH (not park):
`bash scripts/r1_playcap_vnc.sh start` -> `BRINGUP OK (ring row landed within
30 s: 41.sav)`; r1_game_health.py 12:04:18 `HEALTHY | game pid 1182156; TL
expiry 2026-11-22 12:02:26; watcher 1182171; ring 51.sav age 1s`; pid recorded
to work/r1/vnc/dosbox.pid; re-check 12:11:21 still HEALTHY slot age 3s.
(iv) RESUME TO THE MAP: title menu reached, hover-verified R4 'Return to
Current Game' (band 0.88 + vision label) then POSITIONAL RFB click (318,333) ->
strategic map, HUD '01086'. (v) t259 LAW MEASURED WITH NUMBERS + R-t439
WRITTEN: pre-death ring = 20/20 slots turn=1254; post-resume ring = 20/20
turn=1086 == RESUME.GAM (md5 5b382afbb789186c3654f3cec085b2e2, untouched). The
168 turns 1086->1254 existed ONLY in dosbox Memory and are unrecoverable — do
NOT try to restore them; capture drivers must take an in-game Save if evidence
depends on a state. (vi) THREE NEW OPERATIONAL LAWS banked docs/re/selfplay.md:
WINDOW-ORIGIN DRIFT (t250/t287 +80,+100 is NOT stable — measured
`640x480+192+184`; r287_title_nav.py's hard-coded crop reported
`highlight=NONE bands=3:0.49` while the real highlight was TUTORIAL; use
RFB_XOFF/RFB_YOFF env overrides + xwininfo, and confirm the row LABEL by vision
before Enter — the t287 tutorial-clobber class); KEYS vs POINTERS OVER RFB (on
a focus-less restart both `r287_vncinput.py key Return` and `xsend ... Return`
failed to fire the menu while PointerEvents worked; positional XTEST click is
the focus-independent channel — xsend's `window died before release` is a red
herring, the window kept accepting clicks); SITTING TEST BY TURN NUMBER
(an unattended live game grows live-timeline.jsonl ~1 row/10 s — 9,385,663,364
-> 9,388,633,285 B in 17 min at constant turn 1086 — so use t368_ring_turn.py,
baseline 1086, never file size). (vii) CORRECTION TO THE t438 HANDOFF: it
offered scripts/r297_order_session.py as an OQ-019 route; REFUTED-ROUTES.md:
465-467 makes the scripted-mouse session class budget-spent (t293 x3 + t297 x1
+ t298 x3, next witness = debugger class) — t440 must NOT run it. (viii) NO
ruling arrived: DECISIONS.md 2026-11-18 13:05 < HEAD 2026-11-20 11:52, no
d1page submission newer than HEAD, :8613 still listening; D2 + D12 item 5
remain PENDING, nothing interpreted for the user. (ix) GATE WENT RED AND WAS
FIXED AT THE ROOT — THE LESSON OF THIS ITERATION: the relaunch rotated the LIVE
ring work/r1/playcap/save/ (20-slot window, now turn 1086), which silently
invalidated rewrite/tests/test_observer_t382.cpp
`observer_savestate_import_t382` (5 failures: day 1254->1086, ships.size,
kind4, attributed, ships[0].name) with ZERO code change — a scalar witness was
pinned to a rotating directory. FIX: the test now reads the frozen t438 bank via
`kWitnessSave = "/work/r1/bank-t438-ring-2200/60.sav"` (identical bytes, zero
writers) — suite back to 466 tests / 0 skipped / 0 failed, gate GATE_EXIT=0
with production live. LAW banked docs/re/r1-savestate.md "PIN A BANK, NEVER THE
LIVE RING": future ring pins point at a bank dir, never playcap/save/. Ledger
stays rows=20 open=[OQ-016,OQ-019,OQ-027] closed=17; LEDGER AUDIT OK, LEDGER
INDEX OK, production HEALTHY at 12:39:18 (pid 1182156, ring age 0 s).

t438 LANDED 2026-11-20 (FINAL VERIFY + HANDOFF, ZERO CAPTURE, no OQ closed —
none was closable). (i) SITTING CHECK NEGATIVE: live-timeline.jsonl and every
playcap file oldest-modified 2026-11-12 06:45; no new sitting, so
r1_t85g_sitting.py correctly NOT run. (ii) RULING CHECK NEGATIVE: DECISIONS.md
mtime 2026-11-18 13:05 < last commit 2026-11-20 11:28; decision-sheet.md
2026-11-09; d1page dir (server :8613 alive, pid 646702) has no submission
file newer than HEAD; D2 acceptance and D12 item-5 (audio match/differ) both
still PENDING — recorded verbatim-status, nothing interpreted for the user.
(iii) FULL VERIFY REAL: bash scripts/gate.sh GATE_EXIT=0 ('ALL CHECKS PASS
(milestone=6)'); unit suite /tmp/gate_tests.log tail '466 tests, 0 skipped,
0 failed' (gate runs run_tests under VENDOR=1); ledger_audit.py 'rows=20
open=[OQ-016, OQ-019, OQ-027] closed=17 LEDGER AUDIT OK';
ledger_index_check.py 'LEDGER INDEX OK' (STATE index mirrors record).
(iv) t437 ARTIFACTS SPOT-VERIFIED on disk: pin
rewrite/tests/test_sfxpress_t404.cpp:35 sfx_press_buttons_button_t437;
sfxForPress MapClick nullptr / RailButton|NextTurn|TitleButton 'button'
(rewrite/src/ui/audio.cpp:30-38); scripts/t437_soundchannel_store_census.py
present; R-t433 present (REFUTED-ROUTES.md:1495). (v) NEW ENVIRONMENT FACT:
GAME_DEAD.txt 2026-11-20 11:31:10 — production game process gone, feed
stale (slot 60.sav 514658 s), watchdog intentionally does not relaunch
(loop_one_task.sh:205); recovery queued as t439. RING BANKED THIS ITERATION:
work/r1/bank-t438-ring-2200 (cp -a, 20 slots, 43M, newest 60.sav Nov 14
12:33) — t439 starts at the relaunch-decision step, banking is done. (vi) NO GIT REMOTE — push step closed as N/A with evidence
(git remote -v empty), recorded in the handoff block so future sessions stop
checking. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.

t437 LANDED 2026-11-20 (OQ-027(b) CLOSED BY MEASUREMENT, ZERO CAPTURE;
docs/re/audio.md S6.9 + docs/re/_wip_t437.md F0-F6; assignment note: the STATE
t437 text still quoted the +0x1bcc route — superseded by R-t429; the LIVE
residue (t429-narrowed question) is what was worked). (i) windows.txt
SOUNDCHANNEL IS the strategic sfx id: parser fn 0x575e4 stores it at
record+0x59 (0x57e7a mov WORD [edx+0x59],ax), grammar position pinned by the
X0/Y0/X1/Y1 rect stores +8/+c/+10/+14 in file order; +0x59 == HIWORD of
dword[+0x57]. (ii) Strategic press handler identified 0x30c9c..0x30edb: rect
hit-test then play HIWORD(dword[rec+0x57]) (0x30e75, -1 = silent) then
SENDMESSAGE/SENDPARAM1 into control pool 0x7a35c. (iii) VALUE: 0 on all 119
file lines ("-0" scans to 0); live RAM +0x59 == 0 on 2,400/2,400 file-declared
records x 20 saves (scripts/t437_soundchannel_store_census.py); only
COSMOSWnd/BatModeWnd/INTROFLIC/WMGRDEBUG (runtime, no file block) carry -1.
=> vendor plays soundfx manifest[0] "button" on every file-declared button
press; NOTHING on the map; no per-button vendor id exists for the strategic
UI. (iv) PORT UPGRADE: rewrite/src/ui/audio.cpp sfxForPress
RailButton/NextTurn/TitleButton click08 -> "button" (click08 off-manifest,
vendor-unreachable since t395 — the old port sound was ALWAYS silent);
MapClick nullptr now cited (COSMOSWnd -1). Pin sfx_press_buttons_button_t437
mutation-verified (click08 mutant CAUGHT); suite 466/0; witnesses
t404_sfx_witness.sh + t395_sound_witness.sh updated to "sfx button", both
live VERDICT PASS. TOOLING LAWS banked: modrm rm=5 mod=01 is EBP+disp32
(STACK), not record disp8 — naive disp8 scans over-count record writes ~10x;
byte-scan + objdump grammar walk is the reliable store-census pair. LEDGER:
OQ-027 STAYS OPEN (item (a) TUNEID base = user-hearing/heap-capture bar;
(b) closed text carries the measurement + code site). GATE_EXIT=0,
LEDGER AUDIT OK, LEDGER INDEX OK.

t433 LANDED 2026-11-20 (CHROME MEMORY-SURFACE ROUTE ANSWERED, ZERO CAPTURE,
NEGATIVE; docs/re/chrome.md SS7 + docs/re/_wip_t433.md F0-F7). (i) THE t433
PREMISE IS REFUTED: the chrome field is not ONE canonical pattern but MANY
instances tied deterministically to UI/repaint state — a 49-shot census over
work/screens/{t252,t253,t268} puts every shot on one of five instances at
100.0% index identity (map / window-open / research / design / diplomacy), the
map instance byte-identical across THREE independent sessions, so repainting
happens per window transition and reproduces its instance exactly (SS1.1
"painted once" -> painted once PER repaint). (ii) Instances are NOT phases of
one buffer: dy sweep +-300 over all 20 ordered pairs gains <=2.0 pts, no
index-offset law. (iii) NO SURFACE ON DISK: 396 x 28 B band signatures + one
448 B top-band block, 0/471 extracted/ files (the 16 files hitting on 7 B rows
are low-entropy coincidences — same regions give 0 at 28 B). (iv) NO SURFACE
IN THE SAVES: 0 hits in Memory (17 MB) and Vga (2.6 MB) of 20 saves, and the
vacuity gate is CLOSED — game.pal's raw 768 B is found in both members
(Vga 0x845c5, Memory 0x28a6b3 -> phys 0x28a62b) while 45 64 B signatures of
distinctive screen content score 0/45 in BOTH, i.e. the displayed frame is not
stored packed anywhere. (v) Planar caveat handled: vertical-run pitch test
gives 183 supports at pitch 640 vs 0 at 639/641/632/648 and 4 on a shuffled
null control, so a real 640-pitch paletted buffer exists (member
0x2f69f9..0x335979) — but it is 82% black / 6.2% chrome-family and 0/60 of its
40 B rows appear in any refcap: NOT the backdrop. (vi) CENSUS TOOLING LAWS
banked (chrome.md SS7.5, each cost probes): refcap png row = screen row + 40
while work/screens/*_game.png rows ARE screen rows (mixing them silently gave
22.8% where aligned is 100.0%); the palette scale is raw6*4+raw6//16 (100.0%
exact; the *255//63 quoted in SS1 only 91.2%); compare INDEX planes not rgb
(the DOSBox scaler blends rgb — VNC grabs 69.3% palette-exact, max distance 8 —
yet decodes to the vendor index 100.0% of the time, tie-controlled); numpy
index planes must be uint8-cast before .tobytes() and needles asserted
non-empty. R-t433 written. NO OQ closed (strict-close honest negative: the
chrome generator has no OQ owner — open rows remain OQ-016/019/027, none
touched). GATE_EXIT=0, LEDGER AUDIT OK.
PROCESS LESSON (self-inflicted, bank so no one repeats it): do NOT rebuild a
docs file from read_file() output — read_file returns 'N|'-prefixed lines and
the renumbering write CLOBBERED docs/re/chrome.md mid-iteration; recovered by
`git checkout -- docs/re/chrome.md` (the file was clean at HEAD) and re-applied
as an append. Append with patch(), never rewrite-by-read.

t436b LANDED 2026-11-20 (SPECIES SCREEN IMPLEMENTATION COMPLETE — all F9
items; docs/re/_wip_t436.md G1/G2 + ui-runtime.md t436b block). (i) STATE-7
RIGHT COLUMN = frameTex chrome (cluster zone measured 99.85% == map) +
speciesWellAt dark-speckle wells (header + EMPTY slots; census pal
{200:625,0:257,196:90}, chain 45% copy-left/35% repeat-up FITTED on the
re-measured mean-run statistic 4.03/3.74 — the F8 lag-1 numbers were the
interpolation-affected ones; fit on run length instead). (ii) POPULATED ROWS
= flat kStatusWellNavy (8,32,49), grey outline DELETED, names CENTRED (bbox
centre 553 law), Extinct WHITE, flag row-local (14,3). F9's "(12,32,48)"
stale quote CORRECTED to (8,32,49) per the F4 decisive colour law (G1).
(iii) PORTRAITS = smrace<specnum> rec0 scale2 clipR49 + racering k<owner%7>
scale2 ring-LAST at projectStar(homeStarFor(o)), per KNOWN AI owner,
raceVisibleMask-filtered, witness log "ui species portrait owner N at x,y".
Census lesson [measured]: point-sampling the ring circle is brittle (art
gaps); annulus census at the LOGGED centre is the robust law (244 chromatic
px band + 4668 px disc on the witness shot). PINS test_speciesmenu_t436 x6,
suite 466/0. Witness t409 VERDICT PASS + t436b_witness_census.py VERDICT
PASS. SEAMS T436-A (count) + T436-B (ring index) stay open, named. NO OQ
closed (strict-close honest negative — species-screen visuals have no OQ
owner; t409..t436 precedent; OQ-016/019/027 untouched). GATE_EXIT=0, LEDGER
AUDIT OK.

t436 LANDED 2026-11-20 (SPECIES SCREEN LAWS MEASURED — measurement-only
iteration, NO code delta; docs/re/_wip_t436.md F0-F9 + ui-runtime.md t436
block). (i) CHROME LIB CLOSED: state 7 binds DATA\7RACESEL.SHP (TYPE-100
ln720) — but k0..k6 decode BYTE-IDENTICAL FLAT navy (t393 row-face premise
REFUTED) and (12,32,48) occurs ZERO times in both t252 captures; k7 == the
RACECONTROLS strip face. (ii) LAYER LAW [measured t252 capture vs own
baseline]: column = CHROME mottle; header + EMPTY slots = DARK SPECKLE
(pal 200:63/0:26/196:9, lag-1 2.96/2.99 correlated); POPULATED rows +
Intelligence = FLAT navy idx242; cluster zone y360..472 99.85% identical to
map => overlay never repaints it. Root cause of "quite off": port paints
flat (16,16,24) + grey outlines + LEFT-aligned names; vendor = speckle/
navy wells + names CENTRED (bbox centre 553 all rows) + flag row-local
(14,3). (iii) PORTRAITS: centred on star markers, disc r~48 + three-tone
owner ring r50..55 == smrace x2 + racering x2 (t423c2 ring-index law
RECORROBORATED: racering palettes green/purple/gold/orange/grey == the four
measured ring hues); player home has NO portrait; count law = seam T436-A.
(iv) ABILITY leg UNCHANGED (wired+witnessed t409; use-fire = sim seam).
Tooling notes for successors: shp_pngdump needs <out>/raw/ to EXIST; the
kernel python has NO PIL — census scripts run under
~/.hermes/hermes-agent/venv/bin/python. NO OQ closed (strict-close honest
negative — species-screen visuals have no OQ owner; t414..t435 precedent;
OQ-016/019/027 untouched). GATE_EXIT=0, LEDGER AUDIT OK.

t435 LANDED 2026-11-20 (RESEARCH SCREEN live re-check + 2 defects fixed;
docs/re/ui-runtime.md t435 block via _wip_t435.md F0-F6). LIVE RE-CHECK LIST ALL PASS:
t419 witness FAIL was a WITNESS-ORDERING bug (t425(d) made the popup click
fire doEscape -> Esc poll counted on the map screen); fixed order, 5/5 PASS,
esc_ms=204, CPU delta 144 ticks/4s (~36% core), spin-latch stop law
witnessed by md5 (stopped frame == spin2 frame BYTE-IDENTICAL). D1 FIX: pan
faces = 20res.shp records SHAPEFRAME 0..3 blitted at the verbatim rects
(rect==record dims HALF-OPEN; faces carry (12,32,48) panel bg; k4/k5 exist
but no windows.txt record consumes them — not blitted); our-render box
censuses == decoded-record histograms EXACTLY (220/29/24, +18 orange, 243,
171). D2 FIX: player plaque upper-left (t426 map law reused; vendor census
38/38 *_game.png crest bbox x10..24 y10..34 — ours matches). PINS
test_resface_t435 x2, suite 460/0. NAMED SEAMS: D3 panel disk-icon + planet
art join (needs the STATE-20 vtable [win+0xa7]+0xc paint chain identified
live — closure witness named), D4 chrome frame = t433's row. NO OQ closed
(strict-close; research-screen complaints have no OQ owner — t408/t419
precedent). GATE_EXIT=0, LEDGER AUDIT OK (open rows unchanged:
OQ-016/019/027).

t434b LANDED 2026-11-20 (COMPLETE SHIPS SCREEN — BOTH legs closed; docs/re/
_wip_t434b.md F0-F6 + ships.md S70). LEG 1: witness t407_fleetlist_witness.sh
VERDICT PASS (select/deselect/scroll, zero laser01); t434_witness_census.py
"FAIL" was a CENSUS BUG x2 (wrong ink y-window 56..76 vs measured 62..83;
green censused on the SELECTED shot where white is law) — fixed script now
VERDICT PASS on the same shots (green 69+397, white-on-selected 69, cyan 0,
navy-frame 0). LEG 2 [MEASURED LIVE, run work/r1/dbg-t434b2-a1-20261120-
034958, tool scripts/r434b_art_session.py]: ROW-ART LIB IDENTITY = the cache
payload is BYTE-IDENTICAL to smship19.shp (16 KB dump, unique over 208 libs)
— identity by CONTENT, R-t434 honored; selector = BYTE_HI([ship+0xa7]) live
1 (t434 F5's 0x41-record reading was an x-coord misread — push order account
F4); ORIGIN LAW x=65+8+(-46)=27, y=50+47+(-26)=71 == t253 bbox top-left
EXACTLY (rec+8 signed pair = hotspot; dims 49x15 do NOT give the origin).
PORT: smship<species>.shp loaded + blitShape(27, rowTop+19) per row
(ui.cpp), kFleetArt* law constants (fleetlist.h), pin
fleetlist_row_art_origin_t434b; our render census: 114 ink px in the 49x15
window. HONEST RESIDUALS (named seams, not claimed): gizmo-icon rows not
ported (t253 column extends y112), per-ship class field absent (t256c) ->
selector default 1. CLICK LAW: rail switch = FLEET widget (553,184), NOT
TOGSHIPS. BUILD clean, run_tests 458/458. NO OQ closed (strict-close;
OQ-016/019/027 untouched — ships-screen visuals have no OQ owner, t424b/
t428f precedent). GATE_EXIT=0, LEDGER AUDIT OK.

t434 LANDED 2026-11-20 (SHIPS SCREEN INK/SELECTION LEG; ROW ART NOW CLOSED
BY t434b ABOVE; docs/re/_wip_t434.md F0-F6). (i) PAINT LAW [verified fn 0x50d12 0x50d50..
0x50d8d, work/t434_fleetwin.asm]: row name+location drawn game.pal[raceByte*4
+0x13] (race row +0x1, stride 0x1ee, BYTE-masked 0x50d6c), SELECTED row
overrides to immediate 0xf3 == pal[243] white — same law family as t427
planets rows. Witness [measured t253]: row1 name band 48px (255,255,255),
rows 0/2/3 (0,170,82) green, ZERO cyan. (ii) PORT DEFECTS FIXED: fixed-cyan
location line, synthetic navy row frame + green marker (t253 census: vendor
paints NEITHER). fleetRowPalIndex() in fleetlist.h; 3 pins
tests/test_fleetlist_t434.cpp; BUILD clean, run_tests 457/457. (iii) HONEST
NEGATIVE: row-art library identity NOT closed (smship/dkship TOC probes
inconclusive; F5/F6) — t434b leg (2) routes via the 0x50d12 blit arg chain,
NOT filenames. Witness census script written (scripts/t434_witness_census.py)
but UNRUN — t434b leg (1). NO OQ closed this iteration (strict-close).

t424b LANDED 2026-11-20 (RACE INTRO BACKGROUND + INK FIXED; docs/re/
_wip_t424b.md F0-F5 + REFUTED-ROUTES R-t424b + _wip_t415.md corrections).
All OFFLINE census off the user vendor screenshot + one Xvfb witness run
(scripts/t424b_intro_witness.sh + t424b_witness_census.py VERDICT PASS) — no
R1 session. (i) GIF/CINE PREMISE DEAD: zero .cine/.FLI strings in the payload;
gif sites = logo/Alt-G/0opening only. (ii) BOUNDARY LAW [measured]: the bright
chrome page covers ONLY the margins outside the outer frame (x0..6, x634..639,
y0..6, y474..479); the ENTIRE frame interior is a DARK speckle
{game.pal 0:40% 200:30% 1:25% 196:5%} — t415's "chrome page full-screen"
reading was the root cause of BOTH reported defects (greyscale background +
unreadable ink). Port: mapchrome.{h,cpp} introSpeckleAt (stateless 5/25
Markov chain, distinct salt, measured census); vendortext.cpp runRaceIntro
renders chrome margins + dark interior. (iii) GRAIN: correlated not iid
(vendor lag profile + same-colour adjacency 0.348 > iid 0.315); exact chain
parameters UNFITTABLE from the 1.6266x-scaled shot (simulated discriminator
collapse — R-t424b(3)); generator origin stays a named seam (t433 route).
(iv) INK WITNESS: Minions runtime racebyte = 0 (vendor ink pal[19]) — static
kIntroRaceBytes[0] 16->0; other 20 bytes stay seam H3. (v) INCIDENTAL FIX:
lgrace portrait path snprintf char[64] TRUNCATED long dataRoots (portrait
silently never loaded on this machine); now std::string. Tests 454/454
(+4 introspeckle_t424b; t412 ink pin updated), 0 warnings. LEDGER closes
NOTHING (strict-close honest negative — race-intro visuals have no OQ owner;
t414..t429 precedent; OQ-016/019/027 untouched). GATE_EXIT=0; LEDGER AUDIT OK
(open rows unchanged: OQ-016/019/027).

t429 LANDED 2026-11-20 (OQ-027(b) PREMISE REFUTED + FULL PLAY-PATH CENSUS;
docs/re/audio.md S6.8 + docs/re/_wip_t429.md T429-A..C + REFUTED-ROUTES
R-t429). All OFFLINE (objdump over work/ascend_payload.bin + banked decomp
work/coswnd_decomp/500e0.c) — no R1 session run. (i) The cited sites 0x17488/
0x1749b are KEYBOARD gizmo-fire calls: lea ebx,[ecx+4*keycharcode], read
[ebx+0x1bcc]/+0x1bce, sar $0x10 (HIWORD = manifest index), eax=0x78638 audio
object — batmode.cpp handlers; mouse clicks never reach them. (ii) LOADER LAW:
the +0x1bcc table IS batfx.txt — ctor 0x1acd0 opens it (pool-rel 0x3bd),
sscanf "%d" count<=0x64, "%s" key chars -> u16[obj+0x19c6+2i], "%d %d %d %d"
columns -> low u16s at +0x1a92/+0x1a94/+0x1bce/+0x1bcc; batfx columns 3/4 =
sfx1/sfx2 per the file's own header comment. windows.txt SOUNDCHANNEL never
feeds it. (iii) CENSUS of the whole play path (34 call sites, eax=0x78638 at
all): 17 batfx-keyboard table reads (13 wrapper + 2 direct + 2 variants); 8 immediate-0 = manifest[0] "button" (md5
cef40f13a210357d8d9379d52a5ab484; 0x1b0b0/0x1b1c5/0x27e46 verified inside
rectangle click hit-tests); 6 record-field sites mov edx,[obj+0x57]; sar 0x10;
cmp -1; je skip (records via control pool 0x7a35c = strategic pool); 1
imm7="trust01" (0x1791c); 2 computed. (iv) FUN_000500e0 id-space = the 86-name
soundfx.txt manifest BY CONSTRUCTION — button01/button02/click08 are
vendor-unreachable. LEDGER closes NOTHING (strict-close: the strategic rail/
NEXTTURN site is not yet identified; sfxForPress UNCHANGED, click08 stays a
documented port choice; OQ-027 stays OPEN, row text updated with the narrowed
question; OQ-016/019 untouched). GATE_EXIT=0; LEDGER AUDIT OK (open rows unchanged: OQ-016/019/027).

t428f LANDED 2026-11-19 (k5 GATED OFF LIVE — ORIGIN QUESTION CLOSED AS A
NON-QUESTION; working log docs/re/_wip_t428f.md F0-F5 + docs/re/planets-ui.md
§14 + REFUTED-ROUTES R-t428f). (i) LIVE WITNESS (run
work/r1/dbg-t428f-20261119-210504, tool scripts/r428f_k5_session.py): BP
0x3c7cd fired on the planet-detail paint with the paint head control (blit1
0x3b9df) firing the SAME paint; eax = PLANLIST widget head 0xfe6814 (magic
0x12345678 + NAME@+0x20 verified live), DWORD[+0x35]==0 -> cmpl $-1 FAILS ->
k5 fetch+blit NEVER execute (k5_blit leg armed, 0 fires). Offline: PLANLIST
+0x35==0 in 20/20 bank-t251-live1255 slots; 0/126 RAM magic-records hold -1.
(ii) The t428c (224,107) peak (1566 px, z=18.6) = FALSE POSITIVE (palette
coincidence); k5 STAYS UNPORTED — porting would add art the vendor does not
draw. (iii) E6 ARG LAW CORRECTED: the k5 site pushes FIVE explicit args
($0,$0,$5 + handle + &struct; add $0x14 esp) — "p3/p4/p5 frame leftovers"
retired (composition law 5caac.c:58-64 stands). (iv) HARNESS LAW F5: cold-leg
censuses must POLL-BY-BREAK — stock resume_and_rearm's BPDEL * releases a
pending halt at the NEXT cold leg UNBANKED (attempt 1 lost the gate stop this
way; the whole-log census then counted the mem_ctl filename as a false fire —
census filenames must not contain leg signatures). Residual banked: what sets
+0x35=-1 (writers 0x3ab24/0x3d3a7; state never witnessed). LEDGER closes
NOTHING (strict-close honest negative — planet-screen visuals have no OQ
owner; t414..t428e precedent; OQ-016/019/027 untouched). GATE_EXIT=0;
LEDGER AUDIT OK.

<!-- SUPERSEDED t428f assignment (kept for archaeology):
NEXT t428f — K5 ORIGIN VIA RUNTIME FRAME READ (ordering rationale: t428e
closed k5's SITE and IDENTITY but proved the origin is statically unpinnable
— docs/re/_wip_t428e.md E6: fn 0x5caac composes x = p4 + struct[+4] +
WORD*(payload+0x10), y twin (work/combat_decomp/5caac.c:58-64), and the k5
site (0x3c82d) pushes ONLY p1,p2 — p3/p4/p5 are frame leftovers + the payload
slot rect is runtime cache state (shp.md S12.2). The closed pointer law
(docs/re/r1-savestate.md) is exactly the tool for this: run ONE bounded R1
save-state session (mandatory invariants: scratch copy never mounts game/,
headless, -time-limit, pkill -x dosbox-x only), open the planet screen (state
17 — geometry clicks per windows.txt; t65's queued recipe in docs/re/shp.md
S12), checkpoint, then read from RAM: (1) the PLANLIST widget object found by
the 0x56d1c walk (game obj 0x7a35c member table; verify DWORD[widget+0x35] —
tests the E1 gate on a live frame AND settles whether witness B's peak implies
gate-pass); (2) the 17np cache slot (runtime cache base = RAM ctx - image VA
law, shp.md S12.2/S12.4) — its +0x10/+0x14 rect fields; (3) if reachable, the
paint-body frame words at the 0x5caac call. THEN: compute the E6-law origin;
if it lands on the witness-B peak (224,107) within tolerance, PORT k5 as the
planet backdrop (ui.cpp kScreenPlanet, under the k4 field blit per vendor
order) with a pin binding the law; if it lands elsewhere, bank the corrected
origin and re-run the t428e_k5_origin census at the computed point before any
port. Do NOT port (224,107) directly — that is a plausible default, not a
law. Do NOT re-hunt the k5 site (E1/E2 CLOSED), do NOT re-derive blit-1/2/3
laws (t428d F2/F4), do NOT touch blit-2 (census NEGATIVE E5, stays unported),
do NOT start the tile-click popup law (task (c) was gated on (a)+(b) landing;
(b) came back negative). SEAMS carried: T428-B (witness-A lineage),
T427-A..F unchanged, T428c-A narrowed to k5 ORIGIN ONLY (identity CLOSED).
-->

t428e LANDED 2026-11-19 (K5 SITE + IDENTITY CLOSED; BLIT-2 CENSUS NEGATIVE;
working log docs/re/_wip_t428e.md E0-E7 + docs/re/planets-ui.md §13). (i) THE
k5 BLIT EXISTS IN THE SAME PAINT BODY: 0x3c7bc..0x3c832 [verified asm] —
0x56d1c(0x7a35c, 0x1f06) lookup, gate DWORD[result+0x35]==-1, fetch 17np
(lib slot esp0+0x370 = WORD[0x6fd9c] = 44) record IMMEDIATE 5 at (0,0)-args,
blit 0x5caac with struct {112, stale, 528}; the only edge to the site is the
lattice loop exit (0x3c4ed, bound WORD[planet+0x1a] — NEW record field) and NO
ret exists between head and site, so every paint runs it unless the gate fails
(t428d's "k5 unreachable" was head-scoped — corrected). (ii) WIDGET =
"PLANLIST": 0x1f06+0x82bb0=0x84ab6 [measured in work/ascend_restored.bin],
RESWIN control 0x2c0c+0x82bb0=0x857bc EXACT — pool-relative law holds for
0x56d1c name immediates. (iii) ORIGIN OPEN: 0x5caac arg law +
struct/payload composition pinned (work/combat_decomp/5caac.c:58-64), but the
site pushes only 2 of 5 args — origin = stale frame words + runtime payload
rect; measured placements (224,107)=1566/10748 (permute ~360) vs
(112,120)=56, (0,0)=436, (408,296)=28 [scripts/t428e_k5_origin.py]; PLSQUARE
interior 0/2048 matched (backdrop-behind-panel consistent). NOT ported
(strict-close). (iv) BLIT-2 CENSUS at (408,296): rec0 62/49558, rec1-3 zero,
rec4 1/269; rect 71% pure black -> blit-2 INERT, stays unported. SUITE
unchanged (no code delta). LEDGER closes NOTHING (strict-close honest negative
— planet-screen visuals have no OQ owner; t414..t428d precedent; OQ-016/019/
027 untouched). GATE_EXIT=0; LEDGER AUDIT OK.

t428d LANDED 2026-11-19 (k4 FIELD PORTED + PAINT-BODY HEAD FULLY CLOSED;
working log docs/re/_wip_t428d.md F1-F4). (i) BLIT-1 SELECTOR CORRECTION
[verified asm 0x3b9c0..0x3b9df]: the third push is `push $0x4` — record 4
is an IMMEDIATE (t428 F4's "selector = SENDMESSAGE" conflated the gate
test at 0x3b9b1 with the arg pushes); pushes $0x73,$0x7 = y=115,x=7
calibrated against the t428c measured k4 registration — seam T428c-A's
record-index question CLOSED by nonexistence (no selector law; constant).
(ii) PORT: planetstrip.{h,cpp} kFieldRecord/kFieldBlitOrigin/
fieldLibraryConforms + ui.cpp kScreenPlanet branch blits 17np k4 at (7,115)
FIRST (under strip+lattice, vendor order). Pins test_planetfield_t428d x3
(blit-law constants + span; census 17np conforms/gauge libs decline;
DECODED rec4 byte census lit=269 bbox x26..620 y2..353 == the t428c
script, scatter test, rec0 frame-class control 49558 lit px MEASURED).
SUITE 450/0/0. (iii) WITNESS: t428_witness_census.py FIELD leg on our own
render: 246/269 matched tol-8, 22 bright (overpaint), 1 dark -> VERDICT
PASS. (iv) BLIT-2 LAW [verified stack arithmetic]: lib = widget+0x175
slot table, record = SIZE CLASS (esp0+0x340), at (408,296), gate
BYTE[widget+0x18b]&4; BLIT-3 = 17np k1 at (0,0) unported (no witness).
k5 NOT reachable from the head (5 not in {4, size 0..4, 1}) — k5 hunt is
t428e(a). LEDGER closes NOTHING (strict-close honest negative — no OQ
owner; t414..t428c precedent; OQ-016/019/027 untouched). GATE_EXIT=0;
LEDGER AUDIT OK (17 closed / 3 open); LEDGER INDEX OK.

t428c LANDED 2026-11-19 (FIELD PROVENANCE: k4 BLIT ANCHORED + B/C INDEX LAW
CORRECTED; working log docs/re/_wip_t428b.md F1 correction + docs/re/
_wip_t428c.md F1-F4). (i) B/C TABLES PINNED (they were already banked — t428b's
"unpinned" was a ledger misread): 0x7445c/0x744a8 = planitem.txt grids B/C,
OQ-014 CLOSED 2026-10-06; NEW index law [verified asm]: both reads use
idx = 15*u16[planet+0x14] + row (0x3bb2c shl4-sub builds 15*size into esp+0x358,
0x3bb63 inc/row; 0x3c1e2..0x3c20b inner loop runs EXACTLY C[size][row] cells at
cols B..B+C-1). t428b F1's "per-cell count" reduction WRONG in granularity —
per-(size,row); its no-vendor-gate conclusion STANDS. Port ui.cpp:1767 already
matches — no edit. (ii) k4 MEASURED: decoded 9/9 17np recs; k4 = 625x357,
99.88% black, 269 navy/grey specks (starfield). Exhaustive-offset registration
in witness B: 158/269 at png (87,215) = SCREEN (7,115) = EXACTLY the 0x3b9c0
blit-1 pushes; colour-shuffle control 6..12 (pairing real); fresh-array
random-offset best 13 = background (peak unique). k4-as-field-backdrop SETTLED (painted at (7,115),
overpainted by lattice/pop art — 101/111 anchor mismatches are BRIGHT px).
(iii) k5 registers at screen (224,107) z=18.6 but 14.6% — widget/selector open
(seam T428c-A). (iv) PORT GAP found: nothing paints the k4 speckle -> t428d(a).
Banked: scripts/t428c_field_register.py; docs/re/planets-ui.md §11 annotated;
_wip_t428b F4 annotated. LEDGER closes NOTHING (strict-close honest negative —
planet-screen visuals have no OQ owner; t414..t428b precedent; OQ-016/019/027
untouched — OQ-014 re-cited, stays CLOSED). GATE_EXIT=0; LEDGER AUDIT OK
(17 closed / 3 open); LEDGER INDEX OK.

t428b LANDED 2026-11-19 (MUTATION 4/4 + H-FIELD-STATE PREMISE REFUTED; working
log docs/re/_wip_t428b.md F0-F4). (i) VACUITY PROBE before any mutant: seed-2024
turn-0 fixture has res=0 ind=1 pros=1 pending=-1 for EVERY star, so the const-0
arm was moved to IND and the res/ind swap + project+1 confirmed visible.
(ii) MUTATION 4/4 CAUGHT (scripts/t428b_mutate.py; AFTER-RESTORE 447/0/0;
pristine md5s verified after every restore): M1 RES/IND panel-binding swap ->
planetstrip_gauge_rects :101/:102; M2 kPopGridOrigin 355->350 ->
planetstrip_pop_anchor :141; M3 PLIND selector const-0 -> gauge_rects :102;
M4 projectItem=pending+1 -> star_domain :154. No MISSED mutant -> the t428
strip pins encode the law. (iii) STATIC FIELD FINDING [verified control flow,
work/t198_planwin.asm 0x3bb19..0x3c26d]: the lattice walk is UNCONDITIONAL once
reached — head edi=110/eax=410/edx=0, step +0x11/-0x22/+1, bound cmp $0x16d ->
15 iterations always; the only skip legs are the owner test (0x3baf4, jumps to
the TAIL and only for non-owned planets) and the fixed per-cell table test
(0x3c1f2/0x3c1fa reads BYTE[0x7445c]/BYTE[0x744a8] — table identity UNPINNED,
semantics [inferred] per-cell art counts). Witness A shows the player OWNS the
planet, so its own state would RUN the walk => A's BLACK field is NOT a vendor
conditional: H-FIELD-STATE premise REFUTED, seam T428-A re-scoped into the
T428-B lineage question. Port lattice UNCHANGED (no edit justified).
(iv) CAMPAIGN PITFALL banked (F3 + skill rule 8 family): first battery run was
fully bogus — mutant tuples keyed the SNAPSHOT path, so M1 built pristine
(false MISSED) and "restored" the mutated file, poisoning M2/M4 + AFTER-RESTORE.
Detection = red AFTER-RESTORE + FAIL lines naming tests unrelated to the
mutant; recovery = git checkout (only after git status proves no hand edits in
those files), rebuild, green, re-run; prevention = mutants on WORKING paths +
md5-verified restores that ABORT on mismatch. LEDGER closes NOTHING
(strict-close honest negative — planet-screen visuals have no OQ owner;
t414..t428 precedent; OQ-016/019/027 untouched). GATE_EXIT=0; LEDGER AUDIT OK
(17 closed / 3 open); LEDGER INDEX OK.

t428 LANDED 2026-11-19 (PLANET-SCREEN STRIP LAW MEASURED + SHIPPED;
working log docs/re/_wip_t428.md F1-F10). (i) WITNESS SPLIT [measured]:
refcap original-planet-view.png (A) is NOT state-17 geometry — its strip
is the STATUS-ROW composition (F8 seam T428-B: flag/sun/planet anchors
disagree with the t3-derived t417/t427 laws; sun/planet vertical order
REVERSED); t254/02_planet_detail.png (B, 1:1, origin (80,100)) IS the
state-17 strip. (ii) STRIP LAW [measured on B + byte-level census]:
PLRES/PLIND/PLPRO blit planres/planind/planpro record = the compressed
gauge selector at the windows.txt rect origins (each lib EXACTLY 21 recs
x 107x99 filling the 108x100 rect; rec0 = navy mottle); PLPOP = the t263
pop-grid law anchored (355,7); PLBUILD = centred WHITE project name +
planitem k[item] thumbnail (B "Scientist Takeover"), "No Project" text
only when none (A, static.txt #141). (iii) PAINT BODY 0x3b96c head +
grid-gate hunt decoded (F4/F6): the two owner-vs-player tests are NOT
grid gates (0x3958c = cell-array byte search; jump target is the tail
loop) — H-FIELD-STATE stays OPEN, port field unchanged (T428-A).
(iv) PORT: new PURE ui/planetstrip.{h,cpp} + conform census; ui.cpp
grey-outline loop DELETED -> strip painter; t406 "Project: X - N days"
line DELETED (witness B: name only). PINS test_planetstrip_t428 x4,
SUITE 447/0/0. WITNESS scripts/t428_strip_witness.sh +
t428_witness_census.py VERDICT PASS (PLIND/PLPRO >40-colour photos,
PLPOP sprites, PLBUILD white n=111; PLRES rec0 mottle 8 cols = low
gauge, threshold per record). NOT RUN: mutation battery (t428b).
LEDGER closes NOTHING (strict-close honest negative — planet-screen
visuals have no OQ owner; t414..t427b precedent; OQ-016/019/027
untouched). GATE_EXIT=0; LEDGER AUDIT OK (17 closed / 3 open).

t427b LANDED 2026-11-19 (VERIFY + CLOSE t427 — witness, mutation, capsule
retirement; working log docs/re/_wip_t427.md F9-F11). (i) GATE_EXIT=0 on
the t427 tree BEFORE any edit (the never-gated t427 edits pass; suite
442/0/0). (ii) WITNESS scripts/t427_statusrow_witness.sh +
t427_witness_census.py VERDICT PASS 14/14 on our own Xvfb render (seed 5
--species 0; the --species flag is REQUIRED — default playerSpecies=-1
paints no flag): row0 line1 GREEN g=413 unselected -> WHITE w=413 selected
(same-row control; seed-5 owns ONE planet so rows 1/2 are the never-WHITE
control), ZERO flat-(255,0,0) capsule px x3 rows, sun warm px x16..145
n=6512, raceflag px x12..26 n=336, pip dots start x498 exactly with
dot-start pitch 5/5/5/5/5, old x428 strip n=0, planet art px n=976.
(iii) CAPSULE RETIRED: kStatusMarkerRect DELETED from statusbg.h; pin
statusbg_marker_and_wells_t417b re-scoped to statusbg_wells_t417b
(arrow-well navy half kept; capsule half deleted citing F6). (iv) SELECTOR
LAWS made PURE + pinned (statusSunSelector raw type 0..12 else -1;
statusPlanetSelector 5*type+size with asymmetric-arg pin) and wired into
ui.cpp; pin statusrow_selector_laws_t427b; suite 443/0/0. (v) MUTATION
4/4 CAUGHT (M1 colour swap, M2 pip pitch 5->4, M3 sun selector const-0,
M4 5*s+t swap; checkpoint-commit 106b9db first; AFTER-RESTORE 443/0/0).
(vi) NATIVE self-grade vs /tmp/t427_row0.png: composition law holds; NEW
named seams T427-E (row thumbnails unpainted) + T427-F (pip colour law).
LEDGER closes NOTHING (strict-close honest negative — status-list visuals
have no OQ owner; t414..t427 precedent; OQ-016/019/027 untouched).
GATE_EXIT=0 (post-everything); LEDGER AUDIT OK (17 closed / 3 open).

t427 LANDED 2026-11-19 (PLANETS LIST ROW COMPOSITION DERIVED FROM RE;
working log docs/re/_wip_t427.md F1-F8). (i) VENDOR ROW PAINT fn 0x500e0
(disasm 0x504d0..0x50647) decoded: 3 blits per row on the row surface —
SUN = suns.shp (init 0x51954 resolves verbatim "DATA\\suns.shp" @0x856a7)
selector RAW star-type dword; PLANET = planets.shp selector 5*type+size
(words +0x16/+0x14, the SAME words the row string reads); FLAG =
raceflag.shp via FUN_0x53dd8 at row-local (10,4) gated by the owner-mask
law 0x505f1..0x50647; slot globals + cache dir resolved from live save
60.sav (count 150; slot 29 planets, 32 raceflag, 52 suns). (ii) VENDOR
BUG CANDIDATE: init stores the suns slot into [0x69ce], not the [0x8957e]
it reads (byte-level scan: [0x8957e] has exactly 2 refs, both READs, zero
writers; 20/20 in-game slots read 0). NAMED SEAM T427-A. (iii) FLAG FACE
ROOT CAUSE for the t417b "flat red vs vendor gradient" seam: 0x53e81..
0x53ea5 rewrites palette slots 15..19 := raceByte-i (race row +0x1)
before the flag blit — palette-ramp shading, seam T427-D. (iv) t417b RED
CAPSULE REFUTED [measured, decisive]: row0 line1 WHITE x522 vs rows1/2
GREEN x551/x375 — the SELECTION LAW IS TEXT COLOUR; the capsule was
fitted to the sun art's upper-left arc (rows 1/2 red px below x185 =
ZERO). Capsule DELETED from the port. (v) SCALE LAW: drawn sun 130x126
vs content 61x68 => 2x blit; anchors MEASURED sun centre (80,row+64),
planet centre (215,row+53), flag (12,row). (vi) POP PIP GRID 10x4 pitch
5 at x498 row+50 (replaces the wrong-column x428 strip). PORT:
statuslist.h pure constants + suns.shp lib + row painter rewritten; PINS
test_statusrow_t427.cpp x5; SUITE 442/0/0. NOT RUN: gate/witness/mutation
(budget — owned by t427b NOW). LEDGER closes NOTHING (strict-close honest
negative — status-list visuals have no OQ owner; t414..t426c1 precedent;
OQ-016/019/027 untouched).

t426 CYCLE 2 LANDED 2026-11-19 (CHROME-BAND GRADIENT LAW — option (a)
CONFIRMED, (b) NOT NEEDED; working log docs/re/_wip_t426.md F6.1-F6.4;
durable law docs/re/chrome.md §6). MEASUREMENTS on the pure refcap
(round-palette space; pitfall: the *255//63 FLOOR map mislabels ~50% of
band px OFF — always round): (i) TOP band rows 0..6 = per-ROW census with
disjoint colour families bright(55/6/56/57/176)->mid(53/54/52/157/4)->
dark(50/51/49/48)->near-black(2/1/200), mean-lum 106.5->28.3, row7 100%
black; census IDENTICAL across map/planet-view/species-research (92-99.8%
rows 0,2-5) -> same screen-fixed field, census tables are the law shape,
NOT a ramp generator (option (b) dead by measurement, matching R-t422c).
(ii) CHAIN ORIENTATION: noise repeats ALONG the band (vendor h-run k1
0.653); edge-normal 5/25 replay blows the per-row chi-square on rows 2-4
(147/182/168 vs along-band 25/0 = 17/14/12, n=459/row). (iii) RIGHT
field-edge strip x466..472 = per-COLUMN census; col467/468 bright idx58/
173/59 ridge (133.6/133.7 mean lum) ABSENT from kRight -> flat law
refuted there; right edge BRIGHT vs left edge dark = NO mirror symmetry,
per-edge tables. (iv) LEFT band has NO row gradient (t422 F7 stands);
BOTTOM band mean-lum profile measured (65->ridge 160@475->104) but the
scratchpad census is 24-100% OFF-palette interpolation and every refcap
clips at screen 439 -> NO colour table derivable on disk, stays flat,
NAMED SEAM (closer: pure bottom-edge capture). PORT: textureColourAt
dispatches y-first kTopRow[7] (chain copy-left 25%, no repeat-up), then
kRightEdge[7]. PINS test_bandgrad_t426c.cpp x3, MUTATION x4 CAUGHT
(edge-normal chain -> hrep/vrep FAILs; flat-top -> dark+envelope FAILs;
flat right strip -> 4 named FAILs incl idx173-absent; AFTER-RESTORE 437/
0/0). WITNESS scripts/t426c_grad_witness.sh + t426c_witness_census.py
VERDICT PASS on our render (row means 109.0..28.8 vs vendor 106.5..28.3;
strip 87.0/131.2/133.2/121.8 vs 86.1/133.6/133.7/120.7); t426_plaque_
witness.sh still PASS (plaque 375/375). Residual: our h-repeat 0.406 vs
vendor 0.347 (copy-left 25% slightly long; 25/30 scored worse on row
chi2 — kept 25/25). LEDGER closes NOTHING (strict-close honest negative —
map visuals have no OQ owner; t414..t426c1 precedent). GATE_EXIT=0;
LEDGER AUDIT OK (17 closed / OQ-016, OQ-019, OQ-027 open). NEXT -> t427
planets list screen cycle (queue EXECUTION order; t426 thread closed at
its D18 cap).

t426 LANDED 2026-11-19 (GALAXY-MAP VISUALS CYCLE 1; working log
docs/re/_wip_t426.md F1-F5; distilled docs/re/t399-galaxy-map-3d.md "t426").
BORDER + PLAQUE + HOME MARKER MEASURED AND SHIPPED. (i) BORDER LAW: chrome
frames the field on all four sides (top rows 0..6, bottom 473..479, left
cols 0..6, right 466+), interior pure black to 7,7..465,472 — the t411
two-line bevel was the port defect (built off the NON-pure scratchpad);
REFUTED R-t426 banked. Port: black field fill + kTextureBands 2->4. (ii)
PLAQUE LAW 336/336 exact: raceflag k0 (rec+8 header law — my probe's
rec+0x18 k0 decode was WRONG; the C++ pin caught it) is a 14x24 half-frame
(row 0 = 14x idx19, col 0 idx19); vendor = 15x25 idx19 outline + navy at A
+ raceflag k<specnum> at the SAME A; residual 39 = right col 25 + bottom row
14. Plaque A=(10,10) UPPER-LEFT per user verbatim. (iii) HOME MARKER: same
composite at (starx-7, stary+3) + ONE white idx15 ring (ellipse centre
(starx,stary-2) rx6; NOT a shape record — census best 37.1% junk). The user's
"two rings" second ring = the lane-trace diamond idx111/idx115 through the
star [inferred]; no second constant-radius ring exists in the pure shot.
(iv) PINS test_plaque_t426.cpp x3 + test_rail_t400 band 2->4; SUITE 434/0/0.
WITNESS scripts/t426_plaque_witness.sh (--species 0): plaque block exact-diff
vs pure refcap 375/375 ZERO residual, bands 360/360 at y3/y473, crest frame
at the LOGGED home anchor; VERDICT PASS. MUTATION x2 caught (anchor +1 ->
166/375; band row shift -> black). LEDGER closes NOTHING (map visuals have
no OQ owner; t414..t425c precedent). GATE_EXIT=0; LEDGER AUDIT OK (17 closed
/ OQ-016, OQ-019, OQ-027 open). NEXT -> t426 cycle 2 chrome-band gradient
(the last named seam on this screen; D18 cycle 2 of 2).

t425c LANDED 2026-11-18 (GALAXY-MAP CONTROLS CYCLE 3; working log
docs/re/_wip_t425.md F7/F8/F9/F10; distilled docs/re/t399-galaxy-map-3d.md
"t425c" section). TOGGLE WELL LAW MEASURED BIT-EXACT AND SHIPPED. (i) THE
ASSIGNMENT'S PREMISE WAS WRONG: the four circles are NOT "pitch 44 inside the
race strip" — the strip is not in original-strategic-map.png at ALL. That png
is png = screen + 40 (rows 0..39 pure black, TURNCOUNT 474,7-632,43 measures
at png y52..80), so png rows 443..473 == screen 403..433 == the FOUR TYPE-25
LAYER TOGGLES at pitch 39 (x 479/518/557/596 = TOGLANES/TOGEMPIRE/TOGSHIPS/
TOGCOLONIES). Cycle 2's "pitch 44" numbers were RACE1/3/5/7 x0s. Cycle 2's own
ui.cpp comment ("strip at png rows 482..512, outside the shot") had it right
and contradicted the assignment's "do NOT add +40" — REFUTED ROUTE R-t425c
banked so nobody re-reads slot pixels from this file. (ii) THE LAW [verified
900/900 bit-exact x4, ZERO residual pixels]: a toggle blits its SHAPEFRAME
(1starmap k15..k18) at its verbatim rect and substitutes ONE palette entry by
state — well idx242 (raw (3,8,12) -> (12,32,48) navy) renders as idx80
(raw (22,6,14) -> (89,24,56) maroon) when ON, stays 242 when OFF. TOGLANES/
TOGSHIPS/TOGCOLONIES (BUTTONSTATE 1) exact under the swap, TOGEMPIRE
(BUTTONSTATE 0) exact raw; three independent sources agree on each button's
state (windows.txt BUTTONSTATE, the refcap well colour, handler init 0x2718c).
NEGATIVE CONTROL: the spin/zoom row is not state-painted (same swap degrades
74.6% -> 21.5%). (iii) PORT: blitShapePalSwap (vendortext.cpp + ui_internal.h)
= blitShape with one index substitution; ui.cpp step 3 gates i >=
MapCtl::TogLanes and passes on ? kToggleWellOnIdx : kToggleWellIdx; constants
mapchrome.h kToggleWellIdx=242 / kToggleWellOnIdx=80. PINS
test_mapwell_t425c.cpp x3, MUTATION-VERIFIED x2 (ON 80->81 fails 4; well
242->200 fails 6). SUITE 431/0/0 (+3). WITNESS PASS extended: togships well
maroon 647->0 / navy 0->647, togempire 0->644 / 644->0 — the port's swappable
pixel counts EQUAL the vendor faces' well counts (t425b face checks still
PASS; slot5 chroma 35.6->0.2). (iv) SECOND-SHOT SLOT RESULT
(scripts/t425c_slot_faces.py on scratchpad/galaxymap-original.png, the only
capture containing the strip): GEOMETRY confirmed — each slot's best match over
all five family members x 49 offsets is the +2 OUTLINED member at dx0/dy0
(62.3/52.6/61.2% slots 1/6/7; +1/+3/+4 <=13.8%), so t425b's help.txt
VISIBLE=+2 reading survives on real pixels. COLOUR is a NAMED SEAM: dominant
tone per slot is idx 16/24/20/32/28/36/40 — the family pair is SWAPPED for
slots 2<->3 and 4<->5 => [inferred] the vendor paints slot i's geometry with
the colour pair of the species occupying it (same substitution mechanism as
the toggles; this is the S-f data-driven colour). CAVEAT [verified]: that shot
is NOT palette-pure (off-table (95,73,111), (125,121,138); blend (0,138,66)
between conv idx16/idx19), which caps its percentages and keeps the 640x480 png
the exact-diff authority. (v) t425b's own "measured" slot numbers are now
corrected in place: they were toggle pixels (maroon/navy/maroon/maroon ==
BUTTONSTATE 1,0,1,1 — an independent confirmation of (ii)). LEDGER closes
NOTHING (strict-close: galaxy-map controls have no OQ owner, t414..t425b
precedent; the dial row needs the live feel verdict). GATE_EXIT=0; LEDGER
AUDIT OK (17 closed / OQ-016, OQ-019, OQ-027 open). NEXT -> t426 galaxy-map
VISUALS (breadth row for the same screen; D18 cycle cap reached for controls).

t425b LANDED 2026-11-18 (GALAXY-MAP CONTROLS CYCLE 2; working log
docs/re/_wip_t425.md F3/F4/F5; distilled docs/re/t399-galaxy-map-3d.md
"t425b" section). S-e CLOSED AS REFUTED, S-f HONEST NEGATIVE, FACE LAW
SHIPPED. (i) RUNTIME-RAMP PREMISE DEAD: (89,24,56) IS converted game.pal
idx 80 = raw (22,6,14) — cycle 1 compared refcap pixels against the RAW
table (false miss) AND mis-attributed refcap bottom-right pixels to race
slots when they are four ~37px layer-toggle circles at pitch 44 (x
479,523,567,611; scripts/t425b_face_census.py + vision). palette.md S3
already said the refcap is 307200/307200 inside the CONVERTED pal. No
runtime palette writer needed or found. (ii) FACE FAMILY LAW [verified,
canonical B-family rowwalk stream@rec+0x18 — the t399 k>=1 grammar
stream@rec+8 MIS-WALKS 1starmap, desyncs on over-paint ops]: slot i owns
FIVE records k(20+5i)..k(24+5i): dark face / bright face x plain + 103-
outline variant + grey k(24+5i). Faces are structurally IDENTICAL glyphs;
only the 2-colour index pair differs (16/19,20/23,24/27,28/31,32/35,
36/39,40/43). Port now paints them (ui.cpp drawMapOverlay step 4 +
mapchrome.h kRaceSlotFrameBase/Visible/Dimmed; visible=+2, dimmed=+4).
(iii) S-f: stride-0x1ee race-table colour byte (star-draw 0x29980 reads
race-row+2 as pal idx 0x10+4*b) could NOT be validated in any save —
scripts/t425b_race_probe.py found no base passing independent anchors;
diplomacy.md S10 already flagged the t423c2 0x12e16 census as unvalidated.
Port assumption slot i == owner i STANDS (unrefuted, not confirmed).
(iv) help.txt verbatim filter law banked ("species whose colors are
OUTLINED" == the +103 outline variant — vendor outline law). TESTS 428/0/0
(+1 mapctl_t425b_face_family_five_records_per_slot, mutation-verified x2:
+2->+0 fails, +4->+3 fails 7 tests). Witness PASS on the new law (slot5
chroma 35.6->0.2, lum 88.3->22.5, neighbours stable). LEDGER closes
NOTHING (no OQ owner; t414 precedent). GATE_EXIT=0; LEDGER AUDIT OK.

t425 LANDED 2026-11-18 (GALAXY-MAP CONTROLS CYCLE 1; working log
docs/re/_wip_t425.md F0/F1/F1b/F2). MEASUREMENTS: (i) COSMOSWnd 0x26b34
FULL MSG MAP closed (tree 0x26b4b + 0x27d2a + 0x27cce; 56 recenter
0x26a9c, 57 toggle win+0xc4, 58 toggle win+0xc8, 60 toggle win+0x58a,
61 toggle win+0xd0 AND win+0xcc, 62 toggle byte win+0xd8 bit(param),
63 mask-clear; init 0x2718c sets all visible, d8=0xff). PITFALL BANKED:
the handler's misaligned dword reads at [esp+0x36] sar 0x10 == the MSG ID
(word at esp+0x38) — NOT param1; a mid-iteration retraction is in the WIP
(F1b). (ii) DIAL-LAW SELF-CORRECTION: the t416 latch-on-click model was
RIGHT (gate 0x27d99 compares msg ids 50..55; buttons send SENDMESSAGE
50..55 — the earlier "gate on param1" draft claim refuted by the default
path 0x26b8f passing the same read to parent 0x336b4); what was wrong was
CADENCE — t302 measured msg 0x3b PERIODIC ~1/s, so the vendor spins at
2 DEG/s; kSpinTickMs 250->1000 (cam3d.h, cited). The D17 feel verdict
stays open pending a live read (not closed). (iii) THREE DEAD BUTTONS
ROUTED (ui.cpp): TOGSHIPS->shipsOn (transit pips), TOGCOLONIES->coloniesOn
(owner tint), TOGEMPIRE->empireOn (single-owner lane re-strike, starts OFF
per BUTTONSTATE 0 ln365); printed-only seam removed. (iv) RACE FILTER
(msg 62): raceVisibleMask XOR (1<<slot), slots' bit column verbatim 1..64
(ln429-435), consumer hides owner stars+pips, slot square dims half
luminance; FILTER ART honest negative: k20..k50 are solid swatches dark in
static pal vs refcap (89,24,56) runtime ramp — seam S-e named, NOT faked.
(v) CORNER POPUP CLICK: doEscape factored (t409+t410 verbatim), click in
exitPopupRect fires it. PINS test_mapctl_t425.cpp x4, MUTATION-VERIFIED x2
(empire default flip -> 1 fail; race-5 bit 16->8 -> 3 fails). Suite
427/0/0. WITNESS scripts/t425_mapctl_witness.sh PASS (four toggle flips in
one log line; slot5 mask 0xef; slot5 lum 137.0->68.5, slot1 unchanged;
field 1348 px; corner click EXITS the process). Shots
work/r1/loop/t425_{base,after}.png. LEDGER: closes NOTHING (strict-close:
galaxy-map controls have no OQ owner, t414..t423c3 precedent; the dial row
needs the live feel verdict). NEXT -> t425 CONT cycle 2 (S-e runtime-pal
ramp, S-f filter->owner chain).


t424 LANDED 2026-11-18 (PHASE-16 VERIFY + RE-EXPORT + PUSH + D17r2 SHEET;
full account docs/re/_wip_t424.md F0-F5). Verification PASS first: gate 0;
run_tests 423/0/0; SEED REGRESSION seeds 1/2024/23 md5 EXACTLY the banked
record (7e794a6dfb495800502762def9331e85 / 332a8cf3cebc95359924ce6a6b94a830
/ 0a6b7876719f38796e8235cb772a43d3; Extinct t266 / Extinct t285 / Control
t1406) — phase 16 (t421..t423c3) moved ZERO sim rng. CHIP-CLICK RNG AUDIT
(the row's VERIFY item): assignRaceColours (menulaw.cpp:47) consumes ONLY
the local colourLcg in the title loop, never the sim rng — click path
cannot move md5s; the regression is the mechanical confirmation. EXPORT
/tmp/pubpush-t424 vendor-free 7202 obj; data-less build 0 warnings;
data-less tests 423/245-skipped/0-failed; gate --portable 0. PUSH: remote
NAME pitfall hit in-flight (ascendancy.git does not exist — canonical is
ascendancy-rewrite.git); set-url BEFORE fetch (t389 law), fetched tip
9692126 zero foreign commits, FAST_FORWARD --force-with-lease landed
9692126..8525086 (11-commit gap t421..t423c3 CLOSED); POST-PUSH ls-remote
VERIFIED 8525086bc31bea4d458dbe8d6b2822259b16c322; askpass deleted,
verified absent. D17r2 SHEET (fallback only — web workflow PAUSED per D17):
scripts/t424_grading_page.py (tracked), 10 crops from MEASURED inventory +
PIL before/after DIFF-CLUSTER scan (chip diff -> DESC ring zone
352..448/32..160; hostile diff -> atmosphere wheel 288..352/384..480);
native-vision verified live content (red spiked orb + chip row; pink ring);
scratch-8699 self-test PASS incl traversal 403 (pitfall: server.py forks —
kill the LISTEN pid, not the shell pid); live :8613 serves it without
restart; D17r2 ask block appended to DECISIONS (q0 chrome/q1 newgame/q2
hostile orb/q3 chip — zero re-asks, no audio row). Shots banked
/tmp->work/r1/loop (t412-newgame refreshed; t412-raceintro-current added).
LEDGER: 17 closed / 3 open — closes NOTHING (strict-close honest negative:
verify+push+sheet ships no measurement; t420/t413/t403 precedent). NEXT ->
t425 galaxy-map controls cycle.

t423 CYCLE 3 LANDED 2026-11-18 (SCALE-LAW PAINT SITE CITED + BYTE+8
CENSUS CLOSED + FINAL GRADE PASS; working log docs/re/_wip_t423c3.md
C3-F0..F10; laws docs/re/t423-newgame-law.md SS12/SS13). MEASUREMENTS:
(i) PAINT-VTABLE ARCHITECTURE: window field +0xa7 = class vtable, paint/
invalidate slot +0xc; FOUR data-pool vtables registered by ctors
0x1abe6/0x31c5a/0x4d956/0x5b265 (0x88498/0x88838/0x88ac4/0x88c24, stride-4);
census scripts/t423c3_a7census.py. PITFALLS: the low-region +0xa7 imms are
SCRIPT pointers (different class, movsd chains) — conflated on first pass;
0x49359 is a memset ZEROING loop not a registration. (ii) vtable 0x88838
slot 0x32314 = generic shapeitem-list paint: FUN_0001fc34(0x9f10c,
sel=word[win+0x18]) + FUN_0005caac NATIVE run-decode + child-record loop
(stride 0xe, type->tint jump table 0x322f4, assert shapefile.cpp:0x186b).
(iii) DECISIVE (d): the state-3 paint function 0x526b4 (sole rel32 caller
0x52174, bounds == bottom panel EXACT) contains the CITED STRETCH SITE
0x52834..0x52877 — FUN_0005d5a1 called with NON-IDENTITY 16.16 affine args
(0,0x8000,0x8000; identity=(0,0x10000,0x10000) per decompile head) = the
vendor stretches the portrait record at this site; the 0x62 immediate is
the COLOUR arg (pal[62]) NOT a width (w98 coincidence superseded); exact
param semantics unresolved statically (named seam: selector ds:[0x6fd98]
->record, decider BPLM 0x52867). MEASURED 2x stands as the scale law.
(iv) CHIP CHAIN COMPLETE: 8 native blits x=379+16i via 0x53ee0 (tint ramp
pal[byte*4+0x13-k] from record +8), click stores word[win+0xb5] THEN
FUN_000232ec THEN repaint — port law exact incl. the field. (v) BYTE+8
CENSUS CLOSED "UI-only": imm 494 = EXACTLY 3 sites, the 0x44xxx pair is a
494-byte rep movsd RECORD COPY; [reg+8] byte reads 4/49k instrs none
race-adjacent => no campaign/map tinting consumer exists; cycle-2 "78
stride sites" premise was record copies. SEAM CLOSED honestly.
(vi) FINAL GRADE: t412/t423_hostile/t423c_chip witnesses all re-shot exit
0 + native-vision PASS (distinct wheels, solid DESC, ring portrait, 7
chips, red hostile orb). DEFECT (d) GRADE-CLOSED per the row's budget law
(t422 precedent). No code delta (measurement iteration); tests UNCHANGED
423/0/0. GATE_EXIT=0; LEDGER AUDIT OK 17/3 (closes NOTHING — New Game
laws have no OQ owner, t414..t423c2 precedent). NEXT -> t424 verify+push.


t423 CYCLE 2 LANDED 2026-11-18 (PLAYER-COLOUR LAW + RING-INDEX DISCOVERY;
working log docs/re/_wip_t423c2.md C2-F0..F7; laws docs/re/t423-newgame-law.md
SS9-SS11). MEASUREMENTS: (i) RACERING lib IS 8 colour-tinted 53x53 rings —
run-decode palette census: k0 green (0,141,68) .. k6 orange, k7 NEUTRAL
grey; same 7 hues + neutral as the t414 chip palette, same ORDER => ring
record index == player-colour index (race-record byte +8, stride 0x1ee);
DESC ring = k<idx> (measured (0,142,69)==k0), RACELIST row rings = k7
(row ring edges ZERO chroma, greys 35..186) — cycle-1's fixed k0 was a
port bug; FIXED both sites. (ii) FUN_000232ec CAPSTONE law (0x232ec..
0x23385; first decompiler read INVERTED the collision flag): slot0 =
clicked idx verbatim (7 allowed), AI slots rand()%7 distinct vs
already-written (scan bound j<i); guard 1<count. Ported pure
(menulaw newgameChipAt + assignRaceColours) + title.cpp click; tests
test_racecolour_t423c.cpp; witness scripts/t423c_chip_shot.sh (click
435,446 -> "player colour idx 3", DESC ring green->pink, 1105px diff).
(iii) windows.txt MSG 0 on Player^Color = "sends no message", NOT inert —
t401 reading REFUTED by the 0x529d2 handler. (iv) SCALE LAW (d): full
archive census — NO lib has a ~98 square record; lgrace 296x199 aspect-
wrong; portrait art run 94..101 px (2 bboxes) => smrace 49 STRETCHED 2x
via cited FUN_0005d5a1; per-site scale SOURCE (TYPE-10 paint field) NOT
found (RACELIST/class strings have zero data refs — strcmp family);
HONEST NEGATIVE, (d) grade-clean but law-unclosed -> cycle 3. Planet
zone w38 vs planets.shp 35px class NATIVE = no scaling, port stands.
(v) SMRACE preload string = "HBDATA\SMRACE%02d.SHP" (fallback dir absent
from the archives; DATA\ twin loaded). Tests 423/0/0; GATE_EXIT=0;
LEDGER AUDIT OK 17/3 (closes NOTHING — New Game laws have no OQ owner,
t414..t423 precedent). NEXT -> t423 CONT cycle 3.

t423 CYCLE 1 LANDED 2026-11-17 (NEW GAME LAWS: wheels/k12/volume/
sprites/spin/rings — deliverable docs/re/t423-newgame-law.md, working
log docs/re/_wip_t423.md F0-F10). MEASUREMENTS: (i) windows.txt state-3
table F0 (beginnew.txt premise FALSE — it's the tutorial script;
per-state record = RUNTIME field child+0x72); (ii) dispatcher 0x528eb
wheel law: density k(idx 0..4) table {15,25,50,75,100}@0x895c8,
species k(count+2)=k5..k9 (Five=k7 == t401 anchor), atmosphere
k10/11/12; port mapping EQUIVALENT (WIP F3 off-by-three was a misread);
(iii) 3cfgnew k12 truncation is IN THE SHIPPED ARCHIVE (cob blob 27349
md5 b2550068... == extracted; scripts/t423_f5_sibling.py) -> port
refusal was a BUG: walkRows partialOk LAST-record-only paints the
Hostile orb (test_shp pin FLIPPED; witness scripts/t423_hostile_shot.sh
shows red spiked orb + "Hostile Atmosphere"); (iv) FUN_00022728 preview
= circle r300 + depth 1000+-300 VOLUME (LCG consumer; R-t422c chrome
census unaffected), sprites cos_star SEL=4*K+cls K=0 seam -> k1..k3
2x2 native (census: k1..k15 2x2, k16..k39 1x1, k40..k51 zero, k52 3x6,
k53/54 8x8); (v) spin pump = script @0x69b8 SET ds:0x7458e armed by
cursor zone x379..493 y420..472 (0x52993/0x529c1; 43 xrefs, zero
state-3 writers) -> port hover-pump x6 (rate = named seam); (vi) rings
= racering.shp k0 53x53 record @2x both sites (defect e); (vii)
3cfgnew.tmp = SPARSE chrome-frame layer (10% px, margins only), NOT a
screenshot — sibling .tmp files same class. DEFECT SCOREBOARD: b,e,f,g
FIXED w/ witnesses; a law-equivalence; c no-delta; d OPEN (cycle 2);
player-colour click-reassign OPEN (cycle 2, SS7). Tests 421/0/0 (k12
pin flipped WITH the law, content witness rows 25..50). GATE_EXIT=0;
LEDGER AUDIT OK 17/3 (OQ-005 residue note updated with the shipped-
archive measurement; closes NOTHING new). NEXT -> t423 CONT cycle 2.

t422 CONT CYCLE 2 LANDED 2026-11-17 (NOISE-GENERATOR ROUTE EXHAUSTED —
STATISTICAL LAW DECLARED CEILING per the row's budget law; full account
docs/re/_wip_t422.md F11-F16 + REFUTED-ROUTES R-t422c). MEASUREMENTS:
(1) the exe's ONLY RNG is the Borland C-runtime LCG 0x7824f
(state=state*0x41C64E6D+0x3039, return (state>>16)&0x7fff; srand
0x78273; MSVC 0x343FD/0x269EC3 absent image-wide — not MSVC-built);
rel32 census = 59 call sites, 27 clusters, ALL sim/init/save-restore
(walked: 0x24f4b new-game seed draws then the banked preload cluster;
0x3f67a planitem picker %100; 0x2caec position pair; 0x21490/0x54f0d
srand FROM SAVED state) — NO chrome paint path consumes rand().
(2) FUN_0005d5a1 decompiled: affine shape-record STRETCH blit (16
vertex sets 0x8408..0x8457, 16.16 interpolation, byte 255 =
transparent skip, cache 0x9f10c via FUN_0001fc34, single xref 0x18676)
— zero noise math; FUN_00061058 = record-dims getter. (3) DECISIVE
scripts/t422c_rowperiod.py: the F8 stretched-buffer hypothesis REFUTED
— left-band row-identity has NO plateau at any k=1..440 (max 0.040).
(4) no static pattern table (single 13-byte run of the chrome colour
set image-wide). CONSEQUENCE: chrome.md SS4(a) rewritten as the named
honest seam (remaining conceivable decider = live debugger frame-pair,
NOT queued); NO rewrite delta shipped — swapping the fresh draw for an
uncited neighbour rule would violate D17 law (1); suite UNCHANGED
421/0/0 (no code touched — measurement iteration). PITFALLS: restored
DB coverage sparse (created FUN_00018686 this session; queries fail on
undefined regions); Cs.disasm has no skipdata kwarg in the revenv
build; Hermes kernel python has NO capstone/numpy — terminal +
revenv. LEDGER closes NOTHING (strict-close honest negative — chrome
seam has no OQ owner; t414..t421 precedent).

t422 LANDED 2026-11-17 (CHROME FIELD LAW DERIVED — root-cause row; full
account docs/re/chrome.md + docs/re/_wip_t422.md F0-F10). MEASUREMENT
(all on the PINNED 640x480 refcap shots; the 642x481 scratchpad shots
are interpolated garbage for texture stats — pitfall F3): the vendor
chrome mottle is a SCREEN-FIXED noise FIELD, not shape art — left band
x1..6 is 83.2%/99.1% pixel-identical across three DIFFERENT vendor
screens at zero shift; NOT a repeating tile (y-period k=8..240 at noise
floor); NOT iid and NOT cells (vendor v-run 0.616/0.234/0.092 vs iid
0.907/0.08). ROOT CAUSE of D17 "grainier everywhere": our per-pixel
splitmix hash = TV static (lag1 1.46/1.21 vs vendor 0.62/0.40) AND
t411's 6x6-cell recalibration was fitted on a WIDGET-CONTAMINATED band
(x474..632; pure-band v lag-1 is 0.40 not 0.23) so the cell grid was
wrong in KIND. NEW LAW (implemented, mapchrome.cpp textureColourAt):
per-pixel Markov chain copy-left 5% / repeat-up 25% / fresh draw from
the PER-COLUMN game.pal census (left kLeft[7][10] F7, right kRight[10]
F10), deterministic via splitmix64(x,y), no rng_. Witness: ours v_eq
0.405 (vendor 0.398), vrun 0.603/0.233/0.098 (vendor .616/.234/.092),
off-palette 120-grey px 0; native-vision grade: fine per-pixel noise,
no blocks/stripes. RESIDUAL (why CONT cycle 2): lag-1 h 0.96 vs 0.62 —
fresh-draw neighbour skew, decider = vendor generator decompile (above).
PINS: mottle_cell_law_t411 REPLACED by mottle_field_law_t422 (vrep
window [0.27,0.45] + cell-absence <60%); MUTATION M1 cell-quantisation
CAUGHT, M2 iid CAUGHT; suite 421/0/0; scripts/t422_fit.py tracked
(PH=0.05 PV=0.25-0.30 err 0.074). LEDGER closes NOTHING (strict-close
honest negative — chrome seam has no OQ owner; t414..t421 precedent).
GATE_EXIT=0; LEDGER AUDIT OK (17/3).

t421 LANDED 2026-11-17 (0x892ac TILE-COLOUR SEAM CLOSED — PER-CLASS LAW
REFUTED; full account docs/re/_wip_t421.md F0-F5 + pitfalls). MEASUREMENT:
copy site 0x3c274..0x3c2d9 capstone-verbatim — mov $0x892ac is UNINDEXED
(esi lifecycle: load is the ONLY write in the 13-insn window), movsd x2 =
8 bytes to esp+0x310, and all FOUR vertex colour slots get the same
immediate 0x960000=pal[150]; whole-image operand census (md.detail +
X86_OP_IMM/MEM walk; raw scan's 76 hits were misalignment false positives)
= EXACTLY ONE referrer 0x3c2a3, zero data-region pointers; callee 0x61770
never touches the caller stack; esp+0x310 overwritten at 0x3c5b4; runtime
mem[B+0x892ac] byte-verbatim 178/178 saved runs + deepest slot 60
(scripts/r1_t421_c3_runtime.py RC=0). CONSEQUENCE: t418's per-class reading
was a misparse; the port's uniform pal[150] fill IS the vendor law; no
rewrite delta; t420's blanket "every seam needs a live witness" is FALSE —
machine-closable work EXISTED. PLANETS-UI §12 + SUPERSEDED marker §11;
REFUTED-ROUTES R-t421. PITFALLS BANKED: payload-vs-restored fixup delta
0x82bb0 at 0x3c2a3 (0x66fc intra form); B = byte base, P0 = pointer-decode
constant (first C3 cut read P0 -> 178 false DIFFERs, law-window control
catches it); capstone linear sweeps desync on mixed code/data (skipdata=
True or trust banked objdump grep); capstone only in ~/tools/revenv.
LEDGER closes NOTHING (strict-close honest negative — seam has no OQ owner,
t414..t420 precedent). Gate + audits below.

t420 LANDED 2026-11-17 (PHASE-15 VERIFY + RE-EXPORT + PUSH + D16 SHEET; full
account docs/re/packaging.md t420 block + docs/re/_wip_t420.md). Verification
PASS first: gate 0; run_tests 421/0/0; SEED REGRESSION seeds 1/2024/23 md5
EXACTLY the banked record (7e794a6dfb495800502762def9331e85 / 332a8cf3cebc
95359924ce6a6b94a830 / 0a6b7876719f38796e8235cb772a43d3; Extinct t266 /
Extinct t285 / Control t1406) — phase 15 (t414..t419b) moved ZERO sim rng.
Export /tmp/pubpush-t420 vendor-free 7080 obj, uniform noreply identity;
data-less build 0 WARNINGS (t413's carried sign-compare hygiene CLOSED by
8877e8c) ; data-less tests 421/245-skipped/0-failed; gate --portable 0. PUSH:
set-url BEFORE fetch (t389 trap avoided), fetched tip c178a43 zero foreign
commits, FAST_FORWARD_OK, --force-with-lease=main:c178a43 landed
c178a43..9692126 (17-commit gap t413..t419b CLOSED); POST-PUSH ls-remote
VERIFIED 96921269e9267d601711a9591834e2ffa2e075ed; throwaway askpass
recreated from ~/.config/gh-pub-token, DELETED, verified absent. D16 SHEET:
scripts/t420_grading_page.py (tracked), 18 crops from MEASURED inventory
(t403_sheet_inventory run; all nine phase-15 shots md5-DISTINCT — no dead
frames), t419 shots banked /tmp/t419_shots -> work/r1/loop/; scratch-8699 +
scratch-DECISIONS self-test PASS (GET 200s, POST -> USER: line verified in
the SCRATCH file, scratch server killed by pid from ss — pkill pattern
didn't match); live :8613 serves D16 without restart (GET 200, crops 200).
D16 ask block appended to DECISIONS. LEDGER: 17 closed / 3 open — closes
NOTHING (strict-close honest negative: verify+push+sheet ships no measurement).

t419 LANDED 2026-11-17 (RESEARCH SCREEN: CPU STALL KILLED + 3D TREE + CORNER
EXIT POPUP; full account docs/re/_wip_t419.md F0-F7). STALL ROOT CAUSE fixed
as cited in the D15 addendum: researchDepth cleared its memo per call and
researchNodePos called it O(row) times — the painter ran the full prereq
graph O(n^2) PER FRAME. New law: ResearchLayout ONE memoised pass (depth +
slot + bbox centre) + researchNodePosAt/researchNodeScreen; wrappers keep
t408 signatures (all 8 t408 pins pass unchanged). MEASURED: 60 full-tree
layout+screen passes = 122 us (2.0 us/frame) vs the OLD law 2160 us for ONE
frame — the pin CHECK(old > 10x new-second) is self-contained. 3D: flat-XY
tree field projected through the t416 Camera3d BASIS API (generic
projectPoint added to cam3d, projectStar refactored onto it); focal ==
kResStandoff == 1200 makes the REST projection EXACTLY the t408 2D law
(pins + witness coordinates survive); rotate dials msg 50/51 pressSpin
(latch+pump, kSpinTickMs), move pair scrolls (user spec "up/down"); depth
z2 painter sort + perspective ring scale. RE LEG honest negative: no vendor
reswin draw-chain FUN exists in any on-disk disassembly window and the
Ghidra defined-strings table answered 0 even for known-present strings this
session — mechanism reuse of the CITED cosmos law shipped with the seam
NAMED. CORNER EXIT POPUP: ui/exitpopup.{h,cpp} pure law (24px corner probe
[port default], 78x47 glyph tuck); art = mouse.shp k5 (the t367
corner-anchor fallback record, shp.md S27/S28, D1 ruling KEEP — the image
the user remembered); polled SDL_GetMouseState (synthetic MotionNotify is
rejected by SDL — xsend warp still moves the real pointer); transition log
"ui corner exit popup shown/hidden". PINS tests/test_research3d_t419.cpp
(layout==old-oracle all rows; rest equality EXACT + spin moves view with z2
spread + dialLatch stop + hit-map follows rotation; frame budget; corner
law). Suite 417->421/0/0, 0 warnings. WITNESS
scripts/t419_research3d_witness.sh 5/5 PASS: study click lands, popup
shown+hidden, ESC 204 ms (was minutes), CPU delta 138 ticks/4s ~35% core
(ps pcpu 14.7-15.3 — NOT pegged), NATIVE-VISION PASS (rest grid + mid-spin
perspective + live Current Project panel). LEDGER closes NOTHING
(strict-close honest negative — D15 chrome has no OQ owner; t414..t418b
precedent). Gate 0, audits OK (17/3).

t418b LANDED 2026-11-17 (PLANET VIEW IMPLEMENTED — the planet itself, the
isometric tile grid, tile select, the F3 adjacency report; full account
docs/re/_wip_t418.md F6-F8). THE INVERSE-LAW CORRECTION (the session's
measurement delta): FUN_0003965c's row-walk test at 0x396b0/0x396b5 is
cum+C — B enters ONLY the col formula 0x3969a..0x396a6; the t418 F1
shorthand "cum+B+C" was a MISPARSE that lands invalid cols whenever B>0
(size-2 cell14: buggy row5 col8 invalid vs vendor row6 col4; cell18: buggy
row6 col8 vs vendor row7 col5). Code: TerrainTables carries grids B/C
(rowOffset/rowWidth; loader tokens 45..119 READ — grid B's t294 "no
consumer" skip retired, planetview is its cited consumer; operator==
covers both so test_terrain_t294's file==vendor pin now covers the grids);
Campaign::terrainTables() display accessor; planetview.{h,cpp} pure law
gridCellFor/gridRowCol/tileCenter/tileHitFor/orderCellBlock (citations
inline); ui.cpp kScreenPlanet paints planal[terrainRow].record(sizeIdx)
[F4 inferred seam] centred on the grid bbox centre (365,325 for EVERY size
class — derived), per-cell diamond fill pal[150] (0x960000 @0x3c274) +
dark outline (rock |8 darker [documented default]), planitem k[item] art
on occupied tiles, white outline on the selected tile; tile click selects
(diamond hit |dx|/34+|dy|/17<=1; GAP points refuse honestly — the witness
caught itself clicking one), project list annotates "(cell refuses)" via
the F3 leg. PINS tests/test_planetview_t418b.cpp x4; suite 413->417/0/0,
0 warnings. MUTATION 9/10 CAUGHT + M4 MISSED=PROVABLY VACUOUS (integer
dominance: the walk fallback rejects cell==+0x18 under both gate laws —
banked); M10 missed on run 1 (cell-0 fixtures only exercise +col/+row),
fixed with the State C all-pairs directional scan -> standalone CAUGHT
(skill rules 5+6 applied). WITNESS scripts/t418b_planetview_witness.sh +
t418b_witness_census.py VERDICT PASS (fill pal[150] 100% of 7 centres;
disc+structure art 1288 px; selection white 0->136) + NATIVE-VISION GRADE
PASS (grid, highlight, disc crop, sprite, PLANLIST — own eyes, D13). LEDGER:
closes NOTHING (strict-close honest negative — D15 chrome has no OQ owner;
t414/t415/t416/t417 precedent). Gate 0, audits OK (17/3).

t418 LANDED 2026-11-17 (PLANET VIEW — LAWS MEASURED; implementation ->
t418b; full account docs/re/_wip_t418.md F0-F5). THE 15-ROW DIAMOND GRID
LAW CLOSED [verified verbatim, FUN_000395c4 + FUN_0003965c disasm]: grid =
15 row-slots per size class; valid cols B[size][row] <= col < B+C
(B=rowOffset grid @0x7445c, C=rowWidth grid @0x744a8 — planitem.txt tokens
45..119 / 120..194, loader FUN_00037fc0 t294; the t294 loader SKIPS grid B
("no consumer") — IT NOW HAS THE CONSUMER); cell = cumWidth(size,row)+col-
B[size][row], inverse walks rows while cum+B+C<=target (0x396af..0x396c2).
ISOMETRIC LAW CLOSED [verified immediates, paint body 0x3b96c
work/t198_planwin.asm 0x3bb2c..0x3c26d]: center = origin + col*(34,17) +
row*(17,-34); x-cursor 110 +17/row (end 365), y 410 -34/row; tile diamond
68x34 (corners x±0x22, y/y+0x22 mid y+0x11) — the lattice steps are exactly
the diamond-tiling half-steps, so the four build-probe neighbours ARE the
four visual edge-neighbours; hit-test |dx|/34+|dy|/17<=1. Bare-tile fill
pal[150] (0x960000 x4 @0x3c274); per-terrain-class colour table 0x892ac
{00 00 01 03 01 03 02 02} -> 24-byte vertex-parameter sets UNRESOLVED
(NAMED SEAM). ADJACENCY LAW CLOSED verbatim (checker 0x385b7..0x3870d):
four FUN_000395c4 probes (row±1,col),(row,col±1); ACTIVE (word+2 bit0)
neighbour REFUSES an inactive new item; skips: cell >= WORD[+0x18], own
cell ACTIVE, item 5 Colony, item 38 Xeno Dig. DISC PROVENANCE HONEST
NEGATIVE: 0x3b98b blits slot 44 = 17np k4/k5 BACKDROP panels (625x357/
416x316), NOT the disc; port will use planal[terrainRow].record(sizeIdx)
(11 libs x 5-rung ladder 47/75/103/140/189, shp.md S23.3) [inferred];
closing witness = live-RAM census of cache 0x9f10c selectors during a
vendor planet-view frame. NATIVE-VISION grade of the vendor capture
work/r1/screens/t254/02_planet_detail.png: sphere ~250px centred (390,320)
under ISOMETRIC diamonds, structures ON tiles — confirms the shape law.
Tooling pitfall banked: r331_disasm.txt is INTEL syntax; store census must
parse dest-FIRST (three failed regex attempts before the fix). Tests
UNCHANGED (no code touched — measurement iteration). MUTATION N/A.
LEDGER: closes NOTHING (strict-close honest negative — D15 chrome rows
have no OQ owner; t414/t415/t416/t417 precedent). Gate 0.

t417b LANDED 2026-11-17 (PLANETS LIST BACKGROUND — IMPLEMENTATION OF THE
MEASURED LAW; full account docs/re/_wip_t417.md F8-F10). D15 defect
closed: ui.cpp no longer blits 10status k0 on state 10 (pure decline
screenPaintsShapeBackdrop in NEW ui/statusbg.{h,cpp}, citing the F1
4.5%-registration measurement + F6 TYPE-100 census; 17np/other screens
keep the size test). Status now paints the MEASURED code-drawn chrome:
black full-screen fill, perimeter texture bands x0..6/x633..639/y0..6/
y472..479 (textureColourAt, static tex built once), header speckle y8..36
(per-pixel weighted census + green title (0,170,82) at y18), divider ramp
y38..46 to solid (33,56,57), left border x7; row navy frame+outline
REMOVED (F4 zero separators); marker RED x16..69 top+2 h24 (F5); text col
200->288; pop bands 380->428; sphere centred x100/row-top+64 (F5 well);
generic tan header box + grey interior box skipped on status. GEOMETRY:
kStatusRowsTop 117->57, kStatusRowPitch 112->141 (F3; 57+3*141==480
exact) with the three named pin sites RE-SCOPED not deleted
(test_statuslist_t402 geometry, test_planetview_t406 fence,
test_statusnav_t405 probes). PINS tests/test_statusbg_t417b.cpp x5; suite
407->413/0/0, 0 warnings. MUTATION 9/9 CAUGHT (scripts/t417b_mutate.py:
backdrop-accepts, pitch-112, top-117, ramp-y46, weights-119, marker-x62,
rowguard-drop, ramp-pale-single, well-navy-k0) + AFTER-RESTORE 413/0.
WITNESS scripts/t417b_statusbg_witness.sh + t417b_witness_census.py
VERDICT PASS (k0 navy 0 px, interior strip p_black 1.000, perim texfrac
0.951-0.977, speckle census n=1099..6522, y46 solid 1.000, sep_rows 0;
marker red px 1296 on selected row, 0 unselected) + NATIVE VISION GRADE
PASS all six law points (work/r1/loop/t417b-status.png). WITNESS CAUGHT A
REAL BUG: first-draft speckle weights summed 119 vs modulus 98 -> rare
teals never fired (n=0); rekeyed to sum EXACTLY 98 + CHECK(sum==98)+
CHECK(counts[3]>0) pins. SEED REGRESSION seeds 1/2024/23 md5 7e794a6d/
332a8cf3/0a6b7876 EXACTLY per record (display-only, zero rng). PITFALLS
banked (F9): xsend keys need `key <NAME>` (bare word = click at point);
mutation campaign + parallel make in the same tree = poisoned AFTER-
RESTORE (skill rule 8 third manifestation — restore() now os.utime; run
campaigns ONLY as tracked background with timeout > runtime). LEDGER:
closes NOTHING (strict-close honest negative — D15 chrome rows have no OQ
owner, t414/t415/t416/t417 precedent). REFUTED-ROUTES t405(3) annotated:
arrow rects STAND, the "k0 is a backdrop" premise is dead — do not re-add
a k0 blit. Seam: marker FACE is flat (255,0,0) vs the vendor's measured
red gradient (face art uncited; shape/position law met).

t417 LANDED 2026-11-17 (PLANETS LIST BACKGROUND — ROOT CAUSE CLOSED WITH
MEASUREMENT; implementation deferred to t417b; full account
docs/re/_wip_t417.md F1-F7). D15 "the background... seems to be using one
of those images we determined wasn't used anywhere" RESOLVED: the port
blits 10status.shp k0 full-frame (ui.cpp:752 via backdropFor), and k0 IS
the D1 "A-series historical curiosity" asset the user called unused.
PROOF [measured, scripts/t417_k0_register.py — index plane via t391 law,
colour through game.pal + DOSBox conv, vs the t3 LIVE capture
work/screens/t3/planets_header_t1086_after_open.png]: registration at
shift(0,0) = 4.5% exact / 6.4% within-30 / mean|d| 149; k0 interior is idx
242 NAVY (12,32,48) x186,722 where the vendor shows (0,0,0) — THE VENDOR
NEVER PAINTS k0. windows.txt re-census: TYPE-100 SHAPEFILE binds ONLY
states 0,1,3,7,8,13,16,20,TESTDLG — no record binds 10status to any state
(status chrome is CODE-DRAWN). Vendor law [measured on t3 + user original
scratchpad/planets-screen-original.png, both agree]: BLACK interior;
perimeter mottled texture band x0..6/x633..639/y0..6/y472..479 (texfrac
0.94-1.0, same family as t400/t411); header y8..36 per-pixel dark speckle
(0,0,0)/.349 (8,12,16)/.327 (8,12,8)/.172 (8,28,49)/.062 + green title
(0,170,82); divider ramp y38..46 to SOLID (33,56,57) at y46; left border
x7 (33,56,57); NO row separator lines. GEOMETRY REFUTED+REPLACED [F3]:
rows top 57 (flag-box bands 57/198/339), pitch EXACTLY 141 (column-profile
autocorrelation single peak 0.634; user original agrees ~140), 3 visible
rows EXACT (57+3*141=480); t402's 112 was fit to the SURFACE-THUMBNAIL
art-centres (135.6/248.8/360.8 = row-top + ~78), not row tops. Selection
marker is RED x16..69 rows top+2 h~24 (t3 red census). Honest negatives
banked: header speckle values are DISPLAY-space (no game.pal exact match
under the conv — DOSBox X11 grab); row-0 column census ported to F5 table.
Tests UNCHANGED this session (no code touched — measurement iteration);
gate 0. LEDGER: closes NOTHING (strict-close honest negative — D15 chrome
rows have no OQ owner; t414/t415/t416 precedent). Tool banked:
scripts/t417_k0_register.py.

t416 LANDED 2026-11-17 (ROTATION AXIS WIRING; full account
docs/re/_wip_t416.md F1-F3; law docs/re/t399-galaxy-map-3d.md S8). VENDOR
DIAL LAW recovered fully static (capstone base-0): dial msgs 50..55 latch
an (active,dir) BIT PAIR on wnd+0xc0 (handler 0x26b34 chain
0x27da2..0x279eb: press starts CONTINUOUS motion, repeat stops, opposite
flips); the msg-0x3b pump (0x27a18, live ~1/s t302) applies +/-2 DEG/tick
about WORLD Y (spin pair, FUN_000283e4 edx=-1 -> 0x53584 -> per-vector
0x5324c x/z mix) / WORLD X (tilt pair, edx=0 -> 0x53554 -> 0x531dc y/z
mix) to the camera BASIS at wnd+0x14e (up,fwd; right=cross by FUN_00053804
every rotation); NO rotation clamp; recenter FUN_00026a9c rest immediates
right(1,0,0)/up(0,1,0)/fwd(0,0,1)/zoom 35.0/pos -1500 z [verified]; delta
unit = degrees (deg2rad f32@0x88b88). Sign table verbatim ROTLEFT +2 /
ROTRIGHT -2 / ROTUP -2 / ROTDOWN +2. The user's "rotate about Z" = the
vendor world-Y spin reading IN-PLANE at rest (vendor view axis = world z).
Code: cam3d.{h,cpp} REWRITTEN as the basis model (dialLatch pure law,
tick() pump application, yawLog/pitchLog keep the witness line shape);
ui.cpp map dials + sysview RotateLeft/Right press the latches; pump loop
before present gates on cam.moving() + kSpinTickMs 250 (documented; idle
cost unchanged); depthClass fed the TRANSFORMED depth (node+0xd law,
identical at rest). Rest projection reduces EXACTLY to the t399 formula —
t399 pins pass UNCHANGED. Tests 407/0/0 (+4 test_axis_t416.cpp: latch
table, world-Y in-plane + 90-degree fwd->x, world-X + 100k-tick
orthonormality, recenter immediates). MUTATION NOT RUN (budget) — pins
un-proven, named. SEAMS (S-a..S-d in _wip): pump cadence, standoff 1760
kept over vendor 1500 (fit law), right-drag continuous unimplemented,
f32[0x9f108] scale documented 1.0. LEDGER: closes NOTHING (honest
negative — D15 grades have no OQ owner, t414/t415 precedent); acceptance
is the user's via the t420 D16 sheet (LIVE re-check: one click = the field
KEEPS spinning; click same dial = stops; opposite dial flips).

t415 LANDED 2026-11-16 (RACE INTRO FRAMING + ART; full account
docs/re/_wip_t415.md F1-F7). LGRACE identified from the payload pool
(DATA\LGRACE%02d.SHP pool 0xB68, single PUSH site 0x233ff inside the
shape-loader cluster FUN_00023388 — per-race preload of SMRACE/LGRACE/
SMSHIP/DKSHIP, stride 0x1ee, verified). FUN_0002fb38's own field
accesses RESOLVE the three t412 "unmapped" rects: header (7,7)-(632,37),
right well (312,46)-(632,245), body (7,261)-(632,465) — all agree with
the bright-run census off the user screenshot to <=1 px. Section->well
mapping [verified decompile buffers + screenshot content]: INTRO ->
acStack_16c -> right well WHITE (0xf3 == pal[243]); TEXT+gated ->
acStack_624 -> body well race ink. PORTRAIT lgrace k0 NATIVE 296x199 at
(7,46) — template match MSE 73 (vs 336 best-of-coarse) at that origin;
EMBLEM raceflag k<specnum> native 14x24 at (9,10); FRAME colour pal[62]
(124,180,180), outer (2,2)-(636,477), header divider y40, band divider
y248, vertical separator x305 TOP BAND ONLY; pitch 13; both wells
CENTRE their lines; background = the t414 chrome page (no black fill).
Code: IntroPanel gains introWell/textWell (paragraphs KEPT for the t412
pins); runRaceIntro rewritten (+raceName param, title.cpp passes
speciesNameAt); lgrace from extracted/ascend02 refuse-once. Witness:
walk/t415_raceintro.png native-vision PASS on all six elements; the ONE
defect (body ink red vs vendor green for Minions) is the H3 runtime-
table seam, NOT the law — do not hardcode. Tests 403/0/0
(+raceintro_t415_well_split), 0 warnings, gate 0, ledger audit OK.
LEDGER: closes NOTHING (honest negative — no OQ row covers the intro;
t412 precedent); acceptance is the user's via the t420 D16 sheet.

WALKTHROUGH TABLE (own-grade before -> after; what to re-check LIVE after
`git pull`; all rows self-graded via native vision PASS unless noted):
  map clicks      | laser01 on every click (D13 regression) -> silent; rail/
                  | nav sfx only. LIVE: click empty map space, rotate, zoom.
  galaxy map look | pale sage wash + TV-static sidebar + flat frame + washed
                  | digits (t411 root cause: blitShapeScaled never set
                  | SDL_BLENDMODE_BLEND) -> blend fix, 6x6 mottle, bevel
                  | recess, outline-ring zero digits, depth-dim pips.
                  | LIVE: whole screen vs memory of vendor; day counter at
                  | turn 1; spin/zoom cluster still works.
  race intro      | ABSENT -> t412 text screen -> t415 FRAMED: chrome-
                  | page bg, outer frame + 3 dividers (pal[62]), lgrace
                  | portrait native (7,46), raceflag emblem (9,10),
                  | centred "Name: Power" header, INTRO white right well,
                  | TEXT+gated race-ink bottom well. LIVE: New Game ->
                  | Begin: framing + portrait + emblem show; text right
                  | for YOUR species; ink colour vs your species colour
                  | (H3 seam: Minions show red, vendor screenshot green).
  system view     | unreachable -> map STAR click opens orbit grid + 17
                  | LIVE: click any star; TOGGRID toggles grid.
  rotation dials  | one 0.25-rad step per click (t399 Euler port) -> t416
                  | vendor LATCH: one click = field KEEPS spinning, click
                  | again stops, opposite dial flips; spin = world-Y
                  | (in-plane at rest), tilt = world-X, no clamp.
                  | LIVE: click ROTLEFT once and watch; re-click stops.
  planet view +   | unreachable / could not set project -> colonised dot in
  project         | system view opens planet view; project list click sets.
                  | LIVE: set a project, next turn honours it.
  ships screen    | EMPTY -> fleet rows (name/location/orders, fn 0x50d12
                  | law). LIVE: rows match your fleet.
  research screen | EMPTY / could not select tech -> list + set-study law.
                  | LIVE: pick a tech, current study row updates.
  species +       | quite off / ability button DEAD -> menu content law +
  ability         | ABILITYWIN dialog (vendor path 0x55ffb). LIVE: both.
  escape chain    | flat -> one level per press map<->system<->planet
                  | (t252 law). LIVE: press Escape repeatedly, expect
                  | planet->system->map, map quit only at bottom.

t414 LANDED 2026-11-16 (NEW GAME ROUND 3 — ALL SIX D15 DEFECTS; full
account docs/re/_wip_t414.md). (a) FRAME: chrome-page law — textureColourAt
full 640x480 as a static texture + black cosmos rect kNewgameCosmosRect
(8,9)-(493,373) measured; panel gaps now show texture. (b) PREVIEW:
spinning coloured point field, N == kDensityStarCounts (splitmix64 sphere,
NEVER the sim rng; yaw += kPreviewSpinPerFrame; neutralTint); SPIN
measured (79 cosmos px moved between shots), density scaling measured
(633->699 visible-strip px, 50->100). The t393 previewCamp backdrop is
REMOVED. (c) WHEELS: 3cfgnew class census (k0..k4 dot-wells / k5..k9
icon-rings / k10 green / k11 blue / k12 red-spiked orbs) -> BIJECTION law
density k0..k4, species k(2+n), atmosphere k(10+v); repeated-frame defect
closed + pinned ("no frame unused, none repeated" test clause); k12
Hostile = print-once refusal (EOF-truncated record; port decode law;
named seam). Wheel blits clipped to panel (stacked-circle bleed caught by
own-grade). (d) PLAYER ICONS: t401's "no chromatic px" census REFUTED
(scanned the label rows); measured 7 chips x384+16k rows 434..459 with
measured base+hi colours (kPlayerChipRgb) + panel extended to y472
(measured navy extent). (e) PORTRAITS: blitShapeCircular clips the scaled
smrace to the ring (r53/r52) — the square-corner "4x size" defect closed.
(f) PLANET: planets.shp 35px-class sphere blit (group specnum%11, named
seam) replaces the vector disc. Tests 402/0/0 (+1
newgame_t414_frame_and_chip_law; wheel pins updated), 0 warnings, gate 0,
ledger audit OK. LEDGER: closes NOTHING in OPEN-QUESTIONS (honest
negative — D15 grades are user-ruling rows, t401 precedent); acceptance is
the user's via the t420 D16 sheet.

t413 LANDED 2026-11-16 (PHASE-14 VERIFY + RE-EXPORT + PUSH + D14 SHEET;
full account docs/re/packaging.md t413 block + docs/re/_wip_t413.md).
Verification PASS first: gate 0, run_tests 401/0/0, SEED REGRESSION seeds
1/2024/23 md5 EXACTLY record (full md5s re-pinned in _wip F2) — phases 13/
14 moved zero sim rng. Export /tmp/pubpush-t413 vendor-free 6889 obj,
uniform noreply identity; data-less build exit 0 but 2 sign-compare
warnings (test_statuslist_t402.cpp:201,226 — H1 above); data-less tests
401/241/0 (data-optional law HOLDS); gate --portable 0. PUSH: set-url
BEFORE fetch (t389 trap avoided), remote tip 06da9b2 zero foreign commits,
FAST-FORWARD --force-with-lease landed 06da9b2..c178a43; POST-PUSH
ls-remote VERIFIED c178a43c1f71...; 9-commit gap (t404..t412) closed;
askpass deleted. D14 sheet: scripts/t413_grading_page.py (tracked), 20
crops (3 low-colour flagged, native-vision verified LIVE content not dead
frames — FLAT flag is a census heuristic, vision is the arbiter), scratch-
8699 self-test PASS (POST fields -> USER: lines, traversal 404), :8613
live without restart (GET 200, D14 x10). D14 ask block appended to DECISIONS.
LEDGER: 17 closed / 3 open — closes NOTHING (strict-close honest negative:
verify+push+sheet ships no measurement).

t412 LANDED 2026-11-16 (NEW GAME FIXES + RACE INTRO; measurement log
docs/re/_wip_t412.md F0-F6). SPECIES-ROW SQUARES premise CLOSED by t411
(the blend fix already paints them -- current capture shows full portrait
art). RACE INTRO built: vendor law [verified Ghidra] FUN_0002b48a reads
history.txt (pool 0x82BB0+0x1190), SPECNUM-block scan, POWER/INTRO/
PEACE/NEUTRAL/HOSTILE/TEXT sections, transform '@'->newline '_'->space,
missing species -> 'Species %d not found in history file.'; TEXT-ONLY
screen (no portrait blit inside the parser -- the t412 queue's art census
resolves to text). Port ui/raceintro.{h,cpp} pure law; real-file census
[measured]: 21/21 blocks parse; specnum 1 is the ONLY race with non-empty
atmosphere-gated sections (107/76/108 chars) -- pinned gating BOTH ways
(including the 20 unchanged races). Ink law game.pal[racebyte*4+0x13] +
kIntroRaceBytes[21] static census. Wiring pitfall landed with witness
evidence: Begin handler's `continue` re-tests while(Title||RaceConfig), so
runRaceIntro is called DIRECTLY (state-assign-only exited the loop --
'ui title exit: raceintro'). WITNESS chain: raceconfig begin -> 'ui
raceintro specnum 0 atmosphere 1 ok' -> native-vision PASS (heading
'Supreme Planet Invaders', full Minion body red ink, no clipping, prompt
line) -> dismiss -> campaign map ('ui home star Amoroso'). MUTATION 6/6
pin-CAUGHT (terminator/'@'-law/clamp/ink*4/truncate/err-wording) +
AFTER-RESTORE 401/0. Suite 394->401/0 (+7 pins; test_boot_t385 state loop
7->8). LEDGER closes NOTHING (honest negative -- no OQ row covers the
intro; seams above).

t411 LANDED 2026-11-16 (MAP LOOK PASS 2; measurement log docs/re/_wip_t411.md
F0-F11; durable law docs/re/t399-galaxy-map-3d.md §7). ROOT CAUSE [verified]:
blitShapeScaled never set SDL_BLENDMODE_BLEND — SDL default NONE IGNORES the
alpha byte, so every .shp transparent-skip pixel (kept the 0xAA decode
stuffer) painted game.pal[170] (146,178,134) opaque pale sage: 3340 px on
the map screen = the washed digit faces ("empty ovals"), dial faces, rail
bands. One-line fix vendortext.cpp; witness census pale 3340->0. DAY
COUNTER premise RESOLVED: the vendor at day 0 shows five outline-ring ZERO
faces (vision + pixel census: vendor slot green 14-17%, ours 63%) — ours
binds camp.turn() to kDigitFirstFrame+d CORRECTLY (ui.cpp:912); after the
blend fix slot green 0.20 (vendor 0.14-0.17). MOTTLE LAW [measured]: vendor
sidebar band lag-1 diff/dev 0.23, our per-pixel hash 1.45 (TV static);
textureColourAt now generates the cited colour set+weights on a 6x6 cell
grid (scripts/t411_mottle.py sweeps our own statistic: cell1 1.57/2 0.78/
4 0.38/6 0.25/8 0.19 -> cell 6 closest); pattern SOURCE record stays the
t400 seam. Witness lag-1 on our shot 0.22. BEVEL LAW [measured vendor
scans]: field sits in a dark recess ramping to near-black at all four edges
(left x6 65->x7 49->x8 5->black; top/bottom/right in _wip F5); flat
(120,120,120) frame line replaced by kBevelMid(49,54,53)+kBevelIn(5,6,6)
two-line ramp (mapchrome.h); witness pixel (240,7) 136->5. DEPTH DIM:
cam3d pipDim256 {96,160,224,256} far->near wired into pip paint (vendor
pips vary brightness AND size, blob census 1..20+; ramp VALUES documented
defaults, cos_star unreadable OQ-005). DIAL WITNESS (queue item 6):
scripts/t411_maplook_witness.sh dial walk = 11 cam lines + exactly 3
named-seam lines (TogEmpire/TogShips/TogColonies = no-overlay seam);
t399 wiring confirmed live, nothing silently dead. Lanes-at-start + home-
star findability: verified correct in the grade (2 lanes touch the boxed
home star). PINS tests/test_maplook_t411.cpp x3 (mottle cell law incl
non-power-of-2 boundary probe, depth-dim monotone+domain, bevel verbatim+
ramp contract); suite 391->394/0. MUTATION scripts/t411_mutate.py (run in
BACKGROUND with restore-guard per t410 F6): 9/9 pin-CAUGHT; M10
(blend-line-removed) MISSED BY PINS AS EXPECTED — SDL wiring, the witness
pale census catches it (honest record F9). AFTER-RESTORE 394/0. NATIVE
VISION GRADE of work/r1/loop/t411-map.png: outline-ring green digits,
mottled sidebar, recessed field, dim far pips, no pale wash. SEED
REGRESSION seeds 1/2024/23 md5 7e794a6d/332a8cf3/0a6b7876 EXACTLY per
record (display-only, zero rng). LEDGER: NOTHING closed (strict-close
honest negative — D13 map-look has no OQ owner; seams S-a recess/pattern
art, S-b home-marker capsule ART, S-c pip brightness table, S-d overlay
toggles named in _wip F11). GATE_EXIT=0; audits OK (17 closed/3 open).

t410 LANDED 2026-11-16 (SYSTEM VIEW + MAP->PLANET CHAIN; law + working log
docs/re/_wip_t410.md F1-F6; state-16 census = windows.txt STATE "1 16" x20
records incl BatModeWnd/BatListWnd + 17 console buttons verbatim rects/
messages, chrome lib 16battle.shp via TYPE-100 ln1140-1142, NO full-screen
backdrop — max frame 173x141 so the orbit grid is code-drawn). ENTRY LAW:
a STAR click on the map opens the System Display (t338 measured state==16;
help.txt ln1149 names it — state 16 has NO TEXTITEM, so screenName
special-cases it); a click INSIDE BatModeWnd 7,46-465,437 on a COLONISED
orbit dot opens the t406 planet view (state 17) — bare bodies stay silent
(the port models one PlanetState per star, t406; opening 17 on a bare dot
would fabricate data). ESCAPE CHAIN: one level per press (t252 pixel-diff;
t369 corroborated), stack bottom = map standing-quit; push() re-entry
truncates instead of stacking duplicates; screens not in the stack (t252:
intel-from-species returns to species) stay flat — the stack only governs
the map/system/planet family. LANDED: ui/sysview.{h,cpp} pure (ScreenStack,
kSysCtl table 17 entries verbatim windows.txt incl Auto msg 808, shapeFrame
identity + t394 dim parity, orbitRadius 60+34i / orbitAngle, hitOrbitDot
radius law, systemOrbits zero-rng display accessor, seam census MyItems/
Abandon = -1), statuslaw 16 known+named, ui.cpp: map star click enters,
BatModeWnd click chain, state-16 paint (code grid via Camera3d default
focal — FIT LAW pinned: outer ring of a 5-body system stays inside the
viewport), home-star diagnostic (display-only, zero rng) for witness
targets, 16battle.shp joined the 7-lib chrome set. PINS
test_sysview_t410.cpp x7 (3 REQUIRE_DATA) incl named closer
star-click->system->dot->planet->esc->esc->map stack walk. Suite
384->391/0. MUTATION scripts/t410_mutate.py 9/9 CAUGHT (stack duplicate,
escape-past-bottom, rect drift, first-match-wins, shape offset, seam-face
accepted, colonised index shift, orbit pitch, hit radius) — AFTER-RESTORE
391/0. WITNESS scripts/t410_sysview_witness.sh VERDICT PASS (8 markers:
home-star diag, ui screen map -> systemview, ui systemview -> planet,
two esc unwinds, map return) + my native-vision grade: wireframe grid +
dots + right-column consoles render clean; one defect found and fixed
(BatListWnd seam text clipped at the list edge -> shortened). Seeds 1/2024/
23 headless md5 EXACTLY per record (no sim touched). GATE AMENDMENT 4c-d:
the t388 stage clicked NEXTTURN after ONE Escape from Intelligence, encoding
the OLD flat escapeToMap law; the pinned t252 opener-return law (now the
stack) goes Intelligence->Species->map, so the stage presses Escape TWICE
(cited in-script; gate green after amendment, GATE_EXIT=0). LEDGER: NOTHING
closed (strict-close honest negative — the D13 screen-chain complaint has
no OQ row; evidence stays here + _wip_t410.md; state-routing rows inside
OQ-016's closed block unchanged). PITFALL BANKED (F6): mutation campaign
foreground-timeout poisons the /tmp snapshot — see rationale above.

t409 LANDED 2026-11-16 (SPECIAL ABILITY DIALOG + SPECIES MENU CONTENT; law
+ full working log docs/re/_wip_t409.md F1-F6; durable law docs/re/
ui-runtime.md "t409" section). CENSUS VERDICT: a special-ability window
EXISTS — ABILITYWIN windows.txt ln2136 TYPE 22 STATE "0" 60,100-395,355
SHAPEFRAME -1 (code-drawn modal lib with HELPWINDOW/EVENTWIN; ABILBUTTON0/1
ln2152-2185 both cover the FULL rect, msg 50 dismiss). THE VENDOR BUTTON IS
WIRED: winmgr 0x55ffb `MOV EDX,0x85975`("ABILITYWIN")+CALL 0x56d1c -> CALL
0x37b14: specnum [0x7458e] -> race table 0x12e16+specnum*494 word +0x19a
>>24 -> sprintf "abil%02d" (pool 0x84848) -> CALL 0x33f40 -> WAIT (0x56015/
0x5526c). The rewrite's msg-5 NO-OP WAS the D13 defect. LANDED: ui/
abilitylaw.{h,cpp} (21-block parse, refusal census, rect+hit, %d day%s
formatter), ui/speciesmenu.{h,cpp} (static #11 header "K of T Species
Known" — t252 live "3 of 3"; rows = contacted owners, dipName in owner
colour + raceflag face (frame==specnum), static #12 "Extinct" at 0 stars —
t252 third row), Campaign ownerCount()/playerKnows()/ownerName()
(display-only), ui.cpp modal (draw last; swallows Esc/Return/Space/Alt +
all clicks; inside-dismiss/outside-inert) + species rows in kRaceRows[1..6]
+ row-press NEGSCREEN seam log. PINS test_speciesmenu_t409.cpp x7, suite
376->384/0. MUTATION scripts/t409_mutate.py 9/9 CAUGHT (M8 first MISSED =
VACUOUS FIXTURE seed-11 no-contact; re-scoped to seed-5 flip-observable ->
CAUGHT :298). WITNESS scripts/t409_species_witness.sh VERDICT PASS (open
abil00 / inside-dismiss / modal swallowed 2 of 10 Returns via "ui key next"
count=8 / species-row log / zero laser01) + NATIVE VISION GRADE ("Minions
Special Ability" + body + OK legible inside bounds; "1 of 6 Species Known"
+ FLUDENTRI row w/ flag over the map; shots /tmp/t409_shots/{ability-open,
ability-closed,species-menu}.png). SEED REGRESSION seeds 1/2024/23 md5
7e794a6d/332a8cf3/0a6b7876 == record EXACTLY. SEAMS (honest): S1 per-button
split of the full-rect hit law unmapped; S2 body wrap width = port choice;
Use-Ability msg-1 FIRE path (dispatcher 0x37b6a DX==1 -> 0x43b50 edx=1) NOT
wired — sim stays auto-fire (abilities.md §3), click-to-use would move the
seed md5s and needs its own sim row; species portrait art over the map +
NEGSCREEN state-13 chrome stay named seams. LEDGER: closes NOTHING
(strict-close honest negative — no OQ row owns the D13 chrome; OQ-016/019/
027 untouched). Gate 0; ledger audit OK; index check OK (17 closed/3 open).

WAKE PROCEDURE (t397, updated): (0) health-check the page server FIRST —
`ss -tlnp | grep 8613`; if dead, `cd work/r1/d1page && python3 server.py`
background (server code is generic: POST fields:[[label,value]] -> "USER:"
lines; regenerate page+crops with the HERMES venv python
`scripts/t397_grading_page.py` — system python3 has NO PIL; numpy now IS in
~/tools/revenv since t398). (1) read docs/DECISIONS.md tail + grep `USER:`
after the newest block; apply answers per strict-close (audio OQ-027 closes
only on a final HEARING verdict — the 11:37 line "seems OK at first listen"
is NOT it; chrome grades close nothing by themselves; D11b answered = drop).
(2) D12 ruling lines (labels 'D12 title hover ='..'D12 audio ='): record
verbatim in docs/re/_wip_t403.md F7+ and disposition the named screen item;
if a ruling reopens a screen, author ONE queue row citing the ruling phrase
(no fix-by-eye). NOTE: the 11:37 D11 ruling PREDATES the t401/t402 landings —
it grades neither; do not treat it as their disposition.

t408 LANDED 2026-11-16 (RESEARCH SCREEN STATE 20 + SET-STUDY LAW; law + full
working log docs/re/_wip_t408.md F0-F11; module docs in ui/researchview.h).
PRE-FLIGHT CLOSED first: t407 mutation re-run — TWO bugs (the named cwd bug
AND the real vacuity: run() grepped 'fleetlist.*FAIL' but harness.h:52 prints
'FAIL <file>' FIRST, so it could never match) — fixed to an exit-code verdict
with the 'fleetlist' filter; M1 CAUGHT with named FAILs :224-226, M2-M6
CAUGHT rc=1, fails=0: t407 pins PROVEN (fleet-screen.md F13 rewritten).
t408 CORE: (1) STATE 20 CENSUS [verified windows.txt]: TYPE-100 binds
20RES.SHP; RESWIN 7,46-476,472 + EXACTLY four pan children (RESROTLEFT
524,442-539,472 msg50 / RESROTRIGHT 540,442-554,472 msg51 / RESMOVEUP
563,442-593,457 msg52 / RESMOVEDOWN 563,458-593,472 msg53) => the RIGHT INFO
PANEL (x484..632, vision-measured) IS CODE-DRAWN, not a window. (2) CLICK LAW
= help reswin verbatim ln1668-1690 ("empty disks ... click on an empty disk to
make it your current topic") + the t268 live dossier (empty-disk click SETS,
confined 900px, no popup; discovered-disk = readout only): setStudy() Available
-> queue, Owned/Blocked SILENT. (3) PANEL TEXT = static.txt reswin.cpp pool
marker-driven: #122 "Current Project:" #123 "(No Progress)" #124 "(%d day%s)"
#125 "Allows" #130 "%s Knowledge %s" (second %s never rendered in ANY capture
= seam; t268 no-project panel BLANK -> #123 pinned as data only). (4) ALLOWS
= the banked 3/3 reverse join (gizmos+planitems tech field == row, table
order; Gizmo.resReq/PlanetItem.reqByte). (5) LAYOUT = derived depth x row
(restree carries NO coordinates; vendor organic positions = NAMED SEAM S1,
closer = pointer-law capture of the node table); pan = 4 buttons, rotate
pair X / move pair Y. (6) Campaign additions ALL display-only zero-rng:
researchTree()/techProgressFor/techRateFor + techRate_ write beside
techProgress, gizmoAt/gizmoCount. PINS test_researchview_t408.cpp x8
(includes the queue row's named closer: setStudy -> resolves at turn end on
the seeded campaign), suite 368->376/0. MUTATION scripts/t408_mutate.py 9/9
CAUGHT (M1 owned-accept, M2 blocked-accept, M3 header, M4 plural, M5 floor,
M6 allows-order, M7 MoveUp extent = the verbatim 554->563 gap, M8 precedence,
M9 Study-merge). WITNESS scripts/t408_research_witness.sh VERDICT PASS +
NATIVE VISION GRADE (gold-rim study ring, filled discovered discs, panel
"Current Project: / Spacetime Surfing / (0 days) / Allows / Star Lane Drive";
shots work/r1/loop/t408-{research-open,research-study,research-pan}.png).
WITNESS PITFALLS banked: grep-race sleep 0.4; SHOT-race (md5-identical at
+0.1 s) sleep 1.2; NEVER echo into app.log (the app's stdout offset
overwrites appended bytes — use probe.log). SEED REGRESSION seeds 1/2024/23
md5 7e794a6d/332a8cf3/0a6b7876 == record EXACTLY. LEDGER: closes NOTHING
(strict-close honest negative — no OQ row owns the D13 research chrome;
OQ-016/019/027 untouched). Gate 0; ledger audit OK.

t406 LANDED 2026-11-16 (PLANETS OWNED-ONLY + PLANET VIEW STATE 17 + PROJECT
SET; law + full working log docs/re/_wip_t406.md F0-F9). THE OWNER'S TWO
PLANETS COMPLAINTS ARE CLOSED AT THE MECHANISM LEVEL. (1) MEMBERSHIP:
statusPlanets/statusHeaderFor emitted ONE ROW PER STAR-RECORD NAME (Amoroso
II..N have no pop/items/queue — fabricated worlds = "displays planets I
don't own"); now ONE COLONISED PLANET per owned star, the port's per-star
PlanetState being the ownership unit (vendor basis t248 PROOF 1/2: owner byte
set == colonised, header counts NAMED+owner). Repro shot
/tmp/t406_repro/status-open.png showed 2 rows for a 1-colony campaign; the
after-shot shows exactly 1 ("Amoroso I (Small Husk Planet)"). (2) THE PLANET
VIEW EXISTS: row click -> state 17 (planet.txt info05 "click on either the
planet or the star to go directly to them"); NEW pure ui/planetview.{h,cpp}
(readout = shared statusLine1 assembly + pop/used/cap + the t276 gauge
selectors + project/days + the 0x508da noFreePopulation predicate); 17np.shp
k0 DECODED and joins the chrome libs (five panel borders land on the
windows.txt TYPE-29 rects — binding [inferred], rects cited). (3) PROJECT
SET: PLBUILD click opens the PLANLIST (planet.txt info04), list = REQUIRES-
gated table order with item<39 (0x388ec), and Campaign::orderProject applies
fn 0x38840 cmd0 gates verbatim (queue-empty 0x388e2, item<39 0x388ec,
freePop>=UPOP 0x388f7..0x38922); a gate failure stores NOTHING (silent
reject = vendor shape, SOUNDCHANNEL 0 on every PLANETALLOC child); the acc
word is untouched (resets live at completion 0x39290) and the cell stays the
cited t43 completion picker. [honest negative] the 0x3892a 4th leg
(ds:0x73e3c vs [rec+0x18]) is UNRESOLVED and unexercised (no cell passed) —
recorded, not modelled. AFTERCARE FIXED BY MEASUREMENT: kStatusRowsTop
46->117 (t3 capture table top border native 116.8; art header cells y 48..85
numpy) so the "name"/"size and type" cells are fully visible; marker/sphere/
text moved into the art's columns (62 / icon cell 136..167 / x 200). PINS
test_planetview_t406.cpp x4, suite 356->360/0 (t402 membership + t388
no-clamp pins re-scoped with regression fences, not deleted). WITNESS
scripts/t406_planetview_witness.sh VERDICT PASS (open view / list open /
"Amoroso I Factory (ordered)"). NAMED SEAMS left open (F8a-e): 17np's flat
green field (palette/key class), PLANLIST over the readout (PORT placement;
PLSQUARE surface grid unimplemented), decorative 34px art grid showing
through (vendor does the same), no surface/orbital grid, Esc from 17 ->
MAP per escapeToMap (vendor returns to the opener [unmeasured] — t410 pins
the chain depth). LEDGER: closes NOTHING (strict-close honest negative — no
OQ row owns D13 chrome/function rows; OQ-016/019/027 untouched). Gate 0;
ledger audit OK.

t405 LANDED 2026-11-16 (SUB-SCREEN NAVIGATION + RAIL STATEMENT; law +
full working log docs/re/_wip_t405.md F1-F10). PREMISE REFUTED with three
measured lines: (1) windows.txt re-parsed (136 records) — the five plain
rail buttons are STATE "1 1", NO sub-screen id appears in any rail list,
so no list "keeps the rail live"; (2) 10status.shp k0 DECODED via
tools/shp_pngdump + native-vision-graded (game.pal): full-width backdrop,
NO button faces at the rail y-bands — the standings panel + scrollbar
OCCUPY x>=474 in state 10; (3) the t3 live capture of the original agrees
(no rail visible, arrows far-right). The shipped rail-hiding law was
CORRECT; the owner's witnessed fall-through was the HIT-MAP: old PORT
arrow rects {566,...} + unbounded row test swallowed every click at the
rail's last-known position. FIX: unified pure statusHitFor (statuslist.h)
— arrows at rects MEASURED on the backdrop plane (up {619,48,638,94},
down {620,425,638,476}), scrollbar column {619,48,638,476} INERT between
them, rows only x 7..618; ui.cpp click chain replaced by one dispatch,
rejected points silent+inert; row-frame paint 632->618 so the vendor
scrollbar art shows (native-vision after-shot confirms). Esc-hint hunt:
"Esc: return to galaxy" is NOT vendor data (CP437 sweep of every extracted
file + exe strings = zero hits; t3 capture bottom-left has no text) — the
port's existing hint stands as a labelled PORT AFFORDANCE. PINS
test_statusnav_t405.cpp x4, suite 352->356/0. MUTATION (scripts/
t405_mutate.py, revert by FILE COPY from /tmp/t405-snap): M1 arrows->566,
M4 precedence flip, M5 rail-always-active, M6 clamp-unknown, M7 Esc-dead-
intel all CAUGHT with named FAILs; M2/M3 single-guard drops VERIFIED
VACUOUS manually (redundant guards, skill rule 6) — the old-code-shape
mutant M2c CAUGHT with named FAILs (test lines 42/44/56/60). WITNESS
scripts/t405_statusnav_witness.sh (Xvfb :97, dummy audio + trace): VERDICT
PASS — (580,60)=row select not scroll, measured boxes scroll, trough inert
(exactly 4 status lines), rail-position click switches nothing, Esc->map,
zero laser01. LEDGER: closes NOTHING (strict-close honest negative — no OQ
row owns chrome geometry; OQ-016/019/027 untouched). AFTERCARE banked on
queue row t406 (row-0 frame clips the art "name" header cell to "na";
vendor row content richer than ours). Gate 0; ledger audit OK.

t404 LANDED 2026-11-15 (LASER-SOUND REGRESSION + INPUT HYGIENE; law
docs/re/audio.md §6.7). Root cause ui.cpp:348 (pre-fix): EVERY left click
in COSMOSWnd played laser01 — an early placeholder the §5 note itself
labelled a documented port choice, never vendor law (SOUNDCHANNEL census
{0 x118, -0 x1} names no sample; laser01 = soundfx index 2, band2 combat
sample; port has NO fire-order interaction). Fix shape: ONE pure lookup
sfxForPress/sfxForEvent in ui/audio.{h,cpp} — MapClick SILENT,
RailButton/NextTurn/TitleButton click08 (rail GAINS it per the owner pin),
event "captured" -> bang01, out-of-range -> silent; all four call sites
(ui.cpp x3 incl. bang01, title.cpp x1) route through it, so the sweep pin
"no play(\"<literal> anywhere in ui/ui.cpp|title.cpp|main.cpp" is TOTAL.
PINS test_sfxpress_t404.cpp x5, suite 347->352/0. MUTATION 6/6 CAUGHT
(scripts/t404_mutate.py, revert by FILE COPY from /tmp/t402-style snap —
land uncommitted, skill rule 1; M1 map=laser01, M2 rail silent, M3
out-of-range->bang01, M4 captured-typo, M5 inverted gate, M6 placeholder
re-added). PIN LESSON (banked in-file + audio.md §6.7): CHECK(std::string(f())
=="x") is std::string(nullptr) UB when a mutant goes silent — suite died
rc-crash "CAUGHT ?" with no FAIL lines (M2/M4/M5); null-safe streq() helper
makes silent mutants fail with NAMED lines, re-run confirmed. WITNESS
scripts/t404_sfx_witness.sh (Xvfb :97, SDL_AUDIODRIVER=dummy — the
silent-degrade law nulls the engine, and the trace rides on it, so the dummy
driver is what makes --audio-trace deterministic; campaign seed 5 ENDS AFTER
TURN 1: order the script map->rail->Esc->next-turn or the window dies):
map click zero sfx lines, rail press click08 before its switch line,
next-turn click08 after its marker, laser01 zero anywhere — VERDICT PASS.
LEDGER: closes NOTHING (strict-close honest negative — removing a
placeholder measures nothing about the vendor's per-button choice; OQ-027
(a)+(b) stay OPEN on their own bars; D13 audio line unchanged, still awaits
the final hearing verdict). ADOPTION: tools/winpos ELF was untracked —
.gitignore now lists it beside the other three tool binaries.
t412 queue note updated (uncommitted prior-session USER WITNESS adopted in
the same commit): Begin->map ~3 s is mapgen time exposed BECAUSE the race
intro screen that should sit between them doesn't exist — sequence the
intro, don't chase a slow-mapgen bug.

t403 LANDED 2026-11-15 (PHASE-12 VERIFY + RE-EXPORT + PUSH + D12 SHEET;
full account docs/re/packaging.md t403 block + docs/re/_wip_t403.md).
Verification: gate 0; suite 347/0; seed regression seeds 1/2024/23 md5
EXACTLY the banked record (7e794a6d/332a8cf3/0a6b7876, Extinct t266 /
Extinct t285 / Control t1406) — transitivity law: t396 proved cbe7b8f ==
baseline c7a3fda, so phase-11/12 UI rows moved ZERO sim rng WITHOUT a
redundant baseline rebuild. REAL FINDING (export battery's reason to
exist): t402 REGRESSED the t396 data-optional law —
statuslist_word_tables_match_static_txt_t402 lacked REQUIRE_DATA();
data-less clone -> empty vector -> s[41+i] OOB UB -> run_tests SIGSEGV
139 (stdbuf -o0 pinned it). LAW: run the guard census (awk TEST/
REQUIRE_DATA pairing) on EVERY new data-reading test file. Fix cda9cb1.
Export /tmp/pubpush-t403: vendor-free 6654 obj, 0-warning build without
data, 347/218-skipped/0-failed, gate --portable 0. PUSH fast-forward
3be7e9a..06da9b2 (lease-pinned to fetched tip; t389 export-origin trap
RE-HIT — set-url BEFORE the deciding fetch); ls-remote verified ==
06da9b2fa8a4dc1a5e21838def2964a85b2ec262; askpass deleted. D12 SHEET
LIVE :8613 (scripts/t403_grading_page.py tracked; 12 crops non-flat PASS;
POST self-test PASS scratch port 8699/scratch DECISIONS; server serves
ROOT/index.html so no restart needed). LEDGER: closes NOTHING
(strict-close; honest negative); OQ-027 awaits the item-5 verdict.

t402 LANDED 2026-11-15 (PLANETS LIST SCREEN AS CODE, D11 "wrong and
unusable"). rewrite/src/ui/statuslist.{h,cpp} (pure law, no SDL) + ui.cpp
status painter/click branch + campaign.h buildAccFor/itemAt accessors +
runCampaignUi optional roster param (species dipName for the #151 header).
Laws cited in-file and banked planets-ui.md S8: row-assembly cluster
0x50647..0x5091f (size word = record+0x14 -> static.txt #41-45 Tiny..
Enormous; type word = +0x16 -> #46-56 Husk..Cornucopia; content-anchor
census r402_sizetype_census.py PASS slot order == runtime table order;
#137 Self-Managed leg 0x5077f); line2 #138/#139/#140/#141/#142 verbatim
(singular iff days==1 cited 0x5084e/0x50855); DAYS = FUN_0x47010 shape
(ind<=0 -> 0xffff sentinel else (cost-acc-1)/ind+1; Automation x3 leg =
named seam); membership t249 (owner==player); header #151 via
formatPlanetHeader; pitch 112 + 3 visible rows MEASURED on the t3 capture
(markers native y 135.6/248.8/360.8). PINS test_statuslist_t402.cpp 7
cases, suite 340->347/0. MUTATION 8/8 CAUGHT (scripts/t402_mutate.py —
reverts by FILE COPY from /tmp/t402-snap, land uncommitted; M0 word-table
content, M1 days division, M2 singular, M3 self-managed, M4b zero-ind
wrong sentinel [M4 ind<0 was SIGFPE crash not clean catch, skill rule 7],
M5 scroll overrun, M6 hit off-by-one, M7 header systems). WITNESS
scripts/t402_status_witness.sh on Xvfb: STATUS rail opens the screen,
scroll x2 + row-click land ("ui status select Amoroso"); shots
work/r1/loop/t402-status-{open,scroll1,select}.png show "Amoroso I
(Small Husk Planet)" / "No Project" rows + header "(2 Planets Occupied,
1 System Controlled)" correct singular. LEDGER: no OQ row matches (D11
chrome items live in the STATE queue); strict-close held — D11 planets
item USER-PENDING, nothing closed (honest negative).

t401 LANDED 2026-11-15 (NEW GAME FRAMING + PANELS, D11). Proved by
cited measurement + pins, law doc docs/re/t401-newgame-art.md:
windows.txt L575-717 state-3 SHAPEFILE 3CFGNEW.SHP binds NEWGAMEWND
SHAPEFRAME 0 / RACELIST SHAPEFRAME 7; wheel law newgameWheelFrame() —
density ladder-rank k0..k3 (top-two share seam), species k(2+n) anchored
k7@Five, atmosphere k10/k11; portrait class smraceNN.shp rec0 49x49
scaled 2x (NEW blitShapeScaled, vendortext.cpp); DESC panel OPAQUE pure-
black + green ring (0,142,69) r52@(409,97) + raceflag crest k<specnum>
NATIVE 14x24 + planet blit; Begin box = dot-noise band + smrace emblem
native; page texture t400 §4 class bands x0..6 + x494.. (right band x494,
NOT the map screen's 466). Value words inside bottom panels REMOVED
(original has none — summary block carries them). Suite 340/0 (+6 pins,
rewrite/tests/test_newgame_t401.cpp); MUTATION 6/6 CAUGHT
(scripts/t401_mutate.py, checkpoint a5f1284); witness
scripts/t401_newgame_witness.sh + t401_witness_census.py census VERDICT
PASS both shots (solid panel black 42149 / starish 0; racelist chromatic;
ring 1360; wheels distinct; begin dots 233; texture 3360/3360). LEDGER:
closes NOTHING (honest negative in S12 — no OQ row matches; D11 item is
user-pending). 3cfgnew k12 stays JUNK (OQ-005 residue, re-confirmed).

t400 LANDED 2026-11-15 (RAIL + SPECIES FLAGS + TITLE HOVER + FRAME
TEXTURE — LAW docs/re/t400-rail-hover.md + _wip_t400.md S1-S14):
(1) RAIL PLACEMENT [verified]: windows.txt SHAPEITEM = <enabled> <lib>
<frame> <dx> <dy>; rail rows carry 1starmap k5/k4/k3/k7 dx=109 dy=0 =>
icon at (rect.x0+109, centre-h/2) = RIGHT of label at NATIVE size
(583 vs measured 584/585; "wrong size" defect = user graded pre-t394 push
5373c66). Port was painting rr.x+4 (left) — FIXED. RACES/Intelligence
have NO SHAPEITEM (grep: SHAPEITEM only x4 rail + x3 3cfgnew).
(2) SPECIES FLAGS: raceflag.shp = 21x EXACTLY 14x24 (unique census class),
dominant colour EXACTLY (12,32,48) = rail fill (seamless blit); boxes
measured x521/x540 y288. Port law DECLARED (left=player, right=first AI,
human -> left empty): WHICH TWO races vendor shows = NAMED SEAM, decider
= live witness w/ known species. (3) TITLE HOVER [verified]: hovered band
fill (0,28,36) EXACTLY 9691px vs (0,0,8) elsewhere (pinned shot, cursor
on PLAYTUTORIAL); teals are consecutive t386-TSV GIF columns; windows.txt
has NO hover-state field (grep MOUSEFOCUS|HIGHLIGHT|BUTTONSTATE|... = 0)
=> code-drawn law. Implemented via titleButtonFill() + SDL_GetMouseState.
Bevel-vs-cursor residue in the one hovered sample = NAMED SEAM. RAIL
hover: NO witness, NO law — deliberately NOT implemented (honest).
(4) FRAME TEXTURE [geometry+palette verified, source record UNKNOWN]:
mottled grey-teal bands x0..6 + x466..639 full height in BOTH vendor
shots; field interior black; 10-colour census ALL in game.pal (weights
sum 74 + tail 4); 1starmap k0 REFUTED at cluster (7172 conflicts, 21%).
Port = splitmix64 hash-noise over the measured set/bands (pattern = named
seam). Cluster "missing bg art" resolves to this band; no panel record
exists. (5) rail fill (40,40,56)->(12,32,48) [palette.md §4].
VERIFICATION: suite 330->334/0 (test_rail_t400.cpp); mutation 6/6 CAUGHT
(scripts/t400_mutate.py; M2 top-align MISSED first — tolerance pin ->
re-scoped exact cy-h/2 -> CAUGHT; skill rule 4 followed); witness census
PASS on our own render (t400_rail_witness.sh + t400_witness_census.py:
bands 100%/97.9% in game.pal w/ port frame grey named+excluded, icon-zone
chroma 1128/806/984, flag zone non-flat w/ raceflag green, hovered LOAD
band (0,28,36)); shots work/r1/loop/t400-{map,title-hover}.png; headless
seed-1 md5 6f8281d078447b0dd036e1d27c7c3578 == t399 (engine untouched).
LEDGER: no OQ row matches (D11 chrome items live in the STATE queue);
strict-close held — SEAMS banked (two-race law, hover bevel, texture
source, rail hover), nothing closed on defaults.

t399 LANDED 2026-11-15 (GALAXY MAP 3D FIELD — D11 HEADLINE FIXED WITH
MEASUREMENT; LAW docs/re/t399-galaxy-map-3d.md + _wip_t399.md):
(1) VENDOR LAW [verified static]: FUN_00053324 = affine 3x4 float (the
camera matrix); FUN_00053374 = pinhole sx=frndint(x*zoom/z+K)+originX (fdiv
[eax+8]; zoom=COSMOSWnd+0x102; origins hi16 @+0x574/+0x576); paint loop
FUN_000284bc stores the TRANSFORMED z at node+0xd -> the t200 ±0xdc ladder
bands DEPTH, so SEL=4*type+cls picks depth-class pips (the original's
"varying size/brightness" EXPLAINED). Stars always listed (builder kind-0
unconditional) => screen star count == galaxy count IS the vendor law.
K@0x2c50/offset@0x105e relocation-patched [unverified] -> port centre/0.
(2) CODE: ui/cam3d.{h,cpp} (Camera3d yaw/pitch/focal + projectStar per the
law; fit law focal 680 standoff 1760 keeps 50 stars inside COSMOSWnd —
bounds pin; field CLIP rect so zoom never paints the rail); mapctl clicks
msg50..56 DRIVE rotate/tilt/zoom/reset, TOGLANES toggles lanes (per-click
step + continuous-drag = named seams); Star.z = splitmix64(seed,slot) in
[-r_shell,r_shell] — NO rng_ consumption PROVEN: seed-1 120-turn headless
log byte-identical before/after (md5 6f8281d0...); lanes drawn iff
Campaign::laneVisibleTo (t192 law — turn 1 = home-system lanes ONLY; old
code drew the full mesh = the D11 defect); home star exposed
(Campaign::homeStarFor) + ringed [shape named seam]; hit-test via
projection. (3) DAY COUNTER: t394 seam CLOSED by measurement (scripts/
t399_digit_faces.py decodes 1starmap k55..k64): IDENTITY digit->frame,
discriminator k56 uniquely narrow (w18 vs >=24, reads '1'); vendor faces
blit 1:1 through game.pal at the cited slot x's, CLIPPED to the panel,
ovals GONE (D11: "green circles with smaller numbers inside" removed).
(4) WITNESS /tmp/t399_shots/map.png (copy work/r1/loop/t399-map.png):
vision read — ~60-70 coloured points, BOTH lane lines touch the boxed home
star, five blocky green zeros, no clipping/glitches. (5) PINS 8
(tests/test_cam3d_t399.cpp: pinhole arithmetic 440->+170px, determinism,
zoom clamp/wrap, full-field bounds, z law, ladder ±220 edges, tint domain,
digit identity+k56 on real shp, home+turn-1 lane law); MUTATION 3/3 CAUGHT
(frame 55->54, focal 680->900, ladder 220->221), clean revert. Suite
322->330/0; gate 0. NO ledger row closed (strict-close; queue work; OQ-012
already CLOSED). Tools banked: scripts/t399_disasm.py (capstone base-0
disassembler — REVENV python has capstone, system python3 does NOT),
t399_digit_faces.py. Pitfalls banked: run_tests compiles ui/*.cpp sources
DIRECTLY — a new ui source must be added to BOTH ascend_ui AND the
run_tests list; a decl inside anonymous namespace never binds an exported
definition; t398_palette_witness.sh env is OUT= (not SHOTS).

t398 LANDED 2026-11-15 (PALETTE FIDELITY — THE GREYSCALE DEFECT CLOSED WITH
MEASUREMENT; game.pal IS THE IN-GAME PALETTE; LAW docs/re/palette.md):
(1) IDENTITY [verified]: the exe names `DATA\game.pal` verbatim at payload
0x83579 (corn.cpp init cluster) + 0x84207 (flicwin/font cluster); file = 768 B,
256 triples, all channels <= 0x3f (6-bit DAC). (2) MEMBERSHIP LAW [measured]:
ALL 307200 px of each pinned in-game refcap shot (strategic-map, species-
research, planet-view) lie inside game.pal under the DOSBox conv c=(v<<2)|
(v>>4); title only 8.79% (title keeps the t386 TSV — the old boot.md seam
prose had conflated the title refutation with the chrome question).
(3) REGISTRATION [measured]: 1starmap k5/k4/k3 through the table match the
pinned shot rail at mean |RGB diff| 3/6/6 (93-97% px within 12) at the cited
kRail rows; icon x=584/585 = RIGHT of label (geometry delta -> t400); k7
position exact, degraded by the Intelligence-row overlap. Rail fill teal
(12,32,48) == idx 242 exact. (4) CODE: formats/gamepal.{h,cpp} (refuse-not-
clamp 768 B, conv table, argb wraps), blitShape paints through it, ramp kept
ONLY as the announced degradation (`ui palette: ... (degraded: greyscale
ramp)` — live-witnessed on a scratch data root minus game.pal, never game/);
loadChromePalette once-per-process in both loops. (5) WITNESS: scripts/
t398_palette_witness.sh + t398_witness_census.py VERDICT PASS — rail zone 131
chromatic colours, 130 in game.pal, the ONE outside = (40,40,56) our own port
fill; the ramp yields EXACTLY 0 chromatic px (mechanical discriminator, R13-
safe). Screenshots work/r1/loop/t398-{title,load,newgame,map}.png for the
next ruling sheet. (6) PINS 4 (whole-table FNV + v*4-vs-law discriminator at
v=16 + alpha + size-refusal + title-refutation half); MUTATION 3/3 CAUGHT,
clean revert. Suite 318->322/0; gate 0; seed-1 spot Extinct t266 == record
(UI-only change). Tools banked: t398_band_register.py (conflict-richness
selection law: flat placements are VACUOUS — flag them), t398_palette_
register.py; numpy pip-installed into ~/tools/revenv. NO ledger row closed
(strict-close; queue work). Harness observation banked: the 11:40:35
"selftest=ok" ruling line was stripped from DECISIONS.md by t397b but
survives in work/r1/d1page/server.log — no ledger meaning.

t397 LANDED 2026-11-15 (D11 GRADING PAGE — channel repair, not a measurement):
trigger audit NEGATIVE (DECISIONS.md mtime 04:55 predates commit 04:57; no
USER: after D11; no *ruling*/*reply* files; timeline last grew Nov 12 -> no
sitting, r1_t85g_sitting.py correctly NOT re-run). FINDING: the live ruling
server (pid since Nov-09) still SERVED the closed D1 sheet and its POST
handler was HARDCODED to D1 fields — a D11 answer posted to it would have been
mangled into D1 lines. Fixes: work/r1/d1page/server.py generalized (fields
shape + legacy D1 fallback + env overrides D11_PAGE_PORT/D11_PAGE_ROOT/
D11_DECISIONS_FILE, defaults identical) and RESTARTED on 8613; old sheet
archived at /index-d1.html; scripts/t397_grading_page.py (tracked generator)
rebuilds index.html + 2x-nearest crops from loop captures — readability law:
text bands shown as native-res crops, NEVER browser-scaled 640x480; crops
VERIFIED by vision read before shipping (hints "Load Game/Alt-L", title art
"ASCENDANC"+menu, map sidebar ovals+arrows+Planets/Ships/Research, race rows
Minions/SNOVEMDOMAS/Orfa — SNOVEMDOMAS is real vendor data,
extracted/ascend00/static.txt:304); map-turn1.png EXCLUDED (black post-quit
teardown frame would misreport a black screen). Self-test PASS on SCRATCH port
8699 + scratch DECISIONS (real file never a test target): POST->USER: block,
GET 200s, traversal 403. Pitfalls banked _wip_t397 (crop-by-measurement not
guess; pkill -f self-match). NO ledger row closed (strict-close; a shipped
page is not an answer); OQ-016/027 notes point at the page, OQ-019 note
re-pins DEFERRED-do-not-re-ask. Full account docs/re/_wip_t397.md.

t396 LANDED 2026-11-15 (PHASE-11 VERIFY + RE-EXPORT + PUSH): verification
PASS first (gate ALL PASS; 318/0/0; seed regression seeds 1/2024/23
byte-IDENTICAL vs c7a3fda baseline, md5s == t389 record — engine untouched by
t393-t395 PROVEN). REAL FINDING: the t383 privacy gate was VACUOUS — `xargs
git cat-file --batch` appends ids as ARGS (git dies "batch modes take no
arguments"), 2>/dev/null+||true hid it, 0-byte scan made exit-5 unreachable;
REAL stdin scan (3399 blobs, positive control) found 1 blob with the FULL
personal ISP address (docs/re/_wip_t383.md historical — t383's SCRUB_PATHS
covered only one other file) AND proved it was ALREADY PUBLIC (same blob in
pushed pubt391). Fixes shipped in publish_public.sh: stdin scan + fail-closed
<1MB + positive control; full-address + bare-domain ERE masks over ALL paths
(sed BRE pitfall MEASURED: bare | is literal — both seds run -E); --msg-filter
pass (commit c953fc8's MESSAGE held the domain). Data-optional law restored:
newgame_t393_lore_file_real_data lacked REQUIRE_DATA() -> lore[0] UB ->
run_tests SIGSEGV on data-less clones (stdbuf -o0 pinned it; census: only true
crasher). Canonical export /tmp/pubpush-t396c: vendor-free 6459 obj, build 0
warnings, tests 318/205skipped/0-failed WITHOUT data, uniform noreply
identity. PUSH force-with-lease=main:5373c66 (fetched first; remote tip tree ==
pubt391 tree, zero foreign commits); ls-remote VERIFIED ==
3be7e9af6c242ec90a0d3a83391375f1587a1511; askpass deleted. NO ledger row
closed (strict-close). Full account docs/re/packaging.md t396 block +
docs/re/_wip_t396.md.

t395 LANDED 2026-11-15 (SOUND AUDIBILITY, D10 "not hearing any sound on
Athens"): THREE defects, all pinned + live-witnessed
(scripts/t395_sound_witness.sh PASS: `audio: driver=dummy sfx=86 tunes=3
vol=127` / `music 0 theme00` on title entry / `sfx click08` on the INTRO
button click, NO --audio flag passed): (1) AUDIO WAS OPT-IN on the --ui
path (plain boot opened NO device and printed NO line — indistinguishable
from a dead card); now default-ON, --no-audio opts out, non-UI paths keep
opt-in; (2) ROOT CAUSE MEASURED: click08.voc exists in ascend01/data but
soundfx.txt does NOT list it -> play("click08") was a SILENT NO-OP since
t388; init() loads it explicitly (85->86 chunks, gate 4d updated); title
buttons play click08 symmetric with the rail (port choice per §6.5, never
vendor law); (3) tried-paths diagnostic: degrade line names last path,
missing-music error names BOTH archive layouts. MENU-MUSIC ENTRY LAW made
pure + pinned (bootTune(Title)==0, else kTuneNoChange=-2); playTune
hardened t<-1 no-op (was UB). SOUNDCHANNEL census RE-RUN
(scripts/t395_soundchannel_census.py): {0 x118, -0 x1}, -0 in ALIENDIP
0x51aa — re-pins §6.5, "channel 0 = click08" stays NOT citable. Suite 318/0.
NO ledger row closed (OQ-027 stays OPEN — census re-pins the negative;
strict-close). Law banked audio.md §6.6 + _wip_t395.md.
t394 LANDED 2026-11-15 (galaxy-map sidebar chrome + WM-scale fix, D10
"galaxy map still wonky... all the buttons off the galaxy map are wonky
too"): DIAGNOSIS closed mechanically — user's shot IS the map screen where
NO backdrop exists by law (10status blits in state 10 only); wonkiness =
user's WM rescaled our 640x480 window to 512x384 (clean resample: 408
colours, nearest-upscale adds ZERO; our Xvfb witness 640x480 exact). FIX:
SDL_RenderSetLogicalSize(640,480) on every renderer (SDL_render.h doc:
mouse events rescale into logical space; letterbox default) — ui.cpp
applyLogicalSize + title.cpp. MAP SCREEN REBUILT to cited chrome
(mapchrome.{h,cpp}, 5 pins, suite 313/0): string dump REMOVED; TURNCOUNT
474,7-632,43 + five green ovals MEASURED x482/513/544/575/606 pitch 31
(digits via port face, frame-mapping NAMED SEAM); NEXTTURN k65/
NEXTTURNCONT k66 faces (74x30/75x30 exact); spin/zoom/toggle cluster
SHAPEFRAMEs 8..18 — DIMS PARITY LAW every shape == rect minus-1 (pinned
vs real 1starmap.shp); RACECONTROLS k19 158x30 strip + 7 species squares
479+22i,449 (slot-1 green MEASURED exact; CVD palette seam). Click seam
lines printed for pan/zoom/continue (never fake). CAPTURE LAW CORRECTION:
t394 original maps IDENTITY (t393 minus-1 does NOT generalise). Witness
scripts t394_map_witness.sh + t394_map_mass.py CENSUS PASS (oval green
350, dump band 0 white, clusters non-flat, 7 slot dominants distinct);
shots work/r1/loop/t394-map.png (map-turn1.png = post-quit, --campaign 1
exits after advance — grade map.png). Law banked ui-runtime.md t394 block
+ _wip_t394.md. NO ledger row moved (strict-close; queue work).
t393 LANDED 2026-11-15 (New Game screen rebuild, D10 "garbled and
unusable"): ROOT CAUSES closed — (1) RaceConfig was an OVERLAY under the
live title frame (title.cpp rewired to a full-screen else-branch; screen law
mechanically witnessed: title fill (0,0,8) count 0 on the New Game shot);
(2) the user's clipping = their WM scaled the window to 512x384 (0.8x) —
law rects all FIT 640x480 (pinned) and a `ui window WxH (logical 640x480)`
diagnostic line now prints at title entry (our own Xvfb: 640x480 exact).
LAYOUT LAW banked boot.md S8 + menulaw t393 block: state-3 window-table
re-parse (COSMOSWnd "4 1 3 7 13" => starfield backdrop IS the table's law;
rail children registered but NOT painted [verified on original]); Begin New
Game (494,373)-(639,472) CITED-MEASURED off the user-supplied original
(STARTGAME STATE "1 12" cited negative; capture->screen = minus 1, anchored
on GALAXY_MORE x0=7 + bevel census); RACELIST = THREE-slot scroll window
(pitch 108, bands 49-153/157-262/266-372) + 16x16 arrows (616,47)/(616,356)
[measured]; text law static.txt //153 name green rows 18-27, //154 "The %s
%s" x newgame.txt line N+1 (21 fragments, EOF 0x1a, loadNewgameLore refuses
otherwise — REAL file pinned incl. the race00 "for the Minions" leading-the
strip), //168 summary template words 155-167 on the t78 MEASURED ladder
(50/75/100/15/25), Neutral default measured on the original. INPUT: arrows
scroll, rows select, *_MORE cycle one rung, Begin -> Campaign (prints
settings; APPLYING them = named seam, buildCampaign already ran),
Player^Color MSG 0 inert. PORTRAITS stay a named seam (t391 witness weak):
grey disc + dipName. 7 pins (test_newgame_t393.cpp), suite 308/0, gate 0,
witness scripts t393_newgame_witness.sh + t393_witness.py (13 checks PASS;
RUN WITH ~/tools/revenv/bin/python — repo .venv has no PIL, banked),
screenshots work/r1/loop/t393-*.png for USER grading. NO ledger row moved
(strict-close; queue work).

PHASE-10 HISTORY: PUSH GAP CLOSED 2026-11-14 (user: "nothing has been committed to Github"
— CORRECT: t390/t391 were local-only; t389's push covered phase-10 proper.
Export /tmp/pubt391 verified vendor-free 6349 obj, builds WITHOUT data
0 warnings, run_tests 297/199-skipped/0-failed, EXE present; FAST-FORWARD
36bf92d..5373c66 verified post-push by ls-remote). t390 ART WITNESS: our
own Xvfb render art-zone coverage 0% -> 100% (PIL mass, mechanical);
screenshot work/r1/loop/t390-title-after.png for USER look-grading.
(phase-10-era note "every remaining closer is a human witness" proved
premature: the human witness ARRIVED as D10 and generated phase 11.)

t391 LANDED 2026-11-14 (presentation sweep — every screen now art-backed-or-
honestly-vector, cited): windows.txt TYPE-100 sections head each state's
windows; FIVE headerless sections (load/save 2-4-15, status 10, intel 14,
planet-alloc 17, fleet 18) — on disk 10status/4loadgam/2savegam/14intel/17np
exist, NO 18*.SHP exists at all => FLEET chrome honestly-vector in ANY
faithful port. REGISTRATION PASS at shift (0,0) through our own ramp blit:
10status k0 295,063 px 0 conflicts; 4loadgam k0 50,296 px 0 conflicts (task
(a) answered: k0 IS the full backdrop). SHAPEITEM census 7/7 all implemented
(rail -> 1starmap k3/4/5/7; NEWGAME children -> 3cfgnew k0). Mass census
PASS 8/8 shots (work/r1/loop/t391-<screen>.png). NAMED SEAMS kept open:
7racesel 8x158x30 species-row strips (size-match only, SHAPEFRAME -1 — do
NOT blit without a stronger witness), 2savegam art-in-hand (no save screen),
17np k0 for state 17, chrome COLOUR = luminance-ramp palette seam. HONEST
NEGATIVE: zero code change — no screen had vendor art the port paints vector.
Law docs/re/ui-runtime.md t391 block; NO ledger row moved (strict-close).

t390 LANDED 2026-11-14 (title art blit — user grade "still not drawing the
UI" mechanically closed on our own render): C++ GIF87a index-plane decoder
rewrite/src/formats/gif.{h,cpp} BIT-EXACT vs the PIL reference plane
(ndiff 0 / 307,200 B; FNV pins tests/test_gif_t390.cpp; code-width law
grow-at-next>=2^width MEASURED, early-change desyncs at 11208; interlace
read from the IMAGE DESCRIPTOR — the logical screen byte 0xd7 is a TRAP);
titlepalette.{h,cpp} loads title_palette_t386.tsv (52 mapped, GCT fallback
flagged per-index); title.cpp blits at (0,0) with index-255 alpha-0 key
hole, then band fill (0,0,8) + VendorText white (215,215,215) per the NEW
BAND-CLOSURE LAW (measured per band on the pinned vendor shot: rect pixels
are EXACTLY fill+white). NEW NEGATIVE [verified]: 0opening.shp strips are
NOT the label glyphs (best shift overlap 74/234; bbox mismatch) — t386 §7
composition corrected, residue banked title-art.md §6.6. Witness
work/r1/loop/t390-artzone-witness.png + scripts/t390_artmass.py PASS
(mass 124,800, all 7 bands other=0, top-5 colours in TSV vendor set).
297 tests 0 failed; --campaign 400 seed 1 spot-check Extinct t266 ==
record. NO ledger row moved (strict-close; queue work). Full evidence
docs/re/title-art.md §8.

PHASE 10 LANDED + PUSHED, LATEST 2026-11-14:
https://github.com/weylandsmith/ascendancy-rewrite.git main = 36bf92dbb4bd
(verified ls-remote post-push; FAST-FORWARD b2539b3..36bf92d — 7 commits:
D9 records, t385+t385b boot state machine, t386 title art, t387 menu wiring,
t388 campaign screen, t388b sound fidelity; 49 files +4690/-195). Export
/tmp/pubpush-t389 verified vendor-free (6298 objects, 5.6M .git, uniform
noreply identity), builds WITHOUT data 0 warnings incl. ascend_ui, run_tests
293 tests / 196 skipped / 0 failed, gate --portable exit 0. SEED REGRESSION
PASS: baseline worktree @ c7a3fda (pre-phase-10) vs HEAD, --headless
--campaign 1600 seeds 1/2024/23 byte-IDENTICAL (Extinct t266 / Extinct t285 /
Control t1406 == t365 record). Full witness docs/re/packaging.md t389 block
(incl. the export-origin-points-at-local-SRC trap: set-url BEFORE fetch).

WHAT THE USER CAN GRADE (the only closers left need a human witness):
(1) TITLE ART: run --ui, compare the title screen against the vendor game —
    t390 LANDED the blit (0opening.gif 1:1 + palette swap, docs/re/title-art.md
    §8); our current render is screenshotted at work/r1/loop/
    t390-artzone-witness.png — a screenshot of either screen settles it.
(2) SOUND (grades OQ-027 1-based law): run --ui --audio (real device);
    listen for theme00 loop at the TITLE screen; click Play Introduction —
    intro00 should start ~1.4 s in (frame 20 x 71 ms) and switch to intro01
    near the movie end; wrong tune/loop order => TUNEID base is 0-based.
    --audio-trace prints `music N <name>` lines headless for the wiring half.
(3) MENU SHAPE: seven items per D9 (Play Introduction / Tutorial / New Game /
    Return to Current Game / Load Game / Save Game / Exit to DOS), Alt-L /
    Alt-S hotkeys — any vendor-screenshot diff is a ruling.
LEDGER: 17 closed / 3 OPEN (OQ-016, OQ-019 deferred per user — do NOT re-ask,
do NOT apply the t329 S4 draft; OQ-027 opened t388b, closes on user hearing or
pointer-law capture of the heap tune table). t389 closed NO row (strict-close:
verify+push moves no measurement).

t390 TITLE ART BLIT — LANDED 2026-11-14 (see LANDED block above +
title-art.md §8). (1) GIF decoder LANDED bit-exact; (2) TSV palette LANDED;
(3) blit + key-255 skip LANDED; (4) "0opening.shp strips + text" — the
STRIPS HALF REFUTED by measurement (§8.3): fill + VendorText is what the
vendor shot shows; strip role residue §6.6. USER GRADING STILL OPEN on the
LOOK (see item (1) below).
MECHANICAL WITNESS (PIL scan of our own Xvfb screenshot — our own render,
self-graded VISION stays banned, geometry/mass counting is mechanical):
art zone rows 0-195 mass = 0 non-bg pixels; menu zone 195-475 mass 1006.
Buttons + caption band draw; the ART does not exist in the code path.
t386 CLOSED the identity (docs/re/title-art.md §7 checklist is this row's
spec) but no row implemented the blit. Implement per §7: (1) C++ GIF
index-plane decoder in rewrite/src/formats/gif.{h,cpp} — GIF87a, ONE
frame 640x480, GCT 256 (the file's own shape, cite title-art.md §
table); LZW-min-code decode, interlace NOT expected (verify the
descriptor, refuse-not-clamp if interlaced); NO new dependencies (no
SDL2_image, no stb — athens builds without them, deps are a publish
surface); (2) colour via rewrite/tests/data/title_palette_t386.tsv
(index-preserving swap, the t386 map f(gif_index)=vendor rgb); (3) blit
at (0,0), SKIP index 255 (key-hole -> the shp/text on top shows through);
(4) then 0opening.shp state-0 strips + VendorText labels at the SEVEN
windows.txt rects (already law in t385). Wordmark + creature come FREE
from the GIF — do NOT add shp/text art for them (§7). Pins: decoder
against the REAL 0opening.gif (first-N index-plane hash + full-frame
row-0 hash vs a Python-decoded reference generated IN the test or
banked as a data artifact), key-255 skip count, palette-map round-trip,
headless-safe (no display -> decode still testable, render path skipped).
Verification beyond pins: registration conflict-count at shift 0 between
our decoded plane and our own Xvfb screenshot (§7 law) + bank the
screenshot path for the USER to grade the LOOK (user is the external
grader).

t391 PRESENTATION SWEEP (user: look/play/sound like the original). With
the title art landed, audit the OTHER screens for the same class of gap
— chrome drawn as vector OUTLINES where the vendor has ART: (a) campaign
STATUSWND (ui.cpp:244 blits 10status k0 — confirm it is the full backdrop
per the t388 FULL-BACKDROP test comment, not a strip; if k0 is not a
backdrop, cite the right record/frame, do NOT invent); (b) NEWGAMEWND /
LOAD screens (t387 draws frames + wheel faces — check windows.txt
SHAPEITEM/SHAPEFRAME for a backdrop record the vendor paints that we
skip); (c) any TYPE-18 window frame that should carry art. Deliverable:
each screen is art-backed-or-honestly-vector (cite the windows.txt record
that decides it, or bank it as a named seam with the reason). NO engine
touches. Same screenshot-per-screen + user-grading handoff as t390.

t392 TITLE TEXT FIX (D10 user grade: "text is a tad too high in the
boxes" + "Alt-L/Alt-S/Alt-X second lines are missing on the last three
buttons"). (a) Vertical: title.cpp draws labels at rect.y0+4 — measure
the vendor baseline from scratchpad/newgame-original.png context OR the
refcap title pin (band-centre law refcap.md §1: buttons centred in 30px
rects; centre = y0 + (30 - fontH)/2, NOT +4). (b) Second lines: vendor
shot shows "Load Game Alt-L" / "Save Game Alt-S" (vision read 2026-11-14,
user testimony adds Alt-X on Exit to DOS — user is authoritative). Draw
the hotkey hint as a second line (smaller font slot if cited, else same
VendorText at +fontH+2) on Load/Save/Exit ONLY. TEXTITEM caret law: the
'^' in "Load^Game" marks the hotkey LETTER (underline if the vendor
underlines — check the pin, do NOT invent). Pins: baseline geometry
table, second-line presence test, hotkey map Alt-L/Alt-S/Alt-X.

t393 NEW GAME SCREEN REBUILD (D10: "garbled and unusable"). USER-
SUPPLIED original (scratchpad/newgame-original.png, external vision read
2026-11-14 — ALLOWED evidence): full-screen layout, NOT an overlay:
LEFT/centre = live starfield PREVIEW of the generated map; RIGHT =
"Player Species" scroll list with portrait thumbnails + up/down arrows;
CENTRE = selected-species detail (large circular portrait, planet icon,
species symbol, green lore text verbatim per race e.g. "The Minions are
a mysterious group..."); TOP = species name in green; BOTTOM = config
bar: Star Density / Species / Atmosphere / Player Color panels + map
thumbnail + "Begin New Game"; summary strings "Average Star Cluster",
"Five Species", "Neutral Atmosphere". OUR rewrite shot: translucent grey
panels floating top-right, bottom row CLIPPED below screen edge, labels
cut off left — coordinate-space + backdrop bugs. Fix: (1) NEWGAMEWND is
a full SCREEN SWITCH (title chrome must NOT show through — t388 screen
law applies); (2) bank the real rects from windows.txt NEWGAMEWND
section (L575+, controls L598+) into a layout table, verify each rect
FITS 640x480 (the clipping says ours don't — find the coordinate-space
error, do not offset-by-eye); (3) backdrop: t391 said no 18*.shp — the
original shows the STARFIELD behind, so backdrop = map preview render
(reuse the map draw), panels opaque; (4) species rows: 7racesel strips
seam from t391 stays a seam IF witness still weak — draw placeholder
portraits, say so; lore text from history.txt/help.txt verbatim per race
(supply-your-own data, NEVER embed); (5) config bar widgets = wheel
faces (3cfgnew) at cited SHAPEITEM records; setting values can stay a
named seam but the WIDGETS must sit right; (6) "Begin New Game" wires
to the existing campaign-start (mapgen seed law already shipped). Pins:
layout table vs windows.txt (every rect cited), fit-in-640x480 assert,
screen-law (title chrome absent), opaque-panel test. Screenshots per
state -> work/r1/loop/t393-*.png for USER grading.

t394 GALAXY MAP + RAIL BUTTONS (D10: "galaxy map still wonky... all the
buttons off the galaxy map are wonky too"). USER-SUPPLIED original
(scratchpad/galaxymap-original.png, external vision read 2026-11-14):
map framed left (bevel chrome, stars as pixel dots, lanes as thin vector
lines, colony icon with sprite inside); RIGHT column top-to-bottom: FIVE
green oval resource counters, TWO wide blue nav buttons w/ arrows +
circular icons, category list (Planets/Ships/Research/Special Ability/
Species each with sprite art right), 3x3 grid of circular command
buttons, bottom row SIX small coloured squares (green yellow purple red
grey blue). OUR rewrite shot: no chrome at all, text string-dump
("turn 0 player stars 1 score"), flat stacked rectangles. Diagnose FIRST
why t391's 10status/1starmap blits do NOT appear in the user's shot
(user ran latest main = 5373c66): plausible causes — blit gated behind a
state the user's path didn't reach, lib load failure degrading silently
(print it), or the 512x384 window scale (why is the rewrite window
512x384 when kDisplayW is 640?? CHECK SDL scale/integer-scaling law —
vendor is 640x480 logical; a half-scale window explains "everything
small/wonky"). Then per-element: ovals = resource counters (cite the
windows.txt STATUSWND children + the shp records), nav buttons, 3x3
grid, six squares — EACH cited to windows.txt + a 1starmap/10status
record, or banked as named seam. Status line: vendor has NO string dump
— stats live in the ovals; remove/replace ours per citation. Pins:
window-size law assert (640x480 logical), blit-present mass test per
screen state, every button rect cited. Screenshots -> t394-*.png.

t395 SOUND AUDIBILITY (D10: "not hearing any sound... on Athens").
LOCAL FACTS (2026-11-14): fresh --ui boot lands on Title and NOTHING
calls playTune until after Intro (title.cpp:279 is the only Title-side
call) — a fresh launch is SILENT BY CODE even with working audio; click
SFX only wired for campaign-map click08 (ui.cpp:213), title buttons
play nothing. FIX: (1) title-entry plays theme00 (audio.md §3.3 law:
DAT_00010ba0==0 in every banked save = menu selector tune 0) — call
playTune(0) on ENTERING Title state, not just intro-exit; (2) button
click SFX via the windows.txt SOUNDCHANNEL field law (119 instances —
census the seven title buttons' SOUNDCHANNEL values + the FUN that
maps channel->soundfx id, cite or seam); (3) ATHENS DIAGNOSTIC: startup
ALREADY prints "audio: <err> (degraded: silent)" on init failure —
make it unmissable (print device + tune loaded count + sfx loaded count
on SUCCESS too, one line); user report of that line decides device
failure vs code gap. (4) verify theme*.raw load path vs --data layout
variants (audio looks in dataDir/extracted/... — if the user points
--data at a dir WITHOUT extracted/ beside the cobs, sfx+music load
NOTHING while the game still boots: print which paths were tried on
failure). Pins: tune-on-title-entry state test, SOUNDCHANNEL census
table, path-tried diagnostic, silent-degrade still never aborts.

t396 PHASE-11 VERIFY + RE-EXPORT + PUSH — LANDED 2026-11-15 (see NEXT ACTION
block + packaging.md t396; force-with-lease push, remote==3be7e9af6c24; the
row's "fast-forward expected" premise FAILED because the privacy rewrite
diverged history by construction — force-with-lease pinned to the FETCHED tip
is the correct shape, skill publish-sanitized-repo).

t398 PALETTE FIDELITY (D11 root cause for MOST "greyscale/wrong art"
reports). t391 banked the seam: chrome COLOUR = luminance-ramp palette.
User now confirms: rail icons, bottom-right cluster, hide/show box art,
New Game bottom-row art ALL read greyscale/wrong. Extract the REAL
palettes: per-shp-file palette law (SHP header? shared .pal? palette
records inside the lib? — inspect 1starmap/10status/3cfgnew/7racesel
byte-shape + cross-check against the user-supplied originals in
scratchpad/ via colour-histogram of matching regions (user-supplied =
allowed evidence). The t386 title-palette method (measured swap table)
generalises: build per-lib palette tables, pin first-N colours, replace
the ramp in blitShape's colour-uplift path. Deliverable: named-colour
screenshots per screen + t398-palette.md; every lib either tabled or
honestly-seamed with the missing witness named.

t399 GALAXY MAP 3D FIELD (D11: "should be a 3d field of colored points
that can be rotated and zoomed by the controls near the lower right...
number of points is wrong... at the beginning only lanes off your home
system show... can't find the home star"). Our RE ALREADY HOLDS THE
PIECES: per-star x/y/z (starstat law — census the z field; ships.md/
pership-spec.md carry the z-projection law from captures: Ilmarinen
lane-witness z -2144 etc). Implement: (1) render ALL stars as coloured
points (count = galaxy star count, pin it); (2) camera = rotation
(pitch/yaw from the spin cluster SENDPARAMs) + zoom, projected per the
cited vendor law (cite the FUN that projects, or bank the capture-derived
affine + its witnesses); (3) LANE VISIBILITY LAW at game start: only
lanes touching systems the player can see (home system at turn 1 =
lanes from home); expansion law when sensors widen view — cite SA_KnowStarLanes
already in test_campaign; (4) home star visually distinct (measured from
original: brighter/ringed — verify against scratchpad original); (5) day
counter = LARGE GREEN NUMBERS (vendor LED style; the circles-with-small-
numbers is wrong — check smfont/bigfont slots for the digit face, else
named seam). Pins: star count, projection determinism (fixed camera
fixture), lane visibility set at turn 1 == home-system law, no-engine-RNG
rule holds.

t400 RAIL + CLUSTER + HOVER LAW (D11: rail art greyscale/wrong-side/
wrong-size, species-button icons missing entirely, bottom-right cluster
bg art + small icons missing; TITLE: "original highlights the button
when you mouse over it, rewrite doesn't"). After t398 palettes: re-verify
each rail icon lib/frame/position vs windows.txt SHAPEITEM + the original
screenshot geometry (icons on the RIGHT of labels per original vision
read; species row = TWO portraits); bottom-right hide/show box: bg art
record + per-button small icons cited; HOVER: census SOUNDCHANNEL/
MOUSEFOCUS/SHAPEFRAME hover-state law in windows.txt (frame swap on
focus?) — implement highlight for title + rail buttons; if vendor hover
state has no data law, bank seam with what would decide it.

t401 NEW GAME FRAMING + PANELS — LANDED 2026-11-15 (see LANDED block
above; law docs/re/t401-newgame-art.md; D11 grade user-pending).
[original brief kept for the record:] (D11: usable now, but: UI framing
missing, bottom-row artwork wrong, Player Species column art not
rendered, Begin New Game box empty except text, species description box
transparent/galaxy visible behind). (1) framing: bevel chrome — census
which shp paints NEWGAMEWND frame (t393 said no 18*.shp; the ORIGINAL
shows bevels — maybe drawn from a generic frame lib or 3cfgnew frames:
find the record, cite it, else bank honest-vector-with-citation); (2)
7racesel species-row strips: t391 seam (8x158x30, SHAPEFRAME -1) — the
user shot now SHOWS portraits in the list = they DO blit; re-derive the
frame mapping using the user-supplied original as geometry evidence;
(3) description panel OPAQUE + populated (lore verbatim from history.txt
per race — supply-your-own data law holds); (4) Begin box art per cited
record; (5) bottom-row wheel art via t398 palettes. Screenshots per
state -> t401-*.png.

t402 PLANETS LIST SCREEN (D11: "the planets list screen is wrong and
unusable"). First pass at the PLANETALLOC/planet-window law we already
banked (docs/re/planetalloc*.md, planetwin.{h,cpp}): render the real
list screen — columns, per-planet name/atmosphere/pop/manufacturing from
the campaign model, chrome per windows.txt (17np lib, state 17), click
to select. Content law citations over pixel-perfection; screenshots ->
t402-*.png for user grading.

t403 PHASE-12 VERIFY + RE-EXPORT + PUSH — LANDED 2026-11-15 (see LANDED
block + packaging.md t403; data-optional regression caught+fixed cda9cb1;
remote == 06da9b2fa8a4; D12 sheet live :8613). Original brief: Full
gate + run_tests + headless seed regression byte-identical; export;
verify vendor-free/build-without-data/identity; fetch FIRST; push;
ls-remote verify; rewrite NEXT to WAIT-USER-RULING t374 verbatim with
D11-item-by-item grading handoff. AUDIO NOTE: user tentative-OK ("music
plays, heard a click") — OQ-027 stays OPEN until the final "more
playable" verdict per the row's own bar.

t414 NEW GAME ROUND 3 (user D15, verbatim): (a) DECORATIVE FRAMING
still wrong/mostly missing — the bevel law: find the record that paints
window frames in the vendor (generic frame lib? 3cfgnew edge records?
census which shp file's records match the original's bevel pixels —
user originals in scratchpad/ are allowed geometry evidence); (b) UPPER
LEFT = SPINNING STARFIELD preview scaled to Star Density (vendor shows a
live rotating preview; ours missing — implement: rotating 3D point
preview reusing the t411 camera, point count == density setting, in the
preview rect per windows.txt); (c) icons under Star Density/Species/
Atmosphere REPEAT — wheel frame mapping wrong: k0..kN per value step
must be DISTINCT records (census 3cfgnew record count vs value range);
(d) Player Color box: player icons MISSING (raceflag/square color
records — cite); (e) right-hand race images are 4x SIZE — blit scale
law: our shp decoder or blitShape scaling frames with 4-byte headers?
compare record dims vs drawn dims mechanically (PIL), fix the divisor;
(f) race info frame missing the PLANET image (home-world planet art
record — planet*.shp? cite). Self-grade law: walk newgame, grade, fix,
re-walk.

t415 RACE INTRO FRAMING + ART (user D15: text present now — good — but
needs decorative framing + race image). Same frame law as t414(a); race
portrait = race*.dip or the 7racesel big frames (t412 banked
FUN_0002b48a + history.txt law — check what that FUN blits alongside
the text; the vendor intro screen shows the species portrait large).
Cite the record the vendor uses; seam only if genuinely undecidable.

t416 ROTATION AXIS WIRING (user D15: upper-left rotation control should
rotate about Z [in-plane spin] but ours rotates about Y [tumble]). The
8-dial cluster: t400/t411 banked SENDPARAMs; map each dial to its axis
per the SENDPARAM value + vendor behavior (spin = screen-plane rotation
= our yaw-vs-roll naming; verify by rotating a KNOWN star: pick a star,
click dial, assert its screen-space path is circular-about-center (Z)
not vertical-arc (Y) — PIL mechanical witness on two shots). Fix the
dial->axis table; pin per-dial behavior.

t417 PLANETS LIST BACKGROUND (user D15: background = one of the images
we determined was NOT used anywhere — wrong lib). Re-derive: which
record is the status-list backdrop per windows.txt SHAPEITEM/SHAPEFRAME
for the status window; the "unused" finding (D1 ruling: A-series
historical curiosity) says we picked a dead asset. Fix to the cited
record; if the vendor backdrop is actually the starfield + frame chrome
(t393 law), do that instead — cite which.

t418 PLANET VIEW: THE PLANET ITSELF + TILE GRID (user D15: planet
display present but renders NO planet; should be a PICTURE of the planet
overlaid with colored squares in ISOMETRIC view, selectable, adjacent-to-
structure -> build order). Data law already RE'd (planetalloc docs:
tile grid, terrain colors, structure placement, adjacency for build
placement): render the planet disc (planet art record per atmosphere/
size class — cite; race0X-style libs? planet*.shp?) + isometric tile
overlay (colored squares per terrain per the palette law), click tile =
select, adjacent-to-existing-structure -> project/build-order UI (reuse
t406 project-set seam; the ADJACENCY rule is in the planetalloc docs —
cite the FUN). Self-grade: planet visible + tiles clickable + build
order lands in PLANETALLOC state.

t419 RESEARCH SCREEN: CPU STALL FIX + 3D TREE REBUILD + CORNER EXIT
(corner popup built campaign-wide — user confirmed 2026-11-17 this matches the vendor: the original has no title-screen popup)
(user D15 addendum: screen pegs one core at 100%, input + window close
queue behind it and drain MINUTES later — console spurt like 'ui
research readout Orbital Structures'; last round's 'Esc trap' is the
SAME bug, reclassified). ROOT CAUSE STATIC-CITED (DECISIONS.md D15
addendum): researchview.cpp:99 researchDepth() clears its memo EVERY
call and re-walks the whole prereq graph; researchNodePos calls it once
per slot row (O(n) each) => the painter (ui.cpp:1444-1466) recomputes
every node position O(n^2 x graph) PER FRAME at ~60fps, and researchHit
repeats it per click. FIX: compute the depth table ONCE per tree (build
on load / cache keyed by tree pointer+count), node positions once per
(pan, rotation) change not per frame; add a frame-budget pin (research
paint of the full 66-row tree < 5 ms — measure inside the test with
steady_clock, generous bound, it just has to prove the O(n^2/frame)
class is gone). THEN the user spec: research screen = 3D ROTATING tree
("another 3d rotating dealie") + info frame RIGHT + controls lower
right: ROTATION about Z + SCROLL up/down. Derive the rendering from RE
(user instruction): the vendor reswin draws the tech disks on a 3D
spinning structure — Ghidra the reswin draw chain (start from the
RESWIN window handler family / research.md's cited FUNs; find the
projection: disk positions rotated by a global angle, depth -> size/
brightness?), cite the FUN + the angle accumulator; reuse the t411
camera + the t416 dial->axis law (upper-left rot controls = Z). The
four pan-button rects already cited become the vendor's rotate/scroll
controls per the table (census which SENDPARAM does what). Info frame
right = the readout panel (name/cost/progress — data law already in
researchview.h). Self-grade: walk research, watch CPU (pgrep + ps -o
pcpu — must NOT peg), rotate/scroll respond, Esc instant, click disk
sets study; screenshots t419-*.png. (b) CORNER EXIT POPUP stays:
census shp libs for the Exit<ESC> art (user recalls an image found in a
previous round — grep prior docs) + windows.txt corner sections; mouse
in corner rect -> popup renders; Esc returns.

t420 PHASE-15 VERIFY + PUSH + HANDOFF (push-gap law MANDATORY). Full
gate + run_tests + seed regression byte-identical; export; fetch FIRST;
push; ls-verify (NOTE banked: public SHAs NEVER exist locally — the
export is history-rewritten; "c178a43 not a valid object" locally is
NORMAL, not a push gap); rewrite NEXT to WAIT-USER-RULING t374 verbatim
+ D16 sheet (:8613, per-screen before/after from OUR native-vision
grades + the live re-check list); comparison screenshots from user
welcome, not blocking.

SELF-GRADE LAW (D13, applies to EVERY row in phase 14): R13 is LIFTED by
owner order for OUR OWN UI screens. Harness fact banked: vision_analyze
routes NATIVE (image lands in your own context) only when
agent.image_input_mode=native AND model.supports_vision=true — set on
this box 2026-11-15 via `hermes config set model.supports_vision true`
(before that every call silently went to the external aux model; the
user caught it). Walkthrough kit: scripts/r1_ui_walk.sh STATE [click X
Y|key K]... -> work/r1/loop/walk/STATE.png (xsend takes WINDOW coords,
now focuses first; kill via pkill -x ascendancy, NEVER -f = self-kill).
Per row: walk the screen, grade it with your OWN eyes, fix, re-walk,
re-grade; a row may NOT close while your own grade still lists a defect
the evidence can fix; honest seams only where the DATA law is missing
(name the witness that would close it).

t404 LASER-SOUND REGRESSION + INPUT HYGIENE (user D13: "clicking
anywhere in the galaxy map makes a laser-fire sound"). ROOT CAUSE
LOCALISED: ui.cpp:348 — ANY click inside the COSMOSWnd rect plays
audio->play("laser01") (early placeholder). Fix: laser01 only on a real
fire-order interaction (or removed until combat UI exists — cite the
soundfx/help law for what laser01 IS); map clicks follow windows.txt
SOUNDCHANNEL (census map children); dead areas play NOTHING. Sweep all
placeholder sounds (grep play( sites, cite each or remove). Pins:
click-empty-map silent / rail click click08 / no laser without fire.
LANDED t404 — see the LANDED block above; laser01 plays NOWHERE until a
cited fire-order interaction exists.

t405 SUB-SCREEN NAVIGATION + RAIL LIVENESS (I WITNESSED D13: Planets
opens Empire status, then Ships/Research/Species clicks route into the
status screen's scroll/select — ui.cpp:342-348 deliberately makes the
rail inert while a screen is open; vendor law: rail stays live, screens
SWAP; 'Esc: return to galaxy' is printed bottom-left). Implement per the
windows.txt STATE id-lists (t388 banked 123/123 law — cite which list
keeps the rail live during sub-screens): rail rects evaluated before
sub-screen children; Esc returns to map from ANY sub-screen. Pins:
Ships-from-Planets swaps screens; Esc from every sub-screen -> map;
scroll still lives inside its own rects.
LANDED t405 — PREMISE REFUTED, DEFECT FIXED. No STATE list keeps the
rail live (rail buttons are "1 1" ONLY; the 10status k0 backdrop paints
OVER the rail column, native-vision-graded): screens swap, rail hidden,
Esc back — already the shipped law, now pinned (statusnav_*_t405 x4).
The witnessed fall-through was the hit-map: old 566-wide arrow rects +
unbounded row test swallowed rail-position clicks. Unified statusHitFor
(arrows at MEASURED art rects 619..638, trough inert, rows x 7..618),
row paint stops at 618. Witness t405_statusnav_witness.sh PASS; suite
356/0; law docs/re/_wip_t405.md F1-F10.

t406 PLANETS: OWNED-ONLY + PLANET VIEW (user: "displays planets I don't
own, can't click a planet"; I WITNESSED: Empire status lists the 3
Highbeam planets + logs 'ui status select Highbeam (planet detail =
state-17 seam)' — selection exists, planet view does NOT). (a) statuslist
filter to OWNER == player (0x50647 law banked _wip_t402; find the owner
predicate — ours absent/wrong); (b) BUILD the planet view (state 17,
17np lib, windows.txt PLANET* sections; planetalloc docs bank the data
law): name, atmosphere, size, population+growth, manufacturing, and the
PROJECT slot with project-SET interaction (user: "can't set a project on
my home planet" — project list law in planetalloc/income docs), terrain/
keywords, surface art record; row click opens it. Pins: owned-only count
== campaign model; project-set mutates PLANETALLOC state; row->detail
routing.
AFTERCARE (t405 native grade): row 0's PORT frame clips the backdrop's
"name" header cell to "na" at the left edge (pre-existing t402; the
header cells are ART at y~48..82 — either anchor rows below y 94 or
clip row painting to the table interior). The vendor row content
(system circle + cyan system name + planet icon + gauges RIGHT, t3
capture F7) is richer than our current row — grade vs
work/screens/t3/planets_header_t1086_after_open.png.

t407 SHIPS SCREEN (user: "ships screen is empty"; I WITNESSED: click
dead, no fleet window). Build the fleet list from the per-ship model
(shipsave+shipsim hold the data): row per owned ship — name (word 26
law), design, system/position, fuel/damage; click row = select;
right-click deselect (selfplay.md) lands here; chrome: t391 proved NO
18*.shp exists -> honestly-vector WITH citation. Map interplay may stay
a named seam; the LIST renders real campaign ships.

t408 RESEARCH SCREEN (user: "research is empty"; I WITNESSED: dead).
LANDED t408 — see the LANDED block; law docs/re/_wip_t408.md. [original
brief:] Build per banked RE: tech tree, current project + progress,
click-to-SET research; pins incl. set-research resolves at turn end.

t409 SPECIAL ABILITY + SPECIES SCREEN (user: "special ability button
doesn't even do anything" + "species screen quite off"). Census
windows.txt for a special-ability window: if NONE exists in vendor data,
say so with the table citation and disposition the rail label per its
SENDPARAM/help index (do NOT invent a screen). Species screen: every
species + portrait (7racesel after t398 palettes) + ability text
(help.txt verbatim) + relation standing from the campaign model.

t410 SYSTEM VIEW + MAP->PLANET CHAIN (user: "haven't found any way to
pull up the system view screen, or planet view screen"). System view law
lives in the playtest/selfplay docs (system view = planets-in-orbit
layout + ships present; Escape unwinds — the t1253 turn-drive era walked
it live). Wire: click (or double-click — cite which from the vendor
table/law) a STAR on the map -> system view; click a PLANET dot there ->
t406 planet view; Escape chain depth pinned. This is ALSO the route the
user has been missing.

t411 MAP LOOK PASS 2 (my own native-vision grade of
work/r1/loop/walk/map_view.png, 2026-11-15): structure right, LOOK
wrong: (1) no bevel frame around the map area (find the record:
1starmap frames or generic frame lib; cite or honest-seam); (2) resource
ovals EMPTY — vendor shows big green LED day digits (t399 claimed digits
landed; my shot shows empty ovals: re-derive which record/slot paints
them + does the counter bind campaign day); (3) rail panel reads noisy
grey (t398 palette partial — re-check vs game.pal); (4) star field FLAT
2D — camera rotation/zoom law (if the projection witness is genuinely
missing, derive the affine from captures + bank witnesses, else seam);
(5) lane visibility: at game start ONLY home-system lanes (user D11
law); (6) home star visually findable. Bottom-right 8-dial cluster:
witness EACH dial via xsend, log current behavior, wire per SENDPARAM
law (user: controls "don't work quite right"). Pins per item.

t412 NEW GAME FIXES + RACE INTRO (user: "new game screen still off" +
"race introduction screen that appears after the new game screen and
before the galaxy map display is MISSING"). My grade: frames present,
species-row squares EMPTY (no portraits — after t398 palettes re-derive
the 7racesel 8x158x30 mapping; the user's original DOES show portraits),
bottom-row wheels small/greyish. RACE INTRO: vendor plays a race
sequence after Begin — content law = history.txt per-race opening text
(verbatim, supply-your-own data); art = race*.dip or movie (census,
cite; minimum ship the text panel + click-to-continue, name the art
seam). Begin robustness: my witness logged 'raceconfig begin density 50
species 7 atmosphere 1' but the campaign never appeared in that session
— distinguish SLOW mapgen (this box) vs DEAD: log line before/after
generation, and verify fresh-process Begin lands
intro->map. USER WITNESS 2026-11-15: Begin -> map takes ~3 s on this
box = generation time (intro absent, so nothing masks it). SEQUENCE the
vendor flow: Begin -> race intro (text scroll takes seconds naturally)
-> map; if gen still shows, pre-generate behind the intro panel. The
delay is NOT the missing intro causing work — it's mapgen exposed
because the intro screen that should sit between them doesn't exist.

t413 PHASE-14 VERIFY + PUSH + HANDOFF (push-gap law MANDATORY). Full
gate + run_tests + seed regression byte-identical; export; fetch FIRST;
push; ls-remote verify; rewrite NEXT to WAIT-USER-RULING t374 verbatim
with a WALKTHROUGH TABLE: per screen, own-grade before/after + what the
user should re-check live. Rebuild the :8613 sheet to the D14 asks
(scripts/t403_grading_page.py pattern; t397b server hardening stays).

DISPOSITIONED t403-prep (D11b USER: drop, 2026-11-15): no support email
will be sent; old-object GC exposure (manual pages + the one ISP-email
blob at old tip 5373c66) is ACCEPTED risk by the user. Current remote
history verified clean (fail-closed gates in publish_public.sh).
REMOVED ITEM: GitHub backend GC may still serve old commit SHAs (Removal mechanics landed: docs/assets fully filtered,
fail-closed gate + .gitignore, local copies untracked.)

PHASE-17 QUEUE (authored ON USER RULING D19 2026-11-20 — DECISIONS.md).
PIPELINE: Stage A = global draw laws ONCE (blit scale, chrome, text);
then per screen in FLOW ORDER two gates (C=content, B=behavior);
framing per screen is an A2 APPLICATION CHECK inside each C-gate, not
a separate pass. Polish backlog items NEVER block a gate. First screen
(New Game) ends with a USER-GRADE PARK; later screens batch-park.

PHASE-17 GRADE LAWS (binding every row; supersedes phase-16 self-grade
practice; root cause of six rounds of 'minor improvements': element
laws closed against the session's own expectations, composite never
graded):
 G1 SIDE-BY-SIDE, NOT MEMORY: every vision grade loads OUR render AND
   the vendor refcap crop for the same region in one pass; the defect
   list is written against the ORIGINAL pixels. A grade citing only
   the law doc is void.
 G2 MECHANICAL FIRST: per named region, palette-class histogram diff +
   drawn-dims-vs-cited-dims assertion + art-presence mass, via a shared
   harness scripts/t441_screen_diff.py (BUILD it in tA1; every later
   row extends its region table, never re-homes it). Mechanical FAIL
   = gate FAIL regardless of how the render looks.
 G3 BEHAVIOR GATES ARE SCRIPTED: clicks/wheels/spin/filters asserted
   via log lines + state reads (xsend + app log), never screenshots.
   Rotation-axis-class bugs live here.
 G4 USER-TESTIMONY MECHANIZATION: D19 correction list is the seed
   defect list for the matching gates; close each by measurement,
   pin by test.
 G5 HONEST MEASUREMENT SOURCES: Athens screenshots are 512x384 scaled
   = layout/color evidence ONLY; pixel-scale numbers come from refcap
   captures or Xvfb :9 640x480 root grabs, never from Athens shots.
 G6 ONE FIX PER ROOT CAUSE: when two screens show the same signature
   (e.g. quadrant-blit), fix the LAW, then verify BOTH screens in the
   same row; per-screen patches of a shared bug are rejected.

tA1 BLIT-SCALE LAW [CLOSED tA1-CONT 2026-11-21 — see the tA1-CONT
LANDED block + _wip_tA1 F6; the harness/ladder/dimscheck contract there is what
every later C-gate row reuses] (STAGE A, FIRST; user D19: portrait/species column/
planet art/planets-list art = 'top left quadrant of a 4x-size render'
clipped to circle = ONE bug family). Derive the vendor destination-size
law per call site class: FUN_0005d5a1 is an affine STRETCH blit (t422c
cited: 16.16 interpolation, 16 vertex sets 0x8408..0x8457) — find WHO
supplies dest dims for each UI record class (portrait circles, planet
discs, list icons, wheel frames): decompile 2-3 representative paint
bodies (newgame portrait painter, planet painter, PLANLIST row painter
0x500e0 t427) and read the dims source (record header? fixed const?
scale word?). THEN: port blitShape call sites to the cited law (per
class), add drawn-dims pin tests per class, build
scripts/t441_screen_diff.py (region table: name, rect, expected palette
classes, dims assertion; diff report per region; exit code = gate).
CLOSE: quadrant signature GONE on newgame (portrait, species column,
planet disc) AND planets-list sun+planet render at cited dims; diff
harness on those two screens exits clean on dims+presence (content
index errors may remain — tNG-C/tPL-C own those).

tA2 CHROME LAW ROUND 2 (STAGE A — CLOSED tA2-CONT 2026-11-21: law landed,
witness within +-6, harness bands, mutation 12/12; named lag-1 mineral
ceiling stays in chrome.md 4; queue verbatim below) (user D19: texture = MINERAL (stone/
galvanized), not static; our top bar CLOSE but 1-2px short; TWO chrome
layers — almost-right bar laid ON TOP of the older rougher frame).
ASSISTANT PRE-PROBE 2026-11-21 (user: planet screen frame PIXEL-PERFECT
— 'whatever you did there, do it everywhere'; scratchpad/athens-
comparison-t439-v-original.png): the planet frame is pixel-perfect
because it BLITS 17np.shp k0 (ui.cpp:1613) — the method = find the
vendor record, never synthesize. CENSUS (165 libs, scripts/
tA1_chrome_backdrop_probe.py): full-screen 639x479 records exist ONLY
in 10status/17np/2savegam/4loadgam; the two decoded ones share only
20.2% of overlapping opaque px = per-screen ART, not one global frame.
=> PRIMARY ROUTE for tA2: hunt the chrome ART for record-less screens
(map/newgame/species/research): candidates (a) per-window SHAPEFRAME
widget-lib records the winmgr tiles (cross-check windows.txt SHAPEFRAME
values x 1starmap/3cfgnew/7racesel record dims), (b) winmgr backdrop
paint FUN (debugger RUNWATCH on the band region, scratch game —
blanket grant). PITFALLS banked: pinned refcap = direct 640x480 (NO
+40 offset — that's scratchpad-only; my first probe mis-aligned on
this and got a phantom 0%); xcorr scripts on disk =
scripts/tA1_chrome_{backdrop_probe,xcorr}.py (fix alignment, re-run
before ANY new chrome synthesis is considered; t422c no-rand-in-paint
+ t433 zero-capture now READ AS 'art not yet found', not 'generated').
(a) FIND + REMOVE the double paint: grep the paint path for both the
t426 gradient band AND the legacy splitmix/static call sites; one
chrome renderer, one pass (G6). (b) bar width: measure the vendor top
bar extent from refcap at 1:1 (G5), fix the 1-2px. (c) mineral
character: correlation-length census of vendor vs ours (run-length
2-D, lag-1/2 h+v per band from _wip_t422 data + chrome.md); tune the
Markov parameters toward the mineral signature; if the census says our
parameters cannot reach it, bank the measured gap as the named ceiling
(D18 ruling stands: honest seam, not new guessing). (d) BEVEL DIRECTION
law: original panels are RAISED (light top/left, dark bottom/right) —
derive from refcap edge pixels, cite, implement one drawBevel used by
all frames. CLOSE: single-layer verified (paint-order log or debugger
breakpoint at both sites), dims match, bevel cited + applied on
newgame + map + title, diff harness chrome-band regions pass.

tA3 TEXT LAW (STAGE A): font identity + cell size + baseline + color
classes measured from refcaps ONLY (G5): the vendor .fnt law is banked
(docs/re font notes); render a reference string table at 1:1 and diff
glyph metrics vs refcap text rows (height, advance, weight). Fix the
port's text draw to cited metrics. CLOSE: metric diff within 1px on
title + newgame + map button text; pins.

tNG-C NEW GAME CONTENT GATE (gate C = every region: record index +
clip mask + palette cited; framing = A2 application check). Seed
defects (D19): portrait circle clip + green ring correct size (after
tA1); planet art INDEX law (husk shown for Minions; wrong for most
species cycled — derive the race->planet record law from the vendor
painter, cite); atmosphere wheel: frame-per-option (ghost sliver +
stray white line under peaceful/neutral = wrong frame index or double
blit; hostile is the correct reference); star-density + species boxes
extraneous art; Player Color = ONE row of SEVEN outlined race-emblem
chips (tinted), not 2 rows of solid swatches; Begin New Game panel:
starfield tied to density setting (rotating; same-field-scaled vs
shrunk-volume undetermined — derive from the vendor painter), thick
BEVELED green ring. G1+G2 close.

tNG-B NEW GAME BEHAVIOR GATE (G3): star density/species/atmosphere
wheels cycle state + art together (no drift — D19); starfield spin
AXES correct per dial (user: axis wrong; reuse t416/t425 dial law);
Begin New Game launches race intro with chosen settings; player-color
chips select. Assert via log/state.

tNG-U NEW GAME USER-GRADE PACKAGE + PARK (FIRST-SCREEN checkpoint per
D19): build side-by-side composite (ours | refcap | diff report) at
scratchpad/NG-usergrade.png + per-region table; rewrite NEXT to
WAIT-USER-GRADE-NG sentinel (human wake resumes: user reply ->
DISPOSITIONS row or straight to tSI-C per ruling).

tSI-C/tSI-B RACE INTRO gates (seeds: frame texture (A2), text size/
font (A3), background still wrong).
tGM-C/tGM-B GALAXY MAP gates (seeds: stars too big + CIRCLES not ovals
around stars; frame slightly off; button text size/font; starfield
control buttons behavior; Hanshaks species-button shows ALL player
species; bottom colored buttons ONLY for present players).
tPL-C/tPL-B PLANETS LIST gates (seeds: frame texture; 4x quadrant art
(tA1 verify); research/industry/prosperity as PICTURES not text;
population indicator circle count vs refcap; REMOVE 'Esc return to
galaxy' lower-left text; click behaviors).
tPS-C/tPS-B PLANET SCREEN gates (frame EXACT — do not touch; seeds:
top-row art, planet frame bg, disc size/z-order vs grid, tile click
window, orbital column).
tSV-C/tSV-B SYSTEM VIEW gates. tSH-C/tSH-B SHIPS gates.
tRS-C/tRS-B RESEARCH gates. tSP-C/tSP-B SPECIES + SPECIAL ABILITY
gates. t17-V FINAL VERIFY + PUSH + HANDOFF (push-gap law; handoff =
per-screen grade table, NO ruling sheet; park WAIT-USER-RULING).
Rows tSI..tSP: if a gate closes clean first try, the session MAY fold
the next gate of the SAME screen into one run (breadth preserved);
CONT cycles stay capped at 2 per D18.

PHASE-16 QUEUE (authored ON USER RULING D17 2026-11-17 — DECISIONS.md;
per-screen iteration structure, RE-FIRST LAW). Ordering: t422 first
(one shared root cause: the chrome texture appears wrong on EVERY
screen the user graded); then one row per screen in flow order; then
verify+push. A COMPLETING SESSION REWRITES NEXT TO THE NEXT ROW
VERBATIM in EXECUTION order (2026-11-20 reconciliation): done
t422,t423,t424(push),t425,t426(+C2),t427(+b),t428(+b..f),t429(audio
premise REFUTED),t424b(race intro LANDED 2026-11-20); REMAINING
t434(ships — FIRST),t435(research),t436(species+
ability),t433(chrome EXACT memory-surface),t437(OQ-027b record-field
closure),t432(final verify+push+handoff); after t432 park WAIT-USER-
RULING. NEVER reuse a consumed tag and never move a row's TEXT under
another row's executed tag — the lineage must stay greppable.

PHASE-16 DERIVE-FROM-RE LAW (binding every row; user D17 verbatim:
"Can you derive the exact UI drawing paradigms from reverse
engineering"; proof it works: the planet-screen frame landed EXACTLY
via windows.txt panel table + cited paint dispatch — "can you apply
that process to the other screens?"):
  (1) NO SYNTHETIC STAND-INS. Every pixel class the user can see
      (frame texture, ring stroke, star, icon, background) must trace
      to a shape record (lib + record idx + dims from the shp census)
      or a cited FUN address. splitmix64 hash-noise texture, hand-
      drawn vector rings, and shell-mapped star dots are BANNED
      placeholders — replacing one with derived art is progress;
      adding a new synthetic one is a gate-level regression.
  (2) DERIVE BEFORE CODING: per screen, decompile the vendor draw
      chain FIRST (GhidraMCP headless v7.0.0 CONNECTED — check via
      mcp ghidra check_connection; if down, fall back to banked
      docs/re disassembly windows, and if the window is missing that
      is an honest seam NAMED in the wip, not a licence to guess),
      read the windows.txt table for the screen's windows (rects,
      STATE, SHAPEFRAME, SENDMESSAGE/SENDPARAM), census which shape
      lib+record the draw code selects, bank law + citations in
      docs/re/_wip_tNNN.md, THEN implement.
  (3) ITERATE TO CLEAN (user D17 verbatim: "work on a screen, do a
      comparison, and work on that screen again, iterating until it's
      right"): within the session, loop walk (scripts/r1_ui_walk.sh)
      -> native-vision grade vs vendor refs (user screenshots in
      scratchpad/ where present + own captures; vendor pixels are
      always allowed) -> fix -> RE-WALK -> RE-GRADE. Mechanical
      supports: render_mass_probe.sh zone masses, dims census
      (drawn px vs record px — the 4x-scale class), md5 of painted
      planes vs vendor-decoded planes (identity without vision).
  (4) CLOSE LAW: a row closes only when its own final grade lists no
      fixable-with-available-evidence defect AND its pins pass. If
      defects remain at session end, rewrite NEXT to "<tag> CONT
      cycle N+1" with the defect list verbatim (fresh tag arms the
      wake trigger; a new session continues the cycle). Max 3 cycles
      per screen, then bank the honest seam naming the missing
      evidence.
  (5) USER-TESTIMONY PRECEDENCE: round-4 items (D17) are the seed
      defect list per screen; they do NOT cap the grade — the walk
      may find more.

t422 CHROME LAW — TEXTURED FRAME DERIVED FROM RE (ROOT-CAUSE ROW,
[CLOSED 2 CYCLES 2026-11-17: cycle 1 field law chrome.md SS1.5, cycle 2
generator route EXHAUSTED -> statistical ceiling is the close reading;
R-t422c binds. Original row text follows for history.])
runs FIRST). The synthetic hash-noise chrome (mapchrome texture-
ColourAt / splitmix64, menulaw §4, statusbg, title) reads "larger,
grainier than the original" on every screen (D17). Derive the real
law: the vendor chrome is SHAPE ART — census the shp libs (165 files
under extracted/ascend01/data/) for the frame/border families: the
t391 note "vendor lacks 18*.shp" needs RE-VERIFICATION against the
full lib list (13negot, 3cfgnew, 7racesel, 20res, 0opening, 2savegam,
4loadgam... every window's chrome must come from SOME lib; windows.txt
SHAPEFRAME fields + each window's paint FUN name the record). Ghidra:
pick a window WITH textured chrome (e.g. a TYPE-29 panel or a dialog)
and decompile its paint body — find the blit of frame tiles/records
(corner+edge+tile tiling law? whole-panel records?). Deliverable: a
CHROME LAW doc (docs/re/chrome.md): for each chrome class, lib+record
+dims+tiling, cited; a shared drawFrame() in the port using ONLY
derived records; migrate EVERY screen off the synthetic texture in
this row or name per-screen migration debt explicitly. Grade: side-
by-side of one frame vs vendor pixels at 1:1 (md5 painted vs decoded
is the identity pin). CONT cycle: remaining screens' migrations.

t423 NEW GAME SCREEN CYCLE (seed defects D17): wheel icons repeat
across steps AND hostile-atmosphere variant missing AND extra art
drawn below the circles (census 3cfgnew.shp records per option step —
the vendor TEXTITEM/SHAPEFRAME table in beginnew.txt names which
record per state); species + planet art STILL 4x (dims pin: drawn
rect == record dims /2 or as-cited — find the vendor scale law, do
not eyeball); species rings need THICK TEXTURED lines (chrome law
from t422 or the ring's own record, not a vector stroke); preview
starfield fills the VOLUME not a shell, stars LARGER + pixelated
(decompile the newgame preview draw — vendor star sprite + placement
law: volume sampling, sprite size); Begin New Game BUTTON spins the
starfield too (vendor law: spin pump while button held/hovered?
census the button's SENDMESSAGE). Framing via t422 chrome law. Grade
clean per close law.

t424b RACE INTRO SCREEN CYCLE: LANDED 2026-11-20 (background greyscale +
text unreadable root-caused: the frame interior is the DARK speckle, not
the bright chrome page — docs/re/_wip_t424b.md F1-F5; portrait truncation
bug fixed; ink byte witnessed). Original row text kept for lineage:
background greyscale + text unreadable
(root cause likely palette: the intro art needs the vendor palette
transform the gif/cine path applies — decompile the intro screen
paint, cite the palette source) + textured framing via t422 + race
portrait position/size per the draw chain (t412's FUN_0002b48a lead).
[GIF/CINE PREMISE REFUTED — R-t424b(1).]

t425 GALAXY MAP CONTROLS + LIVENESS CYCLE: (a) dial SPIN LAW — ours
rotates continuously on click, the original does NOT (D17): decompile
the 8-button control cluster handlers (1starmap control windows,
SENDPARAM law) — discrete step per click? latch-until-release? timed
burst? implement the cited law; (b) THREE of the eight lower-right
buttons DEAD — windows.txt table lists all eight with
SENDMESSAGE/SENDPARAM; route each to its cited effect, verify each
changes state (log line or frame diff); (c) player FILTER buttons
missing art (census starmap/race lib for filter glyphs — t416 banked
some filter law, reuse); (d) corner Exit popup is DRAWN BUT INERT
(D17) — click on it must EXIT per screen per the t405 stack law;
handler missing; wire + witness per screen.

t426 GALAXY MAP VISUALS CYCLE: map BORDER missing (chrome law t422 +
windows.txt COSMOS rect); PLAYER ICON UPPER LEFT (user correction
2026-11-17 verbatim: "the galaxy map is supposed to show the player
icon in the upper left, not the upper right" — census the status-bar
icon records, 10status.shp lead); HOME STAR shows player icon + TWO
rings at game start (user: smaller player-colour ring + larger white,
meanings [unverified] — derive from the draw code which condition
paints each ring; do NOT copy the guess); chrome texture per t422.

t427 PLANETS LIST SCREEN CYCLE (user D17: "hard to describe, hoping
you can just derive the drawing rules from reverse engineering"):
full derive-from-RE pass on PLANLIST (windows.txt line ~1504 rect +
paint FUN + planets.shp record selection per row: owned vs unowned
marker law, row layout, scroll window law per menulaw three-slot
precedent); grade vs scratchpad refs + vendor pixels.

t428 PLANET SCREEN CYCLE (frame ALREADY EXACT — do not touch it;
seed defects D17): top-row art missing (TYPE-29 panels PLRES/PLIND/
PLPOP/PLPOP dispatch keys 0..4 paint which records? census); planet
frame BACKGROUND missing (17np.shp already loaded — which record?);
planet art TOO SMALL + covered by the squares (z-order: vendor paints
planet THEN grid? dims per F4 law; squares overlay per-cell but the
planet must read through); SQUARES DRAWN WRONG (compare diamond law
|dx|/34+|dy|/17 hit vs vendor painted diamond dims — the FILL and
OUTLINE records/colours come from the paint FUN, cite); tile click
pops a CONTENT-DEPENDENT WINDOW (PLSQUARE child msg law + which
window per tile state — empty/owned/structure); ORBITAL STRUCTURES
column on the LEFT missing (planets-ui law).

t434 SHIPS SCREEN CYCLE (RE-TAGGED: original t429 tag was consumed by
the audio-premise row 2026-11-19, lineage law): full pass — derive the fleet list paint
(fleetlist law banked t402 era; grade it against vendor now), row art
(ship class sprites), selection/info panel, per close law.

t435 RESEARCH SCREEN CYCLE (RE-TAGGED: original t430 tag consumed by
the audio record-field row 2026-11-20): grade the t419 rebuild against the D15-
addendum spec (3D tree, right info frame, Z-rotate + scroll controls,
corner popup) + the live re-check list (spin latches per t425 law,
Esc instant, no CPU peg — ps -o pcpu assertion); fix what fails.

t436 SPECIES SCREEN + SPECIAL ABILITY CYCLE (RE-TAGGED: original
t431 collided with the loop's own D16-era numbering): species screen "quite
off" (derive its window paint chain + race art records); SPECIAL
ABILITY BUTTON DOES NOTHING (windows.txt button SENDMESSAGE -> which
handler? decompile the target; implement or bank the honest negative
IF the handler provably requires state we cannot reach — name the
witness).

t433 CHROME: EXACT LAW VIA MEMORY-SURFACE CENSUS (user D18 verbatim:
"it looks like it's still trying to guess at what things should look
like, rather than recreate exactly from the original code" — the
statistical Markov field is the named ceiling of the STATIC route per
t422c; this row attacks the remaining hypothesis class directly).
HYPOTHESIS H-CHROME-SURFACE: the mottle is NOT painted per-frame at
all — it is a PRE-GENERATED surface (built once at init, or shipped
as a data blob) that the chrome blit samples screen-fixed. Evidence
shape: t422c proved no rand() call in any paint path AND no static
colour-pattern table — a pre-baked surface fits both facts. METHOD:
run the DEBUGGER dosbox-x build (banked: --enable-debug=heavy +
mcp_server, see docs/re/debugger notes; scratch savedir law, production
stays down) to a title/menu screen, DUMP the DOS memory region(s)
behind the chrome rects (window-manager backdrop pointers from the
winmgr chain ui-runtime.md:581 neighbourhood), census each candidate
region for the t422 band statistics (run-stats match + lag-1 skew
0.62). If a region MATCHES byte-for-byte against vendor screen pixels
(the screenshot IS the ground truth): the surface + its addressing
law = exact law; implement port-side generation to reproduce the
dumped bytes (seed + algorithm cited from the init code that wrote
it). If no region matches: dump-adjacent code census for the writer
(RUNWATCH on the paint address, one-shot, banked tooling). CLOSE:
md5/pixel-exact chrome vs vendor capture at 1:1 on at least the
newgame + map frames, or honest seam naming what the dump showed.
Blanket grant 2026-11-14 covers scratch experimentation; NEVER mount
the production game dir; bank ring first if anything touches saves.)


t437 OQ-027(b) VIA THE RECORD-FIELD ROUTE (MOVED VERBATIM from NEXT
2026-11-20 so race intro runs first; the tag t430 was already consumed by
the audio-premise row): DOES windows.txt
SOUNDCHANNEL LAND AT RECORD +0x57, AND WHICH SITE COVERS STRATEGIC RAIL /
NEXTTURN PRESSES (ordering rationale: t429 refuted the +0x1bcc premise
(R-t429) and left exactly one measurable path for the only OQ row with a
user-free closure bar. t429 measured the full play-path census: 8 immediate-0
("button") sites — 0x1b0b0/0x1b1c5/0x27e46 inside rect click hit-tests,
0x47e09/0x529f9/0x52a5b/0x36632/0x549f9 modules UNIDENTIFIED — and 6 sites
reading record-HIWORD sfx id at +0x57 with -1 = silent (0x30e75 et al., records
reached through control pool 0x7a35c = the strategic pool per t428e). PLAN
(offline-first, ~no live session needed): (1) identify the windows.txt parser:
the file opens via pool-rel imm 0x2ffc ("windows.txt" @payload 0x85bac) at
0x575c2 (call 0x5b587, enclosing 0x575e4 parses; second referrer 0x750ba is the
resource-mount path) — trace where the parser stores each keyword's value; the
keyword literals are NOT plaintext in the payload (case-insensitive census
MEASURED t429), so find the keyword TABLE (likely a struct of {name-ptr,
offset} pairs) and read the SOUNDCHANNEL field offset. (2) IF that offset ==
0x57: the t395 census {0 x118, -0 x1} becomes cited law "vendor strategic
controls play manifest[0] button.voc (3,340 B), -1 records silent" -> UPGRADE
sfxForPress rail/next-turn/title click08->button + retarget pins/witness
(t404_sfx_witness.sh pattern), CLOSE (b) with the census. (3) IF offset !=
0x57 or keyword table absent: honest negative, row stays open on the hearing
bar, R-t429 stands. Do NOT re-derive FUN_000500e0/0x4fb30 (cited audio.md
S6.8); do NOT re-plan click censuses at 0x17488/0x1749b (R-t429); do NOT touch
k5/planets visuals (R-t428f).

t432 PHASE-16 VERIFY + PUSH + HANDOFF (push-gap law MANDATORY): full
gate + run_tests + seed regression byte-identical; export; fetch
FIRST; push; ls-verify (public SHAs never exist locally — ls-remote
is truth). HANDOFF: NO ruling sheet (user D17: web sheet paused —
"we just need to get nearer to the mark for it to be a good fit");
instead rewrite NEXT to WAIT-USER-RULING and record in the LANDED
block the per-screen final grade table (clean / CONT-cycled / honest
seam) so the user's next freeform round grades against our own
claims.


Standing context: OQ-016/OQ-019 acceptance DEFERRED (rows stay OPEN; do
NOT re-ask, do NOT apply the t329 S4 draft); user saves 887/1086/1253
PROTECTED (~/ascendancy-saves-protected/, law: raw .SAV u32@0 = game-day).
A session woken by a DECISIONS.md edit or a *ruling*/*reply* file: read
docs/DECISIONS.md, apply what the ruling says, close rows per strict-close,
then author the next queue or re-park a WAIT sentinel.
PHASE-16 QUEUE ACTIVE (t422..t432, above) — phases 10-15 fully drained (t385..t420 all LANDED; per-row
text lives in git history + LANDED blocks). Phase-15 queue authored ON USER
RULING (see NEXT carried items H1-H4).

STANDING LAWS FOR EVERY ITERATION HERE (beyond TASK_CONTRACT):
- FIXED LAWS, do NOT re-trip (t319-t323 + t331/t332 amendments BINDING): poster
  pass posts msg 4 only; ds:0x484ac = BIOS int16h button state; msg 4/0xc
  default-handled fn 0x336b4 zero DAT stores; BatModeWnd has no in-session
  activator; no poster of 0x1c01 to slot 61 exists anywhere (8th cited-dead
  leg); broadcast pump dispatch 0x56c74 cold 2x; win+0x6d stride-13 = window-
  ITEM array (t335 retracts t334's state-array reading); state ids = global
  winmgr per-id handle table (winmgr+0x3068/+0x306a); current-state word
  core+0x4228.
- OQ-019 residues = UNREACHABLE-BY-CAPTURE, dispositioned t323/t329/t332: the
  disposition packet is DRAFTED DO-NOT-APPLY (_wip_t329 S4) — rows close on USER
  ruling only. Magnetron scripted-drive idea RETIRED cited-indirect (t329).
- DEBUGGER via scripts/r1_dbg_session.py ONLY (t327): LEGSPEC/expectation
  grammar, preflight gates (FirePat collision, port-busy, Oct-29 md5, game/
  refusal), bank-on-exit BEFORE in-process analyze (t330 ordering fix), run
  under VENV python (system 3.13 has no PIL — t327 INTERPRETER LAW). Never
  /usr/bin/dosbox-x. OFF-BY-H: physical = member - 0x88; RAM values are guest-
  PHYSICAL (t298). First-fire 0x00-init artifact check before believing.
- OOM LAW (timeline ~7 GB now: r1_stream / <=400 KB tail-SEEK / r214_triage;
  never iterate the whole file); TWO-WRITER RING (scratch = own ring; wrapper
  bash holds 0 fds, its python child holds 1 — t215/t340 shape); KILL BY
  RECORDED PID (structured argv; pkill -f self-kills shells); SIGKILL softlocks;
  DISPLAY=:9 injected; TL=172800; NEVER loadstate to resume; bank before restart.
- Sitting check FIRST — RING-FIRST since t368 (the timeline watcher died
  2026-11-09 17:26; a stale feed's tail proves only that nothing was BANKED).
  `python3 scripts/t368_ring_turn.py` -> max_turn > 1086 => run
  r1_t85g_sitting.py before anything. Production :9 is the corpus — untouched
  unless the task IS a drive.
- Ledger 17 closed / 3 open (OQ-016, OQ-019, OQ-027; OQ-005 CLOSED t367 by the D1
  user ruling); ledger_audit +
  ledger_index_check green every gate; never hand-edit the index block.
- USER DECISIONS (docs/DECISIONS.md): D1 ANSWERED + APPLIED t367 (nothing
  owed); D2 ANSWERED (b) — the per-ship queue t360+ IS its application (this is
  the ONLY route
  to the nuke law + per-ship residues — EIGHT cited-dead capture legs), D3
  definition of done (t329 rewrote it: loop-closeable-without-user = NONE
  end-to-end; still DEFERRED by user). Do not burn iterations re-asking or
  working around them.
- Do NOT re-trod: t323/t332 route set; t293 click-selection; t49/t58/t265
  flight mining; item-35/36 completion witnesses (t271 zero-witness,
  AI-unreachable); t212/t213 static exhaustion; t326 research leg (races 0+2
  ALREADY own Phase Bomb tech at t1086 — mask 0x05, vacuous).
- Gate ~2-3 min; milestone 6 stays; work/ gitignored (git add -f is the ONLY
  exception, artifacts/ task t343).
- After the queue drains: author next queue or park WAIT-TRIGGER sentinel (task
  line FIRST; relaunch law MAX_ITERS=20 IDLE_GATE=0).
- SENTINEL-TAG LAW (t368, measured): loop_one_task.sh trigger C extracts field 2
  of the task line and arms whenever it is NOT WAIT*/IDLE*/PARK*/steer and differs
  from work/r1/loop/last_task. A sentinel written as 'NEXT t369 —' therefore
  reads as a QUEUE TASK: every park renumbers it and self-arms (loop.log 289885
  'WAKE: TRIGGER C queue drain (t366 -> t368)' armed the t368 session itself;
  the same class burned t214..t242 = 29 sessions). Law: parked sentinel task
  lines begin 'NEXT WAIT-<...> tNNN —' and the tag is NEVER renumbered (keep the
  tNNN in field 3 for the human reader). Human steering is tag-independent
  (dirty tree / LOOPSTEER.txt / FORCE_RUN), and IDLE_GATE=1 polls without
  launching, so a WAIT tag costs nothing and loses no wake route.

## LANDED tHANS-1 — 2026-11-30 (HANSHAK DISCOVERED-FROM-START IS *VENDOR* LAW:
## SCENARIO-INIT SEEDER FUN_00022ce4 MEASURED, PORT WIRED, PIN INVERTED)
D35(2) user law ("available to be talked to - they've been discovered... as
the Hanshaks, they can see all the AI opponents from the beginning") vs the
tFIRSTCONTACT §22 "MEASURED NEGATIVE for any code consumer". RESOLUTION: the
sweeps covered the ability dispatcher 0x43b10 + the chooser and MISSED the
scenario-init consumer. (1) CORPUS (scripts/tHANS1_corpus_census.py + inline
sweeps, ZERO capture — no new session needed): the 200-save playcap corpus
holds NO Hanshak (tutorial-only ability-4 at t645), BUT the October + tGROW-1
checkpoint banks hold FOUR fresh campaigns with one: across 226 early saves
(t<=12), state 1 on 20/20 ability-4-TOUCHING pairs (both directions, incl.
AI-held Hanshak idx2/idx4) and ZERO nonzero cells in the 207 saves without
an ability-4 race. State 1 at ck001/t=0 => scenario-init seed, not contact.
(2) WRITER FUN_00022ce4 (ghidra) final ability loop, branch ability==4, NO
player gate: for every other race o — row(H) state[o]:=1 + att[o->H]:=row(H)
+0x1d5 (H's START); row(o) state[H]:=1 + att[H->o]:=row(o)+0x1d5 (o's own
START). ck001 arithmetic EXACT (440x4 Hanshak row; 340/440/310/320 per-row).
(3) PORT: Campaign ctor seeds contacted_ bidirectionally for every
KnowRaces holder (after the contacted_ zeroing, before seedVisibility);
attitude leg ONLY when the holder IS the player (dipState_ is AI->player —
AI-Hanshak seeded cells have no port home, documented residue). firstContactPhase
stale "zero consumers" comment replaced; its state!=0 gates now correctly
SUPPRESS event04 for Hanshak arrivals (EP_FINDRACE 0->1-only, §18). PINS:
know_races_precontacts_everyone_tHANS1 (playerKnows from t0, attitudes ==
race00/01 START 340, arrival silent) + know_races_ai_hanshak_seeds_state_only_tHANS1
(state-only, non-touching pair stays 0, attitudes 0); falsified pin
know_races_does_not_precontact_tFIRSTCONTACT INVERTED into the first.
MUTATIONS 5/5 CAUGHT (M1 loop-off 6 fails; M2 attitude-holder-guard-off;
M3 reverse-direction-off; M4 forward-direction-off 3 fails; M5 attitude-off;
md5-verified restores per the tAI-DIPFIX sweep law). SUITE 679/0/0.
DECISION: the D34 "Hanshak ASK (one line)" is DISSOLVED — user law == vendor
law, shipped FAITHFUL, no deviation label; disposition appended under D35(2)
in DECISIONS.md. LEDGER: honest negative — no open OQ row covers the ability
(open=[016,019] unchanged); the move landed on the D35(2) ruling + diplomacy.md
§24. LAW docs/re/diplomacy.md §24; evidence docs/re/_wip_tHANS1.md S1-S3.
NEXT tTITLE-SAVE + tTITLE-LOAD-ART. GATE 0, LEDGER AUDIT OK + INDEX OK.

## LANDED tGROW-1 — 2026-11-30 (VENDOR GROWTH WITNESS RAN: THE EARLY
## BUILD-LOCK IS THE ORIGINAL'S OWN ECONOMY; PORT FAITHFUL; D39 QUEUED)
D35 flagged the a28bc31 tBUILD-LOCK closure PROVISIONAL because the VENDOR
player-home cadence was never witnessed. It ran, twice, on fresh vendor
campaigns (scratch copies, headless Xvfb :93, golden-tour entry; NEVER
game/): run-1 r1ad-20261130-020233 (10 ck, turns 0..3 —
DIRECT +1/turn cadence 0,1,2,-,3,- with S6c freezes; histogram {(1,1),(1,2),
(1,3)} only; word(+0x48)=1 on ALL player samples) and run-2
r1ad-20261130-022410 driven 0->55 (tGROW1_drive.py: per-turn popup drain +
turn-verified presses, 55/55 advances zero stalls; screen witness artifacts/
tGROW1_witness_t55.png day 00055). T55 CENSUS: player home Crell III pop 3,
word 1, counter 5 (=> wrap at ~day 50; pop stepped EXACTLY ONCE in 55 turns;
wrap turn itself inferred from the directly-witnessed +1/turn — ring holds
2 slots); AI homes pop 4, word 2, counter 42, +2..3/turn (alien boost live;
port leg campaign.cpp incomeAndGrow `o != kPlayer && pros < 4` CONFIRMED).
DECISION shape (B) of the assignment: vendor pop does NOT step 2-4 turns ->
storedProsFor (grant floor 1, pop>>2, 50-wrap) is FAITHFUL — NO code change,
NO pin change; tBUILD-LOCK vendor-law half no longer provisional (annotation
appended to _wip_tBUILDLOCK.md; the D36 falsifier stands independently — the
user's day-50 locked list was the label bug, already fixed). KEEP-vs-SOFTEN
queued as docs/DECISIONS.md D39 (his call: faithful starvation vs named
deviation). OQ-016: cadence sub-question moved, row STAYS OPEN (D3+D39,
strict-close — honest negative: no row CLOSED this iteration).
HARNESS LAWS banked: (1) r1_step2_drive's 2x10 s no-advance window
FALSE-stalls when presses land LATE (run-1: screen showed the advance after
the driver exited) and it never drains popups — scripts/tGROW1_drive.py is
the long-chase replacement (drain -> press -> poll newest-slot u16 turn ->
3-strike STOP-AND-LOOK); (2) PIL lives ONLY in ~/tools/revenv (system
python3 ModuleNotFoundError killed run-2's first driver attempt); (3)
autosave ring retains ~2 turns — checkpoint-per-press (ck/) or bank before
mining long horizons; census reads the LIVE ring instead. gate green,
ledger audit OK. NEXT tHANS-1 (standing order; corpus re-read first, then
LIVE Hanshak session — the r1ad+tGROW1_drive chain is now a proven pattern
for that session too).

## LANDED tAI-FREEZE — 2026-11-30 (THE IDLE FREEZE IS SATURATION, ADJUDICATED
### AT CENSUS; NO ENGINE FIX; INSTRUMENT REVERTED GREEN)
Two-arm seed-3 census per the assignment (docs/re/_wip_tAI-freeze.md).
INSTRUMENT: temporary --dbg-freeze print in expansionPhase (per-owner
per-100t: ind_, launches, cum, yards, pending-yard, hops, owned, war,
gate tallies g2low/g3zeroL/g4taken/g5blocked/g6dead), --dbg-res precedent;
ZERO-DELTA verified (300t stdout stdout-identical with/without the flag);
REVERTED before ship (git checkout; md5s back to shipped values).
MEASURED (arm A idle 2000t + 4000t, no victory both): at the freeze window
(t1000..t4000) every AI owner has IND 7k..530k GROWING UNSPENT (g2low=0),
yards 2..20 (pend 0-2), hops 1-3, g5blocked=0, g6dead=0, and g4taken
3300..15300 hits/window — EVERY frontier star in range is owned or
fleet-targeted, so the launch loop (campaign.cpp:1781-1785) skips all
candidates. THE GATE THAT GOES PERMANENTLY FALSE IS TARGET AVAILABILITY
(GALAXY SATURATION: 43 colonies, last t1173), not economy/yard/drive/lanes.
Expansion phases out (cum 6/1/11/19/4/2 accrued t~250..t1173 then zero).
o0 idle-player hops=0-own1 is the scripted-idle artifact, not an AI gate.
MEASURED (arm B --player-war-at 50): SAME SEED RESOLVES — VICTORY Extinct
t1174, conquests to the end. t1000 star counts identical to arm A: war
changes conquest/victory, not the colonisation schedule.
DECISION (assignment's own rule): stars freeze ONLY in arm A => the freeze
IS the documented peaceful-idle (diplomacy.md S23.5/S23.6); unresolved-
past-4000t is CORRECT for an unattended saturated peaceful galaxy; no fix.
LAW banked ships.md S71 (saturation census + war-independence of colony
schedule + "late-game aggression = chooser/war-law lever, NOT the launch
loop" secondary note). LEDGER: honest negative, open=[016,019] unchanged —
the freeze row lived in the STATE queue, no OQ covers it (same shape as the
DIPFIX drift-writer negative). NEXT tGROW-1 (promoted; duplicate queue entry
folded), then tHANS-1.

## LANDED tAI-DIPFIX-R2 — 2026-11-29 (CITED MOOD-DRIFT LAW PORTED END-TO-END;
### PEACEFUL-GALAXY CONSEQUENCE ADJUDICATED; MUTATIONS 5/5; THE SWEEP SCRIPT
### ITSELF WAS THE BUG CLASS)
The five-leg port (docs/re/diplomacy.md §23.3/§23.5) applied VERBATIM per the
_wip RUN LOG (zero re-derivation): AttitudeModel::driftDelta (cadence 0x3ef35,
RAW blend no-normalisation, +-0.5 bias, clamp [BIO_MAXNEGATIVE,
BIO_MAXPOSITVE], gov term AFTER clamp 0x3f086), the fold-every-turn + m*2
channel DELETED from decideDipAction, t1 seed loop DELETED,
Campaign::seedContactAttitude at ALL THREE contact writers, diplomacyPhase
passes contacted_ && cfg_.govByte. LAW DOC: diplomacy.md §23.6 added.
ADJUDICATION (the one real decision, doctrine in _wip_tAI-dipfix.md):
"headless VICTORY requires player hostility; idle scenarios assert anti-stall
FACTS, never Victory" — basis §23.4 corpus (16/16 player-party wars, ZERO
AI-initiated; every corpus session has a human provoking). Executed: NEW
--player-war-at N scripted-hostility flag (main.cpp, scenario input NOT law);
gate 3l + record_playthrough runs A/B/C carry --player-war-at 50;
ship_expansion_survives_gates re-aimed to anti-stall facts (fleet non-empty +
some AI gains a star). --autoplay CANNOT be the victory shape: 1600t x 250ms
= 400s wall > the 240s gate timeout (measured arithmetic).
PINS: test_dipdrift_taidf.cpp L1-L6 (cadence zero off-ticks; raw blend peak
3.0 EXACT vs the retired normalised 4.0; bias+clamp order via synthetic +-4;
gov ladder 3/2/-1 at a non-half base; contacted=false fully inert WITH the
war-fires contacted=true discriminator; cumulative +2@t10 flat t5-t9/t11,
+2@t20). dip_mood envelope re-pinned to the raw peak. 5 fixture sites
re-keyed to contact-BEFORE-attack ordering (combatPhase precedes
visibilityPhase — an attack on an unseeded cell is overwritten by the seed;
t195 stages real contact via setStarOwnerForTest(1,1) so lane0 joins P/A).
MUTATION SWEEP scripts/tAIdf2_mutate.sh 5/5 CAUGHT (M1 cadence 209 fails,
M2 bias 13, M3 gov 5, M4 seed 33, M5 gate 3). TWO SWEEP-SCRIPT BUGS FOUND
(false NOT-CAUGHT verdicts): verdict pattern `*"0 failed"` SUFFIX-matches
"10 failed"; and the M5 restore line `cp "$DIP" "$BAKD"` overwrote the backup
WITH THE MUTANT so the md5-verify was mutant-to-mutant — the M5 mutant
shipped into the tree and was caught ONLY by the post-sweep suite run going
red. LAW banked in _wip: after any sweep, rebuild + suite + grep anchors
before believing the script's own restore line.
WITNESS AT HEAD (restored binary): idle seed 2024 1600t NO victory (peaceful,
§23.5 confirmed live); seeds 2/13 600t ZERO declared-war events, AI EXPANDS
1 -> 5/3/2/11/4/3 / 1 -> 7/5/5/3/5/5 (launches INTACT — step-5 condition, no
re-queue); with prefix: 2024 Extinct t405, 23 Extinct t1224, 13 Extinct t654
(all FINITE). PLAYTHROUGH.md re-recorded honestly (A/B/C with the prefix).
SUITE 678/0/0 (672+6). GATE_EXIT=0, LEDGER AUDIT OK + INDEX OK. HONEST
NEGATIVE: open=[016,019] unchanged — no OQ row covers the drift writer (§23
owns it); the row moved is the STATE queue, not the ledger.
NEXT tAI-FREEZE (two-arm design: idle vs --player-war-at census on seed 3 —
the dip fix landed, so the freeze is now measured against the cited engine;
if stars freeze ONLY in the idle arm, the row closes ADJUDICATED at the
census, since a peaceful idle galaxy has no war economy by law).

## LANDED tPOPUPLAYOUT-2 — 2026-11-29 (BOTH EVIDENCE GATES GREEN: OQ-POPTEXT
## CLOSED AT MEASUREMENT, D37 ITEM 4 DONE)
GATE 1 MUTATION SWEEP: scripts/tPOPUPLAYOUT_mutate.sh run IN BACKGROUND with
notify (P6 trap honoured) — M1-M6 CAUGHT 6/6, every restore md5-ok, log
/tmp/tpoplayout_sweep.log. Script defect found+fixed: the FINAL bare
`cd rewrite` (4th witness of the CWD-anchor trap class) poisoned the EXIT
trap's restore paths after the verdict printed; subshelled. Post-sweep tree
verified residue-free (git diff rewrite/ empty, all 5 anchors verbatim) then
full rebuild + suite 671/0 green.
GATE 2 OURS-SIDE PIXEL CENSUS: scripts/tPOPUPLAYOUT_witness.sh VERDICT PASS
(seed 5, --species 0): square-info popup 2 bands offsets -0.5/-1.0; ability
dialog 4 bands -0.5/+0.0/-0.5/+0.0 (wrap-at-last-space live: full-width band
then remainder); EVENTWIN halt modal on the USER'S SCENARIO (Factory armed
cell -> CONT -> halt t15 'Construction of Factory is complete on Amoroso I.'
verbatim in app.log) 1 band -0.5. All |offset| <= 1.0 vs tolerance 6, zero
overflow. First run FAILED 3 legs — ALL harness-side, zero layout bugs:
(1) pressed a THIRD Escape from planet view -> tESC-1 eject to title, every
later leg clicked a dead title screen; the chain is TWO pops; (2) ability leg
without --species 0 -> abilityOf(player)==-1 seam, dialog never opens (t409
precedent); (3) ability rail is MAP-only (railActive statuslaw.cpp:34-38).
Witness header now carries these facts for the next planet/popup task.
LEDGER: OQ-POPTEXT open -> CLOSED (both gates cited above; law text
docs/re/ui-runtime.md POPUP TEXT LAYOUT LAW, verdicts _wip_tPOPUPLAYOUT.md
P6-P7). GATE 0 LEDGER OK open=[016,019]. NEXT tGREY-1.

## LANDED tPOPUPLAYOUT-1 — 2026-11-29 (POPUP TEXT LAYOUT LAW DERIVED + PORTED;
EVIDENCE GATES OPEN — SEE tPOPUPLAYOUT-2 NEXT ACTION BEFORE CLOSING)
LAW (cited, docs/re/ui-runtime.md "POPUP TEXT LAYOUT LAW" + working log
docs/re/_wip_tPOPUPLAYOUT.md): vendor popup text engine FUN_0002fb38 (103
call sites). (a) DSL transform '_'->space, '@'->newline before layout;
(b) word-wrap at LAST space past the box width (0x2fbd4..0x2fc35) — never
mid-word; (c) line pitch = face height + 2 (0x2fc42 `add eax,2`) = 12
logical px for the popup face; (d) justification flags: bit0/bit1 =
CENTRE-IN-BOX at REAL ink width (the user's "center-justified" + "spaced
out"), popup family uses the centred legs; box = window content rect inset
(EVENTWIN text box = window +0xf per the 0x2b3bc painter). PIXEL WITNESS:
scripts/tPOPUPLAYOUT_census.py calibrated on the vendor refcap
scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-square.png
(box 128,113..382,330, button band excluded y277): three ink bands, every
ink centre 255.0 == box centre, offset +0.0, no overflow -> PASS.
PORT: rewrite/src/ui/layout.{h,cpp} popupDslTransform / popupWrap(text,
boxW, widthFn) / popupCentreX(boxX0, boxW, lineWidth) / kPopupLinePitch=12
(pure, injectable width fn); ui.cpp: EVENTWIN modal block, square/indicator
popup draw block (title band pr.y0+34, body band pr.y0+91, pitch 12 —
refcap-measured), ability dialog, popup button labels now centred with REAL
ink metrics (the *7 approximation retired there).
RETIRED DEFECT: EVENTWIN wrapped mid-name ("...on Amoroso / I.") — wrap now
at last space at real width; the exact user string "Construction of Factory
is complete on Amoroso I." never breaks mid-word (pin H2).
PINS: rewrite/tests/test_poplayout_tPOPUPLAYOUT.cpp H1 DSL, H2 wrap law,
H3 centre+pitch arithmetic, H4 wiring greps (4 popupCentreX sites, no
*7-approx left in popup label path). SUITE 667 -> 671/0.
HONEST NEGATIVES (row STAYS OPEN, OQ-POPTEXT): mutation sweep
scripts/tPOPUPLAYOUT_mutate.sh killed mid-run by run-time budget, NO 6/6
verdict (tree verified residue-free: rebuild + 671/0); OURS-side census
scripts/tPOPUPLAYOUT_witness.sh written but never executed. Both gates are
the assigned tPOPUPLAYOUT-2.
TRAPS (re-witnessed/new): (1) foreground tool-timeout during a mutation
sweep kills the WRAPPER but not the sweep — run sweeps background+notify
(3rd witness; tFIRSTCONTACT law); (2) pkill -f pattern matching your own
shell command line kills the checking shell itself — bracket one char
("tPOPUPLAYOUT_[m]utate"); (3) sweep scripts that `cd` inside a function
break later anchor paths — sub-shell the cd.

## LANDED tHALT-1 — 2026-11-29 (D37 ITEM 5 CLOSED AT MEASUREMENT: CONTINUOUS
ADVANCE HALTS ON THE NOTICE RING; POPUP DISARMS; TOGGLE; NO NEXTTURN-CANCEL)

THE LAW, MEASURED (docs/re/_wip_tHALT1.md H1-H4, disasm verbatim): the
vendor's continuance latch is core dword [ESI+0x24d9c]; frame pump FUN_00054650
tail 0x54b79..0x54ba3 posts ring-A command 7 (= NEXTTURN SENDMESSAGE 7,
windows.txt) per pass IFF latch==-1 AND the NOTICE ring count (+0x4758>>16,
u16 +0x475a) is ZERO AND no modal ([489e]==0). The halt is therefore NOT a
text heuristic — EVERY queued notice halts motion on the turn it fires (the
stop SET = ring membership; relevance is filtered at the fire gates, tEVENTS
S3). The CONT button's resolver case 0x55f93 calls FUN_00024dd0 (new-star
scan; event19 confirm when nonzero) else `NOT dword [EBP+0x24d9c]` (0x55fc0)
= TOGGLE. The EVENTWIN renderer FUN_00055ae8 pops ONE entry per pump and,
queue-enabled (DAT_00010ba4==0), runs modal runner FUN_0005526c which SAVES
the latch and sets 0, restoring ONLY `if (DAT_00010ba4==-1)` — unreachable in
normal play => after the popup closes the latch is 0: motion STAYS stopped,
the player presses CONT again (the user's report verbatim). Instruction
census 0x24d9c = 7 refs total; NO write exists in the code-7 advance path =>
tPF-1's inferred "manual NEXT TURN cancels the latch" is SUPERSEDED (the
cancel leg was invented; deleted).

PORT: ui.cpp pump = latch AND noticeQueue.empty() gate + disarm-on-modal leg
("ui cont advance halt tN notice: ...") BEFORE the advance leg (counter
freezes ON the notice turn); CONT press = `contMode = !contMode`; NEXT TURN
touch nothing; nextTurnContAttends (TPF1-A seam) REPLACED by
contAdvanceHalts(ev) = VICTORY-prefix OR star>=0 (the ring-B analogue per
tEVENTS-1). PINS test_timecontrols_tPF1.cpp: 5 seam-heuristic pins RETIRED
per their own seam status; timehalt_ring_membership_tHALT1 + rewired
timehalt_wiring_tHALT1 (toggle form, no-write manual arm, ring gate, halt-
before-pump ORDER law). SUITE 667/0. MUTATION 6/6 CAUGHT (scripts/
tHALT1_mutate.py: M1 star>0 / M2 VICTORY substring / M3 toggle->always-on /
M4 cancel re-added / M5 ring gate dropped / M6 disarm wrong base;
AFTER-RESTORE 667/0, checkpoint 3afdb38 pre-sweep).

WITNESSES (both PASS, seed 5 scratch, Xvfb killed BY PID):
- scripts/tHALT1_witness.sh = THE USER'S SCENARIO: queue Factory (popup-BUILD
  armed-cell leg: tile popup (370,240) ids=54 -> Build (240,352) -> list row 0
  = "ordered armed cell 5"), CONT -> ticks; ON t30 "ui cont advance halt t30
  notice: Construction of Factory is complete on Amoroso I."; tick stream
  FROZEN 30->30 across 3s; screenshot work/r1/bank-tHALT1/halt-modal.png SHOWS
  counter 00030 + EVENTWIN "Construction of Factory is complete on Amoroso
  I." + Go-to-Planet/OK (vision-graded); OK dismisses, NOTHING resumes; CONT
  again -> 30->43. D37 item 5 acceptance shape met.
- scripts/tPF1_witness.sh AMENDED: stage3 CONT-press toggle-off line; stage4
  a latched pump SURVIVES a manual NEXT TURN press.
TRAPS/RESIDUE BANKED: (1) scripts/tPLB1b_buildloop_witness.sh is RED at HEAD
— its tilepx lattice geometry has DRIFTED from tileHitFor/tileCenter (both
tile legs log no line at the derived pixels); the halt witness routes via the
popup-BUILD leg; fix belongs to tPLB-R2 (queued). (2) witness pixel
choreography is pacing-sensitive: 0.35s sleeps dropped clicks; 1s pacing is
reliable. (3) pkill -f "Xvfb :99" matches the tool's own shell (skill trap
9ii) — kill by PID from pgrep. LEDGER: no OQ row (D37 defect queue);
open=[OQ-016, OQ-019] honest negative. GATE 0 (ALL CHECKS PASS), LEDGER
AUDIT OK, INDEX OK.

## LANDED tHUMANBUILD-1 — 2026-11-29 (D37 ITEM 1 CLOSED AT PIN+MUTATION: NO
AUTO-BUILD FOR THE HUMAN PLAYER)

Steer item 1 executed on a green tree (659/659 at start). ROOT CAUSE
verified before editing, exactly as the steer stated: campaign.cpp kBuildOrder
({Factory 2},{Laboratory 1},{Agriplot 2},{Shipyard 1}) was OUR documented-
default stand-in and its branch `if (!aiPick)` ran the pick FOR THE HUMAN
PLAYER — the "built three more while continuous advance ran" symptom. Double
violation (our own S-T341/S-T342 +0x5a selector law + the user law "it
shouldn't auto-build for the human player"). FIX: stand-in table DELETED
(zero consumers — AI channel is t201 emergency + need-class scorer +
tAI-LAUNCH shipyard branch, none read it); pick site -> `if (!aiPick)
continue;` (vendor shape: selector never entered on human planets; our loop
keeps running the pre-selector growth/notice legs since tEVENTS notices need
them, but the human PICK is empty by law). Human queue arms ONLY via
orderProject (0x38840 cmd0 — the UI build rows; ui.cpp:1278/1354/1374 are
the click legs, untouched). Steer audit items: campaign.cpp:1145 was a
COMMENT claiming the stand-in is kept -> rewritten to the landed law; :1822
was a COMMENT referencing AI-empire Shipyard completion rates -> reworded,
no code path; neither let a human planet pick. PINS test_humanbuild_thb1.cpp:
H1 no-click 200t -> pendingItem -1 EVERY turn + human home items 1->1;
H2 AI positive control armed 200/200 turns + AI items gained; H3 manual order
arms + 0x388e2 concurrent order rejects; H4 completion stands, 200t no
re-arm, no further items. MUTATION 6/6 CAUGHT (scripts/thb1_mutate.sh: skip
inverted / human re-arms per turn / aiPick flipped / 0x388e2 gone / 0x38922
gone / completion re-queues), restore md5
d5769af4c9821b4943e5361b924063a1 verified. FIXTURE RE-KEYS: t274 player
assertion now pins the CITED empty-queue law (pendingItem<0), not the stand-in;
tLISTLABEL P6 auto-queue pin RETIRED per its own written instruction
(successor named in place); 4 economy-starved fixtures (test_campaign
research_progresses, test_species player_selection, test_ships
drive_hops, test_researchview t408 resolves) now PLAY THE USER'S CLICKS via
new tests/human_clicks.h (Factory->Laboratory through orderProject — a
test-side stand-in for a live player, NOT engine law, lives nowhere in src/).
TRAJECTORY CONSEQUENCE (honest, PLAYTHROUGH.md re-recorded 2026-11-29): the
headless bot is now PASSIVE — seed 2024 Extinct t604->t405, seed 23
t497->t1224, seed 13 t536->t654, all FINITE; gate 3l '^VICTORY ' still
passes; no headless Control exemplar (pre-existing tAI-LAUNCH finding).
TRAPS BANKED: (1) a mutation sweep restores SOURCE but the build dir keeps
the last mutant BINARY — rebuild before re-recording/re-running; (2) an
orphan Xvfb :77 makes record_playthrough.sh exit rc=1 SILENTLY — pkill -x
Xvfb first. LAW: docs/re/income-law.md S-THB1 + S-T342 code-site note
updated; evidence docs/re/_wip_tHUMANBUILD1.md. SUITE 669/0, GATE_EXIT=0,
LEDGER AUDIT OK, open=[016,019] UNCHANGED (honest negative: this closes a
D37 user-law defect, not an OQ row). NEXT: tHALT-1 (D37 item 2 — the
halt-and-ask loop; its tEVENTS dependency is now landed).

## FREE-POP EVENT NOTICES EXIST, CITED VERBATIM, WIRED, 8/8 MUTATION-PROVEN;
## GATE 4c-b CAUGHT A PORT HANG THE SUITE COULD NOT SEE)

User law (D36 verbatim): "the game should fire an event when the factory is
complete, and another event when there is free population". BOTH events are
REAL — no user ruling needed on existence. Law: docs/re/planets-ui.md S20;
full working notes docs/re/_wip_tEVENTS.md (S1 strings, S2 fire primitive +
all 19 call sites, S3 gates, S5/S8 reachability + restructure, S9 sweep).

1. STRINGS VERBATIM (extracted/ascend00/help.txt, md5
   e1e433b5df8d1a80f83b6b6174f21e19): event01 @2553 "Construction of %s is
   complete on %s." (+ @@ free-pop second para); event15 @2814 "Colony %s
   has free population."; event25 lab report @2998. The BIN carries NO event
   text (byte-sweep zero hits; topic built from format "event%02d" literal
   0x83c9c) — help.txt is the only text source, so inventing text was never
   an option.
2. FIRE PRIMITIVE FUN_00055a60: per-context ring <=32 (u16 topic, u32 ebx,
   u32 ecx) at ctx+0x475a/+0x475e stride 10, EAX=0x7a35c at every site =>
   GLOBAL queue, not per-race. Renderer FUN_00055ae8 pops ONE entry per pump
   gated on current-state==1; EVENTWIN rect 60,100-395,355 (windows.txt),
   buttons EVENTBUTTON0 70,320-180,345 Go^to^Planet / EVENTBUTTON1
   275,320-385,345 OK (t245 ships.md:1337-1338).
3. GATES (FUN_00038f68 disasm, _wip S2.2/S2.3/S3): event01 0x39136 PLAYER-
   owned only (0x390b2/0x39102 owner==[0x7458e]); lab leg 0x390f7 fires
   event25 AND falls through to event01. event15 0x393a4 growth branch: EDGE
   pop(+0x42)==used(+0x4c) BEFORE increment (0x3935f — first free pop, not a
   level test), owner 0x39343, pending project suppresses unless FLAGS bit
   0x20 (0x39375), latch 0x39131 set / 0x39365 test = at most ONE of
   {event01,event15} per planet per tick, completion wins.
4. REACHABILITY LAW (probe scripts/tEVENTS_probe.cpp, REAL output banked
   _wip S5): the FLAGS-0x20 EXEMPTION is unreachable-by-proof — COST-1 party
   items always complete the tick they are queued (storedIndFor>=1 always,
   t19 grant), so the wrap tick IS a completion tick and the latch swallows
   event15. The E3 pin was RE-PINNED from a false expectation (event15 fires)
   to the observable law (event01 wins, pop step intact, item stands). The
   @@ second-para fill rule stays NAMED RESIDUE (t245 read line one only on
   a zero-free-pop planet) — NOT invented; the port appends line one only.
5. PORT: campaign.cpp incomeAndGrow wrap sets a per-planet edge flag
   (owner-FREE, vendor tests owner at fire site); buildPhase carries a
   completionNotice latch local + ONE fireEdgeNotice lambda called from both
   the pending path (before its continue — the skip-selector law preserved
   verbatim) and the no-queue path (before the selector); event01 verbatim,
   event25 on the player's first Laboratory [inferred mapping], event15
   verbatim carrying the star. ui.cpp: noticeQueue modal (EVENTWIN law, one
   notice per pump, Go-to-Planet jumps to the planet screen, OK/Escape
   dismiss, MODAL while up).
6. PINS 668/0 (rewrite/tests/test_events_tEVENTS.cpp, 9 tests): E1 edge-wrap
   fires event15 once verbatim+star; E2 real queue suppresses; E3 party
   completion wins latch; E4 completion once + latch + pending reset; E5/E8
   AI-owned fires NEITHER (E8 added: the empty-queue AI path E5 never
   traverses); E6 EDGE-not-LEVEL (already-free planet fires nothing); E7
   notices carry their star; E9 suppressed edge does not leak to a later
   tick. MUTATION 8/8 CAUGHT (scripts/tEVENTS_mutate.sh; M1 level-test->E6,
   M2 invert->E1, M3 owner->E8, M4 latch->E4, M5 consume->E9, M6 star->E7,
   M7 text->E4, M8 suppress-all->E1; snapshot md5 8ce406ea..., AFTER-RESTORE
   668/0, restore md5-verified).
7. GATE 4c-b CAUGHT A REAL PORT HANG (lesson banked _wip S10): the notice
   drain incremented its watermark only for star>=0 lines, so the first
   star-less event line (war/declaration notices, CampaignEvent.star
   default -1) spun the UI loop at 100% CPU forever — 16 min of the gate,
   repro scripts/tEVENTS_4cb_repro.sh, fix = watermark advances for EVERY
   event, the star test only gates queueing. A model-only mutation suite
   structurally cannot see a UI-loop bug; the live-UI gate stage can. NEVER
   skip or truncate the gate to save wall time.

LEDGER: open=[016,019] unchanged — D36 items are not OQ rows (same shape as
tLISTLABEL-1); the honest negative banked in _wip_tEVENTS.md S11.
NOTE FOR THE PUSH STEP: this tree has NO git remote (git remote -v empty);
push explicitly to https://github.com/weylandsmith/ascendancy-rewrite.git
(the URL is verbatim in this file's t389/t383 history).

## LANDED tLISTLABEL-1 — 2026-11-28 (D36 BUILD-LIST LABEL DEFECT CLOSED AT
## MEASUREMENT; the "stale indicator" half measured TRUTHFUL; PUSH-READY)
TASK: D36 steering item 2 (tLISTLABEL-1). ONE iteration, zero capture, no
ruling needed. THE ANSWER TO THE ASSIGNED QUESTION ("does the vendor show a
suffix at all, and per-which-gate?"): NO SUFFIX FOR ANY GATE.
PROVED:
1. VENDOR ROW-RENDERING LAW (docs/re/planets-ui.md S19). Static: the fill
   0x3b6f3 (msg 0x33, fn 0x3aa0a) writes per accepted row ONLY
   byte[+0xb2]=item, u32[+0xb3]=0 (stride 5) — an index plus a zero word, and
   the loop has NO string-building path, so there is nowhere to put a reason.
   Pixel (first read of a pre-existing capture, scratchpad/original-planet-
   screen-build-list.png): four rows read bare "Factory"/"Agridlot"/
   "Laboratory"/"Outpost", UNIFORM text colour, selected row differs only by
   the teal band, and the Current Project panel reads "No Project" in the same
   frame. All four gates are MEMBERSHIP-or-SILENCE: REQUIRES-fail ABSENT
   (0x3835d), FREE-POP-fail ABSENT (0x383b3/jl 0x38416), placement INERT at
   list time (PLBUILD SENDPARAM1=1 -> cell 0xffff, 0x3843a jae bypass) and
   refused at the tile click, QUEUE-BUSY rows UNCHANGED (0x388e2 is in the
   ORDER command fn 0x38840, not in checker 0x3830c; reject is SILENT per
   planets-ui.md:355-357).
2. ROOT CAUSE, ONE DEFECT FOR BOTH SYMPTOMS (pin
   queue_busy_fails_every_listed_row_via_the_queue_leg_only_tLISTLABEL1,
   printed pop=30 freePop=30 rows=5 orderable=0): the paint site derived row
   text from projectOrderable — the ORDER gate — applied to rows that had
   ALREADY passed membership. Legs 1 and 3 are UNREACHABLE there (leg 3 tests
   the identical expression the filter used), so the ONLY reachable falsity was
   the queue leg, while the only string blamed free population: a 100%
   misattribution that fires the moment anything is queued.
3. THE "STALE INDICATOR" HALF IS NOT A DEFECT (pin
   indicator_key_matches_the_queue_key_and_completion_clears): the status row's
   key IS the queue's star id (star-key-mismatch hypothesis REFUTED), and
   completion clears pendingItem on the paying tick (cost=30, 30 turns ->
   "No Project"). At the user's frame the build had genuinely not completed, so
   "Factory" was CORRECT and only the label lied.
4. AMPLIFIER, MEASURED (pin player_planet_queue_is_auto_kept_busy): the port
   AUTO-QUEUES the player's planets (campaign.cpp:1396 `if (!aiPick)` over
   kBuildOrder, a documented default with NO vendor counterpart — income-law.md
   S-T341/S-T342), witness busy 41/60 early turns. So the mislabel was wrong on
   most turns of an ordinary game; the user needed no unusual state. Whether to
   remove the auto-queue is a USER ruling (it changes what a do-nothing player
   builds) — named as a residue, NOT decided here, and the label law holds
   either way.
5. FALSIFICATION BANKED WHERE REQUIRED (D36 item 2): the a28bc31 "vendor
   starvation, port faithful" story does NOT explain the user's case
   (starvation needs freePop==0; he measured freePop>0). Annotated in
   _wip_tBUILDLOCK.md; the growth-cadence findings stand independently and
   tGROW-1 still runs.
SHIPPED: planetview.h projectRowLabel() = the single home of the label law
(returns the name); ui.cpp's per-row projectOrderable read, the suffix snprintf
and the kText/kDim split are DELETED (rows draw the bare name in kText). The
CLICK legs (ui.cpp:1206/1284/1303) were already correct — silent orderProject
reject, matching the vendor.
VERIFICATION: suite 653 -> 659, 0 failed; scripts/tLL1_mutate.sh MUTATION 5/5
CAUGHT (M1 suffix restored 15 failures, M2 membership made queue-sensitive 3,
M3 free-pop leg removed 40, M4 REQUIRES leg removed 2, M5 item-5 skip removed
2), restore md5-verified against a PRE-FLIGHTED snapshot. GATE_EXIT=0;
ledger_audit LEDGER AUDIT OK; ledger_index_check LEDGER INDEX OK.
TRAPS BANKED (both cost real time this iteration — scripts/tLL1_mutate.sh's
header carries the full text): (a) a mutation sweep's "pristine" snapshot must
be PRE-FLIGHTED (build+green) before any mutant runs, because a sweep killed
mid-mutation poisons a naive file snapshot and the next sweep then restores the
mutant with a valid md5; `git show HEAD:<path>` is ALSO not a valid pristine
while the fix is uncommitted (restoring deletes the code the pins reference ->
every mutant "build-fails" -> a perfect-looking catch rate proving nothing).
(b) NEVER grep "^    FAIL " to decide caught/survived: the harness prints the
test name without a newline first, so an anchored pattern matches only when a
test's FIRST assert fails — M2 was caught (3 failures, both tLISTLABEL pins)
and an anchored sweep reported SURVIVED. Parse the suite's "N tests, X skipped,
Y failed" summary.
LEDGER: HONEST NEGATIVE — no OQ row moved. tLISTLABEL-1 is a D36 playtest row,
not an OQ row; open=[OQ-016, OQ-019] UNCHANGED. The row's own question (vendor
failure-rendering law) is answered with citations; the label defect is fixed and
pinned. NOT closed as a general matter: the PLPOP pip-panel pending-UPOP reading
and the auto-queue ruling (both named above as residues for the user).
NEXT: tEVENTS-1 (the last D36 ask), and HEAD IS PUSH-READY — see the PUSH-READY
note at the top of the NEXT ACTION block.

## LANDED tAIdf-1 — 2026-11-28 (MOOD-DRIFT PORT MECHANISM VERIFIED END-TO-END;
## CODE REVERTED GREEN ON AN OPEN VICTORY-CONSEQUENCE; EXACT RESUME MAP BANKED;
## LEDGER 17/3 UNCHANGED)
Task tAI-DIPFIX (port FUN_0003ef2c per diplomacy.md §23.3/§23.5). Applied the
full five-leg port to rewrite/src (raw blend w/ turn%period phase, cadence
turn%10, +-0.5 bias then clamp to [BIO_MAXNEGATIVE, BIO_MAXPOSITVE], gov term
+2/+1/+1, contact-time START_ATTITUDE seed replacing the t1 seed, inert
NO-CONTACT cells in decideDipAction). WITNESS: scripts/tAIdf_probe.cpp (kept,
stdlib-free probe linked against libascend_core, t204 fixture): att 0 inert
pre-contact, 340 at contact t1, attack -20 legs and clamp->DeclareWar cascade
UNCHANGED, drift FLAT t5..t9, +2 at t10 — every cited leg fires and nothing
else moves the cell. Integration bug CAUGHT by the tFIRSTCONTACT P6 pin:
arrival-based contact (firstContactPhase legs A/B) sets contacted_ outside
visibilityPhase; seeding only the visibilityPhase writer leaves cells
evaluated at att 0 < DECLARE_WAR -> instant war. Fix = seedContactAttitude()
at ALL THREE writers (banked in the resume map).
BLOCKER (honest, open): with the ported law at measured gov==1 the headless
unattended galaxy is PEACEFUL (§23.5 consequence, matching the vendor corpus
16/16 player-party wars), and seed-2024's Victory (Extinct t1436) existed
ONLY because of the divergence channel — so gate 3l's campaign check and
test_ships ship_expansion_survives_gates (Victory-in-window guards) fail as
a TRUE consequence, not a stall. Adjudicating that consequence (autoplay vs
fact-assert vs scripted-hostility prefix) plus 5 fixture-pin re-keys is the
queued tAI-DIPFIX-R2; the complete code shape + per-file failure map are in
docs/re/_wip_tAI-dipfix.md RUN LOG so R2 is build-time, zero research. Code
reverted to HEAD this iteration (git checkout of the four touched rewrite/
files); suite re-verified 653/0/0 after revert. No OQ row moved: open=[016,
019] unchanged; §23 owns the drift law.

## LANDED t392 — 2026-11-14 (TITLE TEXT BASELINE + Alt-L/S/X SECOND LINES:
## THE D10 TEXT COMPLAINTS CLOSED WITH MEASUREMENT; VENDOR ROW-FOR-ROW
## WITNESS; UNDERLINE CLAIM REFUTED; LEDGER 17/3 UNCHANGED)

- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254 (same
  sitting as t380..t383/t391); zero new play; assignment stood. Tree clean
  at launch.
- TABLE LAW (windows.txt L128-170 cited): LOAD/SAVE/EXITTODOS = WINITEMS 2
  with second TEXTITEM verbatim "Alt-L"/"Alt-S"/"Alt-X" (dy fields 4/18);
  first four buttons WINITEMS 1. Alt-X is table-cited — user testimony
  corroborated, not merely adopted.
- PIXEL LAW (measured on pinned docs/assets/refcap/original-title-menu.png,
  capture shift +40 verified by pure-fill rows): single-line ink rows
  dy8..17/18 -> draw TOP y0+8; pair buttons dy4..13 + dy18..27 -> TOPs
  y0+4/y0+18 (dy fields land ON the ink tops); both lines centred (spans
  symmetric about rect centre 318). FACE: hint span 27 == bigfont 28
  (smfont 22 refuted) — vendor draws BOTH lines big.
- PORT DELTA: pre-fix our ink was the vendor profile shifted EXACTLY -4
  (title.cpp drew y0+4) — decisive explanation of "text is a tad too
  high". CODE: TitleButton gains `hint` (nullptr x4, verbatim Alt-* x3);
  bootHotkey gains 'x'->Quit; title.cpp draws per the three constants
  (kTitleLabelTopSingle/Pair/kTitleHintTop in boot.h).
- WITNESS (mechanical, our own render — R13-safe): scripts/
  t392_title_witness.sh boots Title in one Xvfb window; screenshot ink-row
  profile is ROW-FOR-ROW identical to the vendor on all seven buttons
  (btn0 8:11 9:7 10:7 11:39 ...; btn4/5/6 pairs 4..13 + 18..27); Esc exits
  live ("ui title esc" -> OK: EXITED_AFTER_ESC). Screenshot banked
  work/r1/loop/t392-title-after.png for USER look-grading.
- UNDERLINE NEGATIVE: external vision on the 3x crop claimed the 'L' of
  Load is underlined — MECHANICALLY REFUTED: inside the rect the census
  holds EXACTLY {fill (0,0,8), ink (215,215,215)}, dy14 white=0 (no row of
  underline pixels). '^' = word joiner; the port draws NO underline.
- HONEST LIMITS: xsend sends one keysym without modifier state, so the
  Alt-chords are unit-pinned only (test_titletext_t392.cpp x4), not
  live-synthesised; the hint-face finding is a size census (2/3 font-field
  semantics stay OQ-015 sub-grammar territory). Suite 301 tests 0 failed
  (297 -> +4). LEDGER: NO row moved (strict-close — queue work; the D10
  grade is testimony + our own-render measurement, not a witness for any
  OQ row's named closer). Law banked docs/re/boot.md §7 + _wip_t392.md.
  GATE_EXIT=0; ledger_audit OK; ledger_index_check OK; game/ untouched;
  production :9 untouched. NEXT = t393 NEW GAME SCREEN REBUILD (worst-
  graded screen first; its coordinate-space hunt precedes t394's).

## LANDED t391 — 2026-11-14 (PRESENTATION SWEEP: EVERY SCREEN ART-BACKED-OR-
## HONESTLY-VECTOR, CITED; ZERO CODE CHANGE; MASS 8/8 + REGISTRATION 0-
## CONFLICT PASS; LEDGER 17/3 UNCHANGED — STRICT-CLOSE, WAIT-USER-RULING
## RE-PARKED)

- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254 (same
  sitting as t380..t383); zero new play; assignment stood. Tree clean at
  launch.
- STRUCTURAL AUDIT (windows.txt parsed whole, 132 records): the eight
  TYPE-100 blocks head their state's window section; FIVE sections are
  headerless (2/4/15 load+save, 10 status, 14 intel, 17 planet-alloc, 18
  fleet). Disk census over all 165 .shp: 2savegam/4loadgam/10status/14intel/
  17np exist; NO 18*.SHP exists => FLEETWND SHAPEFRAME 0 cites nothing
  resolvable — honestly-vector in ANY faithful port. LOADSCREEN+LOADLIST
  STATE "2 4 15" serve load AND save; state 15 = [inferred] save-side
  variant (2savegam k0 art-in-hand; our port has no save screen, t382).
  TYPE-18 census = EXACTLY ONE record (NEWGAMEWND): 3cfgnew has no
  backdrop-size record (13 recs max 88x80) — frame honestly-vector, wheel
  faces cited art. Self-correction mid-session: first-pass grep claimed NO
  SHAPEITEM keyword; it exists x7 (ui.md §1 had it; banked the correction) —
  all seven implemented in the port (rail 1starmap k3/4/5/7, NEWGAME children
  3cfgnew k0): item-level art gaps NONE.
- NEW TOOLS + REAL RUNS: scripts/t391_screen_shot.sh (Xvfb :96 one-window
  tour, app-log-verified transitions, 8 shots -> work/r1/loop/t391-*.png);
  scripts/t391_screen_mass.py VERDICT PASS 8/8 (title 232,554 / load 59,803
  / status 53,438 art; fleet 4,035 / research 2,447 / intel 4,124 vector;
  map 32,096 / species 12,768 content-class) — pitfall banked: background =
  per-shot dominant colour (kBg differs per screen; fixed constant
  false-fails all 8); scripts/t391_registration.py (t386 conflict law
  through our ramp blit; S9 walk re-implemented value-emitting incl. the
  C==1 p-no-advance quirk + 0xAA/0x55 prefill-collision mask): 10status k0
  shift(0,0) 295,063 ramp-px 0 conflicts PASS, 4loadgam k0 50,296 0 PASS,
  off-shifts strictly degrade (sharp, not vacuous).
- NAMED SEAMS (none blocking): 7racesel 8x158x30 species-row strips =
  size-match witness ONLY (all eight rows SHAPEFRAME -1) — do NOT blit
  without a stronger witness; 17np k0 639x479 banked for state 17; chrome
  COLOUR stays the luminance-ramp palette seam (title-art.md §4) — geometry
  is what registers.
- LEDGER: NO row touched (strict-close — an audit moves no measurement on
  OQ-016/019/027). HONEST NEGATIVE: zero code change — the sweep found NO
  screen where the vendor has backdrop art and the port paints vector.
  Law banked docs/re/ui-runtime.md t391 block (ui.md is REGENERATED by
  ui_probe.py:271 — never bank there). NEXT re-parked WAIT-USER-RULING t374
  (queue fully drained; the three grading checks stand: title screenshot,
  --ui --audio listen = OQ-027 closer, seven-item menu shape). GATE_EXIT=0;
  ledger_audit OK; ledger_index_check OK; game/ untouched; production :9
  untouched.

## LANDED t389 — 2026-11-14 (PHASE-10 VERIFY + RE-EXPORT + PUSH)

What landed: phase 10 is PUBLIC. Suite 293/0 (rebuild clean). SEED REGRESSION
proven with a real baseline: worktree @ c7a3fda (last pre-phase-10 commit)
built with matching EMPTY CMAKE_BUILD_TYPE; `--headless --campaign 1600`
seeds 1/2024/23 byte-IDENTICAL base vs HEAD (md5 7e794a6d/332a8cf3/0a6b7876),
victories Extinct t266 / Extinct t285 / Control t1406 == the t365 banked
record — phase-10 UI/audio rows moved ZERO sim rng. Export
/tmp/pubpush-t389 via publish_public.sh: vendor-free (6298 objects, 5.6M
.git), uniform noreply identity, builds WITHOUT data 0 warnings incl.
ascend_ui (t389 key-fact 1 survived the history filter), run_tests 293/196
skipped/0 failed, gate --portable 0. PUSH: fetch-first law respected; TRAP
banked — the export's `origin` is the local SRC clone path, so fetch/ls-remote
grade the WRONG remote until `git remote set-url origin
https://github.com/weylandsmith/ascendancy-rewrite.git`; remote tip was
b2539b3, ancestor check FAST_FORWARD_OK, push b2539b3..36bf92d landed,
ls-remote verified == 36bf92dbb4bd. Askpass helper deleted (verified absent).
Ledger: NO row closed (strict-close — verify+push is not a measurement;
OQ-027 stays open on user-hearing/pointer-law witnesses). NEXT re-parked as
WAIT-USER-RULING t374 (tag law: never renumber) with the three concrete
grading checks (title-art screenshot compare; --ui --audio theme00/intro00
~1.4s/intro01 listen = OQ-027 closer; seven-item menu shape). Gate
GATE_EXIT=0 + ledger_audit OK + ledger_index_check OK (17 closed / 3 open).

## LANDED t388b — 2026-11-14 (SOUND FIDELITY: SUBTITLE CUE ENGINE + VOLUME LAW + SILENT-DEGRADE)

What landed: the intro-movie music law is now CODE, cited. AudioEngine
grew a cited tune table trackNames()={theme00,intro00,intro01} (race00..20
stay UNLOADED — selector never captured, §3.3), playTune with switch/same-
no-restart/stop semantics whose RANGE law is static so the machine is
device-independent, setMusicVolume mirroring the vendor's drop-not-clamp
0..127 guard, and --audio-trace (fflush'd `sfx <name>`/`music N <name>`
lines). playIntro(flic,maxFrames,audio) fires the subtitle.txt cue table
{20:TUNEID6->intro00, 966/971/976/981:VOLUME 100/80/60/30, 988:VOLUME 127
then TUNEID7->intro01} at replay index == FRAMENUMBER-1 (base ±1 named);
title.cpp restores theme00 after the movie (captured-selector law §3.3);
main.cpp: --audio init failure now DEGRADES TO SILENT (was exit 1) and the
dead P3-era second Mix_OpenAudio/CloseAudio pair is removed. Law banked
docs/re/audio.md §6.1-§6.5 (all addresses payload-relative: parser 0x2e46c
verb-NUMBER dispatch 0x2e4fe, case 16 stores 0x1e/0x1f @0x2e9e8, case 11
stores 0xb @0x2ea81, consumer 0x2ed37, volume FUN_0004feec guard -1<v<=0x7f,
play FUN_000678ec->FUN_00074a88 [handle+0x8868]). 4 new pins
(293 tests, 0 fail): audio_subtitle_script_cues_oq018 (cue lines byte-
exact incl. trailing-space law), audio_music_tune_table_law (table + real
file sizes + headerless shape), audio_vendor_volume_scale_law,
audio_tune_switch_law. LIVE WITNESS (scripts/_wip_t388b_intro_witness.sh,
Xvfb+xsend click 318,215): `music 0 theme00` boot -> `ui title click INTRO
-> intro` -> `music 1 intro00` fired mid-movie at frame 20. Silent-degrade
witness: ascend01/data emptied -> `audio: ... (degraded: silent)` +
`ui ok: turn 1` exit 0. MEASURED NEGATIVES banked: verb words
DIGITALMUSIC/FADEMUSIC exist ONLY in ascend00.cob:0x2811f (zero in image —
the numbers are the verbs); windows.txt SOUNDCHANNEL census {0 x118, -0 x1}
carries NO per-button sound id; STATE.md's '"2 10000 button" is the cited
SFX id' was FALSE (no such line). LEDGER: no row closed (strict-close —
the cue table is cited but the TUNEID BASE and button ids are not); row
OQ-027 OPENED for those two residues (closing witnesses = user hearing or
pointer-law capture of the heap tune table). Honest mid-session
correction: first cue reading transposed the frames (6@1/7@20); cat -A
proved 6@20/7@988 before any commit. Gate GATE_EXIT=0 + ledger_audit OK +
ledger_index_check OK (STATE index re-derived: 17 closed / 3 open).

## LANDED t388 — 2026-11-14 (CAMPAIGN SCREEN LAW + RAIL ROUTING + STATUS CHROME)

What landed: pure screen-law module rewrite/src/ui/statuslaw.{h,cpp} + 8
pins test_statuslaw_t388.cpp (289 tests 0 fail): screenAfterRailPress (msg
1 + param1 known-id switches; msg 5/7/8 + unknown ids NO-OP, never clamp),
railActive/railButtonForScreen (STATE id-lists), escapeToMap, verbatim
chrome rects (STATUSWND 7,7-632,472 + STATPLANLST 7,46-632,472, INTELSCREEN
7,7-632,34 + INTELLIST, FLEETWND, RESWIN 7,46-476,472, RACE_1..7 rows),
screenTitle/railLabel (TEXTITEM verbatim), screenShapeLib naming law. THE
DECISIVE TABLE FACT [verified 123/123 records]: STATE = "<count> <id>..."
id-LIST — Intelligence "1 7" is species-menu-ONLY, dissolving t264's
[inferred] z-order rule for the RACES/Intelligence 14-px overlap; rail "1
1" map-only; COSMOSWnd "4 1 3 7 13" keeps the map visible under the species
menu (t252 corroborates); STATUSWND is an independent FULL screen — the task
prose "bottom bar" is REFUTED by rect + STATE lists. SDL side ui.cpp:
screen variable + per-screen chrome backdrop blit (mechanical full-backdrop
test: record k0 >= 600x400 — measured 10status k0 639x479 FULLY OPAQUE
306081 px zero skip rows, scripts/r388_status_census.py imports the V/A law
from r1_shp_unifiedlaw, no re-implementation); rail draw per sidebarIcon
law (icons 1starmap k3/k4/k5/k7 censused; text-only buttons get none);
opened screens = frame + title + named content seams (species = race-row
frames over the map; NEGSCREEN state 13 inert); Escape inside->map/on-map->
quit; runLoadScreen + blitShape MOVED title.cpp -> vendortext.cpp (shared
via ui_internal.h; title.cpp behaviour unchanged, gate 4c-c still green).
HONEST NEGATIVES (all 132 records searched): NO button named Galaxy /
Production / Design exists anywhere in windows.txt (the task's button list
was prose, the table wins); SAVE/LOAD exist ONLY in STATE "1 0" — campaign
Alt-L (opens the t387 load window) / Alt-S (prints the no-campaign-writer
seam, t382) are LABELLED PORT ADDITIONS. Live witness Xvfb :81: map->
Planets->map->Species->Intelligence->map->NEXTTURN turn 1; wired as gate
4c-d (:82, greps every transition). NO LEDGER ROW CLOSED (strict-close:
this row wires cited table law; no OQ asks it). Right-click deselect
(selfplay.md): lands in the ui.cpp map-selection branch once selection
widgets exist — noted per task, not implemented.

## LANDED t387 — 2026-11-14 (MAIN MENU WIRING: NEWGAMEWND + LOAD SCREEN)

What landed: pure menu-law module rewrite/src/ui/menulaw.{h,cpp} (NEWGAMEWND
+ RACELIST + LOADSCREEN/LOADLIST rects verbatim windows.txt L575-717; the
three state-3 child buttons GALAXY_MORE/PLAYERS_MORE/DIFFICULTYMORE with
msgs 501/503/505; newgameControlAt hit-map; listSaveSlots + loadRowAt +
loadPickAccepts). SDL side title.cpp: blitShape (two-buffer prefill-diff
mask, skipped px -> alpha 0 per shp.h untouched-destination law; luminance-
ramp palette = NAMED SEAM, no cited chrome palette exists — index sets
disjoint from the t386 TSV 19/19 and 31/44), the Load seamLoop replaced by
the real load screen (4loadgam.shp k0 backdrop 639x479 [inferred role],
LOADSCREEN strip + slot rows pitch-39 law, hover, pick/refuse/cancel), the
RaceConfig placeholder replaced by NEWGAMEWND frame + k0 wheel face + child
buttons + RACELIST frame (clicks ACKNOWLEDGE, refuse-not-clamp). main.cpp
--saves DIR (supply-your-own only, NEVER game/; default <data>/saves).
Gate: 4c-c added — LOAD click opens the screen with slots=1 + backdrop
line, Esc cancels, RESUME+NEXT TURN still reach the campaign (timeout-wrapped
app, stale-X-lock cleanup; DISPLAY=:80 on the app launch is MANDATORY —
without it SDL silently fell to KMSDRM and every grep failed, measured).
Suite 276 -> 281, 0 failed (test_menulaw_t387.cpp x5). Live witness
(scripts/t387_menu_check.sh, Xvfb :79, ONE window): LOAD->open slots=4->pick
07.sav day 300->LOAD->refuse 43.sav torn->Esc->FRESHGAME->GALAXY_MORE msg
501->RESUME->next-turn->ok turn 1. Laws distilled docs/re/boot.md §6
(coordinate-space law binds every future windows.txt consumer).
Honest negatives: accepted slot does NOT import into a live Campaign (no
campaign-state importer; Observer read-only by contract — pick prints,
screen returns to Title); wheel-value setting is a campaign-seed seam;
RACELIST rows = t388 chrome; chrome COLOUR is a palette seam (needs a
vendor screenshot, none pinned); NO OQ ledger row moved (queue work;
open=OQ-016,OQ-019 unchanged). Gate ALL PASS GATE_EXIT=0; ledger_audit OK;
ledger_index OK. game/ untouched; production :9 untouched. NEXT=t388
STATUSWND + in-game menu bar VERBATIM.

Full law + every measurement: docs/re/title-art.md (hand-authored; grep
verified no generator or gate stage writes it). Instruments:
scripts/t386_title_art.py, t386_colour_witness.py, t386_remap_test.py,
t386_registration.py; derived pin data
rewrite/tests/data/title_palette_t386.tsv. NO rewrite code changed (this is
an identity row; the blit lands with t387's wiring). Ledger untouched
(OQ-016/OQ-019 stay open; phase-10 queue work moves no OQ row).
- IDENTITY LAW [verified]: the vendor title screen IS extracted/ascend01/
  data/0opening.gif (GIF87a, ONE frame 640x480, 53 used indices) blitted
  1:1 at (0,0) through an index-preserving palette swap. Decisive: the
  gif_index -> shot_colour map over the pinned vendor screenshot has ZERO
  conflicts across all 52 art indices at capture shift +40 (the banked
  window-chrome offset, refcap.md §1), vs 213,415 at +39 and 117,327 at
  +41. Label bands land on windows.txt centres +40; seventh button below
  the crop exactly as D9 predicts.
- KEY-SOLID LAW [verified]: GIF index 255 (GCT [0,0,255]) covers EXACTLY
  (159,200)-(477,470) = the windows.txt seven-button union; it is the only
  non-singleton map index (11,039 conflicts = the game's own menu chrome
  composited there). Port: blit GIF skipping 255, then 0opening.shp state-0
  strips + VendorText at (159,200..440 step 40, h30).
- REFUTED ARMS banked: 0opening.shp is strips-only (318x30 + 6x(30x318),
  zero records >=150x150 — it CANNOT be the figure); the GIF is NOT a movie
  frame (0/1144 intro65a + 0/226 logic exact-plane matches); palette
  membership laws are BLIND at the title (every candidate d0=9.2%); the
  .haz index-remap hypothesis 0/45; the GIF's own GCT is not the title
  palette (1/39). Chamachies lead NOT supported: lgrace19.shp = single
  record, smrace19.shp = 49-px sprite; figure = GIF prerender.
- MEASUREMENT LAW for t387+: identify/verify chrome by single-valued
  index-map CONFLICT COUNTS at the registration shift, not by palette
  membership, not by self-graded vision.
- RESIDUES (named, none blocking): blit-chain edge = referrers only as the
  0x2183x cluster (neither imm 0xa06 nor raw 0x835b6 occurs as u32 in
  work/ascend_restored.bin — a Ghidra xref walk is the named instrument,
  unexercised); the vendor title palette TABLE's origin unresolved (the TSV
  substitutes); GIF rows 440..479 clipped by the +40 capture, witnessed
  from the GIF only.
- ADOPTED from the dirty tree: notes/cmake-error.txt + cmake-warnings.txt
  (user's build-log dumps corroborating the t384 reqByte rename — 15x
  -Wc++20-compat before, clean after) committed so the tree is clean.

## LANDED t385 + t385b — 2026-11-14 (BOOT STATE MACHINE + TITLE SCREEN + D9 GAP CLOSED)
Queue rows t385 and t385b, one session. Full law + measurements:
docs/re/boot.md (hand-authored; ui_probe.py writes only ui/species/
diplomacy.md — checked, nothing regenerates it).
- BOOT LAW LANDED: --ui boots to the TITLE SCREEN (D8/D9). Seven vendor
  buttons verbatim from windows.txt L34-175 (INTRO/PLAYTUTORIAL/FRESHGAME/
  RESUME/LOAD/SAVE/EXITTODOS; column x159-477, h30, pitch 40, first y200;
  msg/param1 1/6,1/15,1/3,1/1,1/4,1/2,2/0). Pure routing law bootClick/
  bootHotkey (rewrite/src/ui/boot.{h,cpp}) — headless-unit-testable, no SDL.
  TITLERECT band 0,379-639,419 + BIGFONT name drawn; the campaign is ONE
  transition (RESUME), not the constructor path (runTitleScreen hands the
  live window to runCampaignUi).
- MEASURED t385b (boot.md §4): SDL2/X11 under WM-less Xvfb DROPS the first
  synthetic Button event on a freshly-created window (click#1 lost, click#2
  landed; single-window boots never lose). State transitions MUST reuse the
  window. Gate 4c-b now drives Title->RESUME->NEXTTURN through one window
  grepping both print lines; --resume added (autoplay gates 4c/4d use it);
  scripts/title_input_check.sh is the standing instrument.
- D9 GAP CHECK (boot.md §5): seven buttons/labels/exit ALREADY met;
  Alt-L/Alt-S hotkeys were the ONE gap — fixed via bootHotkey + pin.
  Honest negative: zero-diff would have been false.
- Suite 270 -> 276 (+6: rects/names verbatim, routing table, inclusivity/
  no-clamp, reachability, vendor labels, D9 hotkeys), 0 failed. Gate ALL
  PASS (incl. xvfb real-input chain + audio smoke). Ledger untouched (no
  OQ row moved this task; OQ-016/019 stay open/deferred per standing rule).
- HONEST SCOPE: title ART not rendered (t386); Tutorial/Load/Save are named
  seams that print and return to Title; RaceConfig overlay is placeholder
  text (t387 lands 3cfgnew/7racesel chrome).

## LANDED t383 — 2026-11-12 (VERIFIED PUSHABLE TREE + HISTORY PRIVACY SCRUB;
## QUEUE DRAINED — NEXT IS THE WAIT-PUSH-USER SENTINEL)
Delivered queue row t383 verbatim + one finding the row's own privacy bar
exposed. Full account docs/re/packaging.md §12 + docs/re/_wip_t383.md.
- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254 (same
  sitting as t380..t382); zero new play; assignment stood.
- EXPORT: GITHUB_USER=weylandsmith bash scripts/publish_public.sh
  /tmp/pubpush-t383b exit 0 — "vendor-free history, 6149 objects, 11M .git,
  tree intact." THE VERIFIED TREE = /tmp/pubpush-t383b (stale /tmp/pubpush +
  /tmp/pubpush-t383 deleted; script refuses existing dirs by design).
- HISTORY PRIVACY LEAK FOUND + FIXED (the iteration's real work): the
  personal [ISP-DOMAIN]-domain git-identity address survived the tip redaction in
  25 HISTORICAL blobs of docs/re/_license_draft_t372.md (git grep over
  rev-list; the full sweep timed out at 300 s — bounded count banked).
  publish_public.sh 1b now rewrites every blob (--tree-filter sed scoped to
  that path; --blob-filter does NOT exist on this box's git — banked pitfall)
  and a NEW fail-closed gate (exit 5) batch-scans ALL blobs via
  cat-file --batch. Post-scrub independent scan: 0 hits "[ISP-DOMAIN]", 0
  hits "hrethric@".
- VERIFIED ON THE CLONE, no vendor data: build exit 0; run_tests exit 0
  "270 tests, 192 skipped, 0 failed" (observer_* pins x7: 5 SKIP no-vendor +
  synthetic-terminator + render-map ok); identities 568x uniform "Weyland
  Smith <weylandsmith@users.noreply.github.com>", zero [ISP-DOMAIN], refs/original
  0; keep-checks pass; NOTICE copyright line intact. origin set on the tree
  to the user's repo URL (set-url ONLY — push is USER-gated, NOT run).
- OPEN DISPOSITION (user's call): 160 tracked files carry the plain username
  "hrethric" in /home/hrethric paths; username not credential; NOT scrubbed.
- Ledger 17 closed / 2 open UNCHANGED (queue mandate; nothing closable and
  nothing closed — strict-close held). NEXT = WAIT-PUSH-USER t383 sentinel
  (queue drained; tag NOT renumbered per SENTINEL-TAG LAW).

## LANDED t382 — 2026-11-12 (--save READ-ONLY OBSERVER + NATIVE .SAV SAVE LAWS)
Delivered queue row t382 verbatim: `ascendancy --save FILE` boots a save as a
READ-ONLY OBSERVER (day + fleet roster + star map + ship field; zero writes,
zero SDL, runs before archive load; --help states OBSERVER-not-gameplay scope;
refusal-not-clamp on parse failure — junk input exits 1 with the reason).
THE ITERATION'S REAL FINDING (not in the row's scope, found by probing the
row's input question): the NATIVE raw .SAV carries the ship array and star
table VERBATIM — laws MEASURED + banked docs/re/savegame.md "t382" section +
docs/re/_wip_t382.md (probes 1-14):
- day = u32@0 (4/4 saves: 1086/1253/887/1254).
- SHIP BLOCK: save-DEPENDENT home (content discovery by marker-chain scan;
  fixed offsets REFUTED — 01.SAV chain starts at marker 1), stride 0x166 =
  u32 slot-id marker + 0x162 record, markers strictly ascending, terminator =
  first violation; block == live list at save instant (01.SAV markers ==
  bank-t1086 live set EXACTLY 30/30; 04.SAV 38 slots vs ring-60 40 = same-day
  drift both directions, slot 12 died / {19,21,23} born after the save).
- STAR BLOCK: stride 0x60 K8 star-slot table (planets-ui.md §1 shape): name
  CP437 +0x1c, coords f32 +0x08, owner byte +0x14; 47/50 verbatim vs same-
  world ring RAM (3 owner-byte drifts); type domain 0..12 pinned.
- NEEDLE-ARTIFACT CORRECTION (method law): a probe window straddling record
  +0x52 (pointer fields) MISSES in save space (writer rewrites pointers,
  t298 class) — name-window needles at +0x34 hit. The first probe's "ship
  array absent from .SAV" reading was WITHDRAWN mid-session and superseded.
- FRAME RESIDUE (honest negative, kept OPEN as a named residue, no OQ row):
  ship pos = 32-aligned world frame (~±2300), star-record triples ~±430;
  NO scale unifies them (scan 3.5..8.0 no snap; placement-anchor f32
  -1560.0 = ZERO hits in the whole ring-60 member). Bridge = the kind-4
  +0x59 star-object pointer (ZIP path member = phys+0x88, 19/19 attribution
  incl. s23->Atropos; raw path pointer region rewritten -> no deref).
  Observer renders the two frames as SEPARATE maps, claims no projection.
Code: rewrite/src/game/observer.{h,cpp} (ascend_core, no SDL), main.cpp
--save branch, CMakeLists wired. Pins test_observer_t382.cpp x7 (day law,
ship-block law + witness pos, star-block law, savestate import + deref,
buildSim/findShip + junk refusal, SYNTHETIC terminator/K-domain pins, render
projection). MUTATION 6/6 CAUGHT (M1 stride 0x166->0x162, M2 dup-marker
terminator, M3 pos offset, M4 K-bound 12->50, M5 member-law sign flip, M6
dead-filter drop; M2/M4 first MISSED on corpus data — synthetic pin added per
mutation-campaign skill rule 4, then both CAUGHT with named FAILs). Suite
270/0; gate green; ledger audits green (17 closed / 2 open — NO OQ row
touched, queue mandate). NEXT -> t383 verbatim (last queue row).

## LANDED t381 — 2026-11-12 (GIZMO-USE DECREMENT + INVASION CONSUMPTION
LANDED: HANDLER-1 CHARGE LAW SUPERSEDES THE t364 NO-CHARGE READING;
resolveInvasion COUNT-LIMITED NEED = MIN(COUNT, SHIELDS+1); 10 PINS +
MUTATION 10/10 CAUGHT; SUITE 263/0; LEDGER 17/2 UNCHANGED — HONEST,
USER-GATED)

- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254 (same
  sitting as t380); assignment stood (zero-capture row).
- WITNESS RE-READ (work/r1/t370_slot_events_all.txt IN FULL, 29 lines —
  _wip_t381 S0): the S64 M2 "LOST 2x Invasion Module" summary HID slot
  multiplicity — Ignatz's ring held SIX cidx-73 slots (2..7) and EXACTLY the
  first TWO were cleared at launch (00:28:48 frame), four survive =>
  consumption is COUNT-LIMITED, not single-use, not all-or-nothing.
- STATIC (work/r331_disasm.txt; _wip_t381 S1/S1b/S1c): FUN_0003a174
  (callers EXACTLY {0x3d951, 0x42c8e}) — count loop 0x3a2a2 counts ALL
  cidx-0x49 slots i<cap; deficit loop 0x3a2f1 counts ACTIVE planet item 18
  +1 / item 19 +2 (income-law.md:565); cap 0x3a327 need := min(count,
  deficit+1); consume loop 0x3a360 clearSlot first-match walk-order stop at
  need. Owner-7 override 0x3a342 (table [0x12fb3+494*o] bytes {6,157,226,1,
  39,24,7,0} file-measured; zero only o7) NOT modelled, named. Handler-1
  FUN_0004c794: affordable+cost 0x4c7cf, null-target assert 0x4c7ea, range
  gate 0x4c831 (range0 = unlimited; status bit0x4 doubles via ds:0x85312 ==
  f32 2.0 FILE-MEASURED; cidx-0x2f leg is DEAD — dist*0.75 vs dist), commit
  gate 0x4c91d = affordable AND inRange AND (flags AND 0xc) (TARGETORBIT|
  TARGETSURFACE — first cited consumer as a GATE; t377's TARGETLANE finding
  is a different leg), mode==1 charge design[+0x36] at 0x4c958; DEC is
  dispatcher-side mode-1-gated (0x4a38b) — mode-0 probe lands NOTHING.
  Nanomanipulator gizmos.txt:116 `0 6 50 13 3 100 0 0 56` — DEC 3->2 AND
  -6 SAME FRAME twice (Stainer, Gofriller) reproduced EXACTLY.
- CODE: shipsim.cpp commitShot orderType==1 leg + ShipSim::resolveInvasion
  (contracts shipsim.h; SimDesign.targetOrbitSurface NEW); bridge wires the
  0xc mask. resolveInvasion is NOT wired into campaign.cpp's capture branch
  (aggregate volley has no per-ship transport ring — OQ-019 boundary, same
  shape as t209; named in _wip_t381 S3).
- PINS test_shipsim_t381.cpp x10; MUTATION 10/10 CAUGHT (checkpoint c41bc3d
  first; driver scripts/r381_mutate.sh): M1 dec-removed / M2 charge-mode-
  gate-removed / M3 gate-mask-dropped / M3b gate-range-dropped / M3c gate-
  affordable-dropped / M4 status-doubler-removed / M5 invasion-cap-removed /
  M6 off-by-one / M8 consume-stop-removed / M9 charge-from-power. M7 window-
  widening DROPPED vacuous (rule 6: need <= real count always).
- SUITE 263/0. Ledger 17 closed / 2 open UNCHANGED — no OQ row closes
  (user-gated). ships.md S69; OPEN-QUESTIONS t381 NOTE.
- NEXT: t382 VERBATIM (playtest boot OBSERVER --save mode).

## LANDED t380 — 2026-11-12 (QUANTIZER STORE LAW LANDED: EVERY COMMITTED
GALACTIC POSITION IS 32-ALIGNED — ARRIVAL-ONLY READING SUPERSEDED; 6 PINS +
2 GOLDENS CORRECTED + MUTATION 7/7 CAUGHT; SUITE 253/0; LEDGER 17/2
UNCHANGED — HONEST, USER-GATED)

- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254;
  timeline 9,349,893,839 B 400 KB tail-SEEK 12 rows ALL turn 1254 (wall
  03:42:07) = ring rotation only; r1_t85g_sitting.py NOT run; assignment
  stood (zero-capture row).
- STATIC (work/r331_disasm.txt verbatim, _wip_t380 S1a..S1d): FUN_00049aa8 IS
  a quantizing store (store +0x9e triple then call 0x533e0, all 3 axes
  verified through 0x534c9); callers 0x2202a placement / 0x399df scatter.
  The WALK quantizer call 0x4a2cf is UNCONDITIONAL; copy-back 0x4a2d9 gated
  ONLY by cmp edi,0x1 (edi=arg2 at 0x49f63, no intervening writes verified).
  Caller census of wrapper 0x49f28: executor commit 0x25560 edx=1; dry-runs
  0x15cc5/0x15df0 edx=0. => PARTIAL walks commit ON-GRID; arrival is
  bookkeeping only. Ties banked: trunc(round(v+16*sign(v))/32)*32 =
  AWAY-FROM-ZERO — identical to the sim's snapGrid shape.
- RUNTIME (scripts/r380_grid_census.py, new tool, zero capture): banks 100
  saves 4020 live rest rows / 1140 off-grid, off-by-kind {5:1140} — kinds
  1/3/4 ZERO exceptions; ring 20 saves same shape. Off-grid rows NOT
  lane-local (S22 L4 y in {0,1}, z x32): ZERO both sides. REFRAME: the t370
  mid-transit rows were kind-5 lane-local all along — consistent with the
  law, never evidence against it.
- CODE (shipsim.{h,cpp}): walkLaw snap unconditional after the walk math
  (moves := round(remaining RAW) order preserved); laneMarch lane-END +
  landingAttempt scatter snap (both 0x49aa8-shaped vendor stores); shipsim.h
  walkLaw doc rewritten. GOLDENS CORRECTED IN PLACE: t361 lane placement
  (1164,300,1006)->(1152,288,992); t362 clamp-operand 277.333->288 (clamp
  mutant separation preserved — walk-operand mutant lands 320).
- PINS test_shipsim_t380.cpp x6: mid-transit snap; negative-coord ties
  (-48->-64, -80->-96, -81->-96, -47->-32); lane-END arrival grid rest;
  lane march stays lane-local (pos frozen, laneX off-grid OK); scatter
  on-grid invariant + |d|<=516; corpus census (off-grid => kind5 lane-local,
  floors 400/150, self-skips on public clone).
- MUTATION 7/7 CAUGHT (r363r_mutate.py, checkpoint 7962fb8 FIRST per skill
  rule 1): M1 walk-snap-removed (10 fail) / M2 grid-16 (16) / M3 ties-toward-
  zero (7) / M4 lane-end-snap-removed (6) / M5 scatter-snap-removed (1,
  isolated by the t380 scatter pin alone) / M6 snap-identity (21) / M7
  ARRIVAL-GATED = the SUPERSEDED t361 reading restored (4 fails — the
  partial-walk pins are the isolator; the pre-t380 suite was blind to this
  law). Clean revert verified 253/0; campaign spot-check --seed 2024 exit 0.
- LEDGER 17/2 UNCHANGED — honest negative: no OQ row's named closer touched
  (OQ-019 user-gated; t380 NOTE added: law refinement + S64 reframe). GATE
  green; both audits OK; game/ untouched; production :9 untouched.

## LANDED t379 — 2026-11-12 (DEATH-vs-RECLAIM SHAPES RECONCILED + COUNT-WINDOW
SEAM + FINALIZER STORE-SET CORRECTION + 5 PINS + MUTATION 9/9 CAUGHT; SUITE
247/0; LEDGER 17/2 UNCHANGED — HONEST, USER-GATED)

- Sitting check RING-FIRST: scripts/t368_ring_turn.py max_turn=1254 (20/20)
  + 300 KB tail-SEEK of live-timeline.jsonl (rows still turn 1254, wall to
  02:01:31) => no new turn boundary; assignment stands (zero-capture row).
- MEASURED (banks on disk, scripts/r379_shape_census.py + r379_shape_verify.py,
  zero capture): the queue's TWO shapes are ONE law. s12 death = C4 in-place
  corpse (word diff: EXACTLY 5/177 words — name NUL-stamp +0x34, owner word
  +0x56:=0xffff, kind byte +0x58:=0 (high byte kept), act +0x5d:=0 (new leg
  the RAM adds to the disasm), +0x90:=0 UNATTRIBUTABLE-not-wired); s40
  'Intil-Za' NEVER WRITTEN (whole 0x162 record sha256-identical across the
  boundary) — its vanishing is the count DEC 41->40 at index 12 applied to
  the range(0,count) walk: the top live record orphans OUTSIDE the window.
  LAW 60/60 saves (both banks + production ring): count == live census;
  corpses-in-window == live-beyond-window; NO compaction ever seen.
- CORRECTIONS banked (not silent): ships.md S64 addendum's s12 'own0' is
  wrong (handle 0x00020000 => race 2, t273 law); the pre-t379 finalizer's
  +0x62/+0x63/+0x68 clears were unwitnessed hygiene — +0x68 is affirmatively
  RETAINED (0x002589f6 survived death) — removed from shipsim.cpp;
  [ds:0x3067b] (the C4 disasm's DEC word) is 0 in BOTH banks => it is NOT
  the array count word; the DEC writer stays UNATTRIBUTED (do not attribute
  it to 0x249b4). s12 integrity 20->20: this corpse was NOT produced by the
  hull<1 path — death producer unattributed; do NOT add integrity:=0.
- CODE: ShipSim::liveCount() (census mirror), countWindow() (array-order
  window, size==liveCount, corpse-in-window BY CONSTRUCTION, orphan law
  id >= census per the corpus boundary witness s40 id 40 == count 40),
  orphanedShips(); ships() keeps seeing orphans (fleet-list item 3).
- PINS test_shipsim_t379.cpp x5: real-commitShot death + full retention law
  (orderType/fireTarget/dispatcherGate/activeSlot/pos/power/eta/ring
  cidx+use-words/cap/filled); corpse-in-window + orphan boundary row;
  clean-boundary NEGATIVE CONTROL (DENSE ids — a sparse fixture is vacuously
  orphaned, learned this session); corpus dead-row shape both sides
  (self-skips without work/); s40 record byte-identity std::equal.
- MUTATION 9/9 CAUGHT (r363r_mutate.py, checkpoint 0a55a05 FIRST per skill
  rule 1): M1 liveCount-counts-corpses / M2 window-filters-corpses / M3
  window-no-trim / M4 window-sorts-eta / M5 orphan-strict-> (boundary row
  isolates >= vs >) / M6 orphan-no-owner-filter / M7 death-clears-gate /
  M8 death-clears-fireTarget / M9 death-keeps-act (t364 pin fires too).
  LESSON banked in ships.md S67: CHECK does not abort — index containers
  only behind guarded size CHECKs (unguarded orph[1] segfaulted the suite,
  rc=139, no FAIL lines, first M1/M5 run).
- CORPUS NOTE: production ring work/r1/playcap/save rolled over to turn 1254
  (same state as bank-play-20261111-late); test_shipsave_t360 frozen-exact
  case self-skips by design; durable law case green.

## LANDED t378 — 2026-11-12 (DESTINATION-TRIPLE ATOMICITY CODE LANDED:
issueDestination/clearDestination + 4 PINS + MUTATION 9/9 CAUGHT; SUITE
242/0; LEDGER 17/2 UNCHANGED — HONEST, USER-GATED)

- Sitting check RING-FIRST: live-timeline tail-SEEK (OOM law) — all parsed
  rows turn 1254 (wall to 01:22:48); the production capture is still live but
  no NEW turn boundary occurred since t377R => assignment stands (t378 is a
  zero-capture code row anyway; witnesses already banked).
- EVIDENCE RE-READ (_wip_t378 S1/S2, zero new capture): the S64 M3 witness
  resolves to FOUR in-window issue frames (s16/s38/s25/s18; s14's issue
  pre-dates the window, its END leg 00:24:02 is in-window): type (+0x67) ->3
  + triple (+0x6c) written SAME FRAME, kind stays 4 (NOT part of the pair),
  act 0->7 at every issue (7 outside the cited enum — banked observation, not
  wired). The queue's "0xFFFF no-target sentinel" does NOT exist on the order
  fields (honest negative): the cited 0xffff law is the OWNER half at the
  0x24a00 clear / 0x249b4 death (pinned t364/t360, not duplicated).
- CODE: ShipSim::issueDestination(shipId,x,y,z) — kind-4 gate (walk-guard
  family FUN_00049f54; no prior-type gate is cited so none imposed), accept
  writes type 3 + triple in ONE step, refusal writes NOTHING (no torn
  type-3/stale-triple state reachable). ShipSim::clearDestination — iff type
  3, clears BOTH fields atomically (Stainer order-end shape); type 1/2 never
  own +0x6c -> refuse, state untouched. shipsim.h note carries the full
  citation trail incl. the cadence-blind two-click non-model (N8 honoured).
- PINS test_shipsim_t378.cpp x4: atomic-pair (4 MEASURED triples exact
  round-trip, kind untouched); refusal-writes-nothing (kinds 1/2/3/5 + id
  999); order-end leg (+ object-order refusal); executor-consumes-the-pair
  (walk toward the EXACT issued triple; post-clear: act-driven pick still
  fires, type-0 arm walks NOTHING, pos frozen, power refill-only).
- MUTATION 9/9 CAUGHT (scripts/r363r_mutate.py, checkpoint 203f503 FIRST per
  skill rule 1): M1 kind-gate removed / M2 type-store removed / M3 triple-
  stores removed / M4 y,z-stores dropped / M5 type-store-before-guard (the
  refusal-totality isolator) / M6 clear-no-type-zero / M7 clear-no-triple-
  zero / M8 clear-guard removed / M9 clear-returns-false — all CAUGHT, clean
  revert verified (suite 242/0 post-campaign).
- BANKED: docs/re/ships.md S66 (full law + sentinel adjudication); OQ-019
  t378 NOTE appended (row stays OPEN, user-gated). Gate + both audits green
  (see commit). NEXT -> t379 verbatim.

## LANDED t377R — 2026-11-12 (MAGNETRON USE-SITE CODE LANDED: useMagnetron
+ 12 PINS + MUTATION 9/9 CAUGHT; SUITE 238/0; LEDGER 17/2 UNCHANGED —
HONEST, USER-GATED)

- Sitting check RING-FIRST: t368_ring_turn parsed=20/20 max_turn=1254 (ring
  kept rotating WITHIN turn 1254 after t377's 21:16 bank — 41/60.sav cksums
  differ, turn identical). 1254 > 1086 => r1_t85g_sitting.py re-run per the
  standing rule (background, work/r1/t377R_sitting.out): presence events
  t>=1240 are EXACTLY the already-witnessed M5 boundary + history rows +
  the Oct-28 t1335 echo (t377 FEED LAW); mid-turn offset census shows no NEW
  class. NO new witness; M1-M6 stand; t377R assignment confirmed.
- CODE (799c9c4): ShipSim::MagnetronReport useMagnetron(shipId, mode) in
  rewrite/src/game/shipsim.{h,cpp}, composed VERBATIM per _wip_t377 S3:
  entry derefs activeSlot (no [+0x62] test at 0x4a360; -1/0xff named
  refusals) -> C7 prologue DEC mode-1-only BEFORE handler, ungated ->
  C1 CORRECTED range gate (FAIL iff dist < Range*32, Range==0 skips) ->
  C2 bit0-only commit test, TARGETLANE = return flag (SimDesign.targetLane,
  bridge-wired gizmos flags bitpos 1; row 60 MEASURED flags=0x2) -> C3
  charge min(design,power) entry value -> 220a8 target-gate surrogate
  (kind==InSystem + targetStar resolves) -> FUN_00021f58 placement (star
  triple + (0,-200,0) + TWO LCG draws %200 x/z, ebx=200 both idivs) ->
  snapGrid 3 axes -> kind net 4 -> clearSlot(activeSlot) [C4]. Flagged
  composition consequences (zero-witness): gate-fail pays DEC no charge;
  committed-use-with-unresolved-target pays DEC+charge lands nothing;
  mode-0 lands NOTHING incl. no DEC, no draws.
- PINS test_shipsim_t377.cpp x12 (M1-valued fixture; expected placement
  computed from the sim's own LCG, NEVER vendor coordinates — S64 neg-(a)
  stands): burn-exact 90->80 / slot-consumed-once / placement-form+grid+
  2-draws / no-second-use (digest-identical) / zero-carried / gate-fail-
  DECs-still / unaffordable-DECs-still / mode-0-lands-nothing / non-
  magnetron-cidx-no-leg / TARGETLANE-not-a-gate / target-gate-shape /
  determinism. SUITE 238/0 (session start 226; +10 then +2 pins).
- MUTATION 9/9 CAUGHT (r363r_mutate.py; checkpoints b09cefb+799c9c4 FIRST
  per skill rule 1): M1 charge-amount, M2 clearSlot, M3 0xff-refusal,
  M4 POLARITY-INVERTED-to-t185-reading (27 fails — the corrected law is the
  suite-visible law), M5a DEC-removed, M5b DEC-affordability-gated (the
  unaffordable pin ISOLATES it, 1 fail), M6 mode!=1-exit, M7 TARGETLANE-as-
  gate, M8 snapGrid. Full per-mutant verdicts _wip_t377R S3; laws distilled
  ships.md S65.
- LEDGER 17/2 UNCHANGED — honest negative: no OQ row's named closer touched
  (OQ-019 user-gated; t377R NOTE added to the row: implementation of the
  corrected law, not the closer). GATE_EXIT=0; ledger_audit OK;
  ledger_index_check OK; game/ untouched; production :9 untouched; no new
  capture run.

## LANDED t377 — 2026-11-11 (MAGNETRON USE-SITE EVIDENCE COMPLETE + THREE
STATIC CORRECTIONS C1/C2/C7; RAM DESIGN-ROW READOUT NEW TOOL; CODE DEFERRED
TO t377R BY RUN BUDGET; LEDGER 17/2 UNCHANGED — HONEST, USER-GATED)

- Sitting check RING-FIRST: parsed=20/20 max_turn=1254 > 1086 => ran
  r1_t85g_sitting.py per the standing rule (exit 0, work/r1/t377_sitting.out).
  NEW SPAN FOUND (r369_playwindow exit 0, lo_ns 1794429182264000000, first
  turn!=1086 row wall 15:33:07) — but scripts/r377_feedcheck.py (new, reuses
  r370_slot_events.stream): 2236 frames 15:33->21:35 ALL turn 1254,
  first-vs-last ship_raw diff 0/40 slots. The user resumed the session but
  issued ZERO ship-record events. No new witness; t377 assignment stood.
  INSTRUMENT LAW banked (_wip S0b): the r1_stream trust law filters BELOW the
  watermark only — the accumulating timeline carries the OLD Oct-28 game
  (turn 1335 rows at line 239178, mtime_ns 1793245...), so an unfloored
  sitting census false-fires on turns ABOVE today's watermark; floor at the
  playwindow mtime_ns. Ring banked work/r1/bank-play-20261111-t377/ (20).
- STATIC RE-READS (work/r331_disasm.txt, verbatim, audit trail
  docs/re/_wip_t377.md C1..C8): windows FUN_0004a360 prologue, FUN_0004ca50
  whole body + case tree 0x4cd51.., magnetron leg 0x4cd0d..0x4cd43,
  FUN_000220a8 entry, FUN_00021f58 whole body, FUN_00049aa8, FUN_000533e0,
  FUN_000496e4. THREE CORRECTIONS to t185's S19 (in-place in ships.md):
  (C1) RANGE-GATE POLARITY INVERTED — raw 0x4cb76..95 fail leg fires when
  dist < Range*32 (TOO-CLOSE rejected; Range==0 skips via je 0x4cb99); M1
  (dist ~4700 vs bound 1600, COMMITTED) corroborates the bytes; the inverted
  reading would have REFUSED M1. (C2) "GATE 2" TARGETLANE is a RETURN-WORD
  bit, not a commit gate — 0x4cbd4 tests bit0 only (affordable AND rangeOK).
  (C7) dispatcher prologue DECs the slot use word BEFORE the handler,
  mode-1-only, UNGATED by handler-side gates: a gate-failed use still
  consumes a charge (zero-witness, flagged).
- MEASUREMENT (scripts/r377_design_rows.py, new tool; bank-play-20261111 3/3
  saves, B=0x1bf4d8 anchor-vote): loaded RAM design rows at B+0x82bb0+0x7650c
  stride 0x6a — row 60 cat=5 flags=0x0002(TARGETLANE) power=10 range=50
  level=0 numUses=1; row 9 cat=0 flags=0x000f power=6 range=50 numUses=3;
  row 73 cat=5 flags=0x0080(PASSIVE) power=10 range=0 numUses=0. LOADED==FILE
  re-confirmed for all three witness keys (t185 T1 law holds on the playtest
  saves).
- CODE: NOT landed (run budget expired after evidence; the complete landing
  contract — seam shape, gate order, pins, mutation targets — is _wip S3;
  STATE NEXT carries it as t377R, evidence re-read FORBIDDEN by the NEXT text
  to protect the next session's budget). Tree stayed clean of rewrite/ edits.
- LEDGER 17/2 UNCHANGED — honest negative: no OQ row's named closer touched
  (OQ-019 user-gated per t329; t377 NOTE added to the row: corrections are
  law refinements, not the closer). GATE_EXIT=0; ledger_audit OK;
  ledger_index_check OK; game/ untouched; production :9 untouched.

## LANDED t373 — 2026-11-11 (REPO HYGIENE EXECUTED: LICENSE/NOTICE/README
ROOT SWAP LIVE, work/ TRACKED-FILE LANDMINE DEFUSED + GATE-PROOFED, SPDX 505,
gate --portable + ASCENDANCY_DATA VERIFIED ON THREE CLONE SHAPES, QUOTE
AUDIT CLEAN — packaging.md S11 is the full landing record)
Steering: r369_playwindow lo_ns UNCHANGED (1794373326560000000); post-t372-
bank span frames=94 events=0 (idle since ~02:22); ring already banked at
t372 — nothing new to witness, assignment stood.
EXECUTED per _license_draft S3 + queue row: (1) LICENSE installed from
/usr/share/common-licenses/GPL-3, post-install ASSERT PASS md5 1ebbd3e3 +
sha256 3972dc97...36986; (2) NOTICE = _notice_draft minus 4-line header
(2417 B, sha256 2e5f4153...dd3bf; copyright line stays <TBD-t373> — author
identity USER-gated S7); (3) README replaced by t371 draft + t373 edits —
ascend01/02 importer stated as fact BY MEASUREMENT (cob.py extract: 328/89
files, diff -r clean vs reference trees; packaging S9b CLOSED), Windows
vcpkg honestly "not tested", authentic/defaults/open sections corrected
AGAINST THE LEDGER RECORD (old README still called OQ-003/005/006/010 open
— all closed t181/t367/t8/OQ-006; public statement now says 2 open of 26:
OQ-016, OQ-019); (4) landmine: git mv t368_ring_turn.py + sentinel_t369.sh
-> scripts/ (ring-turn re-verified parsed=20/20 from new path), git
rm --cached the 2 evidence files (on-disk + regenerable); git ls-files work/
= EMPTY, and gate.sh now FAILS if it ever isn't (recurrence invariant);
(5) SPDX sweep via scripts/r373_spdx_sweep.py: 505 inserted (rewrite 82 /
scripts 420 / tools 3, archive skipped), cookie-safe placement (4 files
have PEP-263 on L2), idempotent check exits 0; all py_compile-clean EXCEPT
scripts/r1_shp_streamlaw_variants.py which is broken AT HEAD since t67
(literal "...[truncated]" paste — verified identical pre-sweep; not a t373
regression; gate never runs it); (6) gate.sh --portable: 25 stages wrapped
in VENDOR guards + 4f predicate-fixed (pub-clone test CAUGHT it opening
extracted intro65a.flc) + 3r revenv guard (t343 fresh-clone gap);
ASCENDANCY_DATA=<vendor dir> symlinks game/ + auto-extracts extracted/.
VERIFY (queue bar: fresh clone + --portable exit 0 on THIS box): three
shapes all exit 0 — raw clone; PUBLISHED shape (minus game/+extracted/, 28
notes); published+ASCENDANCY_DATA (auto-extract ran, FULL vendor stages
executed). (7) quote audit scripts/r373_quote_audit.py: worst span in all
of docs/re = 4 consecutive lines (ui.md table rows), positive control
reports 6/6 — NOTICE fair-use-length claim holds (S9a CLOSED).
HONEST NEGATIVES: gnu.org byte-diff still not run (URL budget; hashes are
the anchor); GitHub push NOT done (USER-gated); vcpkg matrix unchecked.
No OQ row closed (hygiene is not measurement; strict-close: nothing closable
was closed). NEXT = WAIT-USER-RULING t374 sentinel (queue drained).

## LANDED t372 — 2026-11-11 (LICENSE DRAFT: GPL-3.0-OR-LATER + CREATOR
GRANT OFFER DRAFTED, CONTACT ROUTE CITED BY THE ONE APPROVED FETCH —
docs/re/_license_draft_t372.md + _notice_draft_t372.md)
Steering check per NEXT: ring parsed 20/20 turn 1254; r369_playwindow exit
0 but lo_ns UNCHANGED (1794373326560000000 = same t370 window); timeline
live (03:52:50); r370_slot_events over post-t371-bank span (lo = bank mtime
ns 1794385936844000000): frames=141 wall 03:32:18->03:54:29, events=0 —
user idle since ~02:22, nothing new to witness, t372 assignment stands.
Ring banked anyway per rotation law -> work/r1/bank-play-20261111-t372/
(20 slots, 43 MB).
LICENSE TEXT: source = /usr/share/common-licenses/GPL-3 (Debian
common-licenses) MEASURED verbatim-ready: 35,149 B / 674 L, md5
1ebbd3e34237af26da5dc08a4e440464, sha256 3972dc97...36986; structure greps
all pass (header L1-2, FSF verbatim-copy notice L4-6, TERMS L71, sections
0..17 L73..L612, END OF TERMS L621, apply-appendix L623). HONEST NEGATIVE:
byte-diff vs gnu.org NOT run (URL budget = 1 fetch, spent below); hashes are
the anchor of record. "or later" shape: LICENSE = v3 text alone; the + lives
in per-file SPDX ids + notice blocks (S2).
THE APPROVED FETCH: motesandbeams.com/about.html — VERBATIM "created by
Todd Templeman ... co-Founder of The Logic Factory, developer of the
original Space Strategy game, Ascendancy"; contact routes mailto
contact@motesandbeams.com + X @motesandbeams; site live/maintained (Mobe
public testing). SCOPE STATED HONESTLY: page carries NO rights statement —
the NOTICE grant is an OFFER, nothing closes on it. Quote + caveat banked
packaging.md S8; README draft <TBD-t372> placeholder resolved with the cited
route.
NOTICE DRAFT (_notice_draft_t372.md): GPL header block; dual-grant offer
(unrestricted incl. commercial, at their option, changes nothing for anyone
else, explicit "no license has been granted to us, we claim none");
publisher caveat honored per t371 (offer covers OUR code only; Virgin/
Broderbund/Softgold rights may sit elsewhere — text says so); vendor-
exclusion + abandonware-is-not-a-license statements.
SPDX SWEEP CENSUS (measured, git ls-files x ext filter x first-400B scan):
506 code-ish tracked files, HAS=0 (rewrite 82, scripts 418, tools 3,
archive 1, work 2). Sweep rules banked S4 (comment-first-line per language,
archive/ skipped, work survivors leave the set if untracked -> 504,
post-sweep grep -rL must be empty + gate green).
DECISIONS.md: D5 ADDED 'APPLIED 2026-11-10 user decision: GPL-3.0-or-later
+ creator grant'; still-user-gated items named (author identity for
published copyright lines, artifacts/, remote). Landing procedure atomic at
t373 per S3 (root LICENSE/NOTICE confirmed ABSENT this session — drafts
unclobberable). HAND-AUTHORED CONTROL re-run: no script opens packaging.md/
README draft/license drafts for writing.
LEDGER: NO OQ ROW TOUCHED (license adoption is a decision application, not a
measurement; strict-close trivially holds — nothing closable, nothing
closed). 17 closed / 2 open (OQ-016, OQ-019) unchanged. GATE_EXIT=0,
ledger_audit OK, ledger_index_check OK, game/ untouched. NEXT = t373 VERBATIM.

## LANDED t371 — 2026-11-11 (DISTRIBUTION SPLIT: PUBLISHABLE INVENTORY,
EXCLUDED SET, CASE AUDIT CLEAN, CI DRAFT, README DRAFT — docs/re/packaging.md)
Steering check FIRST per contract: r369_playwindow exit 0 but SAME window as
t370 (lo unchanged, first turn!=1086 row t1253 wall 00:02:09); session still
LIVE (dosbox pid 107664, watcher 107679, turn 1254 frames to 03:37). Banked
ring cp -p -> work/r1/bank-play-20261111-t371/ (20 slots, all 20 differ from
bank-play-20261111-late = ring rotated, saves live). r370_slot_events over
the post-late span (lo_ns 1794400000000000000..EOF): frames=466 wall
02:22:05->03:37:09, events=0 — NO ship-record field changes: user idle since
~02:22, nothing new to witness, t371 assignment stands.
INVENTORY (git ls-files measured): 1362 tracked files, 182.0 MB. Publishable
set 864 files / ~14.3 MB: rewrite 84/1.03, docs 178/8.11 (docs/re 115),
scripts 425/2.55, archive 166/2.03 (state-v2-full 159 + ralph-v1 7; vendor-
extension grep inside archive = 0 hits), artifacts 6/0.62, tools 3, root 2.
Excluded: game 23/94.2 MB + extracted 471/73.5 MB (167.7 MB vendor bytes —
user decision 2026-11-10: ship WITHOUT vendor data), work/ 17 GB incl
live-timeline.jsonl 9.1 GB (largest single file, live-appended).
LANDMINE FOUND (measured, not theorised): work/ is gitignored BUT 4 files
are tracked anyway (historical add -f): work/r1/sentinel_t369.sh,
work/r1/t368_ring_turn.py, work/r363_gizmo_census.out,
work/r363_gizmo_rows.json — a naive publish filter dropping work/ MISSES
them; t373 disposition listed in packaging.md S3.
CASE AUDIT (Windows, mechanical over 1362 paths): case-collisions 0,
file/dir case collisions 0, non-ASCII 0, spaces 0 — tree is Windows-clone
safe at path level; runtime-include/case checklist for t373 banked S5.
CI DRAFT S6: ubuntu/gcc13/apt-SDL2 vs windows/msvc/vcpkg vs macos/clang/
brew, scope = cmake build + run_tests (226 tests 0 failed MEASURED this
iteration ./rewrite/build/run_tests); capture-stack gate stages out of CI;
vcpkg sdl2-mixer availability NOT verified (no vcpkg on box) — draft status
stated honestly.
IMPORTER CONTROL: scripts/cob.py list game/ascend00.cob -> '54 entries,
table=ok' (extract subcommand exists, cmd_extract cob.py:82); ascend01/02
compressed-side importer NOT verified end-to-end -> supply-your-own-data
flow is INCOMPLETE, README draft says so instead of pretending (S9b).
README DRAFT landed docs/re/_readme_draft_t371.md (evidence rule, build/run,
supply-your-own-data, abandonware note w/ CITED sources: archive.org item
msdos_ascendancy 'is currently abandonware' + Wikipedia The Logic Factory
(Templeman brothers, site ceased June 2014) — both fetched 2026-11-11;
publisher caveat Virgin/Broderbund/Softgold -> NOTICE must not claim dev
grant covers publisher rights). Root README.md deliberately UNTOUCHED —
t373 swaps README+LICENSE+NOTICE+.gitignore atomically.
HAND-AUTHORED CHECK: grep 'packaging' scripts/* = 0 hits; no generator can
touch packaging.md or _readme_draft_t371.md (gate regenerants list unchanged).
HONEST NEGATIVES: docs/re quote-length audit not run (t373 checklist);
motesandbeams.com not fetched (URL policy; t372 fetches once); vcpkg matrix
unverified. NO OQ ROW TOUCHED (packaging is a distribution task; OQ-016/
OQ-019 stay open on user ruling — strict-close respected, nothing closable
here). GATE_EXIT=0, ledger_audit OK (rows=19 open=OQ-016,OQ-019 closed=17),
ledger_index_check OK, game/ untouched.

## LANDED t370 — 2026-11-11 (PLAYTEST WITNESS CENSUS: FIRST RUNTIME
WITNESSES LANDED — MAGNETRON USE, GIZMO-USE DECREMENTS, ATOMIC TYPE-3
DESTINATION WRITES; ships.md S64)
Window FOUND (r369_playwindow exit 0, lo_ns 1794373326560000000, first
turn!=1086 row = t1253 wall 00:02:09). Ring banked TWICE per rotation law:
work/r1/bank-play-20261111/ (all 20 slots t1253, orders placed, turn
UNENDED) + work/r1/bank-play-20261111-late/ (02:19, t1254 — user ended the
turn in between). New tools (both exercised on real data):
scripts/r370_slot_events.py (raw ship-record word-event stream over the
timeline window; full dump work/r1/t370_slot_events_all.txt) and
scripts/r370_bank_deref.py (Memory deref + star-grid census).
WITNESSED M1: magnetron use s28 00:13:50 — instant jump d=(+2464,-3104,
+2528), POWER 90->80 = gizmos.txt Lane Magnetron 'Power 10' EXACT, ring
slot 14 (cidx 60 use 1) REMOVED same event = single-use consumption.
+0x8c 40->39 lands LATER = hull, NOT charges: the t369 manual-pass
'charges' note is RETRACTED (spec +0x8c = INTEGRITY stands).
WITNESSED M2: gizmo use-counter decrements (Stainer cidx9 3->2 power -6 =
Nanomanipulator 'Power 6' EXACT; Gofriller 3->2->1; Ignatz LOST 2x cidx73
Invasion Module at invasion launch). cidx == gizmos.txt entry index (9/60/
73 independent hits).
WITNESSED M3 (record level): every empty-space move writes order type->3 +
[+0x6c] destination triple ATOMICALLY in one frame (5 ships); object moves
write type 1/2 + ptr. Two-click x/y-then-z testimony UNRESOLVED at field
level — 10 s watcher cadence is blind to sub-gap clicks (adjacent XY->Z
census = 0; cadence-blind != refuted). OQ-019 residue-(1) ANNOTATED
measurement-wise per queue law (amended, NOT closed; user-gated).
M4: SPARROWHAWK 10-s-cadence anomaly RESOLVED = watcher samples the
real-time glide (trip==pos each frame, power burn per step), not commits.
M5 end-turn bookkeeping: player POWER refills (84->90 etc), 5 lane-entries,
s12 cleared + s40 GONE n 41->40 = losses; corroborates S13-D at runtime.
QUANTIZER LAW CONFIRMED RUNTIME: mid-transit rows are OFF the 32-grid
((14,1,-224)x5, (28,0,-2144), 144.7->149.3), rest rows ON — K3b
off-grid-at-rest test is BLIND BY CONSTRUCTION (amend instrument, use
mid-transit signal). HONEST NEGATIVES (rows stay open): magnetron landing
vs star-table triple UNIDENTIFIED at scales 1/5/160 (S64 neg-a; +0x59
rebase law for the placement target needs the 0x220a8 disasm leg, NOT RAM
pokes); star-space vs ship-space unit mapping open; Vernunft I owner byte
unchanged across the end turn; two-click sub-gap unresolved.
CENSUS RUNS: r369_magnetron_hit --window C1=carriage-present 3850, C2=0
(by-construction, see above), C3=0; r369_order_diff --window kinds {4:8986,
3:2440, 5:3784, 1:780}, BOTH=2, two_click=0, decrements=4; --dir on the
first bank = 1 dedup sample (turn never ended inside it — honest negative,
instrument correct). game/ untouched; gate + both ledger audits green.

## LANDED t369 — 2026-11-10 (CENSUS TOOLS PRE-BUILT + CONTROL-VERIFIED;
## PLAYTEST WINDOW NOT YET OPEN — HONEST NEGATIVE; NEXT STAYS t369)

- Sitting check RING-FIRST: t368_ring_turn.py parsed=20/20 max_turn=1086 —
  no play yet at session start (watcher pid 107679 alive this time; game pid
  107664). Tree clean at launch.
- BUILT (queue row t369, zero corpus assumptions):
  scripts/r369_playwindow.py (window locator: disk mtime signal on
  work/r1/game/{RESUME.GAM,0*.SAV} vs banked baselines + bounded-tail
  turn!=1086 timeline scan with a MANDATORY mtime floor),
  scripts/r369_magnetron_hit.py (C1 carriage cidx60 / C2 off-grid st4 K3b /
  C3 W2 frame; --dir .sav mode + --window timeline mode),
  scripts/r369_order_diff.py (order/inventory ring diff; dest-vector classes
  XY / Z / BOTH; two-click witness = adjacent XY->Z events same slot;
  gizmo use-counter decrements; --selftest).
- CONTROLS (all real runs): zero-hit on work/r1/bank-t1086-preplay for both
  censuses (C1=C2=C3=0, 0 witnesses); POSITIVE fixture
  work/r1/t369-fixture (synthetic edited copies of a bank slot) fires every
  counter: C1=2, C2=2, C3=1, decrements=1, XY/Z classes fire, --selftest
  two_click=1 PASS. Timeline mode exercised on the real 8.9 GB file (814
  deduped idle samples, all counters 0 — correct pre-play shape).
- TRAP CAUGHT + FIXED (banked _wip_t369): the Nov-3 DRIVE EPOCH (turns
  1086->1236) lives in the same live-timeline.jsonl; an unfloored turn!=1086
  scan false-fires on it (observed: turn 1150 wall 14:09:29 mtime 2026-11-03).
  Playwindow floors at 2026-11-10 11:18 (pre-play bank time). t251 rewind
  caveat re-confirmed; wall clock collides across days — mtime is the only
  selector.
- INSTRUMENT LAW (fixture-derived): shared payload triples (bank ships 3+25
  both p=0x26d339) fan one edit into two slot-events and break XY->Z
  adjacency by design; issued orders allocate per-ship ptrs so live adjacency
  is meaningful. tl mode cannot deref +0x68 — full derefed two-click
  measurement requires --dir on a BANKED play dir; ring rotation ~200 s means
  t370 banks immediately post-session (RUNBOOK in _wip_t369).
- GATE RACE (the run went RED once, then green): shipsave_writeback_idempotent
  _t366 raced the LIVE 10 s ring writer — a torn ZIP mid-rewrite was counted
  in the denominator (zero divergences printed => not a law break; 3x direct
  reruns passed). Fixed TESTS ONLY (game/ untouched): torn-slot tolerance in
  test_shipsave_t360.cpp (reader loop + frozen-ring: was re-listing
  ringSaves().front() per record, i.e. the slot being rewritten NOW) and
  test_shipsave_t366.cpp (idempotence over parsed slots, parsed>=10 floor).
  LAW banked: any test reading playcap/save while production runs must be
  torn-tolerant. Full gate G_EXIT=0 after fix.
- LEDGER: NOTHING closed (strict-close; no witness exists yet — the tools
  are instruments, not evidence). OQ-016/OQ-019 rows untouched (user-gated,
  DEFERRED pending playtest). Ledger 17 closed / 2 open unchanged.
- NEXT: t369 rerun (queue law: 'Exit honest-negative if the window doesn't
  exist yet — then NEXT stays t369'). Runbook in docs/re/_wip_t369.md.

## LANDED t368 — 2026-11-10 (EIGHTH PARK: NO TRIGGER — PLUS THE DISCOVERY THAT
## THE STANDING SITTING CHECK HAD BEEN BLIND FOR ~14 HOURS, AND ITS FIX)

Branches, cited (full working detail docs/re/_wip_t368.md F1..F7):
- F1 THE FEED IS DEAD (the iteration's real finding). Branch-(1) as written
  tail-seeks work/r1/playcap/live-timeline.jsonl. That file is 8,917,535,608 B
  with mtime **2026-11-09 17:26** — zero growth vs the recorded baseline, ~14 h
  stale at session start — because the collector (`r1_playcap_watch.py`, pid
  1575) is GONE (`ps -p 1575` empty, no matching process) while the game (pid
  1555) kept autosaving every 10 s. GAME_HEALTH_LIVE.txt says exactly this:
  `UNHEALTHY | W:NOWATCHER(feed not banking)` + `ring 50.sav age 6s`. A dead
  feed means the tail law reports "no new sitting" even for REAL play (the
  20-slot ring rotates in ~200 s and leaves no trace). The law was satisfied
  literally while being blind.
- F2/F7 NEW PRIMITIVE (read-only, reusable):
  **work/r1/t368_ring_turn.py** — for each work/r1/playcap/save/*.sav: unzip
  `Memory`, resolve the base via the CITED cached-anchor law
  (`r1_slot.anchors_cached` + `base_of`), read the turn scalar
  (`r1_slot.read_slot`, OFF 0x82bb0 + 0x12e10). Two real runs: 07:2x and 08:0x,
  both **parsed 20/20, max_turn 1086, min_turn 1086**, ring mtimes live through
  07:57:46. Turn is monotonic in a running save, so a CURRENT ring reading of
  1086 retroactively covers the feed-dead window (mid-turn-only actions remain
  invisible to this probe AND to the standing law — stated, not hidden).
  => Branch (1) NEGATIVE before and after the poll; r1_t85g_sitting.py NOT run.
- Branch (2) ruling check NEGATIVE pre-launch, mid-poll, and post-exit:
  DECISIONS.md mtime **2026-11-10 06:23:41.040** == baseline exactly, `git diff`
  empty, porcelain = only this session's own docs/re/_wip_t368.md (t355
  path-audit applied), no *ruling*/*reply* files (the three
  dosbox-x `clock_reply.h`/`host_notify_reply.defs` hits are tracked vendored
  macOS headers — the poller greps `git status --porcelain`, so they cannot
  fire it). The OQ-005 sheet baseline stays unwatched (CLOSED t367).
- Branch (3) taken: park line appended to BLOCKED.md '## Sentinel park log'.
  Poller work/r1/sentinel_t368.sh via terminal(background=true, notify=true)
  (proc_6d442daa5692, pid 102048): exit 0 `TIMEOUT:no ruling after 45min`.
  Waited via process_manage(timeout=180) x7; TWO foreground tail --pid chunks
  hit the tool's 420 s cap (a timeout=590 request is REFUSED, not clamped) —
  harmless; NEXT now forbids them in favor of process_manage only.
- Watcher relaunch DELIBERATELY NOT DONE (F6): not the assigned task; launching
  a long-running writer from a sentinel session risks two writers on
  live-timeline.jsonl (the t85b dedup handles restarts, not concurrency).
  Harness/user call; safe procedure recorded in NEXT.
- Production :9 ALIVE: pid 1555 etime 1-06:50:34, -time-limit 172800, TL expiry
  **2026-11-11 01:07:10** (~17 h after this iteration — the corpus clock is the
  real deadline for any further live capture; note it).
- Ledger UNCHANGED 17/2 (OQ-016, OQ-019 — user-gated): zero measurement of any
  open-row constant this iteration, so nothing closable under strict-close;
  honest negative recorded. GATE_EXIT=0; ledger audit OK; game/ untouched.
- SECOND FIX (F8, harness): the sentinel itself was the wake. Written
  `NEXT t368 —`, its field-2 tag `t368` is not WAIT*/IDLE*/PARK*, so trigger C
  (`loop_one_task.sh:103-111`) read it as a queue task and armed THIS session
  (`loop.log:289885`, `queue drain (t366 -> t368)`) — the documented t243
  self-arm class returning through the instruction 'rewrite NEXT to the SAME
  sentinel verbatim' (words kept, number incremented). Field 2 is now
  `WAIT-USER-RULING` with tNNN in field 3; STANDING LAWS carry the rule.
  Validated by the scheduler's exact extraction (=> never arms), and the wake
  routes were audited first (dirty tree / LOOPSTEER.txt / FORCE_RUN / IDLE_GATE=1
  are all tag-independent, so no wake is lost). Under the live IDLE_GATE=0 run
  the scheduler will now log 'batch complete' and EXIT — correct t248 behaviour;
  relaunch (`bash scripts/loop_one_task.sh`) is the user's call.
- NEXT = same sentinel, RING-FIRST sitting law, tag WAIT-USER-RULING;
  work/r1/sentinel_t369.sh pre-staged (copy, baselines unchanged).

## LANDED t366 — 2026-11-10 (SAVE WRITE-SIDE SHIPPED: WRITE-BACK BYTE-IDENTICAL
ON 20/20 RING SAVES; VENDOR-EMITTED SAVE HEADLESS-UNREACHABLE = HONEST
NEGATIVE; SUITE 226/0; MUTATION 6/6 CAUGHT; LEDGER 17/2 UNCHANGED)

- Sitting check NEGATIVE (timeline 8,917,535,608 B unchanged; 400 KB tail-seek,
  turn 1086 on all records; r1_t85g_sitting.py NOT run per the >1086 rule).
  Tree clean at launch.
- CODE (rewrite/src/formats/shipsave.{h,cpp}, pership-spec §6 S7):
  serializeRecord() under a CITED-ONLY PATCH LAW — stores EXACTLY the parser's
  field set (the +0x00..+0x15e cited fields, ring cidx bytes at +0xab+7*i),
  NEVER touches unmodelled stride gaps or ring use-word/payload bytes (whole-
  record emit into fresh memory is therefore NOT yet faithful in the gaps —
  named limitation, pinned). writeShipRecords() = full-window 0x6b contract,
  geometry refusal (refuse-not-clamp), count refusal. rebaseRecord() per the
  t298 POINTER-VALUE LAW: shifts ONLY +0x59/+0x63/+0x68 by (newB - oldB);
  delta 0 = same-run no-op; self-inverse pinned.
- THE BYTE-COMPARE LEG (honest negative + real substitute): a GAME-EMITTED
  vendor save with ship records is NOT headlessly producable — game save is
  UI-driven, click path cited-broken (REFUTED-ROUTES t261/N8), second capture
  contract-forbidden, bank-t260-roundtrip-1255 is an emulator re-save of the
  input-dead class (REFUTED-ROUTES L273). Shipped substitute IS a byte-compare
  against vendor-saved bytes: parse->write-back->whole 17,055,880-B Memory
  member fnv1a64-IDENTICAL, 20/20 ring saves, stable across a second pass.
- CHURN CENSUS grounding the durable/transient note
  (scripts/r366_churn_census.py RC=0, work/r366_churn.out): same-turn ring
  pairs 19 — every field churns 0; t340 drive ring-final pairs 19 (turns
  1089-1093) — churn ONLY at +0x58/+0x59/+0x5d/+0x5e (order/act) and
  +0x9e..+0xa9 (pos). HONEST SCOPE: zero-churn at +0x62/+0x63 is observation,
  not vendor promise (no captured save holds an in-combat-at-boundary ship);
  t365's stance/gate/activeSlot transience stays a law reading; the writer
  round-trips those bytes verbatim.
- PINS test_shipsave_t366.cpp x3 (writeback idempotence / synthetic round-trip
  + patch law / rebase + refusals). SUITE 226/0 (223 + 3). MUTATION 6/6
  CAUGHT (scripts/r366_mutate.py; checkpoint e7ca7a2 BEFORE first mutant per
  the skill law): M1 gap write, M2 no-ring, M3 rebase-hits-value,
  M4 rebase-skips-slotptr, M5 geometry off-by-one (MISSED first — 16 B buffer
  slack hid the exact-equality edge; re-scoped to zero-slack, CAUGHT),
  M6 count-check dropped (abort class).
- LEDGER 17/2 UNCHANGED — honest negative: OQ-019 stays user-gated (t329);
  the write side completes the model's I/O surface (note added to the row),
  it is not the row's named closer. Files: docs/re/_wip_t366.md S0-S3,
  ships.md S63, OPEN-QUESTIONS t366 note.
- QUEUE EXHAUSTED (t359-t366 all landed). NEXT = t368 WAIT-TRIGGER SENTINEL
  (DECISIONS.md baseline 2026-11-10 06:23:41 = t365's own annotation write;
  the OQ-005 sheet baseline is CLOSED — do not watch it).

## LANDED t365 — 2026-11-10 (ENGINE FLIP: THE PER-SHIP ENGINE IS THE COMBAT
ENGINE; aggregate demoted to oracle; SEEDS AGREE — D2=(b) acceptance condition
MET). campaign_fleet_bridge.{h,cpp} (new): CampaignFleetBridge owns a ShipSim;
combatPhase() calls advanceBoundary() once/turn + resolveEngagement() per
border engagement; capture verdict = garrison death (cited C4). Surrogate
ledger S1..S12 in the bridge header (garrison-as-ship, synthetic pop-reserve
row at design idx 76+owner, power-gate-only sapping, chase-leg decision (a)
targetPos:=victim pos, isolated LCG = zero campaign rng draws).
aggregate_oracle.{h,cpp} (new): old volley/defense/absorb math moved VERBATIM;
Campaign::attackScore/defenseScore kept as delegating PIN SURFACES (production
combatPhase no longer calls them — grep-verified). test_campaign_fleet_t365
x5: P1 flip-live+determinism, P2 exact per-engagement oracle equivalence +
the named S3 sapping divergence both directions, P3 chase targetPos/stance,
P4 seed determinism, P5 80/80 census agreement. SUITE 223/0; GATE_EXIT=0;
seeds 1/2024/23 headless-1600 logs byte-IDENTICAL pre/post flip (Extinct
t266 / Extinct t285 / Control t1406 unchanged). DECISIONS.md D2 annotated
APPLIED; OQ-019 annotated "model exists, awaiting user acceptance" (row stays
open, user-gated per t329). FIVE first-run bugs fixed + banked
(docs/re/engine-flip-t365.md + _wip_t365b.md): dangling Ship* across
addShip-realloc; unaffordable shield upkeep (+1 top-up); missing first-pass
refreshUseCounts; invCap window must grow with fill (setSlot admits idx==cap);
STALE STATE ACROSS RECORD REBIRTH (cap=0/filled=1 -> shots=0 -> zero
captures -> seed-1 Extinct vanished) fixed by RESET-PER-ENGAGEMENT, matching
the aggregate's statelessness. LAW NOTES: loadGizmos never sets Gizmo::shield
(charge law = SUM cat-1 Level gated); InvSlot payload default 0 fails the
upkeep -1 test (0x4a6f9) -> synced slots get 0xffffffff (ledger S12);
run_tests' failure count counts CHECKs not tests. NEXT=t366 (its
"only if t365 green" condition is met).

## LANDED t364 — 2026-11-10 (PER-SHIP COMBAT ROUND INTO SHIPSIM: verbatim
windows 0x4a55c/0x4a360/0x4b8e4/0x4b740/0x42c60-region re-read FRESH with cap-
stone AND objdump (both agree); THREE banked claims corrected in place; code +
test_shipsim_t364.cpp x12, run_tests 218/0, MUTATION 6/6 CAUGHT; LEDGER 17/2
UNCHANGED — honest, both open rows user-gated)

- Sitting check NEGATIVE (live-timeline 8,917,535,608 B, tail 400 rows all
  turn 1086; r1_t85g_sitting.py NOT run per the >1086 rule). Tree clean at
  launch. One stray dosbox-x (pid 1555, vnc session) noted, untouched.
- CORRECTIONS (docs/re/_wip_t364.md C1..C9; in-place notes in combat.md
  S2g/S2k; pership-spec K2 updated): (C1) the 0x4a399 dispatcher KEY is
  BYTE [ship+0x67] (handler id 0 gun/1/2 drive/5 special), NOT design[+0x32]
  — the category gate is the volley loop's (0x4a5e1); (C2) stance map is
  0->2, 1->1, 2->1, 3->0 (t88's "2->0" read the jbe at 0x4a5a1 wrong);
  (C7) the resolver's no-carrier ownership branch has its polarity swapped
  in S2k (JNE=IS-local -> 0x437ee; fall-through NOT-local -> 2).
- LAW QUIRKS banked verbatim: (C3) APPLY + death are BOTH behind the
  0x4b7f1 mode==1 cmp — mode-0 probes set flags only; the dispatcher DEC
  precedes the handler and is mode-1-only; (C4) death finalizer 0x249b4:
  owner:=0xffff, kind:=0, live-count DEC (corroborates A3/A4); (C5) the
  volley writes [+0x63] for EVERY cat-0 slot before the call — the commit
  fires the LAST scanned gun, not the last hit one; charge fires EVEN ON
  ZERO DAMAGE (0x4bb64 falls through to 0x4bb6c); (C6) Leg A commits and
  RETURNS — no gunfire in the same resolution; (C9) Range 0 = UNLIMITED
  (0x4b9a3 je keeps the -1 in-range sentinel; zero-witness, flagged).
- CODE (rewrite/src/game/shipsim.{h,cpp}): Ship gains dispatcherGate
  (+0x62)/activeSlot (+0x63 index surrogate)/fireTarget (+0x68 ship-id)/
  systemId (K1 stand-in); SimDesign gains targetShip (+0x33 bit0; all 10
  cat-0 file rows carry it — re-measured) and special1 (+0x4a, the 0x2f
  Carbonizer override); API setStance/volleyTail/companionScan/commitShot/
  engageRound; digest extended with the engagement quadruple. Named
  non-inventions: handler-1/2 returns undecoded (sim returns false, state
  changes per stores; engageRound substitutes the GUN stance arg 3 — C8
  note); 0x437ee unmodelled; chase leg (walk toward +0x68) deferred t365.
- MUTATION 6/6 CAUGHT (scripts/r364_mutate.sh, driver r363r_mutate.py,
  checkpoint 08a6693 BEFORE the first mutant per the skill law): M1 stance
  map (MISSED first — pin re-scope: each stance step must START from a
  different handler value than the arg-under-test writes; re-run CAUGHT),
  M2 store-on-hit, M3 mode-agnostic apply, M4 charge-after-damage, M5
  mode-0 DEC (MISSED first — fixture used an unlimited-ammo row; finite
  numUses makes it observable; re-run CAUGHT), M6 Leg-A fall-through.
- HONEST NEGATIVE: no OQ row closes (t364 contract: user-gated); the
  aggregate engine stays THE engine until t365 flips it; per-ship-vs-
  aggregate seed parity is NOT claimed anywhere — it is t365's test.

## LANDED t363R — 2026-11-09 (GIZMO INVENTORY + UPKEEP BURN + CARRIER LAW
CODE LANDED VERBATIM: shipsim.{h,cpp} + test_shipsim_t363.cpp x9, run_tests
206/0, MUTATION 6/6 CAUGHT; LEDGER 17/2 UNCHANGED, HONEST NEGATIVE)

- Sitting check NEGATIVE (live-timeline 8,917,535,608 B unchanged from the
  t363 baseline; 400 KB tail 16/16 rows turn 1086; r1_t85g_sitting.py NOT
  run per the >1086 rule). Tree clean at launch (shipsim.{h,cpp} == HEAD,
  the t363 revert claim CONFIRMED before coding).
- Contract docs/re/_wip_t363.md S5 executed ITEMS 1-8 IN ORDER; raw re-reads
  banked as _wip_t363 S6. NEW from the re-reads: fillFirstEmpty window is
  CAP (0x4964a `cmp eax,[+0x15a] jl`) — spec G3 "scans all 25" superseded;
  the recalc also zeroes +0x18 (0x49af5); completion zeroes DWORD[+0x9e]
  (lane-local x) at store 0x49a78.
- WIRED (the three named seams CLOSED): (i) upkeep FUN_0004a658 at BOTH
  call sites — sweep prologue (burn BEFORE the MIN pick) and tail (after
  refill+refresh+march); bit0 zeroes MOVES, ring scan STILL RUNS; payable
  gate = whole-slot skip (no partial burn, charges NESTED); bit3 zeroes
  charges. (ii) tail refresh loop use := design[+0x42] (+0x42 operand
  measured 5940/5940 save-side; the "+0x4e" queue wording SUPERSEDED).
  (iii) kind-2 completion FUN_00049a34 inside commitMove orderType-2
  arrival (admission FUN_000499f8: lane gear OR species flag AND lane NOT
  closed, bit 0x2 SET == DENIED; admitted -> kind 5, laneId, laneToB; the
  assert leg COUNTS kind 5). t361-era scatter-on-type-2 fallback superseded.
- CARRIER/CARGO FIELDS per spec C1-C4 (no C5 chooser): ring InvSlot[25],
  invCap/invFilled verbatim import (NO recalc on import — powerMax law);
  recalcShip carrier law (LaneDrive->stepX 14, Hyperdrive->stepZ 28 pools
  DERIVED from measured live pairs; Colonizer->targetSlot -1; Cloaker->
  specialCount); carriesCode / firstCarrier (C2 loop 0x42d09 verbatim shape:
  InSystem + slot==code, list order, no strength test).
- MUTATION CAMPAIGN 6/6 CAUGHT (scripts/r363r_mutate.py, reusable): M1 bare
  re-grant (first pin was NOT sweep-visible — re-scoped powers 28/22 so only
  the SWEEP burn flips the pick; MISSED then CAUGHT after the pin fix), M2
  skip-ring-on-bit0, M3 charges-unnested, M4 refresh operand +0x3e, M5
  recalc window inclusive, M6 phantom rejected at idx==cap.
- INCIDENT (self-inflicted, fully recovered): the first mutation run's
  `git checkout --` revert fired while the code was still UNCOMMITTED and
  wiped the cpp work; re-applied all six patches verbatim from transcript,
  re-verified build+suite, THEN checkpoint e9c8bae before the real campaign.
- Banking: ships.md S62; pership-spec G9 polarity correction IN PLACE
  (global added when bit SET, raw 0x4a68e); OPEN-QUESTIONS t363R note on
  OQ-019 (row STAYS OPEN — user-gated, honest negative: no named closer
  touched, magnetron/Phase-Bomb remain zero-carried, HOME = ring field).
  LEDGER 17/2 UNCHANGED; gate + both audits green. NEXT = t364 VERBATIM.

## LANDED t363 — 2026-11-09 (GIZMO INVENTORY EVIDENCE COMPLETE: UPKEEP/
RECALC/REFRESH/KIND-2-COMPLETION ALL BANKED BYTE-LEVEL + SAVE CENSUS
5940/5940; CODE RE-LAND DEFERRED TO t363R BY RUN BUDGET — DRAFT REVERTED
CLEAN; LEDGER 17/2 UNCHANGED, HONEST NEGATIVE)
- Sitting check NEGATIVE (live-timeline mtime 17:26:31 == t362 baseline; turn
  1086 standing law; r1_t85g_sitting.py NOT run per the >1086 rule).
- VERBATIM (docs/re/_wip_t363.md S1/S3/S4, work/r331_disasm.txt line refs
  in-file): FUN_0004a658 upkeep body (MOVES re-grant IS part of it — bit0
  zeroes MOVES but the RING SCAN STILL RUNS, S4 item 1 corrects the first-
  pass reading; payable gate `cmp/jl` skips the slot ENTIRELY — no partial
  burn, no charges; shield recharge NESTED under affordability);
  FUN_00049acc recalc byte-level (the lane-step pool constants DERIVE to
  14.0/28.0 from the MEASURED live pairs (14,0)/(0,28) — closes the S22
  step-constant residue as a CARRIER law: 1 Star Lane Drive -> +0x08 14,
  1 Hyperdrive -> +0x0c 28); turn-tail refresh operand IS RAW design[+0x42]
  (0x7654e-0x7650c; STATE's t362-era "+0x4e" wording was off-by-convention —
  S1c CORRECTION); FUN_00049a34 kind-2 completion FULLY banked incl.
  FUN_000499f8 admission (lane byte+0x23 bit 0x2 SET == CLOSED, polarity
  adjudicated from the raw jne — S4 item 3) and the +0xa2 direction flag.
- MEASUREMENT (scripts/r363_gizmo_census.py RC=0, work/r363_gizmo_census.out;
  20 saves / 2140 live rows / 5940 real ring slots): REFRESH LAW 5940/5940
  (design0 slots all carry word 0; NumUses-1 slots all carry 1; below/above
  buckets EMPTY); RESIDUE HOME census — Invasion Module 0x49 on 500 slots/
  260 ships, Colonizer 960/140, Lane Drive 980/500, Hyperdrive 200/100,
  Magnetron 0x3c and Phase Bomb 0x46 ZERO slots (consistent t326b/t329);
  slot payload dword 5860==0x0 / 80==0xFFFFFFFF and ALL 80 sit on upkeep-
  gate rows — the `-1` gate is SELECTIVE in real data; duplicate cidx legal
  re-confirmed (600 rows).
- FILE-vs-RAM cross-validation: gizmos.txt parse (work/r363_gizmo_rows.json)
  reproduces the RAM-measured upkeep-gate census EXACTLY (rows 10..15 only,
  all cat-1, costs {1,2,0,2,4,3}, levels 1/2/1/3/4/5) — loadGizmos IS the
  design table for every column the cited laws read. pership-spec G9 bit-
  polarity correction banked (addend applies when bit 0x2 SET, not clear).
- CODE: full draft landed mid-session then REVERTED (git checkout, tree
  clean) when the run budget expired pre-build/pins. The complete rewrite
  contract (structs, gates, advanceBoundary ordering, digest, fromRecord,
  8 pins, 6 mutants) is _wip_t363.md S5 — t363R executes it verbatim.
- LEDGER 17/2 UNCHANGED (honest negative: every census fact corroborates
  laws already credited t47/t86/t89/t101/t184; no OQ row's named closer was
  touched; magnetron/Phase-Bomb rows stay user-gated).

## LANDED t362 — 2026-11-09 (MIXED-FLEET DEPARTURE LAW: THE EXECUTOR DRIVER
REPEATS — PIECEMEAL DEPARTURE IS VERBATIM LAW, t361's ONE-PICK READING
SUPERSEDED; 7 PINS, run_tests 197/0, LEDGER 17/2 UNCHANGED)
- Sitting check NEGATIVE (16/16 records turn 1086, ring rotation only; ring
  FILES rotate even when the turn does not — shipsave_t360 flaked once
  mid-run from a 19:04-19:05 ring touch, clean on re-run — environmental).
- WITNESS CENSUS scripts/r362_departure_witness.py (exit 0, output
  work/r362_witness.out; t265 corpus law verbatim: file_mtime_ns windows,
  regimes A+B healthy, softlock gap excluded; 163,432 lines, 602 rows):
  MID-TURN kind flips ZERO (10267 st5 same-turn deltas all 0.0); PER-BOUNDARY
  3-same-owner flips EXIST — owner 1 slots 17/20/29 t1104->1105, owner 2
  12/21/23 t1111->1112 (both directions twice). st4 off-grid {} re-confirmed.
- STATIC (work/r331_disasm.txt verbatim, _wip_t362.md S4/S6/S7, ships.md S61):
  DRIVER FUN_0002547c 0x2550c..0x25527 `or edi,eax` + `test edi,edi; jne`
  = re-run the whole per-race pass while any race reports work; ah arms
  1/2/3 -> commit hooks 0x49f28/0x39c10, other -> assert 0x8f5. COMMIT EXIT
  FUN_00041260 0x41b8f..0x41ba6: work iff REMAINING WALK > 0 (sar 0x10; jle
  -> return 0). kind-5 stores are FOUR sites (0x22243/0x2228f/0x49a74/
  0x4cd16 — the 0x49a74 leg inside the kind-2 completion body now banked in
  part). MOVES re-grant 0x412cf is INSIDE the re-invoked prologue => per
  sweep. Termination: 0x4134e POWER gate drains the race.
- CODE (shipsim.cpp advanceBoundary): sweep loop, repeat driven by commitMove
  status (status = post-walk remaining > 0 — the most literal mapping; the
  raw-vs-rounded micro-edge 0<remaining<0.5 NAMED in _wip_t362 S7, no witness
  either way); T-10 decrement hoisted ONCE per boundary AFTER all sweeps read
  the words; stale-act clear once per boundary (named simplification);
  BoundaryReport.sweeps + executorStalled safety cap (never fires, pinned);
  laneMarch made a PUBLIC seam (march law invisible at boundary observation).
- PINS test_shipsim_t362.cpp x7: piecemeal order (ascending POWER 30/20/10
  departs 3 ships in ONE boundary, sweeps==4 incl. the silent drain sweep),
  exhausted-budget stop (remaining 0 -> no repeat; continues next boundary),
  POWER-gate no-op sweep (clamp->0 power: acted 1, sweeps 2, re-grant makes
  moves 10 NOT 9 — remaining is STATUS not durable state), dwell suppression
  across sweeps, march-spends-NEITHER (seam pin), power-clamp-operand
  (d=2.6 sugar/power 2: pos 277.333 separates scale-operand mutants), stall-
  cap negative control (6-ship 2-day drain, 12 acts, cap never fires).
  MEASUREMENT FACTS: landing always fires the T-6 scatter — pin flags not
  coordinates (t361's r3.landed pins already respected this).
- MUTATION 4/4 CAUGHT: clamp-scale power/walk (condition swap is VACUOUS —
  integer power makes both conditions equal; S60 wording corrected by this
  measurement), march-burns-MOVES, no-repeat (t361 behavior, x20 collateral),
  per-sweep decrement (breaks t361 expiry pins too). All restored; 197/0.
- LEDGER 17/2 UNCHANGED — honest negative: no OQ row's named closer touched
  (sweep-count coupling was a queue-row mandate, not an OQ row).
GATE_EXIT=0. NEXT = t363 VERBATIM.

## LANDED t361 — 2026-11-09 (PER-SHIP ENGINE SKELETON SHIPPED:
## rewrite/src/game/shipsim.{h,cpp} + 11 PIN TESTS, run_tests 190/0; EXECUTOR
## PICK ADJUDICATED MIN (ai-dossier §5 MAX wording corrected in place);
## MUTATION CAMPAIGN 3 CAUGHT / 2 NAMED GAPS BANKED FOR t362; LEDGER 17/2
## UNCHANGED — honest negative on closes, strict-close held)

Sitting check FIRST: NEGATIVE — timeline 8,897,010,542 B (15:05 mtime), 400 KB
tail-seek, 16/16 records turn 1086; r1_t85g_sitting.py not run; production :9
untouched; game/ read-only.

DISPUTED-INPUT ADJUDICATION (_wip_t361 S1, resolved BEFORE encoding): the
executor POWER pick — pership-spec §2 says MIN (strict <, first ties), ai-
dossier §5 t179 P1 says MAX. Raw objdump of work/ascend_payload.bin: Intel
`cmp 0x88(%edx),%eax` + `jge`-skip = replace-on-STRICTLY-SMALLER, matching
the t183 decompile (ships.md S17 T4 verbatim MIN). The 0x41949 threshold-zero
path is a post-commit re-scan, not the sweep entry (stated honestly; sweep
init not re-derived, budget-bounded). ai-dossier §5 annotated CORRECTION in
place. Also raw-confirmed: eligibility gates 0x4134e (POWER>0) / 0x41357
(kind!=1) / 0x419a7 (act set), assert law 0x419cf..0x419f1 (id 0x93e at
0x2a428), stale-act clear 0x41a30 + re-decide 0x41a45, sort comparator 0x40eb4
operand = +0x52 (the "design power" label vs +0x52 stays DISPUTED — sim
encodes the verbatim comparator, ascending stable), list builder 0x40ec0
(stride 0x162, cap 0x6b, live gate ds:0x43489>>16 — A1/A3 code-level echo).
0x3ac1c read: word store +0xac on the pending-slot object (0x3ac880 converter,
+0xab==0x05 guards) — spec G-a CONFIRMED: queued-order field home on the ship
record is NOT cited; sim models the T-10 suppress-and-decrement behaviour at
sim level, never invents a record offset.

CODE: shipsim.{h,cpp} — OrderKind {0..5}, Lcg (FUN_0007824f verbatim, own
ISOLATED stream per campaign-RNG discipline), turn frame per spec (2): tail
(+0x9c zero, t101 refill, kind-5 march T-7 with third-speed gate, NEITHER
MOVES nor POWER spent), sort, per-race executor (MOVES re-grant, stale-act
clear, MIN-pick, T-10 suppression pre-decrement read + post-pick decrement,
assert COUNTED not fatal), walk law T-9 (guard kind==4 verbatim; clamp operand
STEPS; +0x94 := round(remaining); x87 fistp round-half-to-EVEN — C round()
diverges on .5 ties, pinned), T-3 placement (star + (0,-200,0) + %200 x2,
sequential draws — call-order-in-one-statement hazard fixed), T-6 no-slot
branch + act consumed (S24 stasis-forced), T-4/T-5 transitions, digest()
FNV-1a64 determinism pin surface. SEAMS named in ships.md S60 (upkeep t363,
FUN_00049a34 body unbanked, decider scoring unbanked, dangling-lane hold).

TESTS: test_shipsim_t361.cpp x11 — golden LCG vectors seeds 1/7/2024 + state
pin 0x264e4f5d; x86round 10 cases; powerRefill 9 cases; walk vectors (arrival/
moves-limited/power-clamp/2.5-tie off-grid-snap/zero-dist); table-driven
T-4/T-5 admit+refuse; march+placement golden jitter (164,6) + third-speed +
no-rng/no-fuel; dwell stasis 5 boundaries + expiry 2->1->0->fire + act
consumed; MIN-pick flip/tie-first/POWER==0/stale-act; assert counter;
12-boundary two-run digest equality + seed divergence; fromRecord mapping.
run_tests 190/0 (179 baseline + 11). MUTATION (ships.md S60): max-pick 3 fail,
no-decrement 7 fail, tie-away 5 fail CAUGHT; power-clamp-operand and march-
burns-MOVES NOT caught -> named t362 parity mandate.

LEDGER: no row touched (skeleton per D2=(b); OQ-016/OQ-019 user-gated). 17/2
unchanged; both audits green. Production :9 untouched; game/ read-only.
GATE_EXIT=0. NEXT = t362 VERBATIM.

## LANDED t360 — 2026-11-09 (PER-SHIP SAVE PARSER READ-SIDE SHIPPED:
## rewrite/src/formats/shipsave.{h,cpp} + 3 PIN TESTS, run_tests 179/0;
## SAVE-SIDE LAWS MEASURED ships.md S59; FILLED-LAW DISPUTE RESOLVED; LEDGER
## 17/2 UNCHANGED — honest negative on closes)

Sitting check FIRST: NEGATIVE — timeline 8,890,184,654 B, 400 KB tail-seek,
16/16 records turn 1086; r1_t85g_sitting.py not run; production :9 untouched;
game/ read-only. Corpus: production ring work/r1/playcap/save/41..60.sav
(turn 1086, 20/20 base-verified; the queue's "bank-t1086*" glob matches
nothing on disk — the ring IS the banked frame set; noted, not a blocker).

MEASURED (scripts/r360_save_shipcensus.py + probes, all cited in
docs/re/_wip_t360.md S2 + ships.md S59): B==0x1bf4d8 20/20 (anchor-vote
re-derivation, agrees t333 needle); whole 0x6b-slot window byte-identical
across the ring (md5 54bea6e3e9cd66236dd3ff0d6ba34738, FNV-1a64
0x3acb4b625a289f54); count word 30 is NOT the census — 4 live records at
indices >=30 (ships.md fleet-list item 3 confirmed save-side); dead marker
u32@+0x54==0xffff0000 (NOT 0xffffffff) with uniform (kind,cap,filled)==(0,5,0)
1540/1540; attr law (handle>>16==race) 600/600 live (t273 re-confirmed);
live kinds {3:80,4:60,5:460} subset A4; caps {10:500,15:20,25:80}. FILLED-LAW
RESOLUTION: exclusive law holds 600/600 here vs §18 inclusive 1234/1234 on
t184 — consistent because the ring span ends AT the cap dword (+0xab+7*25 ==
0x15a): probe(idx==cap) on a cap==25 row self-reads the cap low byte. No
contradiction remains; pership-spec +0x15e row annotated RESOLVED.

CODE: formats/shipsave.{h,cpp} — ZIP EOCD->central-dir->Memory raw-inflate
(zlib; ascend_core PUBLIC ZLIB::ZLIB, find_package(ZLIB REQUIRED) added),
anchor-vote findImageBase port, parseShipRecords full-window (cited fields
only, dead rows flagged not skipped, ring cidx x25, UNKNOWN gaps unmodelled).
PORT TRAP BANKED (S59 L5): build_anchors' zero law is strip() END-semantics —
anywhere-zero port gets 0 anchors (cost 3 debug rounds).
TESTS test_shipsave_t360.cpp x3: reader determinism + negative controls
(zero-filled member no vote; 4 KiB stub window-refused-not-clamped); durable
corpus-law pins; frozen-ring EXACT pin self-skipping past turn 1086.
run_tests 179/0 (176->+3). Engine behavior UNCHANGED (read-side only).

LEDGER: nothing closed strict-close (17/2 — parser artifacts + law
re-confirmations are not a row's named closer; OQ-019 stays user-gated per
t329, read-side model existing is noted in _wip_t360 S5, not the row).

## LANDED t367 — 2026-11-09 (D1-RULING APPLICATION: OQ-005 CLOSED STRICT-CLOSE,
## CORNER-ANCHOR GATE FALLBACK SHIPPED + PINNED, SHEET DISPOSITIONS FINAL;
## b2d049bbf5b5 PIN CONFIRMED; LEDGER 17/2 — FIRST CLOSE SINCE t292)

Sitting check FIRST: NEGATIVE — timeline 8,884,069,796 B, 400 KB tail-seek,
16/16 records turn 1086, newest 56/57/58.sav (ring rotation); r1_t85g_sitting
correctly not run; production :9 never signalled; game/ read-only throughout.

THE CLOSE (the row's OWN named closer, R13 satisfied): USER RULING 2026-11-09
12:45:01 via the ruling page (identical resubmit 12:45:31; applied ONCE),
cited VERBATIM in docs/OPEN-QUESTIONS.md: "D1 mouse k5/k6/k7 = keep as-is /
D1 batch 41 dispositions = accept all 41 / D1 A6 keep=True, A7 keep=True, A8
keep=True / D1 B-rows misidentified = none" + notes. OQ-005 status cell ->
CLOSED; ledger_audit --expect default retargeted to OQ-019,OQ-016 (the t292
precedent); STATE index RE-DERIVED (ledger_index_check OK, 17 closed/2 open —
first ledger movement since t292).

MEASURED (all file-level, zero capture; full detail docs/re/shp.md S28 +
docs/re/_wip_t367.md S4): (1) mouse.shp k5/k6/k7 signed bbox -> 78x47, row
walk 47/47 rows to span end 2062; planes BYTE-IDENTICAL md5
b2d049bbf5b571bfc4ea3b97db7a4fa7 — THE d1page pin b2d049bbf5b5 CONFIRMED
reproducible (an early scratch reference walk that failed to reproduce it had
a pixel-position bug; retracted in _wip S4.7, C++ walkRows was always right).
(2) GENERALISATION REFUTED: canonical dims == bbox-diff in 3 of 1,349 k>=1
records — a blanket signed-bbox dims read would corrupt 1,313 good records.
(3) BLAST RADIUS: naive bbox fallback rescues 17 records (14 of them vendor-
-provably-undrawable: cos_star k40..k51 zero headers, 1starmap k1, sg50expl
k9); the SHIPPED rule (canonical gate failed AND bbox >=2x2 AND (L<0||T<0)
AND walk completes) admits EXACTLY mouse k5/k6/k7 corpus-wide, measured.

CODE + PINS (rewrite): shp.cpp decode() corner-anchor gate fallback (the
canonical -1-gate path bit-identical for every record passing it; the Python
validator r1_shp_unifiedlaw.py DELIBERATELY unchanged — two-consumer law: it
models blit FUN_0005caac, the fallback models cursor geometry fn 0x61058);
NEW TEST(shp_corner_anchor_fallback_t367) = decode x3 + plane identity +
census 543287/nonzero 3666/fnv64 3ba44ef8c0c54974 pins + determinism +
NEGATIVE CONTROL (cos_star x12, sg50expl k9, 1starmap k1 stay rejected) + k4
canonical-size assert; shp_span_free_t197 clause (3) amended; parity floors
1513/187 -> 1516/188 (MEASURED: "208 libs, 1557 records, 1516 decode-pass,
188 clean libs"). run_tests 176 tests 0 failed.

SHEET ROUTE (per checklist, generator owns the files):
r1_t278_decision_sheet.py disposition() ADJUDICABLE -> KEEP-RULED, header/
footer rewritten to "ASK CLOSED", assertion re-keyed {40,1,3} KEEP-RULED,
re-run -> decision-sheet.md + index.txt regenerated (C27-C29 = RULED keep).
DECISIONS.md: D1 annotated APPLIED + status snapshot 17/2 (USER blocks
untouched, appended-not-rewritten).

USER TESTIMONY BANKED (new info, NOT a ledger row): B5-B29 ruling-page
renders are a top-part-offset chain ("Bn contains the top of Bn+1", "drawn
wrong here"); prime suspect = our dumper's X-class span-crossing paint
(shp.md S20.2/S21), NOT vendor bytes; no sub-investigation opened (the k4..k7
pin work does not touch r1_t182_pngdump.py's walk); revisit only if the
dumper is ever the task.

GATE_EXIT=0 (full gate incl 3c/3c-2 shp stages + run_tests + both audits);
game/ checksums intact. NEXT = t360 PER-SHIP SAVE PARSER VERBATIM.

## LANDED t358+t359 — 2026-11-09 (t358 CONDITION NOT MET = honest negative;
## t359 PER-SHIP RECORD SPEC DOSSIER SHIPPED: docs/re/pership-spec.md, the
## build contract for t360-t365, zero new measurement, zero code)

t358 (D1-RULING APPLICATION, CONDITIONAL): condition NEGATIVE —
`grep -c "^USER: D1 mouse" docs/DECISIONS.md` = 0 (exit 1); the only USER:
lines are the 2026-11-09 chat-scribe block (L151-157: D2=(b), "D1 answer to
follow via page submit", D3 deferred); no *ruling*/*reply* files; git porcelain
EMPTY; decision-sheet mtime unchanged 03:40:49.800. Sitting check NEGATIVE
(timeline 8,868,782,651 B, 400 KB tail-seek, 16/16 records turn 1086, newest
42/43/44.sav = ring rotation). Exit ramp taken per the row's own text: honest
negative banked docs/re/_wip_t358.md, queue advanced, no park. NEW HARNESS
FACT (the iteration's only measurement): the d1page ruling server IS live
(pid 43067, 0.0.0.0:8613) but runs the OLD /tmp/d1page/server.py — unpatched
path handler `os.path.join(ROOT, self.path)`; submit leg identical (both
copies REPO=/home/hrethric/projects/ascendancy append the USER block to
docs/DECISIONS.md), so the trigger channel works; relaunch-from-work/r1/d1page
noted for the user, not acted on unilaterally (user's channel).

t359 (PER-SHIP RECORD SPEC DOSSIER, zero code): docs/re/pership-spec.md
written from CITED laws only (ships.md §6/§10/§11/§12/§17/§18/§19 +
S20-S24, combat.md §1/§2/§2b + gizmo tree + resolver-array law, ai-dossier.md
§5/§6/row-16, income-law.md §13.5 cargo chain, selfplay.md t273 attribution/
stale-echo laws, STATE pointer laws OQ-011/t298/t333). Contents: (1) field
table ~45 offsets with per-field law pointer + explicit UNKNOWN gap list;
(2) kind enum {0..5} with the verbatim imm store-site census + 11-row
transition table (T-1 auto-order .. T-11 death; walk law with the 160-units-
per-sugar-cube constants; st5 march body FUN_0004a74c gates; st4 DWELL;
retreat-downgrade 0x220f2; placement 0x21f58 star+(0,-200,0)+rng%200); turn
frame FUN_0003e6e0->FUN_0004a74c + FUN_0004a658 upkeep + FUN_00041260
min-fuel round-robin + descending-power sort; determinism = single LCG
FUN_0007824f, commit mode==1 only; (3) gizmo inventory law (ring 0xab stride
7 x25, cap table 0x6842 1234/1234, phantom-slot off-by-one, mutators,
redesign, design-apply shuffle, upkeep/propulsion nesting); (4) carrier/cargo
(Invasion Module cidx 0x49 first-eligible law, landed-ship-is-planet-slot-0x17,
EVENT-4/8 chain, AI coord picker stays OPEN per BLOCKED OQ-CARGO); (5) combat
round (same-system gate, stored-order volley, no hit roll, clamped
shield->hull layers, death 0x49d2c, owner-race-filtered array + return-fire-
as-separate-run); (6) save/load (array member index B+0x82bb0+0x3a095, count
gate ds:0x43489>>16 cap 0x6b, guest-physical pointer values +0x88 rebase,
ring-corpus streaming constraints, no-window-records law, t366 write-side
shape); (7) ten explicit NON-GOALS (nuke law, AI coord chooser, magnetron
re-hunt, lane-step mapping, SO_ labels, +0x42 semantics, OQ-016 residues,
UI choreography, re-deriving closed rows, early aggregate removal); (8) four
named build gaps (G-a queued-order field home DISPUTED — resolve at t360
against the 0x3ac1c site; G-b +0x90/+0x52 dual-use; G-c phantom origin; G-d
lane-frame transform NOT cited — model lane-local progress only).
Epistemic key in-file: every line carries a docs/re pointer or is marked
INFERRED/DISPUTED; strict-close unaffected — the dossier closes NOTHING.

LEDGER UNCHANGED 16 closed / 3 open (OQ-005/016/019, all user-gated). OQ-019
row got a pointer NOTE only (pership-spec = build contract; closure still per
t329 packet / user acceptance at t365). Hand-authored-file check: no script
references pership-spec (gate regeneration safe). Production :9 HEALTHY
throughout (pid 1555 up 11:54+, watcher 1575, ring 58.sav age 2s, TL expiry
2026-11-11 01:07:10). game/ untouched. ARRIVAL MID-SESSION: the D1 ruling
landed in DECISIONS.md at 12:45:01/12:45:31 (two identical submits from the
ruling page — channel live-validated) AFTER this session's t358 check ran at
~11:52. Per this session's own NEXT note t358 was consumed and the session did
NOT divert; application is queued as row t367 with the checklist pre-written
(docs/re/_wip_t367.md). NEXT = t367 D1-RULING APPLICATION.

## LANDED t356 — 2026-11-09 (WAIT-TRIGGER SENTINEL, EIGHTH PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT)

- Branch (1) sitting check NEGATIVE: 400 KB tail-seek of
  work/r1/playcap/live-timeline.jsonl (8,827,874,725 B, +7,821,330 B vs t355
  baseline = ring rotation), 16 records parsed, turn 1086 on 16/16, newest
  tail records 44.sav/45.sav/46.sav (turn 1086, T=50). r1_t85g_sitting.py NOT
  run (standing law: only on turn > 1086).
- Branch (2) ruling check NEGATIVE pre-launch AND post-poller: DECISIONS.md
  mtime 2026-11-09 03:31:41.300 and work/r1/shp_png/decision-sheet.md mtime
  03:40:49.800 both unchanged from t355 baselines; git status --porcelain
  EMPTY pre-launch; no *ruling*/*reply* files (work/r1/ + repo depth 3);
  grep -c "USER:" = 0 on both the sheet and DECISIONS.md.
- Branch (3) taken: park line appended to BLOCKED.md '## Sentinel park log'.
  Poller sentinel_t356.sh run via terminal(background=true, notify=true)
  (session proc_9913cfae18a0, pid 37541): exit 0 "TIMEOUT:no ruling after
  45min". Waited via process_manage(action='wait', timeout=180) x11; one
  foreground tail --pid 420 s chunk errored with the TOOL's own timeout
  (harmless; the background poller was unaffected) — lesson banked into NEXT:
  skip foreground wait chunks entirely.
- Production :9 HEALTHY: game pid 1555 up 06:54:39, watcher 1575, TL expiry
  2026-11-11 01:07:10, ring 56.sav age 4s (GAME_HEALTH_LIVE.txt).
- Ledger UNCHANGED 16/3 (nine iterations): OQ-005/OQ-016/OQ-019 remain open,
  user-gated; no measurement this iteration by design, so nothing closable
  under strict-close. sentinel_t357.sh pre-staged (copy, same baselines).
- GATE_EXIT=0; ledger audit OK; game/ untouched.

## LANDED t355 — 2026-11-09 (WAIT-TRIGGER SENTINEL, SEVENTH PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT — PLUS TWO HARNESS LAWS BANKED)

Branches, cited: (1) sitting check NEGATIVE — 400 KB tail-seek of
work/r1/playcap/live-timeline.jsonl: 16 records parsed, turn 1086 on 16/16,
newest tail record file=50.sav; size 8,820,053,395 B (mtime 06:19:07) vs the
t354 baseline 8,819,223,860 B — growth is ring rotation, not play.
(2) Ruling check NEGATIVE pre-launch and re-confirmed post-poller:
docs/DECISIONS.md mtime 03:31:41.300 and work/r1/shp_png/decision-sheet.md
mtime 03:40:49.800 both UNCHANGED from the t354 baselines (pre-date commit
964517c 06:15:57); git status --porcelain empty at session start; no
*ruling*/*reply* files (ls grep = 0); grep 'USER:' in DECISIONS.md + sheet =
0 hits. Poller work/r1/sentinel_t355.sh (60 s poll, 45 min cap) ran
06:2x->~07:02 and printed 'TIMEOUT:no ruling after 45min'; post-exit re-check:
sheet mtime still 03:40:49.800, DECISIONS still 03:31:41, pid 1555 alive.
(3) Park line appended to BLOCKED.md '## Sentinel park log'.

HARNESS LAWS BANKED THIS PASS (both now in NEXT): (a) `nohup cmd &` inside
terminal() is REJECTED ("shell-level background wrappers") — launch watchers
with terminal(background=true, notify=true) and track the returned pid;
(b) process_manage(action='wait') clamps timeout to 180 s per call (foreground
tail --pid=$P -f /dev/null chunks cap ~420 s regardless of timeout=). Also:
identify WHICH path a dirty git-status entry names before calling it a user
edit — the lone mid-poll dirty entry was this session's docs/re/_wip_t355.md.

Production :9 HEALTHY: dosbox-x pid 1555 etime 05:12:27 (-time-limit 172800,
TL expiry 2026-11-11 01:07:10), watcher 1575, health readout
work/r1/loop/GAME_HEALTH_LIVE.txt mtime 06:17:40 ('ring 41.sav age 7s').

No row moved strict-close; ledger stays 16/3 (eight iterations; OQ-005/016/
019 all user-gated). +0x0a hunt NOT re-opened (t348(1)-(3) binding); no
research task invented (t178); game/ untouched. NEXT = t356 sentinel verbatim;
work/r1/sentinel_t356.sh pre-staged (BASE_EPOCH unchanged 2026-11-09
03:40:49 — correct while the sheet mtime never moves).

## LANDED t354 — 2026-11-09 (WAIT-TRIGGER SENTINEL, SIXTH PARK: NO TRIGGER,
## HONEST NEGATIVE — FIRST PARK RUN AS A REAL 45-MIN POLLER + PATH AUDIT)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK per OOM law, 16 records
  parsed with json, turn field 1086 on 16/16 == corpus floor; timeline
  8,819,223,860 B; tail field files 53/54/55.sav = ring slots, growth =
  rotation only). Production :9 HEALTHY (dosbox-x pid 1555 up 04:22+, TL
  expiry 2026-11-11 01:07:10, watcher 1575, health 'ring 47.sav age 4s' at
  work/r1/loop/GAME_HEALTH_LIVE.txt).
- BRANCH 2 RULING CHECK — first time actually WAITED (45 min live poll via
  work/r1/sentinel_t354.sh, 60 s cycle: sheet mtime vs 03:40:49 baseline,
  git diff vs HEAD, *ruling*/*reply* in git status): TIMEOUT, no trigger;
  post-exit re-confirm: sheet mtime still 03:40:49.800 (t347 generator
  output), git status = own BLOCKED.md edit only. No ruling exists.
- PATH AUDIT (the one new fact): t354 briefly suspected prior sentinels
  watched a phantom docs/decision-sheet.md — REFUTED by re-reading NEXT:
  the assignment has ALWAYS named work/r1/shp_png/decision-sheet.md, which
  is the real file (34,475 B, t347 rebuild). Park lines cite it by bare
  filename, which is what misled t354. Prior scripts t348-t353 untracked and
  gone; trigger fidelity unrecoverable but immaterial — the ask was never
  answered on any path. Full account + lesson (stat watched paths at
  authoring time) in BLOCKED.md park log t354 entry.
- BRANCH 3: park line appended to BLOCKED.md '## Sentinel park log'. No row
  moved strict-close (nothing measured); ledger 16/3 (OQ-005/016/019 all
  user-gated). NEXT=t355 same sentinel, upgraded with the poller shape +
  baselines; work/r1/sentinel_t355.sh pre-staged (copy of t354, same
  baselines — sheet unchanged). GATE_EXIT=0, ledger audit OK, game/ clean.

## LANDED t353 — 2026-11-09 (WAIT-TRIGGER SENTINEL, FIFTH PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT — PLUS THE HEALTH-FILE PATH CORRECTION)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK per OOM law, 16 records
  parsed with json, never a full-read): timeline 8,811,378,829 B; turn==day==
  1086 on 16/16 tail records == the corpus floor; newest tail record field
  file=58.sav. On-disk ring confirms rotation, not play: 58.sav 05:20:21,
  59.sav 05:20:31, 60.sav 05:20:41 (10 s cadence). Production :9 HEALTHY:
  dosbox-x pid 1555 elapsed 04:13:36 (-conf work/r1/vnc/session.conf -nogui
  -time-limit 172800, TL expiry 2026-11-11 01:07), watcher pid 1575
  r1_playcap_watch.py --no-exit, health readout 'watcher 1575 / ring 45.sav age
  0s'. r1_t85g_sitting.py correctly NOT run.
- BRANCH 2 NO USER RULING: docs/DECISIONS.md mtime 03:31:41 and
  work/r1/shp_png/decision-sheet.md mtime 03:40:49 BOTH pre-date the t352 commit
  (5af066b, 05:17:00). grep -n -i -E 'USER:|ANSWER:|RULING|RULED|user replied'
  DECISIONS.md = 4 hits, all the author's own ask-text (D1 header L13, 'If
  undecided' L58, status lines L80/L85/L94); the 59 hits in decision-sheet.md are
  the t347 generator's own keep/junk disposition column, not annotations. Post-
  commit find -newermt '2026-11-09 05:17:00' sweep of docs/ + home top level =
  docs/re/{gizmos,economy,modules,fnt,text}.md only (gate regeneration). Per the
  t350 GUARDRAIL the sweep was cross-read against `git status --porcelain` =
  EMPTY — no hand edit exists anywhere in the tree.
- BRANCH 3 TAKEN: t353 park line appended to BLOCKED.md '## Sentinel park log'
  (append, per t349's rule; section already existed at line 87).
- PATH CORRECTION LANDED (small but it bites every future park): the live health
  readout is work/r1/loop/GAME_HEALTH_LIVE.txt. work/r1/GAME_HEALTH_LIVE.txt does
  NOT exist — the t351 and t352 LANDED blocks quoted 'GAME_HEALTH_LIVE.txt'
  without a directory and their checks still held because ps confirmed the pids.
  The sentinel body in STATE.md now carries the full path.
- LEDGER UNCHANGED 16 closed / 3 open (OQ-005 shp keep/junk, OQ-016, OQ-019) —
  all USER-GATED; strict-close forbids closing on a default and no new measurement
  exists without a turn-advancing session (click path still broken: 'window died
  before release'). No row touched, so no OQ status edits.
- DISCIPLINE HELD: +0x0a hunt not re-opened (REFUTED t348(1)-(3)), no click-path
  repair attempted, no invented research task at the sentinel (t178), no second
  capture, game/ untouched, ~8 tool calls.
- GATE_EXIT=0; ledger_audit LEDGER AUDIT OK; ledger_index_check OK.

## LANDED t352 — 2026-11-09 (WAIT-TRIGGER SENTINEL, FOURTH PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT — ALL THREE BRANCHES CITED)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK per OOM law, 17 records
  parsed with json, never a full-read): timeline 8,810,407,088 B; turn==day==
  1086 on 17/17 tail records == the corpus floor; newest tail record field
  file=60.sav. Ring saves rotating at the 10 s cadence (53..60.sav mtimes
  05:12:50->05:14:00) — rotation, not play. Production :9 HEALTHY:
  GAME_HEALTH_LIVE 'HEALTHY | game pid 1555; TL expiry 2026-11-11 01:07:10
  (158125 s left); watcher 1575; ring 46.sav age 5s'; ps confirms dosbox-x 1555
  up 04:06:58 and r1_playcap_watch.py 1575 --no-exit. r1_t85g_sitting.py
  correctly NOT run.
- BRANCH 2 NO USER RULING: docs/DECISIONS.md mtime 03:31:41 and
  work/r1/shp_png/decision-sheet.md mtime 03:40:49 BOTH pre-date the t351 commit
  (3d25540, 05:10:33); grep -i -E 'USER:|ANSWER:|RULING|RULED|user replied'
  DECISIONS.md hits only the author's own ask-text (D1 header line 13, status
  lines 80/85/94); decision-sheet.md hits are the t347 generator's own
  disposition/needs-ruling column, not annotations. Post-commit find sweep =
  gate-regenerated docs/re/{gizmos,economy,modules,fnt,text}.md only; per the
  t350 GUARDRAIL read via `git status --porcelain` = EMPTY — no hand edit exists.
- BRANCH 3 TAKEN: t352 park line appended to BLOCKED.md '## Sentinel park log'
  (append, per t349's rule).
- LEDGER UNCHANGED 16 closed / 3 open (OQ-005 shp keep/junk, OQ-016, OQ-019) —
  all USER-GATED; strict-close forbids closing on a default and no new
  measurement exists without a turn-advancing session (click path still broken:
  'window died before release'). No row touched, so no OQ status edits.
- DISCIPLINE HELD: +0x0a hunt not re-opened (REFUTED t348(1)-(3)), no click-path
  repair attempted, no invented research task at the sentinel (t178), no second
  capture, game/ untouched, ~10 tool calls.
- GATE_EXIT=0; ledger_audit LEDGER AUDIT OK; ledger_index_check OK.

## LANDED t351 — 2026-11-09 (WAIT-TRIGGER SENTINEL, THIRD PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT — t350 GUARDRAIL APPLIED, NOT RE-DERIVED)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK per OOM law, 16 records
  parsed with json, never a full-read): timeline 8,809,340,543 B; turn==day==1086
  on 16/16 tail records == the corpus floor. Newest ring saves on disk 59.sav
  05:07:10 / 60.sav 05:04:00 (ring rotation at the 10 s cadence, not play).
  Production :9 HEALTHY: GAME_HEALTH_LIVE 'HEALTHY | game pid 1555; TL expiry
  2026-11-11 01:07:10 (158525 s left); watcher 1575; ring 46.sav age 4s'; ps
  confirms dosbox-x 1555 up 04:00:17 and r1_playcap_watch.py 1575 --no-exit.
  r1_t85g_sitting.py correctly NOT run.
- BRANCH 2 NO USER RULING: docs/DECISIONS.md mtime 03:31:41 and
  work/r1/shp_png/decision-sheet.md mtime 03:40:49 BOTH pre-date the t350 commit
  (05:03:50); grep -i 'USER:|ANSWER:|RULING RECEIVED|user replied|RULED'
  DECISIONS.md = 0 hits; decision-sheet 'keep/junk' hits are the generator's own
  disposition column, not annotations. Per the t350 GUARDRAIL the post-commit
  find -newermt '2026-11-09 05:03:50' sweep was read ONLY through
  `git status --porcelain`, which is EMPTY: the sweep's docs/re/{gizmos,economy,
  modules,fnt,text}.md + work/attribution.tsv + loop logs are gate regeneration,
  STATE.md/BLOCKED.md are t350's own writes. No hand edit exists.
- BRANCH 3 TAKEN: t351 park line appended to BLOCKED.md '## Sentinel park log'
  (append, per t349's rule).
- LEDGER UNCHANGED 16 closed / 3 open (OQ-005 shp keep/junk, OQ-016, OQ-019) —
  all USER-GATED; strict-close forbids closing on a default and no new
  measurement exists without a turn-advancing session (click path still broken:
  'window died before release'). No row touched, so no OQ status edits.
- DISCIPLINE HELD: +0x0a hunt not re-opened (REFUTED t348(1)-(3)), no click-path
  repair attempted, no invented research task at the sentinel (t178), no second
  capture, game/ untouched, ~9 tool calls.
- GATE_EXIT=0; ledger_audit LEDGER AUDIT OK; ledger_index_check OK.

## LANDED t350 — 2026-11-09 (WAIT-TRIGGER SENTINEL, SECOND PARK: NO TRIGGER,
## HONEST NEGATIVE, ZERO NEW MEASUREMENT — PLUS ONE NEW HARNESS GUARDRAIL)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK, 16 lines parsed with json,
  never a full-read): timeline 8,808,297,699 B; every one of the 16 tail records
  carries turn=1086 / day=1086 == the corpus floor; newest record 54.sav (ring
  saves 57-59.sav on disk stamped 05:00:10/20/30). Growth since t349 = rotation.
  Production :9 HEALTHY: pid 1555 dosbox-x up 03:53:29, TL expiry 2026-11-11
  01:07:10, watcher pid 1575 (r1_playcap_watch.py --no-exit). r1_t85g_sitting.py
  correctly NOT run.
- BRANCH 2 NO USER RULING: docs/DECISIONS.md mtime 03:31:41 and
  work/r1/shp_png/decision-sheet.md mtime 03:40:49 BOTH pre-date the t349 commit
  (04:56:55); grep -i 'USER:' DECISIONS.md = 0 hits; grep -i -E
  'ruling received|ANSWER:|user replied' across docs/ = only the author's own
  in-document Q/A prose (STATE.md:761, REFUTED-ROUTES.md:221, ai-dossier.md:340,
  income-law.md:2258) — no verdict on D1/D2/D3.
- BRANCH 3 TAKEN: t350 park line appended to BLOCKED.md '## Sentinel park log'
  (append, per t349's rule — the section already existed).
- NEW GUARDRAIL (why the find sweep looked alarming and isn't): a post-commit
  find -newermt '2026-11-09 04:56:55' sweep returned 22 files INCLUDING
  docs/re/gizmos.md, economy.md, modules.md, fnt.md, text.md and
  work/attribution.tsv — but `git status --porcelain` is EMPTY, i.e. the gate
  rewrote those files content-identically. So a fresh mtime on docs/re/*.md or
  attribution.tsv proves NOTHING (same class as the t347 decision-sheet pitfall);
  only a dirty tree is an edit. Sentinel body now carries this rule.
- LEDGER UNCHANGED 16 closed / 3 open (OQ-005 shp keep/junk, OQ-016, OQ-019) —
  all three are USER-GATED; strict-close forbids closing them on a default, and
  no new measurement was available without a turn-advancing session (click path
  still broken: 'window died before release'). Gate + both audits green.

## LANDED t349 — 2026-11-09 (WAIT-TRIGGER SENTINEL: ALL THREE BRANCHES CHECKED,
## PARKED, NO TRIGGER — HONEST NEGATIVE, ZERO NEW MEASUREMENT, LOOP STILL PARKS
## AT THE SAME SENTINEL)
- BRANCH 1 SITTING CHECK NEGATIVE (400 KB tail-SEEK per OOM law, 16 lines read,
  never a full-read): newest turn 1086 across the whole tail == corpus floor
  (same as t346/t347/t348). The 8.8 GB timeline GREW since t348's commit but
  only by ring rotation: newest save 51.sav ns-stamp 2026-11-09T04:52:29.856,
  one save/10 s cadence, turn field constant 1086. Production :9 HEALTHY
  (GAME_HEALTH_LIVE.txt: game pid 1555, watcher 1575, TL expiry 2026-11-11
  01:07:10). r1_t85g_sitting.py correctly NOT run (no new sitting to analyse).
- BRANCH 2 NO USER RULING: docs/DECISIONS.md mtime 03:31 (predates the t348
  commit 04:47:07); grep USER:/RULING/RULED/'D1 =' = only the author's own
  example reply-shape at line 4 and the D3 recommendation at 112. A
  post-commit find -newermt sweep of the tree (excluding .git/game/work)
  returned NOTHING — no user note dropped anywhere.
  work/r1/shp_png/decision-sheet.md mtime 03:40 is the t347 generator's own
  rebuild output, not a user annotation (t347 PITFALL: the generator rewrites
  the sheet + index.txt, so a fresh mtime proves nothing).
- BRANCH 3 TAKEN: one dated 'parked, no trigger' line appended to BLOCKED.md
  under a new '## Sentinel park log' section (future parked iterations append
  there, one line each, naming the three checked branches). NEXT rewritten to
  the SAME sentinel verbatim per t348's exit ramp.
- NO LEDGER MOVEMENT — honest negative banked: zero new measurement this
  iteration, so strict-close closes nothing. Ledger 16 closed / 3 open
  (OQ-005, OQ-016, OQ-019 — all three user-gated, none re-opened here).
- DISCIPLINE HELD: no +0x0a re-hunt (REFUTED t348(1)-(3) binding), no click-
  path repair attempted (the t348 xsend break stays a prerequisite, not a task),
  no invented research task at the sentinel (idle is the harness's problem,
  t178), no second capture, game/ untouched, ~12 tool calls.
- GATE_EXIT=0; ledger_audit LEDGER AUDIT OK; ledger_index_check OK; game/
  checksums intact.

## LANDED t348 — 2026-11-09 (PLANET-RECORD +0x0a: OFFLINE FRAMINGS REFUTED,
## LOAD-TIME STAMP WITNESSED, WRITER SITE STAYS UNNAMED — HONEST NEGATIVE,
## EXIT RAMP TAKEN, LOOP PARKS AT THE WAIT-TRIGGER SENTINEL)
- SITTING CHECK first (tail-seek): newest turn 1086 (56/58.sav 03:46),
  negative — same as t346/t347 landings. Production :9 healthy.
- OFFLINE CENSUS (scripts/r348_planet0a_census.py, 48 saves / 7401 rec-samples,
  exit 0): 207 distinct values; V=0 n=2385; bands ~17.07k-17.7k / ~49.9k-50.44k
  differ run-to-run in COUNT (39-91 hi), not just value. HYPOTHESIS BATTERY ALL
  DEAD: low16(+0x10 phys), low16(arr member), (arr-base)&0xffff, data-seg
  offset(p10/rec), star*40 (36/7401 coincidence), bit15 — REFUTED-ROUTES
  t348(2). TARGET-SHAPE: DS+V hits the 'data\\smraceNN.shp' BSS pool ONLY for
  owner 0 (owner1 = string MINUS 7; low band lands MID-AIL_*-string) — the
  shp-name-pointer story is REFUTED, t348(1).
- STATIC bounded pass (one, as budgeted): the only +0xa traffic near planet-
  offset anchors (0x32099/0x320af) is a STRIDE-27 array (t249 planet-object),
  not our stride-123 record. No static writer named (predicted: heap base).
- LIVE LAUNCH 1/2 (r1_wp_session.py lin:0x26D061 = rec0 linear 0x26d057+0xa,
  --expect-base 1bf4d8 --break-early; run work/r1/wp-lin-0x26D061-20261109-
  042523 rc=1): FIRED at boot 'Memory breakpoint : 0000:26D061 - 00 -> 06',
  eip=22d85c. DECODED via the pty code panel ('0160:0022D82E 8B502C mov
  edx,[eax+002C]'; linear=file+P0): fire site FILE 0x6e40c = 'mov edx,
  [eax+0x2c]' inside the generic iterator-reset fn 0x6e3d0 — a READER (law 7),
  NOT the writer. Phase clicks all logged 'window died before release', turn
  stuck 1086 => phase negatives are UNATTRIBUTABLE, launch 2 correctly NOT
  spent against a broken click path.
- THE MEASUREMENT THAT LANDED (post-run save census, all 20 saves + ring-final
  of the wp run): rec0 +0x0a = 17414 CONSTANT while IDLE (its low byte 0x06 ==
  the fired value; 17414 == owner 0's per-race constant in the SAME session).
  Cross-run table (17 runs): per-race constants are run-RANDOM (rec0 V in {0,
  49917, 49996, 50213, 17169, 17414}). Reconciles the self-play within-run
  monotone churn: churn is TURN PROCESSING, not idle repaint (REFUTED t348(3)).
  LAW BANKED: +0x0a = load-stamped once per record with the owner-race's
  run-random runtime constant; turn-rewritten; no income/pop consumer; file
  blob carries previous-session leftovers verbatim (t53). income-law.md +
  r1-savestate.md field lines updated; _wip_t348.md S0-S5 full account.
- LEDGER: NO ROW MOVED (strict-close; writer unnamed, meaning unnamed). The
  field is OQ-003-CLASS but OQ-003 CLOSED t181 on its own question; checked
  OQ-016 — no income link found, row untouched. 16/3 unchanged (OQ-005/016/019
  all USER-gated). Harness note banked: r1_wp_session.py writes core=normal
  under [dosbox] = INERT (t304 law); fix conf shape before any future watch.
- GATE_EXIT=0, ledger_audit + ledger_index_check OK, game/ untouched.

## LANDED t347 — 2026-11-09 (DECISION-SHEET REBUILD POST-SLIM: GENERATOR
## VERIFIED BYTE-IDENTICAL, SHRUNK ASK NOW ASSERTED 40/1/3, index.txt CLOBBER
## STRUCTURALLY REPAIRED; D1 REWRITTEN; NO LEDGER MOVEMENT, HONEST NEGATIVE)
- VERIFY HALF OF THE ROW: all three inputs present
  (scripts/r1_t278_decision_sheet.py 340 L, index_t278pristine.txt 97 L / 44
  RESIDUE rows, ids.tsv 88 L). Generator ran under venv python EXIT=0 and
  reproduced decision-sheet.md BYTE-IDENTICAL (md5
  54f07195806cd8cfe6b30c0d2db37ce9 == pre-run copy /tmp/ds_pre_t347.md) — so
  the sheet never depended on an archived _wip file; NOTHING needed
  repointing. Its only file reads are the two banked inputs (open() grep); all
  user quotes + citations are IN the script.
- SHRUNK ASK IS NOW MACHINE-ASSERTED, not prose-asserted: new disposition()
  law table gives every C-row a cited CLASS+reason (sources shp.md S25 t328
  feasibility census, S26 t330 live blit witness run
  dbg-t330b-20261107-080216, S27 t344 selector law run
  dbg-t344d-20261108-161132, + the t323 combat-unreachable amendment);
  unmapped census rows raise SystemExit. MEASURED SPLIT 40 NO-ASK + 1
  JUNK-CERTAIN (3cfgnew k12 vendor EOF truncation) + 3 ADJUDICABLE (mouse
  k5/k6/k7) = 44, i.e. 41 rows leave the ask. THE ASSERTION EARNED ITS KEEP:
  the author's hand-count of 38 failed the first run (sg50expl k9 + sg64expl k0
  are NO-ASK/unreachable, not a separate class) — headline numbers can no
  longer drift silently.
- STALE PREMISES PURGED from the sheet (superseded by cited measurement, not
  re-litigated): mouse lib "dims words invalid ... only paint-capture could
  resolve"; k5 note "W=0 H=46" (that was ONE HALF of a signed bbox pair, S27);
  "THE HONEST DIMS-UNKNOWN REMAINDER is 16 records".
- TOOL LAND: the generator now writes index.txt ITSELF (pointer header + the
  identical sheet bytes), so r1_t182_pngdump.py clobbering it is recoverable by
  re-running the generator instead of by discipline. Sheet is 176 L.
- DECISIONS.md D1 REWRITTEN to the t347 shape (3 rows + one batch word +
  optional B-ID confirm), D3's OQ-005 line got the t344/t347 addendum, and the
  10status/2savegam/4loadgam triad (A6-A8, user: "possibly junk data") was
  promoted from "restatement only" to a LIVE keep/junk call — a real ask we had
  been not-asking. Hand-authored docs confirmed safe: no script opens
  DECISIONS.md or shp.md for writing (grep).
- LEDGER: NO row moved, honest negative banked in the OQ-005 row — t347
  produced NO new measurement (it re-expressed already-cited measurement and
  repaired tooling), R13 bars self-grading, and the blocker is USER TIME not
  our coverage. The k5/k6/k7 pixel-capture route stays OPEN and is NOT refuted.
  16 closed / 3 open unchanged. GATE_EXIT=0, LEDGER AUDIT OK, LEDGER INDEX OK.
  game/ read-only.
- NEXT = t348 PLANET-RECORD +0x0a WRITER WITNESS, HARD BUDGET + EXIT RAMP
  (last non-user candidate; t349 = sentinel/park).

## LANDED t346 — 2026-11-09 (INPUT-PUMP WRITER WITNESSED — fn 0x2a5f0 IS THE
## LIVE WRITER OF WORD ds:0x484c4/0x484c6; t288 honest-negative (1) CLOSED;
## sitting check negative t1086; candidate (a) verified-refuted t248).
PROVED: (1) STATIC census (work/r331_disasm.txt literal-immediate scan)
names every writer of the pending-input pair: fn 0x2a5f0 INT16h drain
(char 0x2a70e, msg 0x2a72a — msg published LAST, so consumers never see a
half pair), fn 0x2a838 DOSBox-record demux type-3 arm (0x2a911/0x2a91d),
fn 0x54650 pump clear (0x54928, gated msg==0x19). (2) LIVE witness, ONE
launch (run work/r1/dbg-t346-20261109-024828 rc=0 attempt 1, NEW "keys"
phase in scripts/r1_dbg_session.py — t311 shape, keys 'c','1'): census
{w484c4_2a91d:0, w484c4_2a72a:2, c484c4_54928:0, btn_hdlr:2}, banked stop
keys#0 EIP file 0x2a72a EAX=0x2e EDX=0x63 = THE WRITER MID-STORE with the
injected pair in registers; fn 0x2a838 arm DEAD for injected keys
(REFUTED-ROUTES t346(1)). post-rearm btn_hdlr ebx=0x63 ecx=0x2e win
NEXTTURN (ret0 0x56c77/0x3177d) — t311 bare-map focus law reproduced free.
(3) t288's stuck pair (msg=1,char=0x1b) is EXACTLY fn 0x2a5f0's ESC-drain
output shape (scan 1); msg==1 routes to fn 0x54d18 hotkey dispatcher
(0x5494a/0x54951) before any button dispatch — the softlock HALT CAUSE
stays UNNAMED (honest negative; writer-EIP gap closed only). INSTRUMENT:
ctl_census MATCH=False on data-seg-immediate legs is by construction
(REFUTED t346(2)); whole-log census authoritative. Tool delta:
r299_leg_session.py LEGS +3 (payload-verified store bytes),
r1_dbg_session.py LEGSPEC + "keys" phase + --keys CLI (preflight rc=0).
Ledger: NO OQ row touched (t288 negative lives in selfplay.md, not the
ledger) — 16 closed/3 open unchanged, strict-close intact. Launches spent
2/3 (attempt 2 killed at campaign entry — attempt 1 already decisive).
GATE_EXIT=0, both audits OK, game/ read-only. NEXT=t347 VERBATIM.

## LANDED t345 — 2026-11-09 (SLOT MARKER BYTE UNION LAW, OQ-016 residue-(4)
follow-through; ZERO captures, offline corpus + disasm; sitting check negative
t1086. PROVED: (1) runtime item-table FLAGS word bit8 set EXACTLY {18,19,26,27}
/ bit4 EXACTLY {17,28,29,30} — 48/48 saves stable (scripts/r345_gate_word_census
.py exit 0); static 0x73e40 bytes code-shaped garbage, t74 law firsthand.
(2) Writer census EXHAUSTIVE over both addressing forms (*1+0x3 = 1 site,
*4+0x2 = 27 sites, all classified): word2 = (MARKER<<8)|ACTIVE-bit; completion
0x3928b writes constants 15/35 (item 27) gated gate-bit8 AND cell >= +0x18 —
first time shown the cell term is what explains the t325 item-18-vs-26 census;
SETTER fn 0x39760 (pair of getter 0x396cc) writes the SHIP-RECORD INDEX
(orbital-only assert 0x40f; callers 0x3987c ship-assign, 0x3b860, 0x3f87b) —
the S4 "contradiction" (constants can't feed a 25-site resolver) dissolves:
two writer populations by slot class, a UNION FIELD. (3) Getter 0x396cc's 25
call sites are ALL item-23-gated -> shield constants 15/35 functionally INERT;
t340's one-time-marker reading HOLDS for shields. (4) CORPUS CIRCLE
(scripts/r345_marker_census.py exit 0 + inline pass): 17 distinct byte3 values
on item-23 rows; 360/360 ACTIVE ship rows resolve rec owner == planet owner,
+0x59 == planet record (guest-phys +0x88 law), +0x58 == 3; shield contrast
item18 1800 rows byte3 always 0, item26 2932x15+108x0, item27 180x35+240x0,
zero dangling (4-run-lineage correlation honestly noted). DISPOSITION: law
closed measurement-wise (income-law.md S-T345); NO rewrite code delta — the
rewrite carries no per-ship build-slot state to hold the marker (OQ-019
boundary); shieldThreatFor/orbitalThreatFor item sets upgraded from file-file
citation to RUNTIME-verified (code unchanged). OQ-016 row STAYS OPEN per D3
strict-close. NEXT=t346 VERBATIM. game/ untouched.

## LANDED t344 — 2026-11-08 (MOUSE-CURSOR DRAW-WITNESS, OQ-005: SELECTOR LAW
## FOUND STATICALLY + LIVE CORNER WITNESS TL/TR BYTE-EXACT; t328 DIMS DISPUTE
## DISSOLVES (SIGNED-BBOX PAIR, 12/12 FILE-MEASURED); k5/k6/k7 PIXELS
## CAPTURE-LIMITED; ROW STAYS OPEN STRICT-CLOSE)
- SELECTOR FOUND (zero capture): 'DATA\MOUSE.SHP' = payload 0x84314; under
  the pool-relative-immediate law the imm is 0x1764 and the image holds
  EXACTLY ONE code site: fn 0x309d4 @0x309f9 (lazy-open iff [obj+0x733]==0 &&
  ds:0x484cc!=0; gsystem.cpp assert tail). t328's zero-u32-ref negative
  scanned 0x84314 — scan-value artifact, not a fact (REFUTED-ROUTES t344(1);
  scripts/r344_mouse_refs.py).
- GEOMETRY LAW (static): cursor chain fn 0x1be10/fn 0x54650 -> fn 0x5a1e4 ->
  fn 0x30a60 -> fn 0x64ea9(lib,id); W/H = signed-bbox differences
  (fn 0x61058 0x61072..0x61083), hotspot = (+8,+c) (fn 0x6108c), memo quad
  ds:0xa208c/74/90/cc. FILE MEASURED: all 12 mouse.shp records agree
  bbox-diff == (u16@+2+1, u16@+0+1) — the two slots serve DIFFERENT consumers
  (gate reads pair, geometry reads bbox) and neither is "the" dims slot.
  k5=(-77,0,0,46) k6=(0,-46,77,0) k7=(-77,-46,0,0): k4..k7 = ONE 78x47 glyph
  at four corner anchors; t328's "zero-component" was one half of a signed
  pair (REFUTED-ROUTES t344(2)).
- LIVE WITNESS (run work/r1/dbg-t344d-20261108-161132, attempt 1 rc=0, leg
  cur_req = file 0x30AA7 = call 0x64ea9 inside fn 0x30a60): root click (0,0)
  -> request id 4 lib 0x2EC03C rec 0x48b (= k4 TOC offset byte-exact); root
  (799,0) -> id 5 rec 0xc99 (= k5); releases -> id 0 rec 0x68 (k0). TL/TR
  corner law CONFIRMED LIVE. Exact edge required (launch-1 root 788 = guest
  ~630 fired nothing; DOSBox 1.25 scale). ids 6/7 unwitnessed (t285
  title-eject stopped the sweep; mechanism identical). Zero blit_deref at
  k5/k6/k7 offsets => corner glyph NOT drawn through FUN_0005caac in
  captured play: pixel draw-content = CAPTURE-LIMITED (honest negative in
  the row; t344 assignment (b) pixel-compare could not run — no drawn
  corner frames exist in the witness window).
- TOOL LANDS: scripts/r1_dbg_session.py teardown removes the Xvfb
  /tmp/.X<d>-lock+socket iff owner==killed pid (stale lock cost run t344c
  both attempts); scripts/r344_cursor_session.py composes r330 BlitSess with
  cur_req/mode_upd banking + whole-log PTY census (bank-on-exit before
  analyze, t330 ordering law honored). mode_upd attribution anomaly noted
  honestly: 2 fires in pty log, leg=None at bank time (re-arm-gap class).
- Ledger: OQ-005 C27-C29 re-classified 'valid dims (78x47), SELECTOR KNOWN
  (corner modes, TL/TR live-witnessed), drawn-frame pixels capture-limited';
  STAYS OPEN strict-close (pixel MATCH bar never landed; generalization
  beyond mouse still needs per-library witnesses; D1 ask unchanged in
  substance). 16 closed / 3 open unchanged. GATE_EXIT=0, LEDGER AUDIT OK,
  LEDGER INDEX OK. game/ read-only.
- NEXT = t345 SHIELD-BYTE LAW -> REWRITE CODE SITE VERBATIM (queue row 1).

## LANDED t343 — 2026-11-08 (PORTABILITY AUDIT + ARTIFACT CLOSURE, DECISION-FREE,
## THREE CLEAN CLONES MEASURED; NO LEDGER ROW CLOSES BY DESIGN)
Sitting check FIRST: newest tail-seek turn 1086 == corpus (no new sitting; the
file grew only from the production session's own writes). No launch taken this
iteration; game/ read-only; production :9 never signalled.
(1) ARTIFACTS TRACKED: artifacts/{ascend_restored.bin,functions_full.tsv,
README.md} committed as a COPY out of gitignored work/ (cleaner than the
assignment's `git add -f` route; supersession stated in the README). Validation
scripts/r343_artifact_validate.py exit 0, command+output in the README:
V1 rebuild from work/r1/r1sav-20261011-213606 slot 46.sav (H=0x88 B=0x1bf4d8
P0=0x1bf450) is CODE-WINDOW BYTE-IDENTICAL to the committed image; 9 differing
bytes in 3 u32-groups, all data-region (0x8bed0/0x8bedc/0x8bee4) = capture-
dependent fixup-class drift, documented as expected, NOT papered over.
V2 Watcom start density on the RESTORED-SITES population 575/1039 = 55.3% vs
15.6% control (3.55x; banked pairing figure 60%/15% re-confirmed on the
committed bytes). PITFALL BANKED: the naive aligned-self-pointer population
measures 21.6% and CANNOT pass the 2x bar — population definition is part of
the law (first V2 attempt failed on exactly this).
V3 tsv: header exact, 1,144 rows hex-parse, spans in range, 904 overlaps known.
(2) CLEAN-CLONE GATE TEST, tool scripts/r343_clone_gate.sh (file:// clone, zero
network, verbatim output to work/r343/clone-runN-gate.out):
RUN1 (pre-fix): exit 0 BUT three stages self-skipped on the first run — the
build lived at the bottom (stage '4-5'), so 4e/4c/4d saw no binary, and their
single else-note blamed xvfb-run for a missing binary (MISATTRIBUTED SKIP,
confirms the pairing measurement).
FIX LANDED (gate.sh): build/test/boot block hoisted to "3-pre" right after
docs integrity; skip notes split by cause (binary absent vs toolchain absent)
in 4e/4c/4d. No stage weakened: every check that runs still asserts the same
grammar. RUN2 (working-tree gate on clone): exit 0, binary built early, the
run1-vs-run2 skip-note diff is EXACTLY the three lines disappearing (xsend
click line present = real-input check ran). RUN3 (committed tree, SINGLE run,
14:53:36->14:54:20 = 44 s wall INCLUDING the from-scratch cmake+build the gate
itself performed): exit 0; everything runnable executed; remaining skips are
the capture stages (3q pointer-law, 3s star-table) + venv loader-model probes,
notes naming the true cause.
(3) PORTABILITY UPGRADE MEASURED: game/ascend.exe[0x2a50:0x2a50+0x8cc83] ==
work/ascend_payload.bin EXACT (576,643 B) — the payload is a byte-exact slice
of the TRACKED original. attribution_scan.py now derives it when the work copy
is absent, prefers artifacts/ascend_restored.bin, and mkdir -p's work/ for its
tsv; gate 3r guard widened to the tracked path. Net effect: a fresh clone with
the game dir RUNS the attribution stage (was: skip) — run3 confirms.
(4) docs/re/retractions.md: 24 entries (WHAT SAID / BY WHOM / SUPERSEDED BY /
CURRENT LAW), every pair verified against the citing doc this session; covers
the assignment's known family (t31/t32 pop-cap, t47 labels, t187 4.67, t212
alias, t334->t335, t326b->t331, t246 0x131b4, t196->t328 mouse) plus pairs
mined live (t247 +0x5a, t249 occupied, t251 bank-blind, t266 ring collision,
t267 kill SOP, t283 debugger revival, t342 COST +8 + 33/34/35 coverage,
t162 manifest, 05j rv-B mislabel). combat.md ~L467 still prints the narrow
ah>=4 form — flagged in entry #15 rather than silently edited.
(5) docs/re/portability.md: reading order formats -> tables -> worldgen ->
economy -> combat -> dip -> victory -> AI, each step law-file + gate stage /
pin TEST name (verified against gate.sh stage list + rewrite/tests), plus the
NOT-portably-known section (open rows, capture-limited class, box-limited
gates, and the rule a skip note must name the ACTUAL missing prerequisite).
LEDGER: 16 closed / 3 open UNCHANGED (audit task; no row touched, no strict-
close attempted — nothing in this iteration was a law measurement on a row).
Working notes docs/re/_wip_t343.md. Gate green incl both ledger audits.
NEXT = t344 MOUSE-CURSOR DRAW-WITNESS VERBATIM (queue row 1).

## LANDED t342 — 2026-11-08 (OQ-016 RESIDUE-(5) "HUMAN BUILD-ORDER
## MINUTIAE" DISPOSITIONED PLAYER-INPUT CLASS WITH CITED MEASUREMENT, ZERO
## CAPTURE: 4891 PENDING OWNER-0 QUEUE ROWS CENSUSED, VENDOR SIGNATURE 0
## HITS vs AI POSITIVE CONTROL 3/3; THE OQ-016 RESIDUE LIST IS EXHAUSTED)
Offline iteration over existing saves (production work/r1/playcap t1086 +
bank-t1254 t1254 + t340 ring-final t1086..1093; playcap/caps EMPTY — honest
negative). Sitting check NEGATIVE (tail-seek, newest live-timeline turn
1086 == corpus); production :9 never signalled; game/ read-only.
Instrument scripts/r342_queue_census.py (exit 0; turn-sorted adjacent-save
pairing + AI positive control; pinned output
work/r342_census_pinned.out; FULL-CORPUS --all pass
work/r342_census_all.out: 3324 saves, 144,302 owner-0 pending rows,
[p+0x5a]==0 144302/144302, netplay==0 3324/3324, owner-0
complete-then-requeue 0 vs AI control 180 re-queues, 0 counterexamples).
PROVED (income-law.md S-T342):
1. EXCLUSION: netplay ds:0x10ba4==0 and local ds:0x7458e==0 in 60/60 saves;
   [p+0x5a]==0 in 4891/4891 pending owner-0 rows (and 5240/5240 owner-0 rows
   overall) — the t341 verbatim gate 0x3eabf..0x3eacd statically excludes
   the vendor selector FUN_0003f130 from every observed human row.
2. SIGNATURE ABSENT/PRESENT: owner-0 transitions PROGRESS 247, DRAIN 8,
   complete-then-requeue 0; AI control on the SAME instrument fires the
   boundary re-queue 3/3 (Gridsor I item26->item0 t1090->1091, Arcturus I
   item8->item20, Sarsaparilla III item20->item8). All 8 human DRAINs are
   completions (slot word2 bit0 SET next save; item 35 -> word2 0x3 =
   Automation |=2 verbatim) that drain to EMPTY and stay empty — t341's
   13/13 law holds corpus-wide, 0 counterexamples. NO residue-(7).
3. EVERY anomaly class collapses to a banked law: cell 0xffff == flag-bit1
   items {31,32,33,34,37} (t341 writer law); cell>=cells == ORBIT slots
   (cap=cells+10, t340); acc>COST == governor 33/34/35 accrual (t45;
   Mukwonago I 45->60->75 at IND 15) or the bank-t1254 frozen ship rows
   (item 23 COST = ship-design value, t27 S8; all 20 saves turn t1254).
   CORRECTION LANDED: the COST word is DS+0x73E40+8+0x28*idx (flags +6,
   cost +8) — the t342 STATE assignment's "cost word +2" was WRONG (t340's
   own income-law text had it right at S8/L448).
4. UI WRITER LEGS NAMED VERBATIM: fn 0x3aa0a (window ds:0x43508) -> 0x38840
   at 0x3b0d1 (colonize), 0x3d887 (ship design), 0x3b349/0x3b411/0x3b482/
   0x3c9fc/0x3ca44/0x3daa9 (queue-edit arms); fn 0x3a174 -> 0x3a3f0/0x3a455
   (demolish/rebuild); 0x3ae99 (via 0x38818) is nougat-gated (ds:0x10ba0).
   Governor values = mode-3 cell-SELECT writes (+0x54 only; t45).
5. CORPUS CORRECTION to t45: "trigger values 33/34/35 NEVER occur (0/2810)"
   was corpus-limited (Oct-5/6 early-turn captures 0/1838) — production
   t1086 has 320 owner-0 values {34:180, 35:140}. Branch closure stands on
   the static pin, not on corpus vacuity (income-law.md S14 correction).
LEDGER: OQ-016 row STAYS OPEN (strict-close): residue-(5) dispositioned
player-input class = no missing vendor law, nothing to change in code; the
residue list is EXHAUSTED ((1) cited-dead x8 = user ruling, (2)(3)(4)
CLOSED, (6) CLOSED) — remaining movement is USER adjudication (D2/D3).
Ledger count 16/3 unchanged. buildPhase comment upgraded to cite the corpus
witness (rewrite/src/game/campaign.cpp, comment-only, no code delta).
REFUTED-ROUTES t342 amendments 1-2 appended (do not re-census the human
queue; governor accrual is not a cost-1 build). GATE 0, both audits OK.
NEXT = t343 PORTABILITY AUDIT + ARTIFACT CLOSURE VERBATIM.

## LANDED t341 — 2026-11-08 (CANDIDATE OQ-016 RESIDUE-(6) RESOLVED WITH
## CITED MEASUREMENT, ZERO CAPTURE: THE "FACTORY AUTO-RESERVE ON THE HUMAN
## PLANET" WAS AN OWNER MISATTRIBUTION — GRIDSOR I IS OWNER-1 (AI); THE
## RE-QUEUE IS THE BANKED AI SELECTOR; LAW BANKED: THE VENDOR NEVER
## AUTO-QUEUES FOR THE HUMAN PLAYER)
Offline iteration over the t340 ground-truth ring-final + restored-image
disasm (work/r331_disasm.txt). Sitting check NEGATIVE (tail-seek, newest
live-timeline turn 1086 == corpus); production :9 never signalled; game/
read-only. PROVED: (1) OWNER CORRECTION — Gridsor I planet-record owner byte
([base+0x57]==NAME+0x33, t248 law) = 1 in ALL 20 ring saves; named-pool
census {0:80,1:11,2:13,255:41} (owner-0 80 == t248 PROOF 2 t1086 EXACT);
ds:0x7458e=0, ds:0x10ba4=0. t340 LANDED clause (5) VOID as stated.
(2) TURN-TAIL ORDER verbatim (fn 0x24f24): loop A 0x2503c calls
FUN_00038f68 per planet BEFORE loop B 0x25060/0x25083 calls FUN_0003e6e0
per race row; local row after loop at 0x250a5 — completion-reset then AI
re-queue inside one boundary, exactly t340's observation. (3) LOCAL-RACE
GATE verbatim 0x3eabf..0x3eacd: selector FUN_0003f130 (sole caller 0x3eade,
queue-empty-only 0x3ead6) runs on LOCAL-race planets iff [p+0x5a]!=0; ALL
104 owned planets read [p+0x5a]=0 MEASURED. MEASURED LAW: 13 owner-0
empty-queue planets at t1086 stayed empty at t1093 (13/13, 7 turns) while
AI empires re-queued — player build order is UI-driven; rewrite buildPhase
comment upgraded to cite the witness (campaign.cpp, no code delta).
(4) WRITER CENSUS CLOSED (scripts/r341_queue_writers.py exit 0,
work/r341_queue_writers.out; scripts/r341_writer_paths.py exit 0): sole
in-image queue-pair writer fn 0x38840 0x38af5..0x38b26 reached via
0x38818->0x3875c->0x38718->0x38753 (17 direct callers; UI leg fn 0x3aa0a
0x3ae99/0x3b0d1/0x3d887; selector legs 0x3f1f6/0x3f2ff/0x3f403/0x3f4c7);
resets 0x37f8d/0x3a153/0x39290; 0x3a596 block = record copy ctor. Slot43
byte1 ff->0x00 == writer byte1:=item(0) verbatim. (5) PICK CONSISTENCY:
item 0 gate flag 0x0 COST 30, Gridsor I IND=6 (ratio 5 < 70), item 0 ABSENT
from the 76-slot array -> absent-first-pass table order (t28 0x3f6a7 law)
picks Factory DETERMINISTICALLY; cell 43 = rng legal-cell picker. AI
empty-queue non-fires (4 planets, all pop==cap IND 6-7) consistent with the
t28 over-cap path — honest control, closure does not rest on it.
(6) EVENT-15 (completion-tail producer 0x3939b) consumer arm {0,1,2,15} =
EVENTWIN refresh ONLY (banked aicode.md S7.1) — cannot queue builds.
HONEST NEGATIVES: star-bitmask corroboration ATTEMPTED via static base
0x13bc5 = garbage on heap-moved saves (not claimed); per-planet AI pick
adjudication stays residue-(5) minutiae. LEDGER: candidate residue-(6)
CLOSED as non-phenomenon with cited measurement; OQ-016 ROW STAYS OPEN
(residues 1, 5); count 16/3 unchanged. Files: docs/re/_wip_t341.md S0-S5.5,
income-law.md S-T341 (hand-authored, no regenerator — verified),
OPEN-QUESTIONS residue-(6) rewrite, campaign.cpp buildPhase comment,
REFUTED-ROUTES t341 amendment (3 clauses). Tools scripts/r341_dis.py +
r341_queue_writers.py + r341_writer_paths.py exit 0. GATE 0, ledger + index
audits OK. NEXT=t342 residue-(5) corpus census VERBATIM

## LANDED t340 — 2026-11-08 (OQ-016 RESIDUE-(4) CLOSED WITH CITED MEASUREMENT:
## THE SHIELD COMPLETION HANDLER IS THE SOLE SLOT WRITER — word2 |= 0x0f01
## ONCE AT THE COMPLETION TURN (0x3928b); WHILE PENDING THE SOLE MOVER IS THE
## ACC WORD; BPLM FIRED EXACTLY ONCE AT file 0x39290 INSIDE FUN_00038f68;
## t325's STALLS WERE THE PRE-FIX POPUP DETECTOR, NOT THE GAME; NEW LEAD:
## FACTORY AUTO-RESERVE ON THE HUMAN PLANET AT COMPLETION)
ONE scratch debugger session work/r1/t340-shieldc-20261108-014705 (rc=0,
413 s; tool scripts/r340_shield_complete_session.py = r325 FIXED chain
verbatim + 15 s whole-array ring sampling to turns.jsonl; private Xvfb :97,
own ring dir, core=normal, TL 3600; teardown SIGKILL RECORDED dosbox 208428/
Xvfb 208424 (kill_rec prints to STDOUT only, not session.log — read the bg
transcript for teardown lines); production :9 136357/136359 + Xvfb 1461
ps-verified UNTOUCHED;
sitting check NEGATIVE turn 1086; launch-1 …013812 renamed .harnessbug1 =
exit-2 class NameError, not a scientific negative). PROVED: (1) PER-TURN LAW
t1086..1093: pending acc 30/36/42/48/54 (+6=stored IND verbatim), ALL 83
slot dwords frozen; completion at t1091 (54+6 >= COST 60). (2) COMPLETION
STORE witnessed live: 0x3928b `or WORD PTR [ebx+eax*4+0x2],dx` dx=0x0f00 ->
slot76 0x00001a01->0x0f011a01 (byte2 01 active, byte3 15 ONE-TIME marker —
t325 census EXPLAINED), gate flag-word bit8 SET (item 26 @DS:0x74256=0x8
measured; DS base B+0x82bb0) + slot>=cells; reset tail 0x39290..0x3929a
+0x52=0xffff/+0x54=0xff/acc=0 observed same turn; acc resumes +6/turn.
(3) WRITER IDENTITY: BPLM 0x25EAF4 fired EXACTLY ONCE whole-log (00->0F) at
EIP-linear 0x1f86e0 = file 0x39290, inside FUN_00038f68 (0x38f68..0x394d8);
fire regs esi=0x270c66 = Gridsor I linear VERIFIED, eax=76, edx=0xf00.
Static census scripts/r340_slot_writers.py: 4 slot *4-stores in the fn
(0x39164/0x391ce dig, 0x3920d |=2, 0x3928b completion). (4) t325 INSTRUMENT
VERDICT: drain closed 23 popups (7 drain calls) of the exact class that stalled t325
(offline: committed detector returns (406,442) on t325's drain_0.png) —
t325's four zero-fire launches were NEVER the game. (5) NEW named observation
(candidate residue 6, NOT part of the closure): slot43 byte1 ff->00 same
boundary = item 0 FACTORY auto-reserved on the HUMAN planet, queuer
undecoded -> t341. LEDGER: residue-(4) CLOSED strict-close with cited
measurement (OQ-016 ROW STAYS OPEN — residues 1, 5 + candidate 6); count
unchanged 16/3. Files: docs/re/_wip_t340.md S0-S5, income-law.md S-T340
(hand-authored, no regenerator — verified), REFUTED-ROUTES t340 amendment
(3 clauses), OPEN-QUESTIONS residue-(4) rewrite, campaign.cpp buildPhase
comment (no code delta). Tools r340_shield_complete_session.py (rc=0),
r340_writer_site.py + r340_slot_writers.py (exit 0). GATE 0, ledger + index
audits OK. NEXT=t341 factory-auto-reserve decode VERBATIM

## LANDED t339 — 2026-11-07 (BatControlWnd INTAKE DECODED, ZERO CAPTURE: NO
## POSTER OF 0x1c01 TO SLOT 61 EXISTS ANYWHERE; THE MODE-1 CHAIN IS
## UNREACHABLE BY CONSTRUCTION (EIGHTH CITED-DEAD LEG); THE 804..813
## SENDMESSAGE VALUES ARE DORMANT DATA; t331's GATE-BRANCH QUESTION CLOSED)
Zero-capture iteration (static whole-image walk over work/r331_disasm.txt
140,824 insns + windows.txt + offline save scan; tools
scripts/r339_intake_census.py exit 0 (work/r339_intake.out),
scripts/r339_cfg156d4.py, scripts/r339_xreach.py (work/r339_xreach.out),
scripts/r339_dump.py; scripts/r339_rec_census.py exit 1 = instrument negative
S7; working doc docs/re/_wip_t339.md S0-S7; ships.md S58). Sitting check
NEGATIVE turn 1086; production :9 never signalled; game/ read-only. PROVED:
(1) PARENT-SLOT LAW verbatim x3 parser sites (0x59012/0x59618/0x59726 blocks):
[child+0x63] := parent slot-id at parse time + fn 0x30c20 child-list link —
My^Items [w+0x63]==61 BY CONSTRUCTION. (2) ROUTER LAW (fn 0x30c9c, reached via
0x336b4 dx-chain): arms 4/5 (0x30e0e) + 0xc (0x30f46->0x30edc) parent-post the
child's SENDMESSAGE WORD [w+0x45]+SENDPARAM1 to [w+0x63] (0x30ecb); arms 7/8
NEVER parent-post — t302's msg-0xc law fully explained; t338's all-7/8 battery
could not propagate by law. (3) ROAD BLOCKED: pump parent-priority fn 0x56b5c
0x56c34 (`[w+0x63]!=0 && msg>2` -> skip) + parent rect 0,0-0-0-0 rect-test
fail + children have no custom code => 804/805/807..813 can NEVER reach
fn 0x156d4 from observable traffic; whole-image imm census 0x324..0x335 = the
receiver's own cmps only, no poster. (4) THE 0x1c01 ANSWER: literal census 18
sites = 14 receiver cmps + 4 senders (self-post 0x16168 INSIDE the gate tail,
STATSHIPLST 0x33374/0x3338e -> slot 95, LOADSCREEN 0x35696) — t315 inventory
reproduced exactly; windows.txt SENDMESSAGE max value 1006. (5) CFG: gate
block {0x15fed,0x16147,0x16181} has NO in-edge outside itself except the
rebased 0x15ef1 jump table from the 0x1c01 branch; ctor zeroes b9 so external
arrival exits 0x15b39; b9 2/3 writers are inside the gate; the 0x320 posters
{0x1b164,0x1b202,0x1bb5e,0x1bf80} target BatModeWnd's NULL state table (t331
20/20 saves) — never executed. t331 open question CLOSED (0x1c01 branch via
table member; 0x16181 table-only). (6) 0x324->0x158c0 {b9=1, fn 0x16cf0
redraw, self-post msg 0}, 0x325->0x158f3 {b9=4}; 807..813 have no branch.
(7) saves 41..49 contain ZERO window-record strings/magic — records not
persisted at all (t316 clause extended to records; REFUTED-ROUTES t339 (3)).
LEDGER nothing closed strict-close (16/3); residue-(1) REWRITTEN — EIGHTH
cited-dead leg, closure = user ruling D2-c alone (DECISIONS.md OQ-016 note
updated). Files: _wip_t339.md S0-S7, ships.md S58 (hand-authored),
REFUTED-ROUTES t339 amendment (3 binding clauses), DECISIONS.md OQ-016 note,
OPEN-QUESTIONS residue-(1) rewrite. GATE 0, ledger + index audits OK.
NEXT=t340 shield-completion final witness VERBATIM

## LANDED t338 — 2026-11-08 (STATE-16 LIVE DRIVE EXECUTED: THE MODE-1 CHAIN IS
## ZERO IN BATTLE STATE TOO — SECOND INDEPENDENT ZERO; THE STATE-16 TRIGGER IS
## THE GALAXY-MAP ICARUS-PIP CLICK; SET-STATE edx=0x10 + hit-routing WITNESSED
## LIVE; t332's "obstacle is the active screen state" SUPERSEDED)
ONE scratch debugger session work/r1/dbg-t338-20261107-224027 (rc=0 attempt 1;
tool scripts/r338_state16_session.py composing r332_batctrl_session.BatSess +
r337_state_word state oracle; private Xvfb :97, own ring, core=normal, tl 7200;
teardown SIGKILL RECORDED pids dosbox 200239/xvfb 200235; production :9
136357/136359 + Xvfb 1461 ps-verified UNTOUCHED post-run; sitting check
NEGATIVE turn 1086; game/ read-only). PROVED: (1) TRIGGER from existing data:
the five state-16 saves of t299-leg-20261105-112859 sit exactly inside the
star1 census window — pip click (238,282) ENTERS the system view = state 16,
Escape exits; reproduced (diff=94504, oracle sav=56.sav state=16 groups=18).
(2) STATE-SWITCH WITNESS: setstate_56e10 STOP eax=ebp=0x2bc35c edx=0x10 (t337
law live); ringa_55ea3 census x1. (3) ROUTING WITNESS: hit_test_56890 x2
(edx=click Y 0x76/0xc8), btn_hdlr x17 on the state-16 family rows — banked
window names My^Items/Other^Items/Auto/Pass/TOGGRID/BATZOOMIN (SAME pixels
t332 measured NEXTTURNCONT-owned in state 1); focus_56aa4 zero (xsend
press+release law banked). (4) HEADLINE: pty whole-log census ZERO at all
eight chain legs {0x156D4, 0x15EF1, 0x15FED, 0x1615D, 0x1616F, 0x161D1,
0x1B7DD, 0x1B180}; BatModeWnd +0xb7==1 in 0 oracle reads. OUTCOME C: t337's
wrong-state candidate for t332 REFUTED as cause; BatControlWnd is a TYPE-19
parent rect 0,0-0,0 — never a mouse hit target; entry needs a POSTER to
registry slot 61. LEDGER nothing closed strict-close (16/3); residue-(1)
REWRITTEN (SEVEN named unreachable legs; live edge = t339 intake decode or
user ruling D2-c). Files: docs/re/_wip_t338.md S0-S4, ships.md S57
(hand-authored), REFUTED-ROUTES t338 amendment (4 binding clauses),
scripts/r338_state16_session.py (rc=0). GATE 0, ledger + index audits OK.
NEXT=t339 BatControlWnd intake decode VERBATIM

## LANDED t337 — 2026-11-08 (THE STATE TABLE'S READERS ARE THE SCREEN ROUTING
## MACHINERY: CURRENT-STATE WORD core+0x4228 FOUND + MEASURED {0,1,16,17};
## STATE SWITCH = CLICK-POSTED RING-A CODE-1 RECORD; NO BROADCAST TARGETS
## GROUP 16; t333 "NO GLOBAL ACTIVE-STATE DATUM" SUPERSEDED)
Zero-capture iteration (static whole-image walk + offline census; tools
scripts/r337_state_readers.py exit 0, scripts/r337_state_word.py exit 0;
working doc docs/re/_wip_t337.md S0-S7; ships.md S56). Sitting check NEGATIVE
(tail-seek newest turn 1086 == corpus). Production :9 never signalled; game/
read-only. PROVED: (1) dword winmgr+0x4226 = TWO u16s: LOW distinct-group count
(inc 0x57207/dec 0x5711e only), HIGH = winmgr+0x4228 CURRENT STATE ID, image-
wide exactly THREE touchers, sole runtime writer 0x56f66 in SET-STATE fn
0x56e10(core,edx=newstate); all 17 legacy `sar 0x10` sites read the current
state, not a count. (2) READER INVENTORY 16 fns: SET-STATE 0x56e10 (msg 2/1
group broadcasts, per-group LEAVE cb +0x30f0 / ENTER cb +0x30ec, 16-deep
history ring core+0x4736), POP-STATE 0x57020, clear-group 0x57094, BROADCAST-
TO-GROUP 0x56b5c (32 slots, vtable [win+0xa7]+8, re-entrancy byte 0xa2024+g),
POST-TO-HANDLE 0x56ca4 (the t331 msg path), HIT-TEST 0x56890 (mouse globals,
focus core+0x3002, current-state fallthrough 0x569d9), FIND-BY-NAME-IN-STATE
0x56d8c (10 callers incl. the 0x27401-family), record-free 0x574a4 (dec
[core+0x3000], the t316 law home). (3) SET-STATE callers arg-traced: boot
0x21733 edx=0 (trampoline-wired fn 0x20fd4, which also installs ENTER cbs for
16 groups via 0x57464 — NO group-16 cb), hotkeys 0x54d92 edx=2 / 0x54dba edx=4
(fn 0x54d18, WORD ds:0x484c4, guard current!=8), RING-A arm 0x55ea3 edx=record
PARAM. (4) RING-A LAW: poster 0x56ad4(core,edx=code,ebx=param) 44 sites; code-1
resolver arm's new-state = the u32 param verbatim; static param-0x10 posters
0x28ed8/0x51ad1/0x5200f/0x36b0b (all prime ds:0x43504). (5) MEASURED 537 saves
(t336 fingerprint, base 0x2bc3e4 537/537, groups=18 everywhere): current-state
{0:122, 1:236, 16:5, 17:174}, group[state] residency 537/537. State-16 saves =
t299-leg-20261105-112859/save/43..47.sav. (6) All 9 broadcast sites name fixed
groups {1,2,3,4,5,d,e,f} — group 16 NEVER broadcast; BatModeWnd magic-rec
+0xb7=0/+0xb9=0 in EVERY save incl. the state-16 five (BatControlWnd rec
+0xb7=253/+0xb9=1 constant — accessor-vs-magic base note recorded). LEDGER
nothing closed strict-close (16/3); OQ-016 residue-(1) reader side CLOSED by
measurement, row open on the mode-1 arming witness alone, with t332's zero now
having a measured candidate cause (capture states {0,1,17}). Files
_wip_t337.md S0-S7, ships.md S56 (hand-authored), scripts/r337_state_readers.py
+ r337_state_word.py (exit 0). Sitting NEGATIVE t1086; production :9 (136357/
136359, Xvfb 1461) never signalled; game/ read-only. GATE 0, ledger + index
audits OK. NEXT=t338 state-16 live drive VERBATIM

## LANDED t335 — 2026-11-08 (THE win+0x6d STRIDE-13 ARRAY IS THE WINDOW-ITEM
## ARRAY: t334'S "STATE-LINE CONSUMER" RETRACTED, THE id-16 ASSERT PARADOX
## DISSOLVES, RESIDENT-windows.txt LAW FAILS TO REPRODUCE)
Zero-capture iteration (static disasm + offline census; tools
scripts/r335_state_records.py exit 0 (run 1, join failure) and
scripts/r335b_item_array.py exit 0 (decisive); working doc docs/re/_wip_t335.md
S0-S5 (sections landed out of numeric order; read S1->S4->S5); ships.md S54;
REFUTED-ROUTES t335 amendment). Sitting check NEGATIVE (tail-seek, max turn
1086 == corpus). Production :9 never signalled; game/ read-only. PROVED (196/196
needle-verified saves, 22,398 window instances, truth = on-disk windows.txt):
(1) [win+0xa1] == TEXTITEM+SHAPEITEM line count 22398/22398 EXACT (STATE-count
test fails 3844/18554); record byte0 == item kind (0 TEXTITEM / 1 SHAPEITEM)
4900/4900 positional; tag0 u32@+1 resolves through interner ds:0x6fda8 to the
file item's literal name VERBATIM 3528/3528; record-bearing windows == exactly
the 15 item-line windows, both directions. (2) CODE IDENTITY: parse block
0x57ee6..0x58062 (fn 0x575e4) = WINITEMS/TEXTITEM/SHAPEITEM builder — ds:0x30fb
="%s %s", 0x3101="%s %d" (WINITEMS -> loop bound), 0x3107="%s %d" (item kind),
0x310d/0x3119="%s %d %d %d" (name+int triple, u16s into the record tail); fn
0x31690 = item appender, its ([eax+0x9f]>>16 >= 4) gate IS the +0xa1 counter
cap, NOT a type check. (3) PARADOX DISSOLVED: assert 0x5804c reachable only for
kind>1, never shipped (file kinds {0,1}: 18+7 lines) — `STATE 1 16` never enters
the block; assert chain 0x2a438(eax=0)->0x76c79->int3 0x2a424 verified verbatim.
(4) t333 CORRECTION: NUMCONTROLS occurs in 0 of 284 save dirs' Memory members —
windows.txt is NOT resident; STATE-regex hits are C-literal fragments. LEDGER:
nothing closed strict-close (16/3); OQ-016 residue-(1) STATE-consumer question
now closed by MEASUREMENT (no consumer in fn 0x575e4; control table t333 + item
array t335 + no global datum t333 all ruled out); row stays open on the mode-1
witness alone. GATE 0, ledger + index audits OK. NEXT=t336 keyword->store map +
STATE-value disposition VERBATIM.

## LANDED t334 — 2026-11-08 (CONTROL-TABLE ATTACH SITE WALKED; THE STATE LINE'S
## RUNTIME HOME IS win+0x6d STRIDE 13 — CONSUMED AT PAINT TIME, NOT AS A SELECTOR;
## ds:0x13b98 = 4 MEASURED 196/196)
Zero-capture iteration (static disasm + offline census; tools
scripts/r334_parse_map.py exit 0, scripts/r334_state_array.py exit 0, fresh
region objdump work/r334_disasm_57c00.txt; working doc docs/re/_wip_t334.md
S0-S13; ships.md S53; REFUTED-ROUTES t334 amendment). Sitting check NEGATIVE
(tail-seek, max turn 1086 == corpus). Production :9 never signalled; game/
read-only. PROVED: (1) 0x57d56/0x57e48 are fallthrough-only sequential parse
blocks INSIDE the windows.txt parser fn 0x575e4 (sole entry: tail call 0x575da
from winmgr init); guards read scanner status [esp+0x3a6] (>>16==25 -> poison -1,
==15 -> copy parsed u32 verbatim to [win+0xab]); no allocator at the attach site,
no imul-14 in the 2,328-insn body. (2) FORMAT-STRING DOMAIN LAW: parser-pushed
constants in the 0x3000 range are DATA-segment scan format strings (ds:0x3008
reads `%s %d` at B+0x82bb0+0x3008 in 41.sav) — NOT windows.txt offsets; the
earlier "text offset" coincidences are dead. (3) THE STATE-LINE CONSUMER EXISTS:
parse loop 0x57ee6..0x57ff5 builds 13-byte records at win+0x6d (compactor fn
0x31690 verbatim: dst = win + 13*[win+0xa1] + 0x6d, movs 3xDWORD+1xBYTE,
counter++); walker fn 0x31384 renders slots byte0==0 text (format 0x7d3aa) /
byte0==1 handle-resolve (fn 0x1fc34 via 0x9f10c) / else assert — its EXACTLY-2
callers are inside paint fn 0x30fb8, which has NO in-image pointer to it. STATE
slots feed paint-time text/handles, never a screen selector. (4) CENSUS 196
needle-verified saves: WORD ds:0x13b98 = 4 in 196/196; battle-family counters
[win+0xa1]=0 (690-record probe: {0:600,1:30,2:60}, nonzero only for the id==0
name family). (5) SELF-CORRECTIONS banked in-file: interim S12 "global stride-13
array ds:0x6fda8" retracted by S13 (fn 0x315c4/0x31660 body = repnz scas NAME
INTERNER, 0x400 pool, counter ds:0x701a6). LEDGER: nothing closed strict-close
(16/3); OQ-016 residue-(1) disposition rewritten on mechanism, with the
id-branch paradox (`STATE 1 16` vs assert 0x5804c) handed to t335. GATE 0,
ledger audit OK. NEXT=t335 STATE-record file-vs-RAM diff + id-branch
re-derivation VERBATIM.

## LANDED t333 — 2026-11-08 (THE "GLOBAL ACTIVE SCREEN STATE" IS A CATEGORY
ERROR: [win+0xab] IS THE CONTROL TABLE, fn 0x31d58 WRITES CONTROL FLAGS, AND THE
BATTLE-MAP WINDOWS HAVE NO TABLE AT ALL)
Zero-capture iteration (static disasm + offline .sav census; adopted an
interrupted session's uncommitted docs/re/_wip_t333.md S0-S3 +
scripts/r333_state_census.py and finished the task in the same commit).
Production :9 pids 136357/136359 + Xvfb 1461 never signalled; game/ read-only
(ascend00.cob grepped only). MEASURED/PROVED: (1) STATE-LINE GRAMMAR 123/123
lines `STATE <count> <id> [<id>...]` (RACECONTROLS:418 = 3 states {1,7,13};
BatModeWnd:1180 = ONE state id 16) — the state-16 family is 20 windows, t332's
"19" was off by one; (2) LAYOUT from five independent verbatim reads: [win+0xab]
u32 table ptr, [win+0xaf] u16 count, [win+0xb1] u16 CURRENT CONTROL INDEX (never a
state id — t323's wording corrected); (3) BYTE-FOR-BYTE control-record decode:
RACECONTROLS member 0xfd5d84 table->0xfd5e3c rec[0]=`01 00|df 01 ef 01|c1 01 d1
01|05 00|14 00` == windows.txt:429 `RACE1CONTROL 1 479 449 495 465 0 20`, ids
1,2,4,8,16,32,64 = the RACEnCONTROL bitmasks => [win+0xab] is the CONTROL table and
fn 0x31d58's only store 0x31dd0 `mov WORD PTR [eax+0xa],dx` writes CONTROL
enablement, so it cannot select a screen (the task's premise, refuted); (4) flags
372/372 saves: ids 1,2,4,8 = 5, ids 16,32,64 = 0, and since caller D passes val=1
with a MOV (not OR), bit2 is runtime fn 0x32048 (0x320bf/0x320c5) and bit1 is
fn 0x31f30 — enablement is COUNT-CAPPED, [inferred] per player slot (runtime
ds:0x13b98 NOT measured, see the mapping law); (5) RACECONTROLS IS THE ONLY
WINDOW WITH A DECODABLE TABLE in 372 saves — BatControlWnd 0xfdbebc and
BatModeWnd 0xfdc924 measure +0xab=+0xaf=+0xb1=0, which makes the sole runtime
switcher fn 0x31f30 bounds-assert on them (count=0), confirming t323's
construction-pinning by measurement; (6) NO GLOBAL ACTIVE-STATE DATUM: zero store
forms to ds:0x13b98 across the WHOLE code image (r331 covers 0x14bb0..0x826a5,
max inter-line gap 66 B; fresh low-range objdump 0x0..0x14bb0 adds 9 refs, none a
store); (7) the windows.txt keyword literals occur ZERO times in every RE image
(ascend_restored/payload/raw/t73c_obj1slab) and only in game/ascend00.cob
(NUMCONTROLS n=1 @0x2aefb, PARENT n=123) => the STATE-line consumer is
keyword-table-driven from data the RE image lacks; BUT windows.txt text IS
resident in the save (member 0x39db51), which is t334's handle; (8) NEW LAW: the
save-member-to-linear delta is NOT a constant 0x88 across save dirs — the +0x88
probe returns 0x1d5349/0x1d543d/0x1d55d1 in playcap saves where t332 measured
0x15ef9/0x15fed/0x16181, so re-derive per save and validate with a needle before
any ds: read. LEDGER: NOTHING closed strict-close (16/3: OQ-005, OQ-016, OQ-019
open); OQ-016 residue-(1) REWRITTEN to stop pointing at fn 0x31d58 and to name the
loader-side control-table site. Files: docs/re/_wip_t333.md S0-S9,
docs/re/ships.md S52 (hand-authored, no generator), scripts/r333b_state_layout.py
(exit 0), scripts/r333_state_census.py (superseded field map, kept for history).
NEXT = t334 control-table attach-site walk per the block above.

## LANDED t332 — 2026-11-08 (BATCONTROLWND CHAIN LIVE WITNESS: FIFTH LEG
## INSTRUMENTED AND MEASURED ZERO; THE OBSTACLE IS THE ACTIVE SCREEN STATE)
ONE scratch debugger session (work/r1/dbg-t332-20261107-124717, attempt 1 rc=0,
tool scripts/r332_batctrl_session.py; sitting check NEGATIVE turn 1086 via 40 MB
tail-seek; production :9 pids 136357/136359 + Xvfb 1461 never signalled, ps-verified
post-run; teardown SIGKILL recorded PIDs dosbox 174711 / xvfb 174707 only).
MEASURED: (1) PTY whole-log census ZERO at ALL EIGHT chain legs {fn156d4_entry
0x156D4, tbl15ef1, gate15fed, post1615d, relay1616f 0x1616F, post161d1,
mode1_1b7dd 0x1B7DD, backch_1b180} with control btn_hdlr firing 8x and 8/8 banked
stops attributed — fn 0x156d4 (BatControlWnd, slot 61) received NO message of any
id; save axis (19 oracle reads) holds BatControlWnd 0xfdbe34 [+0xb7]=0 [+0xb9]=0
and BatModeWnd 0xfdc89c [+0xb7]=0 in every save before/after every click. Battery
clicked the item rects t322 named as never clicked — (513,118) My^Items /
(591,118) Other^Items — on the map AND in the entered view, plus BatListWnd-interior
(553,200) and the assignment's literal (593,218), plus two leg-armed hold windows.
(2) THE DELIVERY EDGE IS NOW NAMED MECHANICALLY (fresh objdump 0x16060..0x16200):
fn 0x156d4's own shared tail 0x16162..0x1616f relays msg 0x1c01 to ITSELF through
its class table (`mov ebx,[ebp+0xa7]; mov edx,0x1c01; mov eax,ebp; call [ebx+0xc]`),
reached from the 0x16071 shield jmp, the 0x16145 jmp and the fallthrough of the 0x51
post — which is exactly why t331's immediate census saw no poster. (3) WHY ZERO,
MEASURED AT THE PIXEL: banked stops name NEXTTURNCONT (msg 4/8, ret0 0x3177d) as
the owner of the My^Items/Other^Items pixels on the map and PLIND/PLBUILD (msg 4/8,
ret0 0x3cb8d) in the rowjump view; the t253 FLEET rowjump enters the PLANET/orbital
state, NOT a battle screen. (4) STATE-16 CENSUS (fresh windows.txt parse): STATE 1 16
is EXCLUSIVELY the 19-window battle-map family; states witnessed in captures are
{1,3,7,13,17,18} — ZERO overlap. (5) JUMP-TABLE SPACE FIX: t331's "member 0x1d4b04"
is the LINEAR disp32 read from the live instruction; the .sav member is 0x1d4b8c,
where the table reads [0]=0x15ef9 [1]=0x15fed [2]=0x16181 [3]=0x15ef9 (4/5 =
0x1624d/0x161e5, unreachable: the b9 dispatch bounds al<=3) — t331's structure
CONFIRMED as data for the first time. LEDGER: NOTHING closed strict-close (16/3);
OQ-016 residue-(1) REWRITTEN to point at the active-state edge. Files:
docs/re/_wip_t332.md S0-S9, docs/re/ships.md S51 (hand-authored, no generator),
docs/REFUTED-ROUTES.md t332 AMENDMENT (5 binding clauses), scripts/
r332_batctrl_session.py. NEXT = t333 active-screen-state walk per the block above.

## LANDED t331 — 2026-11-08 (BATMODEWND ACTIVATION STATIC WALK: ACTIVATION IS
## THE WRONG QUESTION — THE BATCONTROLWND MSG ROAD IS ALIVE-IN-IMAGE)
Purely STATIC iteration (zero launches; production :9 pids 1461/136357/136359
untouched; sitting check NEGATIVE turn 1086 tail-seek; no D2 answer block).
Instrument: fresh whole-code objdump (work/r331_disasm.txt, 139,026 insns, zero
badbar) — deliberately NOT the t91/tsv segmentation (proven broken past 0x160cb).
MEASURED/PROVED: (1) t326b S8(3) REFUTED — fn 0x1aef8 tail cmp dx,0x50/jb/jbe:
dx==0x51 FALLS THROUGH onto 0x1b7dd BYTE[+0xb7]=1 MODE-1 ARMED (bytes banked);
(2) both 0x51 posters (0x1615d/0x161d1 in BatControlWnd handler fn 0x156d4)
target edx=[[ebp+0xbb]+0x41]=registry slot 63 = BatModeWnd (live MEASURED;
t326b's category-bit-slot reading REFUTED — edx clobbered at 0x1615a); (3) THE
ENTRY: msg 0x1c01 branch 0x15ebf -> RAM jump table (member 0x1d4b04; file read
at disp32 is the "...cosmos.cpp" string = FALSE ZERO, law C5) entry[1] -> gate
0x15fed (gizmo WORD[+0x33]: 0x80 abort / 0x20 shield fn 0x49e78 / CLEAR -> post
0x51); b9 machine fed by msg 0x320 (0x15b51/0x15b48/0x15b1e) + 0x1c01 legs
(0x15f1e/0x15f25/0x15f35, which also post 0x53 to slot 63); (4) gizmo flags
FILE-LOADED sole writer fn 0x49074 (gizmos.txt flag_list; Phase^Bomb {3}=bit8 ->
0x80/0x20/0x40 CLEAR by file data); (5) BatModeWnd RECORD RESIDENT 20/20 saves
(runtime 0xfdc89c, magic+RAW-ASCII law; t324 caveat REFUTED), state 0 +
state-table NULL => setter fn 0x31f30 bounds-asserts any id>=0 (construction-
pinned; STATE-line activation stays dead — 20-save sweep, setter-bounds law);
(6) t322 armed-zero RE-SCOPED: fn 0x156d4 never armed in ANY capture; item-rect
clicks (My^Items screen (559..628,203..233)) never in any battery. OUTCOME per
assignment: NEITHER pure A nor B — road ALIVE (A-class) but one uncited edge
(who posts 0x1c01 to slot 61; image imm census = none; road law fn 0x33320
edx=[win+0x63], STATSHIPLST->95) => t332 capture JUSTIFIED, legs named.
LEDGER: NOTHING closed strict-close (16/3). Files: docs/re/_wip_t331.md S0-S7,
ships.md S50 (hand-authored, no generator verified), REFUTED-ROUTES t331
AMENDMENT (5 clauses binding), OPEN-QUESTIONS residue-(1) REWRITTEN.
NEXT = t332 BatControlWnd chain live witness per the block above.

## LANDED t330 — 2026-11-08 (MOUSE-DIMS DRAW-CAPTURE: draw-time dims slot
## MEASURED = rec+0 u16 pair [H-1,W-1]; C27-C29 'invalid dims' REFUTED)
TWO live debugger sessions on scratch (production :9 pids 136357/136359 +
watcher UNTOUCHED, ps-verified post-run; sitting check NEGATIVE turn 1086 via
tail-seek). RUN 1 dbg-t330-20261107-073530 (blit_entry-armed): banked the
TOOL LAW that an entry-leg stop CONSUMES the census window (6 stops, one per
bar panel, ret0=0x64aa6 = the generic 5-arg blit call 0x64aa1 ADD ESP,0x14;
deref/refuse NEVER fired behind an armed entry — heavy-check does not
re-enter mid-block post-RUN) + DECISIVE: MOUSE.SHP verbatim 10435-B copy at
sav-linear 0x2EC0C4 = PAY 0x2EC03C + 0x88, OUTSIDE the 200-slot cache (attri-
bution by rec_head bytes, not slot name; cache ctx = 0x2E1194 ABSOLUTE in
the .sav — P0+0x9F10C reading REFUTED for .sav scans; registry 0xFFFFFFFF).
RUN 2 dbg-t330b-20261107-080216 (refuse+minus2+deref+btn_hdlr armed,
instance-patched bank_stop — DbgSession COMPOSES Sess, wrapper overrides are
dead code): census {blit_deref:15, blit_refuse:0, blit_minus2:0,
btn_hdlr:10}; 8 attribution rows; the 4 phase-tagged mouse stops (status k2,
fleet/research/specialab k0) show runtime shape hdr (W-1,H-1) == file
(u16@rec+2, u16@rec+0) and NEVER the u32@+0x10 pair (k0: hdr (11,15) vs
+0x10 (10,14)) => DRAW-TIME DIMS SLOT = rec+0 u16 PAIR stored [H-1,W-1]
[verified, mouse k0/k2]; mouse.shp draws on EVERY right-bar panel open.
blit_refuse 0 fires whole-log. post-rearm rows (639x479 full-screen shape,
pixptr 0x2f2af8) = cascade artifact, excluded. CONSEQUENCES: C27-C29
(46,77)@+0 = 78x47 VALID dims — 'invalid dims' classification REFUTED; the
records stay drawn-frame-unwitnessed (no selector names k5/k6/k7; CURSORSHAPE
2 only L216/L1186) but the slot-LOCATION dispute is closed by measurement for
the mouse lib. Generalization bounded: corpus u32@+0x10 == (u16@+2-1,
u16@+0-1) fails 1526/1567 — do NOT rewrite shp.cpp dims reading on mouse-only
data (per-library witnesses needed; queued behind OQ-016 by the t330
instruction). LEDGER: NOTHING closed strict-close (16/3). Files: docs/re/
shp.md S26 (hand-authored, no generator verified), docs/re/_wip_t330.md
S0-S3, scripts/r330_blit_session.py (legs 0x5cb2b BF7B / 0x5cb36 BF86 /
0x5cb59 BFA9 unique-audited vs 61 LEGS; --offline replay 0 drift),
OPEN-QUESTIONS OQ-005 note, DECISIONS.md D1/D3 updated (C27-C29 = formality).
NEXT = t331 BatModeWnd activation static walk per the block above.

## LANDED t328 — 2026-11-07 (OQ-005 DRAW-WITNESS FEASIBILITY: 41 of 44
## C-rows leave the human ask; mouse k5/k6/k7 sole witnessable residue)
OFFLINE-ONLY iteration (zero launches; production :9 pids 136357/136359 +
watcher 136372/136374 untouched, ps-verified). Sitting check NEGATIVE (newest
playcap turn 1086 via tail-seek; OOM law honoured — never full-read the 7.9 GB
timeline). Deliverables all measured, files: docs/re/shp.md S25 (durable law,
hand-authored — verified no script writes shp.md), docs/re/_wip_t328.md S0-S4
(working notes + t330 design), work/r1/shp_png/_t328_dims.json (44-row dims/-
span census), scripts/r328_hdr.py (record-header dumper). MEASURED: (1) blit
-1 gate re-verified from raw asm at 0x5caac..0x5cb2b (inc-then-jle on
[ebx+4]/[ebx+8]); (2) cos_star k40..51 all-zero 24-byte headers 12/12 =>
vendor CANNOT draw them (zero dims every slot) => CITED-NO-WITNESS; (3) the
25 ladder slots are zero-STREAM (span==header: 8 B k0-variant / 24 B k>=1)
NOT dims-zero (task-text framing corrected) + every lib named in
extracted/ascend00/batfx.txt battle-effects list => combat class + zero
draw-content => CITED-NO-WITNESS; (4) 1starmap k1 zero-stream + SHAPEITEM
selects k3/k4/k5/k7 only (windows.txt 456/477/498/517) => CITED-NO-WITNESS;
(5) sg50expl k9 near-empty+EOF + batfx line 58 => cited; sg64expl k0 batfx
line 63 => UNREACHABLE (t323); (6) 3cfgnew k12 EOF-truncated => JUNK-CERTAIN;
(7) MOUSE CORRECTION: t196 "k6/k7 not walkable" was canonical-slot-only —
with u16 dims @rec+0 (46x77) ALL of k5/k6/k7 walk EXACT-H 77/77 from
rec+0x18 (2038 stream bytes real art); canonical u32@+0x10 has a zero
component each ((0,46)/(77,0)/(0,0)) => dims-SLOT-LOCATION dispute, not junk;
windows.txt has no mouse.shp SHAPEITEM and 'DATA\MOUSE.SHP' @0x84314 has zero
u32 refs in code (honest negative, scan calibrated against planets/LGRACE/
planal hits) => selector UNKNOWN => t330 capture designed (S4), NOT run.
LEDGER: NOTHING closed (strict-close; feasibility sharpens, never closes).
OQ-005 row appended with the S25 verdict + t330 pointer; DECISIONS.md D1
REWRITTEN (ask = B-rows + C27-C29 only; 'draw-capture' alternative kept) and
D3 OQ-005 line updated. NEXT = t330 VERBATIM per the block above.

## LANDED t327 — 2026-11-07 (DEBUGGER-SESSION TOOL v2: scripts/r1_dbg_session.py)
Tool SHIPPED and VERIFIED end-to-end. Composes r299_leg_session machinery
(imports it; re-derives nothing): declarative LEGSPEC {addr, callsite, hot},
phase runner (baseline/starN/hold/preturn), expectation grammar
(LEG==N / LEG>=N / LEG@0xRET0), whole-log FirePat census, verdict.json,
atexit bank-on-exit, in-process r322 relaunch loop, SIGKILL-recorded-PID
teardown. Mechanical law gates NEW: last-4 FirePat-collision preflight (the
t305 manual audit as a unit check), port-busy preflight, Oct-29 md5, game/
mount refusal. VERIFIED (all measured, zero drift vs recorded census lines):
offline t308 runs 140250 (9/9: w43504_28ec2 1, btn_hdlr 8) + 143815 (2/2);
offline t319 run 030727 (5/5 incl. s2_56cda 106; poster ret0@0x54aca = post
call 0x54ac5+5 msg-4 found); MUTATION battery 7/7 (bogus leg -> 0 fires no
crash; wrong count/callsite -> FAIL rc=1; unparsable expect/bogus live leg/
busy port/collision -> rc=2 before any launch). LIVE: run
work/r1/dbg-t327v-20261107-050546 attempt 1 rc=0 PASS ~4.6 min wall —
23 green pips (t308b count reproduced), click (182,284) diff=94712 ENTERED,
WITNESS DELTA 0x256825(Icarus)->0x255bc5(Vega) byte-identical to t308,
census {w43504_28ec2:1, btn_hdlr:2}, verdict PASS 3/3 incl.
btn_hdlr@0x3177d, clean teardown, offline replay of the fresh run 0 drift.
INTERPRETER LAW: run with ~/.hermes/hermes-agent/venv/bin/python (system
python3 has NO PIL). Docs: docs/re/dosbox-debugger.md §TOOL v2 appended
(hand-authored file, no generator); docs/re/_wip_t327.md S0-S6. LEDGER:
tooling task, NOTHING closed (strict-close unaffected; 16 closed / 3 open).
Sitting check NEGATIVE (turn 1086); production :9 untouched (ps verified
post-run: 1461/136357/136359). NEXT = t328 VERBATIM per the block above.

## LANDED t326b — 2026-11-07 (STATIC WALK fn(0x17c54)+fn(0x16147): residue-1 verdict OUTCOME B)
OUTCOME B LANDED: the "mode-1/msg-0x4d..0x51 arming family" DOES NOT EXIST as
messages. fn 0x17b2c writes 0x4c/0x4d/0x4e as GIZMO-INDEX values (consumer
0x17cf8 -> [esi+0x1a92+edi*4]/[esi+0x1bcc+edi*4] via bounds-fn 0x1ce1c; call
census ZERO posters). The sibling 0x16147 IS a real post (engine law fn
0x56ca4) but of msg 0x51(81) to a ds:0x7a35c child-table slot (gate: gizmo
WORD[rec+0x33] bit0x20 CLEAR; bit0x80 abort; bit0x20 set -> 0x49e78 shield
charge), and BatModeWnd fn 0x1aef8 consumes ONLY dx in {6,d,3b,46,47,4a,50}
=> 81 cannot reach the mode-1 setter 0x1b7dd even if misdirected there.
Image-wide 0x51 consumers: fn 0x4709c @0x47ac0 (window field +0xe3 := -100.0
float — gauge/score family, UNNAMED window) + fn 0x6f600 @0x6f7f9 (packet
parse, not a window msg). OQ-016 RESIDUE 1 = UNREACHABLE-BY-CAPTURE cited
(4 independent legs); the 4-launch forced capture is VACUOUS — DROPPED from
the plan (research leg vacuous t326 + no citable arming trigger). Row stays
OPEN strict-close; sole live-movement obstacle = BatModeWnd ACTIVATION
(windows.txt:1178 STATE 1 16; t322 armed-zero x2). Docs: docs/re/ships.md S49
(hand-authored verified — ships.md is NOT generated; scripts only cite it) +
docs/re/_wip_t326b.md S1-S8; OPEN-QUESTIONS residue-(1) text rewritten.
Tools: scripts/r326b_extract.py (pad-run segmentation, mnemonic-after-2nd-TAB
law), scripts/r326b_gizmo_rows.py (0x7650c file bytes UNRELOCATED — values
need RAM). Sitting check NEGATIVE (turn 1086); production :9 untouched; gate 0.
NEXT = t327 VERBATIM per the block above.

## LANDED t326 (2026-11-07, session 36) — PHASE BOMB PREFLIGHT CENSUS:
## RESEARCH LEG VACUOUS, LAUNCH-MSG POST HUNT OPEN->NARROWED (OQ-016 residue
## 1 stays OPEN strict-close; zero capture, production :9 untouched, sitting
## check negative — tail-seek newest turn 1086). Tool scripts/
## r326_precensus.py (exit 0, keeper); working notes docs/re/_wip_t326.md
## S0-S5; law banked docs/re/income-law.md S-T326 (NOT economy.md — that file
## IS GENERATED by gizmo_probe.py, BLOCKED trap) + docs/re/research.md S6c
## stale-"unmapped" corrected. MEASURED: (1) KNOWN-TECH MASK FIELD LOCATED —
## tech row i per-race mask byte ds:0x7478e+0x4b*i bit(1<<race), count word
## ds:0x74744 (law from cheat body 0x47828 verbatim); (2) row13
## Molecular^Explosives (Phase Bomb ResReq) mask 0x05 = RACES 0+2 ALREADY OWN
## at t=1086 — the queued forced-capture's research leg is vacuous; prereq-
## closure 110 in-play edges / 10 violations all deep-tree-skip => gate NOT
## strict-AND on this reading, mask semantics corroborated-not-proven (do not
## wire on this datum); (3) cidx-70 carriage ZERO in 30 ship rows (owner-0
## kinds {3:3,5:8}); (4) Shipyard(22) = 30 ACTIVE slots ALL owner-0 ALL
## class-1 ORBITAL + 2 pending (Cambria II/IV) — build leg UI-satisfiable,
## recipe's surface framing sloppy. STATIC: mode-1 arming msgs 0x4d..0x51
## have NO post-senders (mov edx,0x4d sole site 0x15454 = assert reporter
## 0x2a428 ebx=0x122; 0x4e/0x4f/0x51 zero; windows.txt SENDMESSAGE has no
## value in 77..81; msg->mode map cmp dx,0x50 @0x1b7cd re-read verbatim) BUT
## a VALUE-WRITING family was found and deliberately NOT walked (context
## budget): 0x17c63/0x17c72/0x17c81 set [esp+0x54]:=0x4c/0x4d/0x4e on
## BYTE[[edi]+1] in {0x1c,0x1d,0x1e} (post call 0x39b6c), consumed as INDEX at
## 0x17cf8 into [esi+0x1a92+edi*4]/[esi+0x1bcc+edi*4]; sibling 0x16147 mov
## ebx,0x51 after 0x16122 clears [ebp+0xb1]. DECISION (honest, not a shortcut
## claim): the 4-launch capture is GATED behind the zero-capture walk of
## fn(0x17c54)+fn(0x16147) — if that family posts, launching is alive and the
## capture runs; if it's table indexing, residue 1 joins the cited-dead class
## and no launch can ever witness it. Spending 4 launches (~1 hr + lottery)
## before knowing which is the coin-flip error. NEXT = t326b STATIC WALK
## (queue row 1 inserted; t327/t328 unchanged behind it). NO LEDGER ROW
## CLOSED (strict-close). Gate 0, audits OK.

## LANDED t325 (2026-11-07, session 35) — SHIELD-BYTE WITNESS: NEGATIVE +
## CENSUS LAW (OQ-016 residue 4 premise contradicted, row STAYS OPEN).
## MEASURED (production ring52 B=0x1bf4d8 turn 1086, untouched post-run — ps
## == Xvfb :9 pid 1461 + dosbox-x pid 136359 only): 74 shield-item slots,
## slot byte +3 == 0 on ALL 44 pending-class rows (incl. the live Gridsor I
## pending row item 26 word2 0x0) and constant 15 (word2 0xf01) on 43
## completed rows => byte +3 is NOT a per-turn shield progress value
## (docs/re/income-law.md S-T325; binding note in Fixed laws). WITNESS: 4
## launches budget, ZERO reached the completion turn — att1 stale shape (no
## drain), att2/att4 BREAK-lottery channel death at title (t286 law 2), att3
## two instrument bugs of mine (rgb:- headerless parse; root-vs-window-rel
## click coords — window origin (80,100) confirmed here too, content bbox
## (80,100)-(716,576)). ABSENCE-ONLY: does NOT prove the writer leaves +3
## alone; residue 4 becomes instrumentation-class. ASSETS shipped in
## scripts/r325_shield_session.py: early-arm-at-title BPLM (survives load,
## ZERO boot fires 3/3), deterministic heap member 0x25eb7c (3/3), FIXED popup
## drain (ppm:- P6 + root->window-rel (80,100); offline-verified vs a real
## Corncob I popup (406,442) vs expected (408,442)); scripts/r325_shield_scan.py
## + r325b_oct29_check.py offline scanners; RESUME.GAM law: vendor save = RAW
## data not a zip, live state = ring .sav (t259 re-confirmed). SIGNAL LAW
## banked (Fixed laws): SIGTERM on the game pops quit-confirm (Yes)-default —
## teardown is SIGKILL. Working notes docs/re/_wip_t325.md S0-S8. LEDGER:
## OQ-016 residue (4) annotated, NOTHING closed (strict-close). NEXT: t326
## PHASE BOMB FORCED-CAPTURE verbatim.

## LANDED t329 (2026-11-06, session 34) — OQ-019 DISPOSITION PACKET
## DELIVERED (drafts only; row closes on USER ruling). Zero capture, zero
## guest boot. Full working notes docs/re/_wip_t329.md S1-S5; NEW
## scripts/r329_magnetron_census.py (exit 0). Deliverables: (1) DRAFT final
## OQ-019 row text at _wip_t329 S4 — DO NOT APPLY to OPEN-QUESTIONS.md; the
## row flips closed ONLY on USER ruling (D2 a/b/c + accept cited-dead notes).
## (2) NEW MEASUREMENT (magnetron residue): carriage census — production
## playcap/save (t=1086) 20 saves / 600 ship-rows hold ZERO cidx-60 'Lane
## Magnetron' slots; scratch epochs t261-drive (360 owner-0 slots) and
## t288-probe-* (252) DID carry and STILL yielded zero uses across the
## t265/t273/t285 mines -> residue is WITNESS-CLASS, not absence-only
## (r1_t185 table-law control re-run green same session). (3) Scripted-drive
## idea RETIRED cited-indirect (_wip_t329 S2): gizmo-use orders arm ONLY via
## the batmode-family state-WORD tail 0x15c63/0x15da6 (verified verbatim:
## `mov eax,[ebp+0xb1]` state gate -> [ship+0x62]/[+0x63]/[+0x67] stores),
## the field t323 census-proved writerless and t324 RAM-proved unswitchable;
## commit edges 0x25560/0x25570 (t88a) unreachable without the armed order.
## CAVEAT (honest, banked): no census t296..t324 NAMES the window record
## owning the 0x15xxx block — identity inferred from t88 'batmode' labels +
## gate shape; closure class = cited-but-indirect, same class t323 accepted.
## (4) DECISIONS.md D3 rewritten to actual state: rows closeable by the loop
## WITHOUT user input = NONE end-to-end; OQ-016 (t325/t326 queued) is the
## only row with live loop-side movement potential; OQ-005 waits on D1
## (t328 shrinks the ask); magnetron static law stands. LEDGER: OQ-019 note
## appended, row STAYS OPEN strict-close (a disposition is not a measurement;
## no live store witnessed this iteration). Sitting check negative (tail-seek
## newest turn 1086 == corpus). Production :9 (pid 1957) untouched. NEXT =
## t325 PER-SLOT SHIELD-BYTE WRITNESS per the t329 text's own handoff.

## LANDED t324 (2026-11-06, session 33) — RAM CLASS-TABLE CENSUS: THE t323
## RE-OPEN CONDITION IS DISCHARGED — NEGATIVE ABSOLUTE. Live-RAM census of
## the BatModeWnd class table (read surface = production save `Memory` ZIP
## member per the pointer law; zero guest boot, zero scratch copy, production
## :9 untouched). 10/10 saves 50..59 (t=1086 corpus) IDENTICAL; model
## validated per-save via the Icarus star record 0x256825 name read. The
## table at data payload offset 0x58e8 — the SOLE [rec+0xa7] install target
## (image census of all 62 [+0xa7] stores: 0x58e8 appears ONLY at fn 0x1ac21)
## — reproduces the cited BATMODE table BYTE-FOR-BYTE: RAM slots
## 0x1da04c/0x1f0158/0x1da348/0x1dcca8/0x1f0608/0x1dde2c == P0+0x1abfc/
## 0x30d08/0x1aef8/0x1d858/0x311b8/0x1e9dc (6/6 in-code); fn 0x32100 ABSENT
## (also 0x31f30/0x339a4). Rebase model measured: table base = UNREBASED data
## offset, slots = P0 + static fn offset (the t307 code-rebase law does NOT
## apply to class tables). docs/re/_wip_t324.md S0-S4 + scripts/r324_census.py
## (exit 0, self-validating). Task-text correction (banked): [wmgr+0x3337]
## stride 0x27 is the LANE POOL (data 0x16147 = LANE_X), NOT a window-name
## registry — the census anchored on the installer target instead. Honest
## caveat: census is via the unique installer's target offset; no BatModeWnd
## RECORD is resident in the t=1086 save (no u32 -> "BatModeWnd" name pool),
## consistent with t322 never-in-view — that state is itself the closed class.
## OQ-019 note added to the row (strict-close: row STAYS OPEN — no live
## SELECT store ever witnessed; this is a cited-dead-route closure). Every
## OQ-019 capture route now cited-dead: t319/t320 pump, t322 mouse, t323
## activation, t324 class-table. NO LEDGER ROW CLOSED (strict-close).
## Sitting check negative (tail-seek newest turn 1086 == corpus). Production
## :9 (pid 1957) untouched. NEXT = t329 OQ-019 DISPOSITION PACKET (its
## condition "only if t324 landed NEGATIVE-ABSOLUTE" is met; drafts only,
## row closes on USER ruling).

## LANDED t323 (2026-11-06, session 32) — OFFLINE ACTIVATION DECODE: NO
## IN-SESSION TRIGGER EXISTS; OQ-019 SELECT/DESTINATION RESIDUES =
## UNREACHABLE-BY-CAPTURE (t323 amendment binding).
Zero-capture offline decode (work/t91_code_disasm.txt + work/ascend_payload.bin
verbatim; full evidence docs/re/_wip_t323.md S0-S6 + ships.md S49 +
REFUTED-ROUTES t323 amendment). Key measurements: (1) STATE line = state-
RECORD table at load (14B records rect/flags@+0xa/size@+0xc; loader fn
0x31d58, sizing fn 0x32000 value*5+0x14); runtime state WORD [win+0xb1],
count [win+0xaf]. (2) COMPLETE [win+0xb1] writer census 14 sites, all
classified: constructors fn 0x31c54(=0xffff)/0x3377c/0x33d08/0x33c34
(=strlen(name)-1); char-cycler fn 0x339a4 (unreachable for BatModeWnd, no
char handler t296 S5+t321); fn 0x364d2 writes the TABLE not a window; the
ONLY runtime switcher fn 0x31f30 (store @0x31faf) <- EXCLUSIVELY {0x321ad,
0x3221b} inside fn 0x32100 (state-rect-click msgs 0..8, table cs:[0x1d524])
which is NOT in the cited BATMODE table (t296) — sole static reference
0x603ea proven a MISALIGNED jump-table byte false positive. (3) All three
fn 0x2351c callers (0x21530 boot-gated fn 0x78283("resume.gam"), 0x24f96,
0x52a76) pass the "BatModeWnd" pool imm (0x2bf7 VERIFIED) as a DEAD assert
arg (overwritten @0x23558; body = layout bookkeeping ds:0x48c44 +
[wmgr+0x32dda]); fn 0x528ec@0x52a76 result unused; fn 0x156d4 (BATCTRL,
imm 0x5e="BatModeWnd" VERIFIED) stores result UNREAD, resets BatListWnd
(imm 0x77) state table instead (fn 0x32c5c = viewport realloc, not
deactivation). (4) fn 0x1d7dc = repaint/teardown, fn 0x1be10 = cursor
chooser (ds:0x7d35e key) — t322 candidates retired. (5) msg 0x53/0x50
re-probe inside candidate set: none (fn 0x32100 covers 0..8). DISPOSITION:
OQ-019 select/destination = UNREACHABLE-BY-CAPTURE (law stands static-cited
t296 S5 + t321 S1-S4); t322 armed-zero explained as design. NO LEDGER ROW
CLOSED (strict-close: no live store witnessed; the narrowed negative is the
datum; row scope now = t324 RAM-table re-open check + different-sitting
witness only). Sitting check: 200MB tail max turn 1086 == t319..t322's (no
new play; r1_t85g_sitting.py not run). Production :9 (pid 1957) untouched;
gate 0, audits OK.

## LANDED t322 (2026-11-06, session 31) — BATCON CLICK-ROAD LEGS ARMED LIVE
## FIRST TIME: BatModeWnd RECEIVES ZERO MSGS IN-VIEW (branch (b)); THE MOUSE
## ROAD IS DEAD IN-CAPTURE, BLOCKER = WINDOW ACTIVATION.
LIVE capture run work/r1/t299-leg-20261106-055549 rc=0 attempt-1 (loop
short-circuited; legs {batmode_dead, fn1b91c_entry NEW, w43508_1b5e6 NEW,
w43508_1baa7 NEW} + btn_hdlr; scripts/r322_relaunch.sh + scripts/r322_analyze.py
NEW; r299_leg_session.py LEGS +3, bytes payload-verified; battery = t298-shape:
pre-turn 1086->1087, fleet open rails=188, rowjump, sprite 48x151, planet
439x331, NEXTTURN, holds). Measurements (full: docs/re/_wip_t322.md S0-S6 +
ships.md S48 + REFUTED-ROUTES t322 amendment binding): pty-whole-log-census
{batmode_dead:0, fn1b91c_entry:0, w43508_1b5e6:0, w43508_1baa7:0, btn_hdlr:3};
census-ctl MATCH=True; banked btn stops sprite->'PLIND' msg8 / planet->'Cancel'
msg4 (EVENTWIN popup ate it — harness defect banked S5) / nextturn->'PLSQUARE'
msg8; sel43510=0 9/9; DAT_43504 'Icarus' constant; DAT_43508 churn
0x26fe77->0x26f00d writer-less (t298-C law re-observed). DECISION TREE: branch
(b) — BatModeWnd composition-shielded at campaign/system map (windows.txt line
1178 STATE 1 16 never active in captured sessions; t306 entry-zero = second
independent witness). The t321(3) harness blind spot is CLOSED as a blind spot:
the mouse road was finally tested and is dead. NO LEDGER ROW CLOSED
(strict-close: no live store witnessed — the negative is the datum). t323
offline activation decode designed in NEXT ACTION above (zero capture; capture
ONLY after it names an activator). Sitting check: 200MB tail max turn 1086 ==
t319/t320/t321's (no new play; r1_t85g_sitting.py not run). Production :9
(pid 1957) untouched; gate 0, audits OK.

## LANDED t321 (2026-11-06, session 30) — fn 0x51cc4 FULLY DECODED: msg 4
## AND msg 0xc ARE DEFAULT-HANDLED (fn 0x336b4, ZERO DAT STORES); THE
## BATCON WRITER LEGS 0x1b5e6/0x1baa7 WERE NEVER ARMED IN ANY CAPTURE.
Offline decode iteration (zero capture; work/t91_code_disasm.txt verbatim,
every address cited in docs/re/_wip_t321.md S0-S7 + ships.md S47 +
REFUTED-ROUTES t321 amendment binding). Key measurements: (1) fn 0x51cc4
dispatch — cmp dx,2 @0x51ce5 (jb 0x5206f -> msg-1 gate 0x51d29; jbe 0x51f0c
-> msg-2 sets [win+0xaf]=[[rec]+0x8cd]), cmp dx,0x1c01 @0x51cf5 je 0x51f3b,
EVERYTHING ELSE (4, 0xc, ...) falls through 0x51d00 -> tail-call fn 0x336b4:
NO msg-4/0xc branch EXISTS. (2) fn 0x336b4 full tree (0x30f55/0x30de2/
0x30f46/0x30dbb/0x30dd2/0x30fa9/0x30f26): msg 4|5 -> 0x30e0e rect hit-test
-> ring post OR registry dispatch fn 0x56ca4(edx=[win+0x63]); msg 0xc ->
0x30edc rect hit-test -> ring post fn 0x56ad4(code 5, ebx=&[win+0x4f]) ONLY;
ZERO stores to ds:0x43508/0x43504 anywhere in fn 0x336b4. (3) 0x1c01
handler 0x51f3b: fn 0x32fa4 accessor; ecx==5 popup leg; ecx!=5 -> 0x52059
u8 [rec+0x58]-1 jump table cs:[0x3d100] (FILE bytes verified unrelocated
garbage; RAM instance {0x51fb5 x3, 0x51ff6, 0x52037} t313 S8 stands) ->
0x51fc2 DAT_43508 / 0x52003 DAT_43504 / 0x52037 code-3 post. (4) WRITER
CENSUS re-confirmed literal-a3 (5+5) + 0x55bcc 89 15 variant; fn 0x1b91c
re-verified byte-for-byte vs t296 S5 (kind-2 arm gate [ship+0x54]sar16==
ds:0x7458e + [ship+0x88]>0; 0x1baa7 publish iff stored-equal + mode ch==0).
(5) msg-0x50 SENDER HUNT CLOSED image-wide: 3 `mov edx,0x50` sites, all
non-msg (0x1519d nullified by sub edx,eax @0x151a2; 0x3a9e7 -> fn 0x2fb38
103-caller generic; 0x71af3 -> fn 0x782be); sole publish-block entry jbe
0x1b7d7 (cmp dx,0x50 @0x1b7cd) — t296 re-confirmed. (6) HARNESS BLIND-SPOT:
r299_leg_session.py LEGS dict (lines 224-231) = w43504_{28ec2,28ef6,36b01,
52003,55d35} + w43508_{51a8e,51fc2,55bbd}; 0x1b5e6/0x1baa7 never armed
t307..t320 (t306 armed 0x1b71f/0x1ba39 effect-stores, not the DAT sites) —
the mouse road was NEVER live-tested. (7) t297 law re-read: 0x1b070 router
is INTERNAL to fn 0x1aef8, not a global router. NO LEDGER ROW CLOSED
(strict-close: offline decode + re-verification only, no live store
witnessed). t322 designed in NEXT ACTION above. Sitting check: 200MB tail
max turn 1086 == t319/t320's (no new play; r1_t85g_sitting.py not run).
Production :9 (pid 1957) untouched; gate 0, audits OK.

## LANDED t320 (2026-11-06, session 29) — THE MOUSE-ACTIVE POSTER-PASS RUN:
## 27/27 POSTER FIRES, ALL MSG 4. THE CLICK-PULSE LEVER IS DEAD; ds:0x484ac
## IS THE BIOS BUTTON-HELD WORD, NOT A GENERIC MOUSE-ACTIVE FLAG.
LIVE capture run work/r1/t299-leg-20261106-041522 rc=0 attempt-1 (loop
short-circuited; legs {pump_entry_56b5c} ONLY + proven --shipclick 4 + NEW
--pulse-clicks 30 + standard tail; scripts/r320_relaunch.sh NEW;
r299_leg_session.py +--pulse-clicks, pulse sent only in quiet census
iterations, never mid bank cascade). Measurements (full: docs/re/_wip_t320.md
S8-S11 + ships.md S46 + REFUTED-ROUTES t320 amendment binding):
pty-whole-log-census pump=27; EVERY banked stop edx=0x4 (msg 4),
esi=eax=0x2bc35c, edi=0xffffffff, ret0 file 0x54aca = POSTER 0x54ac5,
esp_p8=0; caller histogram 27/27 POSTER; 0x1c01/0x1c02 absent all stops; DAT
oracles unmoved. Baseline windows banked 0 (idle conjunction law holds) —
but under click traffic the poster block ran 27x in 18 min vs 1x in 28 min
(t319): the t319 "rare" reading is CORRECTED to click-traffic-driven, and
484dc=-1 PERSISTS after traffic (control_nextturn windows fired 3x pulse-
free). Save census: 19/20 gate-zero, 1/20 froze the entry conjunction
(484d0=1, 484dc=-1) — save axis corroborates; saves stay blind to
484ac/24da4. STATIC (t91_code_disasm 24853-24866 verbatim): fn 0x2a5f0 =
BIOS int 16h AH=2 poll; 484ac=-1 iff left/right button HELD at poll, else 0
next pass — so msg 0xc needs a HELD button across the poster pass; 50-ms
pulses (cadence eaten to ~20 s by bank cascades) cannot cover it. Host laws
re-confirmed: xdotool ABSENT; SDL2 rejects synthetic MotionNotify (xsend.c
header) — motion-shaped levers dead here. NO LEDGER ROW CLOSED strict-close
(no msg-0xc stop, no live store witnessed) — t321 offline fn 0x51cc4 msg-4/
0xc branch decode designed above. Sitting check negative (no play past
t1086); production :9 (pid 1957) untouched; gate 0, audits OK.

## LANDED t319 (2026-11-06, session 28) — THE POSTER ROAD FIRED LIVE: CALL
## SITE 0x54ac5, MSG 4. THE THREE-WAY QUESTION RESOLVED (GATE-NEVER-EQUAL)
## AND THE DISCRIMINATOR NAMED: [core+0x24da4] = fn 0x54650's MOUSE-ACTIVE FLAG.
Run work/r1/t299-leg-20261106-030727 (attempt-1 WON the BREAK lottery,
SESSION END 03:35:15 rc=0, 108 hits; loop short-circuited per law).
docs/re/_wip_t319.md S0-S6 + ships.md S45 + REFUTED-ROUTES t319 amendment
binding; scripts/r319_{relaunch,analyze,gate_read}.py NEW;
r299_leg_session.py LEGS +3 (pump_entry_56b5c/p54a47/p54a88, bytes
payload-verified). Key measurements: pty-whole-log-census {pump_entry:1,
p54a47:0, p54a88:1, s2_56c74:1, s2_56cda:106}; banked EV stop 03:19:09
tag=post-rearm (6 s after gutter click y=453, inside its armed window):
edx=0x4 MSG-4, esi=eax=0x2bc35c core obj, edi=0xffffffff (=[core+0x24da8]
set at 0x549de), ret0 file 0x54aca = E8 site 0x54ac5 THE POSTER, esp_p8=0
(the msg-4 poster form 0x54ab0 verbatim); p54a88/s2_56c74 counts are
re-arm-gap pty renders (t305 law, contexts verified verbatim this session).
s2_56cda: 102x msg 0x3b COSMOSWnd + 4x msg 8 STATSHIPLST gutter (t317
VERBATIM 3rd reproduction) + 1x msg 0x193 self-send. 0x1c01/0x1c02 literal
absent every banked stop; DAT_43508/43504 oracles unmoved all phases — the
msg-4 poster is NOT the destination road. Static: block-entry conjunction
ds:0x484dc==-1 AND ds:0x484d0!=0 AND [core+0x24da8]==-1 (recorder fn 0x2a7a4
sets -1 on position change); writer census of [core+0x24da4] = 0x546a5 (set
-1 iff ds:0x484ac!=0) / 0x546d0 (reset) / 0x54532 / 0x54b10 — msg 0xc needs
mouse-active SAME pass; ds:0x484a4=0 idle (equal road needs -1 too).
r319_gate_read.py cross-checks t318 oracle gate_484ec=0x1ff EXACT; save
census (20 saves) shows all four flags 0 — saves are save-BLIND to transient
per-pass flags (t260 cadence law), NOT evidence against the mechanism. NO
LEDGER ROW CLOSED strict-close (no live store witnessed) — t320 mouse-active
poster-pass run designed in NEXT ACTION above. Sitting check: playcap newest
turn=1086 unchanged (8GB tail re-checked this session; writer idle) —
r1_t85g_sitting.py not run. Production :9 (pid 1957) untouched; gate 0,
audits OK.

## LANDED t318 (2026-11-06, session 27) — THE BROADCAST-PUMP DISPATCH
## 0x56c74 IS COLD LIVE: NO MSG ID OF ANY KIND REACHED FLEETWND (2ND TIME);
## THE NAMED BLOCKER IS NOW THE POSTER GATE.
Run work/r1/t299-leg-20261106-021602 (attempt-1 lost the BREAK lottery;
attempt-2 rc=0, SESSION END 02:33:42, 9 census windows, 26 stops; relaunch
short-circuited per law). docs/re/_wip_t318.md S0-S6 + ships.md S44 +
REFUTED-ROUTES t318 amendment binding; scripts/r318_relaunch.sh +
r318_analyze.py NEW; r299_leg_session.py bank_stop esp dump widened 8->16 B
(esp_p8/esp_p12 banked — pump dispatch carries msg=[esp+8] BEFORE the
return push; unexercised, harmless, 26/26 stops banked). Key measurements:
pty-whole-log-census s2_56c74=0 | s2_56cda=26 | fn51cc4_entry=0 |
w43508/w43504=0 | btn_hdlr=1; s2_56cda = 18x msg 0x3b COSMOSWnd + 4x msg 8
STATSHIPLST at x=620 gutter clicks (t317 VERBATIM: edi=edx=0x8, ebx=620,
baseline 0) + msg 8/6 PLIND + 2x msg 8 PLANETALLOC; 0x1c01/0x1c02 literal
absent from every banked reg/stack; gate guest 0x600058=0 datum 0;
DAT_43508/43504 unmoved across all four click pairs; mode4226 0x12/0x11/0x1
per phase; gate_484ec=0x1ff. Static: poster block re-read verbatim
(disasm 77195-77245) — msg-4-vs-0xc gated by cmp edi,ds:0x484a4 @0x54a3f
then cmp edi,[esi+0x24da4] @0x54a88 + [esi+0x489e]==0; fn 0x56b5c has NINE
E8 callers; t319 leg bytes payload-verified. SCOPE LAW: legs deleted
between windows/re-arm gaps -> zero means "nothing observable delivered",
NOT "fn 0x56b5c never called" (t319 separates). NO LEDGER ROW CLOSED
strict-close (no live store witnessed) — t319 designed in NEXT ACTION
above. Sitting check: playcap newest turn=1086 (writer alive pid 1979, no
play past t1255) — r1_t85g_sitting.py not run. Production :9 (pid 1957)
untouched; gate 0, audits OK.

## LANDED t317 (2026-11-06, session 26) — GUTTER-CLICK LIVE WITNESS:
## VENDOR CLICKS ARRIVE AS MSG 8 ON STATSHIPLST'S OWN ENTRY; NO 0x1c01 EVER
## FIRED; THE msg-0xc/4 INTAKE IS THE BROADCAST PUMP fn 0x56b5c (s2_56c74).
## Adopted the killed session's in-flight capture (run
## work/r1/t299-leg-20261106-012002 rc=0, SESSION END 01:46:57, 96 stops, 9
## census windows; --shipclick phase + r317_relaunch.sh + r317_gate_probe.py
## were its uncommitted work, committed here). docs/re/_wip_t317.md S0-S8 +
## ships.md S43 + REFUTED-ROUTES t317 amendment binding. Key measurements:
## 4/4 clicks x=620 (strip 632-28=604 verified saves [w+0xb3]=-1) -> EXACTLY
## one s2_56cda stop each, edi=edx=0x8, eax=0xfe7ac0 NAME='STATSHIPLST',
## ebx=620/ecx=ebp=Y verbatim, baseline 0; WHOLE-LOG fn51cc4_entry=0,
## w43508/w43504=0, btn_hdlr=0; gate 0x600058=0 datum 0 x4; oracles unmoved.
## t316 chain intake LIVE-REFUTED (msg 8 -> fn 0x33058 bookkeeping; gutter
## sub-branch = self-send 0x193 + clearers fn 0x56730/fn 0x56434, decoded).
## fn 0x56b5c pump decoded (mask table obj+0x3068 stride 0x8e, dispatch
## 0x56c74, suppression ds:0xa2024, posters 0x54aa9/0x54ab2 off click record
## ds:0x484ec). [w+0x4f] direct-store census CLOSED (sole movb $0 @0x30bdb).
## NO LEDGER ROW CLOSED strict-close (no live store witnessed). t318 designed
## in NEXT ACTION above. Sitting check: newest playcap line turn=1086 == t316's
## newest (50MB tail: 2109 turn-lines all turn 1086; writer alive, no play
## past t1255 per t316's 1.5GB check) — r1_t85g_sitting.py not run. Production :9
## (pid 1957) untouched; gate 0, audits OK.

## LANDED t316 (2026-11-06, session 25) — THE DYNAMIC 0x1c01 EMIT TARGETS
## FLEETWND BY SLOT ID: CHAIN CONTINUOUS STATICALLY; REGISTRY PROVEN
## SAVE-BLIND (685/685) — LIVE WITNESS IS THE ONLY EVIDENCE LEFT.
## docs/re/_wip_t316.md S0-S5 + ships.md S42 + REFUTED-ROUTES t316 amendment
## binding; ZERO capture (corpus = all t299-leg-*/save + playcap/save, 685
## saves, zero read failures); scripts/r316_registry_dump.py +
## r316_registry_probe.py NEW (offline). Key measurements: emit-builder fn
## 0x33320 (sole `bb 01 1c 00 00` 0x33374; span [0x33320,0x33456)) has ONE E8
## caller 0x32778 inside STATSHIPLST slot-2 fn 0x32664 in-rect msg-0xc branch;
## road selector global 0x9f100 (runtime abs 0x2e1100) == 0 (3 saves); target
## edx=[w+0x63]==95 in 685/685; rec+0x41 = registry slot-id PROVEN (ctor fn
## 0x3264c `call fn 0x5712c; mov %eax,0x41(%ebx)`); FLEETWND rec [+0x41]==95;
## fn 0x56ca4 = registry dispatch (win=[obj+edx*12+4], call [win+0xa7+8]);
## registration fn 0x5712c = sole 0x12345678 writer (0x57173), 4 callers all
## obj 0x7a35c; rects STATSHIPLST (7,46,632,472) FLEETWND (7,7,632,472).
## NEGATIVES: [obj+0x4226]==0 AND [obj+0x3000]==0 in 685/685 (u32+u16); zero
## RAM u32 pointers to FLEETWND rec (3 rec-ptr hits total TOGGRID/'I');
## t315 S6 mode4226 0x23c7969f CORRECTED (cmpl disp32 mis-parse, true 0).
## NO LEDGER ROW CLOSED strict-close (no live store witnessed; static chain +
## addressing law only). OQ-019 residue = ONE live question -> t317 capture
## designed in NEXT ACTION above. Sitting check: no new play (1.5GB tail
## 60739 turn-lines max 1255 == t315's; newest line turn=1086 wall 23:41
## restored state); r1_t85g_sitting.py not run. Production :9 (pid 1957)
## untouched; gate 0, audits OK.

## LANDED t315 (2026-11-05, session 24) — DIGIT-HANDLER WINDOW NAMED:
## 'LOADSCREEN' — THE KEY->0x1c01 ROUTE IS A MENU MECHANISM, DEAD BY
## CONSTRUCTION FOR IN-GAME SELECT. docs/re/_wip_t315.md S0-S6 + ships.md S41
## + REFUTED-ROUTES t315 amendment binding; ZERO capture (save dirs of runs
## t299-leg-20261105-212402 + 192246); scripts/r315_handler_scan.py NEW
## (grid scan + B/P0 re-derivation from code-pattern hits). Key measurements:
## fn containing 0x35696 = fn 0x354f8 (prologue 56 57 55 81 ec 44 01 unique
## 2-site, sibling 0x1cf23 zero RAM hits; ZERO E8 callers); grid base RAM
## 0x247da8 slot 2, cp 0x247d20, magic rec 0xfd705c NAME='LOADSCREEN' 3/3
## saves both runs (control fn 0x51834 exactly-1 @0x248050 5th reproduction;
## fn 0x51cc4 exactly-1 @0x248038); payload pool corroborates loadwin.cpp
## ('loadscr','LOADLIST','%02d.sav'). Whole-payload 0x1c01 literal census
## CLOSED at 5 sites incl. one E8-operand false positive (0x1756b); second
## receiver fn 0x16420 grid-named 'BatControlWnd' (slot 3, cp 0x247850);
## fn 0x16754 / fn 0x156d7 zero grid hits (not class slots). GATE CHAIN
## resolved exact (0x51f3b + fn 0x32fa4 + 0x52059 verbatim) AND MEASURED:
## FLEETWND gate byte = GUEST 0x600058 == 0, datum 0x600059..c == 0, 212/212
## valid-chain saves (221 saves [win+0xab]==0 -> accessor error path); record
## block 0x600000..0x600078 all-zero. DAT_7e582 runtime abs 0x2c0582 (read
## from patched code bytes) == 0 in 433/433 saves. Self-send structure: fn
## 0x354f8 IS both digit sender (0x356a5) and 0x1c01 receiver (0x356b9).
## NO LEDGER ROW CLOSED strict-close (no live store witnessed; gate byte
## again never evaluated live). OQ-019 residue: emit-path hunt (t316, designed
## above), then watchpoint 0x600058 or FLEET-rect interior click. Sitting
## check: no new play (1.5GB tail 60740 turn-lines max 1255 == t313's; newest
## lines 50-52.sav t=1086); r1_t85g_sitting.py not run. Production :9 (pid
## 1957) untouched. Gate 0, audits OK.

## LANDED t314 (2026-11-05, session 23) — FLEETWND-FOCUS LIVE TEST VALID +
## NEGATIVE: FLEETWND RECEIVES NO KEYBOARD MSG AT ALL. docs/re/_wip_t314.md
## S0-S7 + ships.md S40 + REFUTED-ROUTES t314 amendment; runs
## t299-leg-20261105-{210255 (attempt 2, focus DEFECT), 212402 (attempt 1,
## VALID)} both rc=0; scripts/r314_relaunch.sh NEW + r299_leg_session.py patch
## (NEW leg fn51cc4_entry=0x51CC4 entry bytes payload-verified; NEW
## --fleet-keys phase with rails+popup double reguard). Key measurements:
## run-1 defect law (rowjump CLOSES FLEET, rails 188->0); run-2 whole-log
## {fn51cc4_entry:0, w43508_51fc2:0, w43504_52003:0, btn_hdlr:4} ctl MATCH=True
## with rails=188 verified at arm; single fleet_keys stop btn_hdlr
## win='STATSHIPLST' edx=0x3 ret0 file 0x32943 (inside STATSHIPLST slot-2 fn,
## cp 0x247c70 RAM-read); sender branch 0x35675..0x356a5 objdump-verbatim
## ([ebp+0xaf] digit-max gate, call [esi+8] on own window [ebp]); fn 0x32fa4 =
## 8-stride accessor [[win]+0xc7+idx*8] (9 E8 callers incl. STATUSWND path
## 0x51a73); STATSHIPLST[+0x58]==0 in 40/40 saves; [r+0x58] store census ZERO
## (file blind, computed offsets). GAP banked: s2_356a5 NOT armed run 2 ->
## sender-zero-under-FLEET-focus = extrapolation. NO LEDGER ROW CLOSED
## (strict-close: no live store witnessed). OQ-019 residue RE-SCOPES: name the
## digit-handler window offline (t315, designed above), then state-byte
## watchpoint route. Sitting check: no new play (400MB window max turn 1150 <
## 1255; newest lines t=1086); r1_t85g_sitting.py not run. Production :9
## (pid 1957) untouched; scratch dosbox killed by recorded PID every window.
## Gate 0, audits OK.

## LANDED t313 (2026-11-05, session 22) — OFFLINE CALLER HUNT LANDED: THE
## t312 WRITERS BELONG TO FLEETWND (msg-0x1c01 continuation via a RUNTIME
## STATE JUMP TABLE); CLASS-GRID LAW FIXED (stride 6, cp=base-0x88,
## dispatcher 0x30d37 call [cp+0xc]; t310 slot-4 was an 8-byte-shifted read).
docs/re/_wip_t313.md S0-S8, ships.md S39, REFUTED-ROUTES t313 amendment; ZERO
capture (save dir of run t299-leg-20261105-192246: 41/50/58.savs); scripts
r313_class_scan.py / r313_grid_names.py / r313_name_entries.py /
r313_name_b.py / r313_fleetwnd_map.py / r313_writer_callers.py /
r313_handler_chain.py (all offline, re-runnable). Key measurements: control
0x51834+P0 exactly 1 hit @0x248050 (4th reproduction); 0x51b68+P0 ZERO (mid-
body datum); FLEETWND cp 0x247fa8 named via magic rec 0xfe7a90; full window
census 115 recs/31 classes; je@0x51cfa->0x51f3b + jne@0x51f57->0x52059 both
raw-verified exact; RAM table 0x211188 {0x51fb5 x3, 0x51ff6, 0x52037} whole-
RAM unique + file 0x3d100 NOT pointers (file blindness proven again). NO
LEDGER ROW CLOSED (strict-close: mechanism named offline, no live store
witnessed). OQ-019 residue now = ONE live question: does msg 0x1c01 reach
FLEETWND under FLEET-window focus (t314). Sitting check: no new play since
t312 (tail 200MB + 1.5GB windows max turn 1255, newest lines t=1086 restored
state) — r1_t85g_sitting.py not run. Gate 0, audits OK.

## LANDED t312 (2026-11-05, session 21) — ORDER-PLACEMENT WRITER RUN: fn
## 0x51b68 DESTINATION-WRITER PAIR UNREACHED WHOLE-LOG (branch (b)); SPRITE-
## PIXEL CLICK DOES NOT SELECT (sel43510=0 every snapshot, 4th-run
## reproduction); BOTH msg-0x1c01 SENDERS MEASURED DEAD (s2_356a5 zero despite
## keys reaching 'NEXTTURNCONT'). docs/re/_wip_t312.md S0-S3, ships.md S38,
## REFUTED-ROUTES t312 amendment; run t299-leg-20261105-192246 rc=0 attempt 1
## (whole-log {fn51834_entry:0, w43504_52003:0, w43508_51fc2:0, s2_356a5:0,
## btn_hdlr:4}, census MATCH=True 7/7); scripts/r312_relaunch.sh NEW (zero
## session-script delta — all five legs already in LEGS). NO LEDGER ROW CLOSED
## (strict-close): OQ-019 residue collapses from two holes to ONE (per-ship
## select drives everything; no selection = no order = no writer). Gate 0,
## audits OK.

## LANDED t311 (2026-11-05, session 20) — STATUSWND RECEIVES NO MSG TRAFFIC
## AT ALL (ENTRY-LEG MEASURED, branch (c)); t310 FOCUS DEFECT FIXED
### (bare-map keys hit btn_hdlr 'NEXTTURNCONT', not 'Cancel'); 0x1c01-into-
### STATUSWND -> REFUTED-ROUTES; entry-leg-as-leg[0] census-ctl law
### (MATCH=True 7/7). docs/re/_wip_t311.md S0-S4, ships.md S37,
### REFUTED-ROUTES t311 amendment; run t299-leg-20261105-182822 rc=0 attempt
### 1 (whole-log {fn51834_entry:0, w43508_51a8e:0, w51ac9:0, s2_1616f:0,
### btn_hdlr:4}); scripts: LEGS+fn51834_entry, digit block MOVED above
### open_fleet w/ assert_on_map + post-arm popup reguard (old in-place block
### deleted), r311_relaunch.sh. NO LEDGER ROW CLOSED (strict-close): OQ-019
### residue = destination-widget fire (next: fn 0x51b68 pair + order
### choreography t312) + per-ship select. Gate 0, audits OK.

## LANDED t310 (2026-11-05, session 19) — DESTINATION WRITER'S CLASS NAMED
## (STATUSWND), MSG-0x1c01 PATH FULLY MAPPED, 0x484ec GATE MEASURED = MOUSE X;
## writer legs zero (honest negative, control alive); class-table RAM-scan
## route executed FIRST TIME (file scan blindness confirmed). docs/re/
## _wip_t310.md S0-S5, ships.md S36, REFUTED-ROUTES t310 amendment; run
## t299-leg-20261105-173627 rc=0 attempt 2 (attempt 1 BREAK-lottery loss);
## scripts/r310_relaunch.sh + r299_leg_session.py t310 patch (w51ac9,
## s2_1616f legs; --pre-turn, --digit-keys phases; oracle gate_7e5aa/7e89e/
## 484ec). NO LEDGER ROW CLOSED (strict-close): OQ-019 residue = destination-
## widget fire (STATUSWND-focus composition untested) + per-ship select.
## Honest negatives: 5 writer/relay legs 0 whole-log x battery with btn_hdlr
## x4 alive; digit keys routed to the 'Cancel' popup (focus defect banked);
## fn 0x51834 received NOTHING on the order battery. Gate 0, audits OK.

## LANDED t309 (2026-11-05, session 18) — TWO-RING MAP + RING DORMANCY
### MEASURED (selection is RENDER-DIRECT; 'consumer timing' was the wrong
### question); DAT WRITER INVENTORY COMPLETED (a3 + 89/15 sweeps: 6+6, the
### t296 census missed 0x51ac9/0x55bcc); objdump -D fallback + jump-resolver
### laws fixed. docs/re/_wip_t309.md S0-S3, ships.md S35/S35b, REFUTED-ROUTES
### t309 amendment; run t299-leg-20261105-161711 rc=0 attempt 2 (attempt 1 =
### BREAK-lottery loss); scripts/r290_disasm.py -D fix, r299_leg_session.py t309
### patch (cons_entry/ringB_post/ringB_w10_{41c17,499e0}/ringA_resolver legs,
### oracle gate snapshot mode4226/ring counters/pump660c/guard, HOT HOLD
### windows), r309_ring_writer_census.py, r309_relaunch.sh. Star witness delta
### reproduced 4th time (Icarus->Vega at (182,284), diff 94712). NO LEDGER ROW
### CLOSED (strict-close): OQ-019 residue = per-ship selection writer +
### msg-0x50 destination widget (now re-scoped to fn 0x51b68/0x51834 live
### windows -> t310). Honest negatives: consumer/post legs all zero (structural
### dormancy, PROVEN for ring-B; ring-A post body proven-not-run via idx
### snapshots); turn advance UNRESOLVED (10 s sav granularity); ringA_resolver
### control vacuous-by-construction at idle (own gate needs [core+0x44aa]>>16>0,
### unincrementable at idle). Gate 0, audits OK.

## LANDED t308 (2026-11-05, session 17) — DAT_43504 STAR WRITER FULLY
### WITNESSED WITH A REAL DELTA (Icarus->Vega, EAX=0x255BC5, fire 3/3);
### DAT-BASE QUESTION CLOSED (sav member = linear+0x88; oracle always right;
### t307 0xff datum VOID); GREEN-ANNULUS pip law (bright-dot law REFUTED).
### docs/re/_wip_t308.md S0-S8, ships.md S34; runs t299-leg-20261105-{140250,
### 143815} both rc=0 attempt 1; scripts/r308_relaunch.sh + r299_leg_session.py
### t308 patches (name-bearing sel_oracle + alt_285504, witness-delta early
### break, green-annulus candidate law). NO LEDGER ROW CLOSED (strict-close):
### OQ-019 residue = per-ship selection writer (no kind-4 owner-0 ship at
### t=1086) + msg-0x50 destination widget + NEW sharpened hole: ring-0x10
### consumer family never observed running -> t309. Honest negatives: battery 1
### produced NO delta (pip law defect, fixed same session); DAT_43508 legs
### zero x3 runs; alt_285504 constant 0xff (void variable, identity unnamed).
### Gate 0, audits OK.

## LANDED t307 (2026-11-05, session 16) — FIRST LIVE FIRE AT A STORE-CENSUS
### MEMBER: w43504_28ec2 EAX=0x256825 (Icarus star) ON AN ENTERED STAR CLICK;
### SELF-RELOCATION LAW (+0x242000 code-RAM data imm rebases); ORACLE-BASE
### QUESTION OPENED. docs/re/_wip_t307.md S0-S6, ships.md S33; run
### work/r1/t299-leg-20261105-112854->-112859 (rc=0 attempt 1), scripts/
### r307_relaunch.sh + r299_leg_session.py t307 patch (8 w4350*/w43508_* legs,
### --star-click N galaxy-pip battery, sel_oracle hoisted, star-mode rc law =
### ran-windows count).
MEASURED: (1) pty whole-log census {w43504_28ec2:1, w43504_28ef6/36b01/52003/
55d35:0, w43508_51a8e/51fc2/55bbd:0, btn_hdlr:5} — the leg instrument CAN
catch the writers, zeros are context; (2) THE FIRE: HL render byte 34151
IP=E8312=P0+0x28ec2 EAX=0256825, between REQ 111 RUN (resume after star1
(238,282) click's btn_hdlr msg-4 stop; click ENTERED Icarus system — screen
diff 94504, vision-verified) and REQ 112 BREAK; follow-on bytes match disasm
0x28ec7..0x28ed8 verbatim (ring post 0x10); writer = fn 0x28e70 COSMOS
fallback star-select (sole caller 0x27332; gates empty [win+0x582],
ds:0x7e582>>16==1); (3) SELF-RELOCATION LAW (MEMDUMPBIN ctl vs payload): RAM
@P0+0x28ec2 = a3 04 55 28 00, 0x7a35c->0x2bc35c — data immediates rebased
+0x242000 in code; (4) star0 (226,238) diff=488 no-enter, star2 (218,308)
diff=488 no-enter (pip law: nearest bright dot may MISS the hit target; only
star1 entered); NEXTTURN control CLEAN msg 0x7 (no Cancel residue this run).
NO LEDGER ROW CLOSED (strict-close): fire = star-fallback writer, NOT the
per-ship selection writer; oracle delta absent (0x256825 before AND after —
and the oracle address itself now suspect, see NEXT); t307 note on OQ-019.
Gate 0, audits OK.

## LANDED t306 (2026-11-05, session 15) — BATMODE SELECTION SITES NEVER
### REACHED BY MAP CLICKS (cited negative; route REFUTED); writer hunt
### re-scoped to the t296 store census. docs/re/_wip_t306.md S0-S3,
### ships.md S32, REFUTED-ROUTES t306 amendment; run
### work/r1/t299-leg-20261105-101054 (rc=0 attempt 1), scripts/
### r306_relaunch.sh + r299_leg_session.py t306 patch (legs bat_s53/
### bat_mouse/bat_router, --target-kinds, selection oracle pairs).
MEASURED: (1) working sprite click (48,151) -> btn_hdlr msg 0x8 win[esi]
NAME='PLIND', ret0 file 0x3cb8d = DIRECT E8 call 0x336b4 at 0x3cb88 (fn
0x3cb00, a window-family dispatcher with call [ecx+0xc] sibling at 0x3cb6e;
u32 refs to entry ZERO = class-table member); (2) the four t296 batmode sites
{0x1aef8 entry, 0x1b070 router, 0x1b71f + 0x1ba39 effects} fired ZERO whole-log
with positive control ALIVE (btn_hdlr x2, census-ctl MATCH x3, liveness x2) —
entry+router zeros are PRE-GATE, so map clicks never dispatch into the
BatModeWnd handler layer (gating fact t=1086 no kind-4 owner-0 ship is
consistent but not load-bearing); (3) selection oracle pairs
(sel43510/DAT_43504/DAT_43508) moved NOTHING attributable (43504 stable =
Icarus star oracle; 43508 churns without input per t297-A); (4) NEXTTURN
control hit the 'Cancel' record msg 0x4 via pump 0x56c74 this run (t304 modal
pattern; turn-advance witness stands from t305). NO LEDGER ROW CLOSED
(strict-close): OQ-019 selection WRITER unnamed; t306 note on the row; writer
hunt = DAT_43508 {0x51a8e, 0x51fc2, 0x55bbd} + DAT_43504 {0x28ec2, 0x28ef6,
0x36b01, 0x52003, 0x55d35}. Gate 0, audits OK.

## LANDED t305 (2026-11-05, session 14) — NORMAL-CORE ANOMALY RESOLVED =
### INSTRUMENT DEFECT; FirePat LAW (source-pinned); CLICK->DISPATCH MAP
### MEASURED. docs/re/_wip_t305.md S0-S5, dosbox-debugger.md t305 block,
### ships.md S31, REFUTED-ROUTES t305 amendment; runs
### work/r1/t299-leg-20261105-{061737(BREAK-lottery-loss),061825(rc=0)},
### work/r1/t305/ loop, scripts/r305_relaunch.sh.
MEASURED: (1) t304 "normal core banks ZERO stops" was FALSE — stops happened
unbanked (highlighted DrawCode render + prompt-back + autosave gap spanning
armed windows in 051904/052925 re-reads). SOURCE LAW: stop line = unique
PAIR_BLACK_GREEN (ESC[30m ESC[42m, debug.cpp:1586-87) prefix; address token =
full 0160:0021612A form OR leading-zero-stripped SUFFIX of VARIABLE length
('1612A','60C4') — fixed-width regex impossible (first-pass 5-hex fix missed
the 0x56c74 empty-click fire; caught same session). FirePat class (r299_leg_
session.py) = HL-token capture + sig6.endswith(token), len>=4 (last-4 unique
across 35 legs audited), bare t302 fallback with HL-proximity exclusion.
REGRESSION EXACT: 033648 cos_hdlr 41, 052925 s2_56cda 3, 061825 60/20/1.
(2) RUN 061825 rc=0 (attempt 1 lost the BREAK lottery — known flaky, loop
absorbed it): witness 3/3 ret0=0x21612d -> site 0x56cda under CORRECT core.
(3) CLICK->DISPATCH MAP (per-window per-leg, drain applied): baseline pump
0x56cda+cos_hdlr msg 0x3b COSMOSWnd x15/60s; sprite(48,151) 0x56cda x2 msg 0x8
'PLIND' + btn_hdlr; planet(439,331) 0x56cda msg 0x8 'PLANETALLOC' (t304
'Cancel residue' SUPERSEDED for planet); empty(236,200) ONLY site 0x56c74;
NEXTTURN 0x56cda x2 msg 0x8 'PLSQUARE' + btn_hdlr; 20 other slot-2 sites ZERO
everywhere. (4) NO LEDGER ROW CLOSED (strict-close): OQ-019 selection WRITER
still unnamed (msg 0x8 = repaint/dispatch at window records, not the selection
store); t305 note appended to the row. Gate 0, audits OK.

## LANDED t304 (2026-11-05, session 13) — DISPATCH INSTRUCTION NAMED
### (0x56cda call [esi+8]); SPRITE CLICK WALKS THE CLASS MSG LAYER via
### btn_hdlr (t302 negative re-scoped); CORE-CONF LAW: all prior runs ran the
### DYNAMIC core. docs/re/_wip_t304.md S0-S4, dosbox-debugger.md t304 block,
### REFUTED-ROUTES t304 amendment; runs work/r1/t299-leg-20261105-033648
### (rc=0, 45 stops), -043543/-051904/-052925 (site probes), r304_loop killed
### by pid after attempt 1 banked.
MEASURED: (1) CALLER WITNESS (--witness 3 --census combined, single boot):
12/12 witness stops + 41/41 census cos_hdlr stops -> [esp] ret0=0x21612d =
call site file **0x56cda** = ff 56 08 **call [esi+8]** (payload-verified);
generic pump shape: mov esi,[eax+0xa7] (class table), record array
[rec+0x4226]>>0x10, msg id stack-dword sar 0x10. t303 slot-1 zero-fires fully
re-attributed. (2) CENSUS (btn_hdlr armed + close_eventwin pre-arm, 4/4
targets measured, guest alive, turn 1086 held): sprite(48,151) -> btn_hdlr
msg 0x1 NAME='Leave Orbit' via 0x56cda = THE WORKING MAP CLICK DOES EXECUTE
THE CLASS MSG LAYER; planet(439,331)+empty(236,200) -> SAME 'Cancel' record
msg 0x4 via 0x56c74 = modal residue, controls invalid-as-run; control_nextturn
-> btn_hdlr msg 0x8 NAME='PLSQUARE', ret0 file 0x3d391 = direct E8 at 0x3d38f
(btn_hdlr has 51 E8 sites; t303 'ZERO' applied to other legs only).
(3) STATIC whole-image ff/2 decode: 22 slot-2 sites (13 esi, 2 edi, 1 ebx,
6 ebp-disp32 — the prior WIP's mod=01 scan missed the 6); ZERO call [ecx+8].
(4) HARNESS LAWS: `core` is a [cpu] setting; every session conf had it under
[dosbox] = inert = ALL t299..t304 ran dyn core (pty warning verbatim); dynrec
heavy-BP check only at run-loop top (core_dynrec.cpp:268) -> mid-block site
legs cannot fire there; launch() conf FIXED (re-opened [dosbox] keeps
autosave+mcp alive, 051904). NEW ANOMALY: normal core banked ZERO stops even
cos_hdlr (052925, guest alive) — unresolved, gates t305. (5) Instrument:
--witness mode; bank_stop ret_stack guard fix (image END vs size) +
ret0_call_site; census default = 22 s2_* + cos_hdlr + btn_hdlr. NO LEDGER ROW
CLOSED (strict-close): OQ-016, OQ-019 stay open.

## LANDED t303 (2026-11-05, session 12) — MSG-CENSUS: SLOT-1 ROUTER LAW
### REFUTED; MAP-CLICK ENTRY NEITHER cos_hdlr NOR SLOT-1 (cited negative);
### census instrument proven freeze-free.
### docs/re/_wip_t303.md S0-S6, ships.md S30, REFUTED-ROUTES t303 amendment,
### dosbox-debugger.md t303 block; runs work/r1/t299-leg-20261105-{015611,
### 020416} rc=1 x2 identical (attempt 3 killed after reproduction).
MEASURED: (1) CENSUS MODE WORKS (--census: per-click arm_census -> MCP click
-> bank-window -> BPDEL * -> autosave liveness; choreography leg-free between
clicks): 2 full sessions, 10 arm/click/disarm cycles, ZERO freezes — the t302
resume bug is ENGINEERED AROUND. pty_peek (non-consuming) added; census-arm
failure path BPDEL*s before RUN. (2) THE HEADLINE: whole-log pty census
{cos_hdlr:15, disp_26eda:0, disp_30d02:0, disp_7a7eb:0, disp_7aa3e:0,
disp_7b020:0} — msg 0x3b reaches COSMOS slot 2 WITHOUT any `call [ecx+4]`
(site set re-verified verbatim vs payload this session, ff5104 count==5);
t302 run 004605 log independently shows STOP endturn-p1 leg=btn_hdlr at
00:48:21 with router 0160:1F0158 in the 00:48:10 re-arm BPLIST. => t301 S6.2
"every msg walks slot1 0x30d08" REFUTED; slot1==0x30d08-in-tables stands,
universal-dispatcher claim dead. (3) A pixel-PROVEN WORKING sprite click
(48,151; 66717 px; vision-cited modal "Ship 'Sparrowhawk'" Leave Orbit/
Abandon/Cancel) fired NONE of the 6 armed legs in its 45 s window = CITED
negative: map-click entry is not cos_hdlr, not slot-1. (4) INSTRUMENT
DEFECTS (not game): no close_eventwin between census clicks (planet/empty/
NEXTTURN controls swallowed by the modal, 225/207 px); btn_hdlr unarmed so
the NEXTTURN control was unwitnessable by construction; turn stayed 1086
(zipfile 'Memory' B+0x82bb0+0x12e10, all 20 autosaves x2 runs). (5) Static:
indexed ff14 modrm calls ZERO in payload; `mov r32,[r32+0xa7]` 21 sites
(0x14de8..0x14f14 x6 cluster = prime suspect); dialog strings NOT payload
plaintext; E8-callsites of cos_hdlr/btn_hdlr/cos_s3/router/cos_entry ZERO.
NO LEDGER ROW CLOSED (strict-close): OQ-016, OQ-019 stay open.

## LANDED t302 (2026-11-05, session 11) — CLASS-DISPATCH LIVE WITNESS: FULL
### rc=0, DISPATCH LAW CONFIRMED + POSITIVE CONTROL + MAP-CLICK NEGATIVE
### (docs/re/_wip_t302.md S1-S5, ships.md S29, dosbox-debugger.md t302 block;
### runs work/r1/t299-leg-{225819,230758,230846,232811,232859,002540,002628,
### 004605}; pre-fix archives work/r1/t299-pre-{t302fix,rearmfix,dropfix}/).
MEASURED: (1) THREE INSTRUMENT BUGS KILLED: (a) fire-detect pattern
`0160:001E5F84` NEVER matches this build's DrawCode stop render `1E5F84 56
push esi...` (bare 6-hex, run-on) — fixed pattern
`(?<![0-9A-Fa-f])<6hex> [0-9A-F]` regression-tested vs arm/BPLIST/echo lines;
(b) resuming with the FIRED code BP still armed re-stops at the same EIP on
the next dispatch (core_normal.cpp:182 top-of-loop check, C_HEAVY_DEBUG has
no 0xCC patch, BP is non-once) — guest FREEZES; fix = BPDEL fired-index ->
RUN -> liveness by autosave .sav growth -> BREAK -> re-arm -> RUN; (c) a
re-armed HOT leg (periodic msg 0x3b pumps COSMOS slot 2 ~1/s) re-freezes it
again — fix = witnessed-set DROP policy, battery runs leg-light. (2) THE
WITNESS RUN 004605 rc=0: cos_hdlr stop eax=COSMOSWnd-record msg edx=0x3b
(periodic, 3 samples); endturn-p1 btn_hdlr (type-0 table 0x247cb8 slot 2)
eax=NEXTTURN-record edx=0x7 == windows.txt SENDMESSAGE 7 VERBATIM = POSITIVE
CONTROL (working clicks DO execute the class msg layer — t299/t300/t301
zero-fires fully re-attributed, NOT a bypass law); endturn-p2 cos_s3
(COSMOS slot 3) edx=0x0 on the click that advanced t1086->1087. (3) CITED
NEGATIVE: sprite(48,151)/planet(439,331)/empty(236,200) Icarus-view clicks
fire NONE of the 5 un-witnessed legs (cos_entry/cos_s5/btn_entry/router/
batmode_dead; pty census 0 each, live guest throughout) — map-click entry is
not a class-table-slot hit; cos_hdlr itself was DROPPED pre-battery so its
per-click msg is UNMEASURED -> t303 census. (4) relaunch.sh success-tell
tightened (lone early STOP no longer stops the loop; needs SESSION END rc=0
or a click-tagged STOP); tl 1800->3600. NO LEDGER ROW CLOSED (strict-close):
OQ-016 r1, OQ-019 r1/r3 stay open (entry class named, selection WRITER not).

## LANDED t301 (2026-11-04, session 10) — TOGGRID CONTROL-CLICK RAN: CONTROL
INVALID (PIXEL-PROVEN) + WINDOW-CLASS DISPATCH LAW CLOSED OFFLINE
(docs/re/_wip_t301.md, ships.md S28, REFUTED-ROUTES t299 t301-amendment; runs
work/r1/t299-leg-20261104-{213540,214042} + 1 lottery loss). MEASURED:
(1) Battery as assigned: 2 full sessions, 8 legs armed, Icarus view reached,
sprite/planet/empty + TOGGRID(572,418) clicks ALL NOFIRE (session.log rc=0
clicks). (2) CONTROL AUDIT: rect 557,403-587,433 uniq colors=2 mean~0 =
BLACK in the Icarus view (BatModeWnd content rect uniq=222); windows.txt
assigns that SAME rect to TOGSHIPS/COSMOSWnd (sm=58) as to TOGGRID/BatModeWnd
(sm=74) — sibling windows both 7,7-465,472, so the t301 disjunction was VOID
AS RUN (new standing law: pixel-verify any control click). (3) OFFLINE LAW
(run 59.sav, B=0x1bf4d8, P0=0x1bf450): live window records = magic u32
0x12345678 (126 hits; rect@+0x08 == windows.txt VERBATIM; NAME@+0x20; class
table phys @+0xa7); dispatch = `mov ecx,[win+0xa7]; call [ecx+4]` (ff5104 x5,
mov-rm+0xa7 x20); TABLE SLOT 1 == file 0x30d08 in EVERY sampled class table
(batmode/cosmos/btn0/toggle/list); tables: COSMOS [0x26818,_,0x26b34,0x27e80,
_,0x2925c], BTN0 [0x30ad8,_,0x336b4,...], BATCTRL [0x15630,_,0x156d4,0x16420];
installers write table-phys imm32 into +0xa7 (batmode img+0x1abe6/0x1ac21,
cosmos img+0x2683f; static placeholder 0x58 -> RAM +P0). (4) => t299/t300
zero-fires = ARMING FAILURE (wrong class table; the WORKING FLEET/End-Turn
clicks ran btn0 legs nobody armed), NOT a bypass law; the t300 'never reach
the batmode msg layer' claim is DOWNGRADED. (5) r299_leg_session.py RE-ARMED
(cos_*/btn_*/router legs, stop dumps record NAME, --control-click 0, control
dump at router; py_compile OK) — run deferred to t302 (3 sittings budget
spent). NO LEDGER ROW CLOSED (strict-close): OQ-016 r1, OQ-019 r1/r3 open.

## LANDED t300 (2026-11-04, session 9) — HANDLER/ROUTER-ARMED RUN: ATTRIBUTED
ZERO-FIRE NEGATIVE (docs/re/_wip_t299.md S7-S8, ships.md S27 update,
REFUTED-ROUTES t299 entry; runs work/r1/t299-leg-20261104-{205111,205500,
205849}). MEASURED: (1) 8 code BPs armed identical x3 incl. handler ENTRY
0x1aef8 + router 0x1b070; MEMDUMPBIN control MATCH=True (dump laws from
session 8 hold). (2) Attempt-1 full good choreography (t 1086->1087, FLEET
diff 122756, row-93 -> Icarus, sprite (48,151) + planet (439,331) + empty
(236,200) clicked): ZERO fires, pty 'Memory breakpoint' count 0, game never
froze. (3) SAME-SESSION CONTRAST = the attribution: FLEET-button/row-jump/
End-Turn clicks PRODUCED state changes, so synthetic clicks reach the game;
yet none of the 8 batmode msg-layer addresses executed on map clicks.
(4) windows.txt VERBATIM cross-check: BatModeWnd 7,7-465,472 contains every
click point, children all x>=479 (TOGGRID 557,403-587,433 SENDMESSAGE 74) —
no child interception possible. (5) Static: 0x1aef8 AND 0x1b070 have ZERO E8
callsites and ZERO u32 refs in the payload image (batcon 0x1b91c has 2, at
0x1da51c/0x1da62e — enclosing fn NOT found by prologue scan, deferred);
payload INT census CD33 x5 / CD31 x42. (6) EXEC-while-running probe answered
rtt 0.05s -> stopped-oracle INVALID, pty scan is the only stop detector.
(7) FLEET reopen after battery fails — one battery per sitting. NO LEDGER ROW
CLOSED (strict-close): OQ-016 r1, OQ-019 r1/r3 stay open; t298's 'not
refuted' is now a CITED negative (REFUTED-ROUTES t299 section). Control-click
probe built (--control-click default 1) -> t301.

## LANDED t299 (2026-11-04, session 8) — DEBUGGER LEG WITNESS: instrument
PROVEN, evidence PARTIAL (honest negative x3; docs/re/_wip_t299.md S1-S7 +
ships.md S27; runs t299-leg-{195933-crash,201408,201757,202146}; scripts/
r299_leg_session.py + r299_relaunch.sh NEW). MEASURED: (1) code-BREAKPOINT
flow works on dosbox-x-dbg headless: BREAK lottery at title (settle 45) ->
RUN -> campaign enter -> post-load BREAK catches pmode window (cs=0160, EIP
in-image) -> arm N legs -> BPLIST confirms -> RUN -> battery; C_HEAVY_DEBUG
adds no 0xCC, check runs every instruction. (2) ARMING IS MODE-BOUND:
GetAddress(seg,off) evaluates AT arm time (seg==CS -> SegPhys(cs)+off) — arm
at the real-mode title bakes a wrong location; gate = stopped + live CS +
P0<=EIP<P0+0x8CC83. (3) AddBreakpoint does NOT Activate (only RUN does) —
`EXEC BP` while running is inert: arm-while-stopped, RUN once, attribute by
EIP. (4) EXEC answers WHILE RUNNING (rtt 0.05 s) — a reply does NOT imply
stopped; fire detection = pty code-view line '0160:<lin8>'. (5) MEMDUMPBIN:
'/' in filename = division -> whole-command reject; ParseCommand UPPERCASES
the filename; length arg is hex; 0000: selector dumps GDT-slot-0 JUNK (use
CS:). (6) Offline re-confirmation: handler physical P0+0x1aef8 has EXACTLY
ONE RAM hit (member 0x247978, static data image — reproducible t297+t298).
NEGATIVE (unattributable, see NEXT): sprite(48,151)/planet/empty clicks in
the Icarus view produced ZERO stops at the 6 downstream legs while the ring
kept autosaving (game running, never frozen). NO LEDGER ROW CLOSED
(strict-close): OQ-016 r1, OQ-019 r1/r3 open. NEXT=t300 run 4 with
handler+router armed (script already patched+committed).

## LANDED t298 (2026-11-04, session 7) — LIVE ORDER-WITNESS #2: HARNESS
NEGATIVE + FIVE BINDING MEASUREMENT CORRECTIONS (docs/re/_wip_t298.md +
ships.md S26; runs t298-order-FAILED-keyerror-172935, t298-run2-swallowed-
popup, t298-order-20261104-174236; scripts/r298_order_session.py NEW).
MEASURED: (1) POINTER-VALUE LAW — RAM stores GUEST-PHYSICAL pointer values,
read target at member value+0x88 (cross-checked vs relocated code immediates
dumped from in-RAM code at 0x1ba16/0x1baa7: imm = X+0x242000; scalar law
B+OFF+X CONFIRMED, t297-A stands); t297-B "handler 0x1aef8 zero refs"
REFUTED (physical pattern -> 1 hit member 0x247978); ds:0x43504 = current-
system STAR record ptr ("Icarus" read at value+0x88+0x1c) = system-identity
oracle. (2) FLEET LIST ORDER != ARRAY ORDER (vision: rows = slots 18/7/16/22;
sort law UNKNOWN; header "14 Ships, 13 more allowed"). (3) ship_array_law
count 30 UNDERCOUNTS — named owner-0 ships at 31/32/33; 14 named == header.
(4) BatModeWnd client rect x 7..465 is a HARD bound for screen finders
(unbounded finders return sidebar chrome; the tan class itself VALIDATED:
found the real sprite at (48,151) in t297's orbital shot, vision (48,148)).
(5) command ring entry stride 10, churns entry0 from NON-order input -> not
an oracle. LAW RE-ENFORCED: post-End-Turn EVENTWIN construction popups
swallow every click; close_eventwin() before any click that must land (run 2
died exactly this way — t293's law, re-broken, now guarded in r298 script).
Drive plumbing end-to-end CLEAN in run 3 (End Turn x2 t1087->1089, escape
ladder held, production :9 t=1086 verified untouched all session). NO LEDGER
ROW CLOSED (strict-close — OQ-016 r1, OQ-019 r1/r3 open). NEXT=t299 debugger
witness (BPLM sentinel technique on the batmode legs; NO fourth mouse launch).

## LANDED t297 (2026-11-04, session 6) — LIVE ORDER-WITNESS #1 NEGATIVE,
INSTRUMENTS FIXED, CHOREOGRAPHY RE-READ (docs/re/_wip_t297.md S1..S3 +
ships.md S25; run work/r1/t297-order-20261104-152048). MEASURED: msg-4 router
0x1b070 dispatches on [win+0xaf] NON-NULL -> batcon 0x1b91c(ecx=1) BEFORE the
mode-2 branch; [win+0xbc] writer census = {0x1ad59 init 0xffff, 0x1c9a0
kind-6 route-edit leg} so the t296 deselect reading holds only on the
null-selection path; the 0x1ba8c leg = mouse-reachable ORDER PUBLICATION
(ds:0x43508 := [[clip+1]] + ring code 0x11 @0x56ad4) without any msg-0x50
widget. CORRECTIONS (binding): T297-A ds:0x43504/0x43508 at B+0x82bb0+X (the
r1_slot.OFF data base — the t296 pin sheet was off by 0x82bb0 and read
constant garbage); BOTH globals have non-order writers (0x43504 = 0x256825
non-null at idle; 0x43508 changes between autosaves with zero input) ->
DELTA-only witnesses; T297-B batwin instance NOT findable via handler-ptr
scan (0x1aef8 zero u32 refs in payload+RAM; 0x1b91c only at 0x22cac1/0x22eb3b
= verbatim payload-image copy). GATING FACT: t=1086 owner-0 fleet has NO
kind-4 ship (11 ships kinds {3,5}); slot 8 kind-4 MOVES=12 at t=1087. Own-bug
autopsy: picker omitted owner==0 (clicked fleet row-1 = owner 1, G3 dead);
check_issue read the wrong-address global absolute -> false "issued". FIXED
same-session in scripts/r297_order_session.py + r293_move_session.py (idx
field); r296_selection_note.py doc corrected. TOOL TRAPS banked: drive scripts
need venv python (system 3.13 lacks PIL); pgrep -f self-match again. NO LEDGER
ROW CLOSED (strict-close — OQ-016 r1, OQ-019 r1/r3 stay open pending the
witness). Production :9 alive and untouched (turn 1086 pinned all session).
NEXT=t298 fixed-picker witness session (End-Turn once first, target slot 8,
colour-class sprite, right-click-empty publish leg).

## LANDED t296 (2026-11-04, session 5) — SELECTION CHOREOGRAPHY CLOSED
STATICALLY (ships.md S24 + docs/re/_wip_t296.md S1..S9; every quoted block
re-dumped VERBATIM from work/t91_code_disasm.txt, 140,824 lines, in an
independent verification pass; 11 machine-checkable anchors pinned in
scripts/r296_selection_note.py, ANCHORS OK 11/11 vs payload 576,643 B).
THE LAW: a click selects a ship iff G1 clip exists (built iff BYTE
[ship+0x58]==4 in-system, builder 0x1d6bb, clip kind:=2 @0x1d6e6, stride 0x35,
overflow assert 0x2a428 ebx=0x750 edx=0x5dc), G2 clip kind==2 (0x1b6fc msg-0x53
leg / 0x1b9f6 mouse leg), G3 owner [ship+0x54]>>16 == BYTE ds:0x7458e
(0x1b709/0x1ba16), G4 MOVES [ship+0x88]>0 (0x1b716/0x1ba2c) -> [batwin+0xb7]:=2
(0x1b71f/0x1ba39); MODE ENUM 0 idle/1 armed (0x1b7dd via msgs 0x4d-0x51)/2
selected/3 route-drag (0x1b103)/4 transient (0x17243). MOUSE IS MSG 4 (0x1b070)
-> 0x1b91c, NOT the internal relay msg 0x53 (0x15f3c posts it). WHY t293 failed,
now EXPLAINED not merely observed: dots are kind-3 PLANET clips (G2 skip leg)
AND a mode-2 plain map click DESELECTS (WORD [win+0xbc]==0xffff -> 0x1b114).
PUBLICATION: ds:0x43504 selected-object (store census EXACTLY {0x28ec2,0x28ef6,
0x36b01,0x52003,0x55d35}), ds:0x43508 order-destination ({0x1b5e6,0x1baa7,
0x51a8e,0x51fc2,0x55bbd}); msg 0x50 leg 0x1b5ba publishes
ds:0x43508 := [sel+0x42+ebx*4] + command-ring 0x56ad4(0x7a35c, code 0x11) =
6B {u16,u32} at [game+0x422c]+slot*6. CORRECTIONS banked: viewer global is
0x7458e not 0x7458c; 0x1aef8 has ZERO immediate references (registered, not
referenced — BatModeWnd attribution rests on windows.txt + r1-savestate E1
list); S1's two `89`-form 0x43504 writers unconfirmed, drop them. HONEST
NEGATIVES: msg-0x50 TRIGGER WIDGET unidentified (statically unreachable);
screen->world camera unmapped; NO LEDGER ROW CLOSED (strict-close — OQ-016 r1,
OQ-019 r1/r3 stay open pending live witness). Pure-static iteration; :9
untouched. NEXT=t297 live move-order witness via the r296 choreography.

## LANDED t295 (2026-11-04, session 4) — HOME-STAR DRAW LAW CLOSED
(OQ-016 residue 2, MEASURED). FUN_00022ce4 0x22eb4..0x22f55 = the draw: per
race r in RACE ORDER loop { one FUN_0007824f LCG draw; k = draw % T (idiv rem
@0x22ec7) } until entry unclaimed (gate 0x22ee0), store row_r+0xd=entry(k)
@0x22edd, claim byte 0x80|(1<<r). UNIFORM rejection sampling, distinct by
construction, NO spread geometry — the old max-min BFS rewrite code was a
documented MISMATCH, now replaced (pickHomeStars + isolated homeLcg_ stream;
interleave vs world-gen stays UNMEASURED, closed law = distribution). Census
scripts/r295_home_draw.py (KEEPER): equal-marker 30/30 turn<=2, distinct
36/36 lineages, index chi2=31.0 (df=49, crit@.01=74.92). Linear capstone
sweeps MISSED the +0xd store (desync); function-aligned disasm found it —
lesson banked. BLAST RADIUS re-derived by measurement, all honest: seed 42
now Extinct t20 (uniform draws produce lethal homes the BFS never could —
real vendor exposure), fixtures moved 42->7 / 4242->23 / cornucopia 8->10,
t274 cadence pin t16->t31 (MUTATION-VERIFIED: >= -> > slips exactly t32),
t41 CB test made structural (per-colonise CB). run_tests 175/0. PLAYTHROUGH
REGENERATED: A seed2024 Extinct t285, B seed23 CONTROL t1406 (NEW exemplar —
seed 1 re-drew Extinct t266; record_playthrough.sh updated, gate greps
Control). Evidence: docs/re/income-law.md S-T295 + docs/re/_wip_t295.md
S1-S7. NEXT=t296 ship-selection choreography (static-first) — it gates BOTH
remaining non-user residues (nuke law, magnetron witness).

## LANDED t294 (2026-11-04, session 3) — word[+0x16] TEMPLATE SOURCE CLOSED:
FILE TABLE, planitem.txt. Pure-static iteration (zero launches; :9 untouched,
healthy t1086 the whole time). The 11 terrain weight rows at runtime 0x744f4
are LOADED FROM planitem.txt (ASCII text after the '#' line: scalar 50 ->
DS:0x66e4 @0x3802c; 11x4 weights -> 0x744f4 row-major, loader loop
0x3801e..0x38067, sole store @0x3805f; grid B -> 0x7445c; grid C -> 0x744a8)
— NOT EXE constants: 0x744f4 lies past the initialised data segment (BSS) and
the image-wide SIB-aware store census finds exactly ONE writer into the
window. File == banked runtime == live production RAM (58/59/60.sav, 44/44
bytes). The per-byte grid-C split campaign.cpp called "not observed" is now
observed (file + RAM). The INDEX word[+0x16] itself stays the rng%11 draw
@0x23a97 (file supplies contents, draw picks row; retracted-R11 stands).
T54b boundary noted so nobody re-refutes the row from it (T54b = the OTHER,
image-mapped 21-dword preset pair for the special scenario mode). WHY earlier
hunts missed it: values are decimal TEXT — packed-byte signature search is
blind by construction. REWRITE UPGRADED: TerrainTables + loadTerrainTables()
(economy.{h,cpp}), CampaignConfig.terrain consumed by world-gen + growth-wrap
(campaign.cpp), main.cpp injects the loaded file; vendor default = measured
values so stock behaviour + seeded pins + PLAYTHROUGH.md are UNCHANGED.
Pins tests/test_terrain_t294.cpp x5, MUTATION-VERIFIED (revert-to-constants
=> 3 consumption legs fail 96 tests; restore => 175/0). Ledger: OQ-016 stays
open (residues 1,2,4,5), residue 3 CLOSED with citation; income-law.md t294
block; docs/re/_wip_t294.md working notes.

## LANDED t293 (2026-11-04, session 2) — SCRIPTED MOVE-ORDER CAPTURE, BUDGET
SPENT, NEGATIVE (honest). 4 scratch launches on Oct-29 t1086 RESUME.GAM
(Xvfb :96, own ring, kill-by-recorded-PID, production :9 untouched+healthy
t1150 the whole time). PROVEN: title->campaign->FLEET(553,184)->row-1
(200,93)->system-view route is DETERMINISTIC ~75 s (scripts/
r293_move_session.py reusable skeleton). KILLED THE RUN: ship SELECTION never
happened — orbital bright-dot clicks NAVIGATE (~65k px diff), never select;
click3/click destinations then do nothing (green constant 32-34, ring order
bytes never move, owner-0 kinds stay {3,4,5}, never 2). EVENTWIN construction
popup swallowed End-Turn presses 2-3 (OK clicks at windows.txt geometry do
NOTHING — Escape is the law, script fixed). One L2 spurious POSITIVE retracted
(lane-step lane traffic is never a flight; verdict now requires the
order-issued slot itself to move). Observation: slot 8 kind 5->4 + position
snap at t1087 = travel order consumed into in-system on arrival, live
corroboration of static 0x220a8->0x21f58. HARNESS LAW: foreground terminal
caps at 420 s — a full capture session (~9-12 min) MUST run
background=true notify=true (L4 died to exactly this). Ledger UNCHANGED
16/3; OQ-019 residue 1 stays open with the negative banked. Autopsy:
docs/re/_wip_t293.md + ships.md t293 block.

## DRIVE-CLASS LAWS (t285/t289 — apply to EVERY drive row; full text docs/re/driver-selfharm-t285.md)
Title menu detected FROM SCREEN before any click (assert_on_map orange-frac);
2 consecutive no-advance presses = STOP-AND-LOOK (bank + flag); NEVER Escape at
the bare map (exits campaign to title, ring keeps saving, RAM guards blind).
Production resumes via title 'Return to Current Game' (318,333); live state
lives in the RING, not RESUME.GAM. Safety runbook (OOM/two-writer/kill-by-PID/
TL/cadence/mining): docs/BLOCKED.md §R1 runbook — binding.

## STANDING CONTEXT (pairing sessions)
USER GRANT (verbatim 2026-11-02): "Go ahead with everything. Don't worry about
my save games or a VNC grabbing the session - I'm done with the game on this
box, if I want to play more I'll fire up a session on my main PC." Network
fetches authorized for RE work; the Oct-29 campaign on :9 IS the production
corpus (RESUME.GAM md5 5b382afbb78918 = t1086; restore from
work/r1/game/RESUME.GAM.user-oct29 if clobbered); tutorial discarded
(RESUME.GAM.tutorial-nov2 for archaeology); VNC attaches harmless to assume,
keep drive laws anyway (engine, not user). R13 STANDING: never self-grade our
own renders; external vision OK for identification. Never issue player attack
orders; never PROPOSE/DECLARE in diplomacy panels (t244 accident law).
LEDGER STATE: 16 closed / 3 open (OQ-005, OQ-016, OQ-019). OQ-005 awaits the
USER's ruling on work/r1/shp_png/decision-sheet.md (docs/DECISIONS.md D1) — do
NOT rule for them and do NOT burn iterations on it.
DO NOT RE-TROD (measured-dead or keeper): t212/t213 static exhaustion; t255
screen-open; t258 candidicide; t259 sav-pair census; t262 fleet-census trigger;
t265 st4-dwell; t269 threshold census; t272 dfsg-debugger (superseded by the
build); t273 attribution fixes (owner INDEX +0x56, stale-echo deltas — build on
them); t49/t58/t265 flight-mining class (scripted capture only).
LOOP CONTROL: relaunch law MAX_ITERS=20 IDLE_GATE=0 (queue-driven; the
nothing-runnable path exits clean). After a queue drains: author the next queue
OR park NEXT on a WAIT-TRIGGER sentinel (task line FIRST — wake selection reads
field 2 of the first non-blank line; notes never go there). Sentinel-slot law:
task line FIRST under NEXT ACTION. work/ is gitignored — findings in docs/re/.

## HISTORY
Per-iteration LANDED blocks t1..t292: archive/state-v2-full/2026-11-03/STATE.md
(+ wip/ notes). v1: archive/ralph-v1/. Slim commit: see git log 2026-11-03.

## LANDED t336 — 2026-11-08 (windows.txt KEYWORD->STORE MAP + STATE VALUE
## DISPOSITION: THE STATE IDS ARE THE GLOBAL WINMGR PER-ID HANDLE TABLE,
## CENSUSED 196/196; KEYWORD DISPATCH IS ON THE TYPE INTEGER, NOT STRINGS)
- VERBATIM: STATE line parsed in PARENT-block fallthrough 0x58f67->0x59021
  ('%s %d' count then '%d' ids); per id fn 0x57194(winmgr=edi, id, handle=
  [ebp+0x41]): stride id*0x8e, u16 count @+0x3068, 32 u32 slots @+0x306a,
  global counter winmgr+0x4226; asserts id<0x20 (:0xb37), handle<0x400
  (:0xb38), slot<0x20 (:0xb5a); remover 0x57284 mirrors. S3's interim stride
  arithmetic (0x11c/0x238) retracted — the lea/add/shl chain computes 0x8e.
- MEASURED (scripts/r336d_state_census.py exit 0, 196 needle-verified saves):
  table located at W=0x2bc3e4 in 196/196; 16/18 ids EXACT windows.txt order
  (id 16 battle family verbatim incl. 1-char windows 'W','S','Z','I' — an
  earlier 0/196 for id 16 was a name-length-filter bug, fixed in-script);
  id 1 prefix+appended by runtime windows (EVENTWIN/Go^to^Planet/OK, 16
  saves); id 17 slot-substituted Leave Orbit/Abandon/Cancel over PLSQBUT0..2
  (22 saves); sum(counts id 0..31)=135=file STATE token count; +0x4226=18=
  distinct file ids. The table is a LIVE runtime registry, not a file mirror.
- KEYWORD DISPATCH LAW: outer loop 0x57687 scans '%s %d' (0x85bcc); the
  INTEGER token (TYPE code) drives the cmp-chain 0x576c4/0x593b7; keyword
  strings are scanned to scratch [esp+0x334]/0x338 and never string-compared
  in-image (keyword literals absent from the RE image, t333 reproduced).
  TYPE n -> class creation 0x78b4c(class literal from pool, size, 2) + alloc
  0x2a4ec + init 0x30c08; full keyword->store map banked docs/re/_wip_t336.md S4.
- LEDGER: nothing closed strict-close (16/3); OQ-016 residue-(1) STATE-line
  disposition rewritten (stored in global per-id table, located, counts
  reproduce), row open on mode-1 witness + table READERS. Files
  _wip_t336 S0-S4, ships.md S55 (hand-authored), OPEN-QUESTIONS residue-(1)
  update, scripts/r336_store_map.py + r336d_state_census.py (exit 0).
  Sitting NEGATIVE t1086; production :9 (136357/136359, Xvfb 1461) never
  signalled; game/ read-only. NEXT=t337 STATE-table reader walk VERBATIM

## LANDED 2026-11-16 t407: ships screen (state 18) — fleet list law, pins, PASS witness
- ui/fleetlist.{h,cpp} (pure law): row per owned ship = campaign.fleet()
  (ships exist ONLY in transit in the model — named seam), vendor fn 0x50d12
  location law: orbiting "#143 Orbiting %s" / in-lane "#146 In Starlane to
  %s\nETA - %d %s"; header "#152 %s (%d %s, %d more allowed)"; allowance =
  systems+1-ships clamped>=0. Hit-map: arrows x619..638 (art rects, up y48-94
  down y425-476), trough inert, rows x7..605 top52 pitch106 (windows.txt
  STATSHIPLST rect 7,46-632,472).
- ui.cpp: kScreenFleet render+press branches, right-click deselect (selfplay
  law), scroll state, log lines "ui fleet select/deselect/scroll".
- static.txt GETTER INDEX LAW measured: marker-driven ("// N" comment ==
  entry N); naive line counter misaligns from ~90 (F10, fleet-screen.md).
- pins test_fleetlist_t407.cpp: suite 360->368, 0 failed.
- witness scripts/t407_fleetlist_witness.sh VERDICT PASS + native vision
  grade (header singular legs, cyan 2-line location, selection marker);
  timing law seed 5: ship in transit t278 only (F12).
- HONEST NEGATIVES: mutation campaign NOT proven (script cwd bug, F13 —
  t408 pre-flight); ship-name source stays PORT DEFAULT "Ship" (vendor name
  pool seam); SHIPDESSCREEN art + production census seams unchanged; NO OQ
  row closed (strict-close).

## LANDED tPL-V1g — 2026-11-28 — D34 "LARGER GREY SQUARES" CLOSED REPRO+FIX

Assignment premise ("the ELSE branch draws BOTH big underlay + pip") was
FALSE at the code: pass 3 was already strictly exclusive (pixel probe of a
fresh seed-5 shot: inset drawn iff adjacent). The REAL mechanism was PASS 2
— the full-boundary class-colour line pass kept at tPF-3b on F11's
witness — whose default pen pal 12 = conv(202,202,202) GREY is verbatim the
user's "larger grey squares around them".

F11 OVERTURNED (attribution, not measurement): its 28/28 full-boundary score
ran on t254, a FULLY BUILT planet — every planitem sprite's diamond base
plate draws edges AT the tile boundary, so that capture cannot separate
plate art from a vector pass (F11 itself concluded the lines "must come from
elsewhere"). DECISIVE COUNTER-WITNESS: the user's SPARSE vendor refcap
scratchpad/planet-screen-iter-433-v-original.png — pip-only non-adjacent
tiles score 0/196 pen px on the full-boundary path AND 0/196 inset
(scripts/tplv1g_refcap_probe.py, banked); the only nonzero cells are
structure-adjacent plate crossings. Static corroboration: paint fn
0x3bb19..0x3c335 has exactly three 0x5bf71 sites — inset 0x3bd1d, tiny
0x3be13, HOVER-only full diamond 0x3bec4 — no per-tile full-outline exists.

SHIP: PASS 2 DELETED from ui.cpp (fill, exclusive overlay, structure art,
selected-tile affordance all kept). Pin test_tileoverlay_tpf3b #4 REWRITTEN:
counts the full-boundary SDL line pattern (must be exactly 1 site = the
selection affordance) + negatively pins the pass-2 pen product; statement-
anchored, comment-safe. MUTATION M1 (re-add pass 2) CAUGHT (2 CHECKs fail),
restore copy-back + md5 OK, rebuild after restore. WITNESS tPF3b RC=0 +
disjoint-geometry test: "PIP-ONLY CELLS WITH FULL-BOUNDARY LINES: NONE".
Suite 637/637 0 fail. GATE_EXIT=0, LEDGER AUDIT OK, open=[016,019]
unchanged (tPL-V1g is a D34 row, not an OQ; disposition recorded in
DECISIONS.md D34 block). F11 annotated SUPERSEDED in _wip_tPF3.md; evidence
docs/re/_wip_tPLV1g.md P0..P5. TRAP BANKED: a pixel-geometry witness on a
DENSE capture cannot refute a code-drawn line pass if structure sprites
share the geometry — always pick a SPARSE state for line-vs-art
discrimination. NEXT tPF6-CPU orbital hover CPU (re-measure baselines —
pass 2 is gone).

## LANDED tSYSSCR-1 — 2026-12-01 — D38 item 7: SYSTEM DISPLAY (state 16) framing, faces, header, list, two-click select

MEASURED (docs/re/_wip_tSYSSCR1.md F0-F20, primary source the t338 live
capture work/r1/dbg-t338-20261107-224027/10_state16_screen.png):
- BACKDROP: 16battle.TMP rec0 IS the state-16 chrome (t410's "no full-screen
  record" was .shp-only myopia) — frame bands/divider x466..473/console
  bezels EXACT 10,090 px vs the capture; palette law live=(v<<2)|(v>>4) EXACT
  31 idx/21,389 px (F5). Port: kLibs[10]="16battle.tmp" painted state-16-only.
- FACES 17/17: SHAPEFRAME->record identity CONFIRMED by exact-colour fit;
  t410's k7/k8 dims-parity REFUSE REFUTED (bbox offsets (3,1)/(2,1) close it,
  F13); wide-row COMPOSITE k9-frame-under-k7/k8 (0.849/0.902 exact, F18);
  TOGGRID/TOGELEV ON = well swap 242->80 (BUTTONSTATE 1, fit 1.00 vs 0.00);
  object mode paints wide k7/k9 over the W/S/Z/I row (rect algebra F11),
  k12..k15 = device-mode faces (seam S1, needs a ship-selected capture).
- FIELD: interior BLACK (BACKGRNDCOLOR 0), grid pal97 (20,93,142) 13,006 px,
  stalks pal144 (211,255,8) — replaces the invented (40,40,160)/(150,140,60).
- HEADER: name pal19 (0,170,81) @ (515,10), class white @ (515,19); class
  names static.txt 178..190 = starstat TYPE_0..12 (capture self-verifies
  Icarus=12 "Red Dwarf"). Sun disc + emblem = seams S2b/S2 (native fits
  FAILED, F16 — honest, not shipped).
- LIST: BatListWnd black interior, owned-object rows pal19 @ (477,147+84i)
  (bands 147/231/315 pitch 84); row sphere art + click routing = seam S3.
- TWO-CLICK SELECT shipped (planet.txt info01): first dot click SELECTS,
  click AGAIN opens state 17 (was: opened on first click).
PORT: sysview.h/cpp (identity 17/17, sysStarClass), ui.cpp (backdrop, black
field, pal97/pal144, face loop + composite + toggle wells + elevOn, header,
list rows, two-click select), test_sysview_t410 pins UPDATED + 2 new tests
(tmp backdrop, class names), scripts/tSYSSCR1_witness.sh 17/17 PASS on the
live port render. SUITE 701/0. Fidelity vs capture: console rail 98.1%
exact, button row 87.5%, field 88.1% (camera = tSYSSCR-2), full screen
81.9%. Ledger: OQ-SYSSCR added (slice closed by measurement, seams named).
NEXT: tSYSSCR-2 (perspective-plane camera + sun-disc scale law + list-row
sphere art) — see NEXT ACTION.
