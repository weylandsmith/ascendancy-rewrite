# _wip_tSYSSCR14 — D38 ITEM 7 CONT (A): item-35 Automation slot-word slice size-up + wire-if-small

Inputs: STATE NEXT ACTION tSYSSCR-14; tSYSSCR-13 size-up (_wip_tSYSSCR13 A2
item (ii)); disasm bank work/r331_disasm.txt (0x394d8 body verbatim — no
Ghidra spin needed). Playcap unchanged 10,512,108,087 B / 2026-11-26 00:30:25
(verified this session) — no steering, assignment stands.

## F0 — FUN_000394d8 COST RESOLVER, VERBATIM (work/r331_disasm.txt
## lines 44058-44112; fn 0x394d8..0x39556 per functions_full.tsv 127 B)
Inputs: eax = planet-record ptr (PL), bl = SLOT INDEX (edx arg low byte —
callers pass cell/slot; di := dx kept as si), edx = extra arg (si).
- 0x394e1 mov di,dx; 0x394f1 ebx := [PL+0x10] (slot array base);
  bl := BYTE [ebx + edi*4 + 1]  ; slot byte1 = item id at slot (0xff free)
- 0x394f8 bl==0xff -> 0x39553 return eax=0xffff (FREE SLOT -> no cost)
- 0x394fd bl==0x17 (23) -> ship branch: 0x396cc(PL,slot) -> rec;
  [rec+0x58]==2 -> ax := [PL+0x77] (0x39516) else 0x396cc+0x4a41c
- generic: ax := WORD [itemIdx*0x14 + 0x73e48] (item-table cost word)
- X3 LEG 0x39545..0x39550 (VERBATIM):
    cmp bl,0x23          ; item id AT THE SLOT == 35 (Automation)
    jne 0x39553
    cmp si,WORD [ecx+0x52]   ; edx-arg == PL+0x52 word
    jne 0x39553
    imul eax,eax,0x3
KEY READING: bl at 0x39545 is the slot's ITEM ID byte (byte1), loaded at
0x394f4. The "+0x52 slot-word equality" seam from statuslist.cpp:74 is a
compare of the CALLER'S edx arg against PL+0x52 — NOT a word2 test. The
T39b completion write word2|=2 has NO consumer inside 0x394d8 (bl is byte1
only). RESOLVE: what is edx at the call sites, and what reads PL+0x52.
Call sites of 0x394d8 (r331 bank): 0x390a3 (completion check in
FUN_00038f68), 0x39573 (FUN_0x39558 days: si=[PL+0x44] IND, dx=[PL+0x52],
cx=acc [PL+0x50]), 0x3bf78, 0x3c669, 0x3dd8b.

## F1 — SEMANTIC CORRECTION (from work/coswnd_decomp/38f68.c, the
## FUN_00038f68 decompile, banked Oct 12): "+0x52" IS THE PENDING-SLOT INDEX
## WORD, not a per-slot word. The slot array is param_1[4] ([PL+0x10]),
## 4 bytes/slot: byte0=terrain/class, byte1=item id (0xff free), word2=flags,
## byte3=shield byte. Evidence (38f68.c line numbers):
- L100 pbVar7 = slot[ [PL+0x52] ]; L101-109: slot byte0&8 (rocky) -> AND
  0xF7 + byte1=0xff (T39a rock-consume); else word2|=1 (normal activate).
- L124-128 item 36 ($): word2:=0; byte1:=0xff; byte0:=1 (T39b terraform).
- L129-132 item 35 (#): slot word2 |= 2  (THE item-35 write — on the slot at
  index [PL+0x52]).
- L137-146 generic flag&8: slot byte3:=0; word2 |= (id==0x1b?0x23:0xf)<<8.
- L147-149 TAIL: [PL+0x52]:=0xffff; byte[PL+0x15]:=0xff; word[PL+0x14]:=0
  (pending slot/item/acc cleared — NOT the slot array).
- L56 + L67: the cost probe FUN_000394d8 is called with the pending slot in
  [PL+0x52]; resolver 0x3954a `cmp si,[ecx+0x52]` therefore reads "the slot
  being priced IS the pending slot". bl at 0x39545 = slot byte1 = item id AT
  THE SLOT. => X3 LAW (inferred from F0+F1, pending call-site check):
  pricing the pending slot when its byte1==35 (Automation) triples the cost.
  word2|=2 has NO consumer inside 0x394d8 — the seam note in
  statuslist.cpp:74 mislabels [PL+0x52] as "+0x52 slot-word"; it is the
  planet-record pending-slot word.
OPEN: who writes slot byte1 = item id (order path) and whether byte1 PERSISTS
after completion (38f68 frees byte1 only for 36/38/rocky; normal activate
sets word2|=1 and leaves byte1 = id) -> if it persists, the x3 leg prices
REBUILD-ON-A-COMPLETED-AUTOMATION-SLOT. Probes: order-path writers of
byte1/+0x52; edx at call sites 0x3bf78/0x3c669/0x3dd8b; word2|=2 consumers.

## F2 — CALL-SITE MAP OF 0x394d8 (r331 bank, verbatim ranges):
- 0x390a3 (FUN_00038f68 completion check): edx = [PL+0x52] pending slot ->
  cmp acc >= cost. THE completion gate itself.
- 0x39573 (FUN_0x39558 days): si=[PL+0x44] IND, dx=[PL+0x52], acc=[PL+0x50]
  -> 0x47010 days math. x3 leg APPLIES here (dx==[+0x52] tautologically
  true when slot!=0xffff): DAYS FOR THE PENDING AUTOMATION ARE x3.
- 0x3bf78 (planet-window paint, ds:0x43508=current planet record): guard
  0x3bf34 ax:=[PL+0x52]; cmp eax,edx(esp+0x330 = hovered slot); JNE 0x3c0cf
  — call ONLY when hovered slot == pending slot; edx=edi (hovered slot).
  x3 leg fires on this path too (si==[+0x52]).
- 0x3c669: guard 0x3c645 dx:=[PL+0x52]; cmp edx,ebx; jne 0x3c723 — same
  hovered==pending gate; then edx=[esp+0x330] (hovered slot).
- 0x3dd8b (status-list row, ds:0x43508): 0x3dd30 dx:=[PL+0x52];
  0x3dd39 cmp edx,0xffff; jge 0x3dd48 (skip if no pending); al := slot byte1
  of the PENDING slot; 0x3dd48 cmp al,0xff je skip (pending slot free);
  edx := [PL+0x52] at 0x3dd85 -> call. x3 leg tautologically TRUE.
=> EVERY PRODUCTION CALL SITE passes edx == [PL+0x52] (the two UI sites
gate on hovered==pending first). So the x3 leg reduces to: IF THE PENDING
SLOT'S byte1 == 35 (Automation), THE COST/DAYS OF THAT PENDING BUILD ARE
TRIPLED. The cmp si,[ecx+0x52] is a tautology-guard at every site
(defensive: 0x394d8 is generic over slot index).

## F3 — CORRECTION TO income-law.md S8 (S8 said "item 23 (Ship) ... TRIPLED
## when the queried cell == +0x52" — CONFLATION): the Ship leg and the x3
## leg are DIFFERENT branches. 0x394fd cmp bl,0x17 (23=Ship) -> design-value
## cost branch (0x39502..0x3952a, NO imul); the x3 leg 0x39545 cmp bl,0x23 =
## 35 = AUTOMATION (planitem row plitem35 "#Automation", extracted/ascend00/
## planhelp.txt:797; index 35 per income-law S7 recalc-value map 0x21/0x22/
## 0x23 = 33/34/35). bl at 0x39545 = slot byte1 (loaded 0x394f4) EXCEPT when
## the slot arg == 0xffff, where bl is the CALLER-SET byte: the completion
## gate 0x39094 sets bl := [PL+0x54] (pending-item byte); UI sites preset
## ebx=0xff (no x3 when no slot). So x3 fires iff (slot==[PL+0x52]) AND
## (the item at that slot / the pending item == 35). AUTOMATION BUILDS COST
## 3x TABLE COST AND TAKE 3x DAYS. income-law S8 sentence needs amending.

## F4 — word2|=2 (0x3920d, item-35 completion write) CONSUMER CENSUS:
## EVERY reader of slot word2 ([base+idx*4+0x2], 27 sites in r331 bank):
## bit0 tests 0x38679/0x3869e/0x38d5a/0x38d95/0x38dd0/0x39ae5/0x4ad87/
## 0x509ab (all `xor ah,ah; and al,1`); UPPER-BYTE charge reads 0x396f2
## (sar 8)/0x397fa (RMW preserves upper); whole-word!=0 test 0x3e06d
## (progress-line skip); writers 0x21f37/0x391ce (=0), 0x3895e cmd0 (=1),
## 0x389aa cmd0 (|=count<<8), 0x3920d (|=2 THE item-35 write), 0x3928b
## (|=shield<<8), 0x3ca2c (and 0xfe clears bit0), 0x35cd6 (byte=dl).
## => BIT1 HAS NO TEST ANYWHERE. The Automation word2|=2 is DEAD STATE
## (same class as the T271 S4 shield byte). The LIVE Automation law is the
## x3 COST leg keyed on byte1==35, which keys on the PENDING ITEM ID — the
## port ALREADY models that (pendingItem). NO slot-word state needed.
## The statuslist.cpp:74 seam note ("needs the +0x52 slot-word equality
## state") is a MISLABEL: +0x52 is the planet-record PENDING-SLOT word
## (port analog = pendingCell, shipped tPLACE-1), and the equality is
## tautological at every call site. PORTABLE SLICE: cost x3 for item 35 at
## the completion gate + every days/cost display site.

## F5 — CALL-SITE CENSUS IS EXHAUSTIVE (6 calls in the whole image,
## work/r331_disasm.txt `grep -c "call 0x394d8"` = 6): 0x390a3 (completion
## gate, bl:=[PL+0x54] pending item, edx:=[PL+0x52]); 0x39573 (FUN_0x39558
## days: bl=[PL+0x54], dx=[PL+0x52]); 0x3bf78 + 0x3c669 (planet-window paint,
## ebx preloaded 0xff, edx = HOVERED slot, both GATED on hovered==[PL+0x52]);
## 0x3dd8b (status row: bl = byte1 of the PENDING slot, edx:=[PL+0x52]);
## 0x3e08f (the "No progress is being made" line: 0x3e06d skips unless the
## row's slot word2 == 0, i.e. slot has no queued item -> bl stays 0xff ->
## x3 CANNOT fire there). => NO site prices a non-pending slot: the
## `cmp si,[ecx+0x52]` equality is satisfied at every site by construction.
## THE LAW (cited): cost(slot) = item-table COST word (0x73e40+8+0x28*id),
## TRIPLED iff the priced slot is the pending slot AND the item id there (or
## [PL+0x54] when slot==0xffff) == 35 AUTOMATION. Item index 35 == Automation
## is CITED by the help-file mapping extracted/ascend00/planhelp.txt
## (#Automation -> help plitem35 at :797; neighbours #Endless^Party->plitem33,
## #Scientist^Takeover->plitem34, #Terraforming->plitem36) and agrees with
## income-law S7 (recalc 0x21/0x22/0x23 = 33/34/35) and campaign.h:483.
## AUTOMATION TABLE COST IS 1 (extracted/ascend00/planitem.txt row
## "Automation 0 0 0 0 1 1 51 0 255" -> IND/RES/PROS/MPOP/UPOP/COST/REQ/FLAG)
## => vendor Automation build costs 3 INDUSTRY and takes 3 INDUSTRY-DAYS; the
## port pays 1. Real behavioural delta, tiny port slice.
## SHIP LEG IS SEPARATE: 0x394fd cmp bl,0x17 (23=Ship) computes the DESIGN
## cost (0x396cc/+0x4a41c) and jumps to 0x39545 where cmp bl,0x23 FAILS ->
## ships are never tripled. income-law.md S8's sentence "item 23 (Ship) ...
## TRIPLED when the queried cell == +0x52" conflates 0x17 with 0x23 — AMENDED.
## AI NEVER SEES THE x3: the selector FUN_0003f130 candidate rows are surface
## 0..21 + the named special legs 0x3f7eb (0x16), 0x3f837 (0x17 Ship),
## 0x3f909 (0x19), 0x3f997 (0x18) — item 35 is never AI-ordered, and the
## selector's 70-day abort test (0x3f6eb `cmp eax,0x46` on COST/IND) uses the
## RAW table cost, not 0x394d8. So the x3 is a HUMAN-order-only pricing law.

## F6 — PORT SLICE (small; WIRE): four cost/days consumers read `pi->cost`
## raw today: campaign.cpp:1236 completion gate (`ps.buildAcc >= pend->cost`),
## planetview.cpp:42 statusDays, ui.cpp:2769 statusDays (status-list line 2),
## indpopups.cpp:156 countdownDays (the SEAM TPLB2-A note names exactly this
## site). Port shape: ONE helper (single definition = mutation anchor)
## `buildCost(int tableCost, int item)` = item==35 ? 3*tableCost : tableCost,
## called at all four sites. No slot-word vector needed: F5 shows every
## vendor call prices the PENDING slot, and the port's pendingItem IS
## [PL+0x54]. word2|=2 stays UNMODELLED as DEAD STATE (F4 census) — same
## class as the T271 S4 shield byte, so the tSYSSCR-13 "needs per-SLOT word
## state" framing is RETIRED by F4+F5.

## F7 — WIRING DECISION (tSYSSCR-14): WIRE. One helper (single definition =
## mutation anchor) `int buildCostWord(int tableCost, int item)` in
## campaign.h/.cpp: item==35 -> 3*tableCost else tableCost (0x39545..0x39550;
## cmp bl,0x23; imul eax,3). Call sites (every port consumer of the PENDING
## item's cost, each a cited vendor 0x394d8 caller):
##  1 campaign.cpp buildPhase gate  (vendor 0x390a3 cmp ax,[+0x50])
##  2 planetview.cpp:42 statusDays  (vendor FUN_0x39558 sites 0x3cfa6/0x5080d
##    — 0x39558 itself calls 0x394d8 with dx=[+0x52], x3 applies)
##  3 ui.cpp:2769 status-list line2 (vendor 0x3dd8b status row)
##  4 indpopups.cpp:156 PlInd popup (vendor key-1 body 0x3dd17..0x3dd8b)
##  5 projbox.cpp:49 projectBoxDays (vendor 0x3cfa6 -> 0x39558)
## NOT wired: campaign.cpp:1884/2601 ship-launch cost (item 23 Ship — the
## 0x17 design-cost leg, x3 leg NOT taken for 0x17, F3); selector 70-day
## abort 1677 (vendor 0x3f6d8 reads the RAW table word, no 0x394d8);
## planetview.cpp:125 ProjectOption list price (shopping list = raw table
## cost, the x3 gates all price the PENDING slot only); 0x3e08f "No progress"
## row (bl preset 0xff -> x3 cannot fire, port draws no number there).
## word2|=2: NOT modelled (F4 dead state). Automation table COST = 1
## (planitem row 35) -> vendor Automation build = 3 IND / 3 days, port paid
## 1: REAL behavioural delta on the completion gate, not display-only.
## REFUTED t271 amendment: the "needs per-SLOT word state" deferral is
## RETIRED by F4+F5 (equality tautological at all 6 sites; bit-1 consumer
## census = ZERO of 27 word2 sites); reopen-(a) already satisfied t13.

## F8 — LANDED + MUTATION 8/8 (2026-12-04)
WIRED: game::buildCostWord(tableCost,item) (campaign.cpp, single definition
= mutation anchor; item==kAutomationItem(35) ? cost*3 : cost) at FIVE cited
sites: buildPhase completion gate (vendor 0x390a3), planetview statusDays
(0x5080d->0x39558), ui.cpp status-list row (0x3dd8b), indpopups PlInd KEY-1
(0x3dd17->0x3dd8b; SEAM TPLB2-A CLOSED for the x3 half), projbox
projectBoxDays (0x3cfa6->0x39558). NOT wired (with reason): ship-launch cost
(campaign.cpp ship budget — item 23 takes the separate 0x17 design branch,
x3 unreachable), the AI selector 70-day abort (0x3f6d8 reads the RAW table
word), the project-list price column (shopping list prices the not-yet-
pending item), 0x3e08f "No progress" row (bl preset 0xff -> leg cannot fire).
PINS tests/test_automation_tsysscr14.cpp x4 (suite 744->748/0): P1 law-fn
value table (35 -> x3; 23/36/38/34/-1 passthrough); P2 COMPLETION-GATE turn
count (order 35 at IND 1..2 -> still armed after tick 1, completes at
ceil(3*cost/IND); a passthrough gate completes on tick 1); P3 the three
display seams vs a LITERAL 3*COST expectation with a discriminating-fixture
guard (table-days != x3-days at the fixture's acc/ind); P4 wiring text-pins
(gate expression + fn body + all four display sites).
MUTATION scripts/tSYSSCR14_mutate.py (work/r1/tSYSSCR14_mutate.out): PRE-
FLIGHT GREEN, 8/8 CAUGHT — M1 law passthrough (P1/P3/P4), M2 x3-every-item
(P1/P2-via-campaign_build_queue_law_oq016/P4), M3 wrong id 36 (P1/P3/P4),
M4 gate wiring dropped (P4), M5 planetview wiring (P3/P4), M6 indpopups
wiring (P3/P4), M7 projbox wiring (P3/P4), M8 status-row wiring (P4).
AFTER-RESTORE GREEN, all five touched files md5-verified against the
pre-campaign snapshot. NOTE M2's catcher set includes the PRE-EXISTING
campaign_build_queue_law_oq016 pin (an x3-on-everything build breaks the
general queue law) — the general suite already guards against over-tripling.
HONEST NEGATIVE: ZERO vendor witnesses of an item-35 completion exist in the
capture corpus (t271 census: item 35 appears in ZERO slots across 1074
saves), so this wire is LAW-DRIVEN from cited branch tables + the exhaustive
6/6 call-site census, not witness-driven; strict-close of the OQ-016 row
still awaits the D3 user adjudication, not this slice.
