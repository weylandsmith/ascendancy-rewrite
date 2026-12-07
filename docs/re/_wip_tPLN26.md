# tPLN2-6 — THE PLANET POPUP "AUTOMATE" BUTTON (D43 planet item, last open user-defect row)

Task (STATE.md NEXT ACTION): measure the vendor Automate order law (fn 0x38840
mode ecx=2, item ebx=0x23), the popup-button eligibility gate, and the
"Automated <item> on <type> Square" text leg; compare against the port's
kPbAutomate refusal (ui.cpp ~1501); port + pin.

SITTING CHECK (first action): work/r1/playcap/live-timeline.jsonl mtime
2026-12-06 21:04, tail 200 KB = 8 rows all turn 1086 == banked ring max, zero
USER: lines. NO new sitting; assignment stood.

## A0 — THE ITEM TABLE (extracted/ascend00/planitem.txt parsed this iteration)
Count line "39 22 9" at file line 55; 39 item rows follow (name line then a
numbers line IND RES PROS MPOP UPOP COST REQ FLAG [255]):
  35 Automation            0 0 0 0 1 1  REQUIRES=51  FLAG 0
  36 Terraforming          0 0 0 0 1 50 REQUIRES=26  FLAG 0
  37 Lush^Growth^Bomb      0 0 0 0 1 200 REQUIRES=62 FLAG 1
  38 Xeno^Archeological^Dig 0 0 0 0 1 50 REQUIRES=6 FLAG 0
Runtime record stride 40 (0x28, loader 0x381d5 `add eax,0x28`); byte map
(0x73e40 base, loader 0x38261..0x382bb): +0 IND +1 RES +2 PROS +3 MPOP
+4 UPOP +5 COST-word(+0x73e48) +6 REQUIRES(+0x73e45) +7.. FLAG WORD(+0x73e46)
built by OR-ing (1<<flag-token) at 0x381a6..0x381be (loop bounded 8 tokens).

## A1 — THE DISPATCH (banked in _wip_tPLN2-1.md P4, re-read byte-exact)
Handler 0x3da8e (msg 0x3a = static-id 64 "Automate" minus 6):
  0x3da91 ecx=2 (MODE)  0x3da98 ebx=0x23 (item 35 = AUTOMATION)
  0x3da9d edx = WORD[widget+0xab] (the armed cell)
  0x3daa4 eax = ds:0x43508 (world)   0x3daa9 call 0x38840
  then 0x3dab0..0x3dac5 parent msg 0x32 arg 0 ecx=0xa = DISMISS UNCONDITIONALLY
  (same tail as the Abandon handler — refusal is silent, popup still closes).

## A2 — fn 0x38840 MODE DISPATCH (0x388ba..0x388cc, re-read byte-exact)
mode = cl. cmp cl,1 / jb 0x38b8a ; jbe 0x389be (mode 1 = ABANDON, P5) ;
cmp cl,3 / jbe 0x38a38 (modes 2 AND 3 share one leg) ; else recalc-only 0x38ba4.
Prologue 0x38846: esi=world; 0x3888b kind = (cell < WORD[world+0x18]) ? 0 : -1
(surface/orbital); edi = world+0x10 + 4*cell (the cell record: byte+0 terrain
flags, byte+1 item, word+2 state).
EARLY GUARD 0x38857: cell == 0xffff (no cell armed) -> the item's FLAG bit1
(WORD[0x73e46+40*item] & 2) must be set AND mode==2, else return 0 (0x38b92).
Item 35 FLAG=0 -> a CELL-LESS automate press is a NO-OP (matches the tPLN2-5
"cell-less leg never arms" family).

## A3 — THE MODE-2/3 LEG 0x38a38 (re-read byte-exact) — AUTOMATE GATE
  0x38a38 je 0x38a9f            ; mode==3 jumps straight to the tail (the
                                 "queue-without-checker" order path)
  0x38a3a..0x38a5a: if planitem FLAG bit1 (WORD[0x73e46+40*item] & 2) -> SKIP
     the checker (item 35 FLAG = 0, so the checker RUNS for Automate)
  0x38a5c..0x38a6c: eax = 0x3830c(esi world, ebx=cell, edx=item);
     test eax,eax / je 0x38b92 = REFUSE (recalc-only, return 0). THE ELIGIBILITY
     GATE IS THE GENERIC BUILD CHECKER 0x3830c — the same predicate as Build.
  0x38a72..0x38a7f: state = WORD[edi+2] & 1 (ACTIVE); if ZERO -> 0x38a9f (an
     INACTIVE cell skips the item-35 special case and takes the generic tail)
  0x38a81: cmp item,0x23; jne 0x38b92 = REFUSE (an ACTIVE cell + a non-Automation
     item is not a legal mode-2 order)
  0x38a8c..0x38a99: if WORD[edi+2] & 2 (ALREADY AUTOMATED) -> 0x38b92 REFUSE.
     ** THERE IS NO UN-AUTOMATE PATH ** (bit 1 is never cleared anywhere —
     the only writer image-wide is an OR, see A7).

## A4 — POPUP BUTTON GATE (fn 0x3d2fe composition, msg 1 leg) BYTE-EXACT
  0x3d51d ebx=0 / edx=0x23 (item 35) / bx = WORD[widget+0xab] (the ARMED CELL)
  / eax = ds:0x43508 world -> 0x3d533 call 0x3830c -> 0x3d538 test eax,eax /
  je 0x3d591 (skip) -> 0x3d53f ecx=0x3a appended to the button list.
  THE BUTTON SHOWS IFF 0x3830c(world, cell, 35) == -1 (legal), the SAME
  predicate the per-item Build list uses at 0x3d579 (0x3d559 skips item 5).
  Button order in the list (0x3d44b..0x3d5a8): 0x34 Create Colony (when cell
  item==0xff, 0x3d444), 0x38 Refit (0x3d464 0x49768 ship test + foreign owner),
  0x37 Leave Orbit (0x3d49a when 0x3958c(world,0x18) != -1 i.e. a ship cell),
  0x35 Abandon (cell ACTIVE 0x3d4e7 AND own planet 0x3d4ef), 0x3a Automate
  (checker), 0x33 Cancel LAST (0x3d599) with 0xa0 = the button width.

## A5 — THE CHECKER'S AUTOMATION RULE (0x3830c rule F, 0x38576..0x385b5)
  *** CORRECTION TO _wip_tPLN2-4.md T2: "RULE F 0x38576: item==35 (Lush Growth
  Bomb)" MISLABELS THE ITEM. planitem.txt (A0): INDEX 35 = Automation, INDEX
  37 = Lush^Growth^Bomb (and 0x391fe's item-0x25 completion leg = the
  +10-prosperity bomb, corroborating 37 = the bomb). tPLN2-4's rule-D/rule-G
  conclusions are UNAFFECTED (rule D keys item 38 = dig; rule G exempts 5/35).
  VETO polarity in 0x3830c: `xor edi,edi` = VETO, `mov edi,-1` = no veto;
  0x386fe exits legal iff ebp!=0 AND edi!=0 (else eax=0 at 0x3870d).
  RULE F (0x38576): `cmp dl,0x23 / jne 0x385b5` — APPLIES TO ITEM 35 ONLY
    cell = world+0x10 + 4*cell
    0x3859c WORD[cell+2] & 1 (ACTIVE) == 0 -> VETO (empty/inactive cell)
    0x385a0 BYTE[cell+1] == 0x17 (Ship)   -> VETO
    0x385a6 WORD[cell+2] & 2 (AUTOMATED)  == 0 -> NO VETO (fall through legal)
    0x385b5 -> VETO (already automated)
  SHARED LEGS every item passes (0x3830c prologue + rules A/B/C/D/G):
    REQUIRES 0x38364..0x383ad: req = BYTE[0x73e45 + item*40]; if req != 0xff
      and req < ds:0x74744 (tech count) then the restree OWNED-MASK dword
      ds:0x7478b + 75*req read `sar 24` = its TOP BYTE must have bit (1<<owner),
      ELSE ebp stays 0 = ILLEGAL. Item 35 REQUIRES = restree row 51.
      (Same owned-mask field OQ-016's t326 note located at ds:0x7478e+0x4b*i.)
    POP HEADROOM 0x383b3..0x3841d: legal iff
      (WORD[world+0x42] pop - WORD[world+0x4c] upkeep
        + (BYTE[world+0x54] queue item != 0xff ? UPOP(queue item) : 0))
      >= signext UPOP(item)   [UPOP = record byte +4 = 0x73e41 sar 24]
      — the currently-QUEUED project's upkeep is GIVEN BACK when testing the
      new order. Item 35 UPOP = 1.
    RULE C 0x384db SKIPS items > 30 -> AUTOMATE IS OFFERED ON ORBITAL SLOTS TOO
      (the tPLN2-4 rule-C finding covers items <= 30 only).
    RULE D 0x38519 RUNS: veto iff (cell byte0 & 8) != (item == 38) -> for item
      35 a RUINS cell VETOES automation; orbital slots (byte0 bit3 clear,
      tPLN2-4 measured 5790/5790) pass.
    RULE G adjacency 0x385b7 SKIPS orbital cells (0x385b7 jae 0x386fe), skips
      ACTIVE cells (0x385e0 test bit0 / jne 0x386fe) and skips items 5 and 35
      (0x385f6 / 0x385ff) -> rule G is a NO-OP for Automation.
    Slot bound 0x3843a: cell index >= WORD[world+0x1a] -> exit (tPLN2-4 law).
    RULE A 0x38446 item<39: FLAG&1 set -> VETO unless owner race record byte
      0x12fb3[owner*40]==2 (the "species-unique" flag); Automation FLAG=0 -> no
      veto from rule A.

## A6 — THE AUTOMATE WRITE: A QUEUED PROJECT, NOT A FLAG SET
  (fn 0x38840 mode-2 leg + shared tail 0x38a9f, byte-exact; completion leg
  0x391fe in the per-turn build fn.) THE PRESS DOES NOT SET THE FLAG:
    TAIL 0x38a9f (modes 2 and 3):
      0x38a9f edx = WORD[world+0x52] (the ONE-SLOT BUILD-QUEUE cell); if >= 0:
        0x38ab0 if the OLD queue cell's item == 0x17 (Ship) -> 0x396cc +
          0x49d2c = THE SHIP DEATH HANDLER: ordering Automation SCUTTLES a
          queued, not-yet-active ship (same death handler as Abandon, P7).
        0x38ac3..0x38ae2 if that old queue cell is INACTIVE (state bit0 clear)
          -> BYTE[old cell +1] = 0xff (the never-started order is erased).
      0x38af5 WORD[world+0x52] = 0xffff (queue cell cleared)
      0x38afb if planitem FLAG & 2 -> 0x38b1e (skip the cell-item write)
      0x38b0e WORD[world+0x52] = the ARG cell (the queue now points AT this cell)
      0x38b16 cmp item,0x23; je 0x38b1e -> **FOR AUTOMATION THE CELL'S ITEM
          BYTE IS NOT TOUCHED (the structure stays in place)**; every other
          item writes BYTE[cell+1] = item at order time.
      0x38b26 BYTE[world+0x54] = item (the queue ITEM byte = 35)
      0x38b29 if planitem FLAG & 4 -> progress seed 0x38b54 call 0x39b6c,
          BYTE[cell+3]=0, WORD[cell+2] |= progress<<8. ITEM 35 FLAG=0 -> SKIPPED.
      0x38b75 ebp = -1; call 0x38ba4 (the planet recalc); return -1.
  THE FLAG IS SET AT COMPLETION: the per-turn build fn 0x39005..0x39212
  switches on the QUEUE ITEM BYTE[world+0x54]:
    0x391c3 item 0x24 (36 Terraforming): WORD[cell+2]=0, BYTE[cell+1]=0xff,
      BYTE[cell+0]=1 (terrain := 1 Primordial) — SIDE FINDING, banked.
    0x391fe item 0x23 (35 Automation): `or BYTE[world+0x10 + 4*WORD[world+0x52]
      + 2], 0x2` — **CELL STATE WORD BIT 1 = AUTOMATED**, the ONLY bit-1 writer
      image-wide (grep for `or BYTE[..+0x2],0x2`: exactly ONE hit, 0x3920d).
    0x39212 item 0x25 (37 Lush Growth Bomb): once-ever latch world+0x66 bit0 ->
      WORD[world+0x55] += 10.
    0x39290 WORD[world+0x52] = 0xffff (queue cleared on completion).
  COST OF THE AUTOMATION PROJECT: cost getter 0x394d8(world, cell) =
  WORD[0x73e48 + 40*item] where item = the CELL's item byte, with 0x39545
  `cmp bl,0x23 / cmp si,WORD[world+0x52] / imul eax,eax,3` = x3 ONLY when the
  CELL's item byte is 35 (a cell literally carrying Automation) — for the
  normal Automate press the cell keeps the STRUCTURE item, so the queue
  progress leg (0x390a3 compares accumulated industry WORD[world+0x50] against
  0x394d8's cost) charges THE STRUCTURE'S COST AGAIN. The x3 leg is reachable
  only for a cell whose item byte is 35 (a mode-0 build of item 35 onto an
  empty cell, which the UI never offers since rule F vetoes Automation on a
  non-active cell). NAMED SEAM, not modelled.
  CELL STATE WORD SEMANTICS (now fully pinned): bit0 = ACTIVE (built),
  bit1 = AUTOMATED (only writer 0x3920d, OR-only), byte+3 = progress hi-byte
  seed (0x38b60 / 0x38ff2 for FLAG&4 items).

## A7 — THE POPUP TEXT PAINTER'S AUTOMATED LINE (fn 0x3db80 SQUARE case)
  0x3dfb6 eax = [ebp+0x5e] = the CELL RECORD; 0x3dfb9 mov ax,WORD[eax+2];
  0x3dfbf `and al,0x2` = **THE AUTOMATED BIT IS THE TEXT GATE**:
    set   -> 0x3dfc8 getter 0x54 = static.txt id 60 "Automated " (prefix)
    clear -> 0x3dfd4 literal 0x1ff2 (the empty-string slot: the composed line
             is then just the square-type name, which is exactly the tPLN2-1 P8
             finding "a non-automated structure is NOT named")
  0x3dfe1 copies the 50-byte format block at 0x6740 (12 dwords + 1 word);
  0x3dffc `cmp WORD[widget+0xab], WORD[world+0x18]` -> BELOW = SURFACE:
  0x3e006 getter 0x55 = static.txt id 61 " on %s Square" (surface only; the
  orbital case skips it — the 0x53 "Orbital" getter is the SEPARATE square-type
  line at 0x3e1dd, P6); 0x3e025 sprintf(format, prefix, squareType, suffix) ->
  0x3e054 draw 0x2fb38(surface 0x7d3a2, ebx=0xf, y=2, edx=0, ecx=buf, 2,
  0xffffffff, 0xffffffff, 0).
  THEN 0x3e059..0x3e078: reads WORD[cell+2]; if NON-ZERO (the cell is ACTIVE —
  bit0 set makes the word nonzero) the painter JUMPS to 0x3e4db = DONE, so the
  PROGRESS line (0x3e07e..0x3e125: 0x394d8 cost + 0x47010 + getters 0x56 "No
  progress" / 0x1c / 0x1d / 0x57 "%d day%s until completion", drawn y=0x32)
  shows ONLY WHILE THE CELL IS NOT ACTIVE, i.e. while a project is queued or
  under construction. The owner line (0x3e12f, getters 0x58/0x59) and the
  square-type line (0x3e1b5: cell flag bit3 -> done; else orbital -> 0x5a
  "Orbital", type 1 -> 0x5b, type 0 -> 0x5c, else 0x5d "%s %s Planet" drawn
  y=0x50) are the NON-active branch's other lines.
  => THE AUTOMATED LINE IS DRAWN ON ACTIVE CELLS TOO (it is painted before the
  0x3e078 active-exit), which is the ONLY place a structure's NAME ever appears.

## A8 - TAIL + COST + COMPLETION, BYTE-EXACT (closes A6's citations)
TAIL fn 0x38840 0x38a9f..0x38b89 (modes 2 and 3 share it):
  0x38aa1 edx = WORD[esi+0x52]; 0x38aab jge 0x38ae6 when >= 0xffff (no old
    queue). OLD QUEUE CELL (0x38aad..0x38ae2): if BYTE[old cell +1] == 0x17
    (Ship) -> 0x396cc(world, old cell) + 0x49d2c = SHIP DEATH HANDLER: ordering
    Automation SCUTTLES a queued ship. Then if that old queue cell's state bit0
    (ACTIVE) is CLEAR -> BYTE[old cell +1] = 0xff (erase the never-started
    order). The vendor does NOT clear +0x54 there; 0x38b26 overwrites it.
  0x38af5 WORD[esi+0x52] = 0xffff; 0x38afb planitem FLAG bit1
    (WORD[item*8 + 0x73e46] & 2) set -> skip to 0x38b1e; else 0x38b12
    WORD[esi+0x52] = arg cell AND (0x38b16) item != 0x23 -> 0x38b1b
    BYTE[edi+1] = item. **ITEM 35 IS THE ONLY ITEM WHOSE CELL ITEM-BYTE THE
    ORDER DOES NOT WRITE**: the existing structure stays on the cell while it
    is being automated.
  0x38b26 BYTE[esi+0x54] = item (queue item = 35). 0x38b29 FLAG bit4 (progress
    seed) -> 0x38b54 call 0x39b6c, BYTE[cell+3]=0, WORD[cell+2] |= seed<<8;
    ITEM 35 FLAG = 0 (planitem.txt A0) so NO progress seed.
  0x38b75 ebp = -1 -> 0x38ba4 recalc -> return -1 (SUCCESS). Refusals 0x38b92
    recalc and return 0.
COST GETTER fn 0x394d8(world eax, cell edx) - THE OPERAND IS THE CELL'S ITEM
BYTE, NOT THE QUEUE ITEM:
  0x394f1 bl = BYTE[world+0x10 + 4*cell + 1]; 0x394f8 bl == 0xff -> return 0
    (0x39553 exit with eax still 0 from 0x394e4);
  0x394fd item 0x17 Ship -> ship-design cost (0x396cc rec, +0x58==2 ->
    WORD[world+0x77], else call 0x4a41c);
  0x39531 else eax = WORD[0x73e48 + item*40] (table COST);
  0x39545 bl == 0x23 AND si == WORD[world+0x52] -> 0x39550 imul eax, 3.
  *** THE x3 LEG IS KEYED ON THE CELL'S ITEM BYTE == 35, NOT ON THE PENDING
  ITEM. *** For the human Automate press the cell keeps the STRUCTURE's item
  byte (0x38b16 skips the write), so the automation project costs THE
  STRUCTURE'S TABLE COST, not 3x. The x3 leg needs a cell literally carrying
  item 35, which the order path never writes (0x38b16).
  PORT DIVERGENCE: campaign.cpp:89 buildCostWord(tableCost, item) triples when
  the PENDING item == 35 and campaign.cpp:1594 gates completion on it
  (tSYSSCR-14). Under the measured law that x3 is applied to the wrong operand
  for the Automate press; see A10.
COMPLETION fn 0x38f68 tick 0x3907b..0x390ac: acc WORD[+0x50] += stored IND
  WORD[+0x44] (plus the +1 grant at 0x3884 when ds:0x13bc4==2 && +0x44 < 4),
  then `call 0x394d8` with edx = WORD[+0x52] and `cmp ax, WORD[+0x50] / ja
  not-done`. Completion switch on BYTE[+0x54]:
  0x391bf item 36 Terraforming: WORD[cell+2]=0, BYTE[cell+1]=0xff,
    BYTE[cell+0]=1.
  0x391fe item 35 AUTOMATION: 0x3920d `or BYTE[world+0x10+4*WORD[+0x52]+2],0x2`
    - sets cell state bit1. NOTHING ELSE: no item push, no cell re-assignment,
    no byte1 write, no +0x4c used-pop write at completion.
  0x39212 item 37 Lush Growth Bomb: once-ever latch (+0x66 bit0) -> +0x55 += 10.
  0x3922d FLAG bit8 items on ORBITAL cells -> progress-seed word write.
  0x39290 queue reset: +0x52 = 0xffff, +0x54 = 0xff, +0x50 = 0.

## A9 - CORRECTION TO _wip_tPLN2-1 P8: THE SQUARE POPUP HAS TWO BRANCHES
Byte-exact re-read of fn 0x3db80 SQUARE case 0x3df41..0x3e078:
  0x3def1 bl = BYTE[cell+1] = THE CELL'S ITEM BYTE (bh zeroed 0x3deec); the
    colour word [ebp+0x66] comes from BYTE[cell+0] & 7 via the jump table
    0x28fa4 (0x3df17), colour ids 0x4b..0x52.
  0x3df41 ecx = bx = the ITEM byte; 0x3df46 cmp ecx,0xff; 0x3df4c je 0x3e12f.
    => EMPTY CELL (0xff) -> 0x3e12f = THE SQUARE-DESCRIPTION BRANCH (ruins
    title 0x3e12f, colour+" Square", body help, owner line 0x3e17c
    "Owned by |%d|%s", max-pop line). THE PORT'S squareInfoLines IS THIS
    BRANCH AND ONLY THIS BRANCH.
  NON-EMPTY CELL falls through to 0x3df52: builds the STRUCTURE NAME from the
    item table (0x73e40 + item*40 + 0xa, 2-byte chars until NUL -> [ebp-0x3a]);
    0x3df85 item==0x17 Ship -> ship-record name via 0x396cc + format 0x1fea;
    else 0x3dfb6 prefix = getter 0x54 "Automated " WHEN WORD[cell+2] BIT 1 is
    SET, ELSE THE EMPTY STRING 0x1ff2; format block 50 bytes copied from
    0x6740; surface cells append getter 0x55 " on %s Square" with the COLOUR
    word (0x3e006; orbital cells skip the suffix, the 0x53 "Orbital" id
    belongs to the EMPTY-branch square-type line 0x3e1dd); compose 0x76c79 and
    DRAW AT y=2 (0x3e054, surface 0x7d3a2).
  0x3e059..0x3e078: WORD[cell+2] != 0 (ACTIVE) -> jmp 0x3e4db DONE. So a
    NON-EMPTY ACTIVE CELL SHOWS EXACTLY ONE LINE:
      "<ItemName>"            (not automated)
      "Automated <ItemName> on <Colour> Square"   (surface, automated)
      "Automated <ItemName>"  (orbital, automated)
    A NON-EMPTY IN-CONSTRUCTION CELL adds the progress line (0x3e07e..0x3e125,
    y=0x32: getter 0x56 "No progress" / "%d day%s until completion").
  => P8's "a NON-automated structure is NOT named" is WRONG in the strong
    sense: it is named, WITHOUT the "Automated " prefix; what it is NOT is
    described by the square-type/owner/max-pop lines. THE D43 DEFECT ("popup
    never tells me what is built there") IS THIS MISSING BRANCH.
## A10 - COST x3 OPERAND DIVERGENCE (port vs vendor)
0x394d8 prices from THE CELL'S ITEM BYTE (0x394f1 bl = BYTE[world+0x10 +
4*cell + 1]), and 0x39545 triples only when THAT BYTE == 0x23 AND the priced
cell == WORD[world+0x52]. The popup Automate order (mode 2) NEVER writes the
cell item byte (0x38b16 je-skip for item 35), so a popup Automate of e.g. a
Factory (item 0, COST 30) costs 30 IND, NOT 3. The x3 leg is reachable only
when the cell LITERALLY carries item 35, which mode 0 (project-list build,
which writes byte1 = item at 0x38b1b) can produce - income-law.md:2538's
"item 35 -> word2 0x3" witness family. PORT DIVERGENCE: campaign.cpp:89
buildCostWord triples on PENDING ITEM == 35 (tSYSSCR-14), which is the MODE-0
shape; for the popup Automate path it must price the CELL'S item. The port
currently has NO automate order at all (ui.cpp:1501 refuses), so the fix is
additive: an automate path priced by cell item, leaving the mode-0 pending-35
x3 path (and its tSYSSCR-14 pins) intact.
## A11 - MODE-2 (POPUP AUTOMATE) DOES NOT REQUIRE AN EMPTY QUEUE
0x38a38 (mode 2) has NO pending-empty check (contrast mode 0 at 0x388e2
`cmp BYTE[esi+0x54],0xff`); the tail 0x38a9f DISPLACES the current queue:
queued-Ship -> scuttle via 0x396cc+0x49d2c, inactive old cell -> byte1 := 0xff,
then +0x52/+0x54 are overwritten. So AUTOMATE PREEMPTS THE CURRENT BUILD
PROJECT. Mode-2 gate = checker 0x3830c(world, cell, 35) (0x38a65) AND cell
ACTIVE (0x38a72 bit0) AND cell item != Ship (checker rule F 0x385a0) AND NOT
already automated (0x38a8c bit1) AND NOT a ruins cell (rule D) AND REQUIRES
tech (restree row 51) AND pop headroom pop-used >= UPOP(35)=1 (0x383b3, the
pending project's UPOP is given BACK inside the test).

## A12 - THE x3 RESOLVED: MODE 0 vs MODE 2 ARE DIFFERENT ORDERS (closes A10)
Re-read fn 0x38840 prologue + mode-0 leg 0x388e2..0x389bd byte-exact:
  MODE 0 (0x388e2, the SELECTOR/immediate-place mode): gate cell byte1 == 0xff
    (EMPTY cell), item < 39, pop headroom, surface/orbital class match
    (0x3892a item >= ds:0x73e3c == kind); NO checker call; WRITES THE SLOT AT
    ORDER TIME: 0x38948 BYTE[edi+1] = item, 0x38958 WORD[edi+2] = 1 (ACTIVE),
    FLAG&4 progress seed 0x3896d..0x389aa, queue pair untouched.
  MODE 2 (popup AUTOMATE, 0x38a38): checker 0x3830c FIRST, then the tail
    0x38a9f which QUEUES (+0x52/+0x54) and SKIPS the cell item-byte write for
    item 35 (0x38b16 je).
  COST GETTER 0x394d8 WITH THE CALLER-REG TRACE (closes A10): bl is the
  CALLER's byte when the queue cell == 0xffff (0x394e4 eax:=0xffff; 0x394e9
  je 0x394f8 returns eax = 0xffff UNCHANGED -> a CELL-LESS QUEUE NEVER
  COMPLETES, cost 65535 > acc; corroborates income-law S14 "governor +0x54
  33/34/35 acc grows forever, never completes"). When the queue cell is VALID
  0x394f1 OVERWRITES bl with BYTE[cell+1], so the x3 leg 0x39545 fires iff
  THE CELL'S ITEM BYTE == 35.
  => THE x3 COST BELONGS TO THE MODE-0 ITEM-35 BUILD (a cell literally
  carrying item 35: mode 0 writes byte1=35 at 0x38948 and word2=1 at 0x38958;
  completion 0x3920d then ORs bit1 -> word2 == 3 == income-law.md:2538's
  "item 35 -> word2 0x3" corpus witness RESOLVED). The popup MODE-2 Automate
  order NEVER writes byte1 (0x38b16 skip), so its cost is THE STRUCTURE'S
  TABLE COST on the queue cell (a Factory (item 0, COST 30) automates for 30,
  not 3). tSYSSCR-14's pending-item-keyed x3 stays correct FOR THE MODE-0
  PATH (the port's orderProject(star,35)); the port's Automate order must
  price by the CELL'S ITEM (0x394d8 operand law) - Campaign::pendingCostFor.
PORT LAW LANDED THIS ITERATION (task c):
  PlanetState.cellAutomated[] = the cell state WORD bit1 analog (only writer
  = completion 0x3920d; the port has no un-automate path, matching the
  OR-only writer). Campaign::automateCell = the mode-2 law (checker-rule-F
  gates + pre-empting queue write, no cell-item write). Completion of pending
  item 35 sets the flag, adds NO item, picks NO cell. placementBlock gains
  RULE F (0x38576: item 35 vetoes unless cell ACTIVE, item != Ship, not
  already automated) - the gate the popup button 0x3d533 shares with the
  order. squareInfoLines gains the NON-EMPTY-CELL branch (0x3df4c fallthrough:
  name line only, "Automated " prefix iff bit1, " on <Colour> Square" suffix
  for SURFACE cells only (0x3dffc), ship cells name the ship 0x3df85).

## A13 - THE CELL-LESS QUEUE NEVER COMPLETES (0x394d8 cell==0xffff path)
0x394e4..0x394f8: when WORD[+0x52] == 0xffff the cost getter returns eax
UNCHANGED from 0x394e4 `mov eax,0xffff` = 65535 (bl preset 0xff skips the
table read). The completion gate 0x390a3 `cmp ax,[+0x50] / ja not-done`
therefore NEVER completes a CELL-LESS queue (acc is a WORD). CORPUS
CORROBORATION (income-law.md:2541 S-T342 3(a)): cell==0xffff rows are
exactly the flag-bit1 items {31,32,33,34,37}; income-law 0x38e00-block note:
"governor values 33/34/35 ... acc keeps +IND/turn while the governor sits in
+0x54 — Mukwonago I 45->60->75 at IND 15" — they never drain BECAUSE THE
COST IS 65535. The governor items are cell-less orders (flag bit1 -> 0x38af5
keeps +0x52 = 0xffff). [inferred-from-bytes + banked corpus: no separate
completion path for a cell-less queue exists at 0x390a3.]
PORT SEAM (named, NOT changed this iteration): orderProject's documented
fallback lets a cell-less (-1) order complete via the picker; the vendor's
cell-less queue never completes. Only reachable via the selector/gift arms
(the human UI always supplies a cell); the port's mode-0 model (complete-
then-place) already diverges from the vendor's immediate-place mode 0
(0x38948 byte1:=item, 0x38958 word2:=1 AT ORDER TIME). Changing the fallback
would move tSYSSCR-14/tPLACE-1 pinned behaviour — deferred, named here.

## A14 - THE AUTOMATED FLAG IS DISPLAY-AND-REFUSAL ONLY (recalc scan)
Full scan of the recalc fn 0x38ba4..0x38f70 for tests of slot word+2 bit1 or
byte+3: ZERO hits (grep `0x2],0x2`/`0x3],`/`and al,0x2` over the whole range).
The recalc slot loop reads byte1 (item), word2 BIT 0 ONLY (0x38ca4
`and edi,1` active test) and byte0 class bonuses. => An AUTOMATED cell earns
IDENTICAL IND/RES/PROS/MPOP to a non-automated one. The flag's ONLY consumers:
(a) the popup text prefix "Automated " (0x3dfbf), (b) the refusal 0x38a8c
(cannot automate twice), (c) checker rule F 0x385a6. The POP-HEADROOM charge
for an automation ORDER is the +0x54==35 leg of the +0x4c used-pop block
(0x38e16 += UPOP(35)=1, guarded by queue-non-empty 0x38df0) — charged WHILE
QUEUED, gone at completion (0x39296 +0x54:=0xff). The port's governor==35 leg
in usedPopFor models the corpus's PARKED governor rows; the popup order needs
the same charge on pendingItem==35.
PORT SCOPE DECISION (this iteration): cellAutomated flag + automateCell
(mode-2 law) + completion leg + placementBlock RULE F + popup non-empty-cell
branch (the D43 defect) + ui kPbAutomate wiring + pins. NAMED SEAMS left
open: (S1) the four display seams price the pending item via buildCostWord
(3x item-35 cost) — the vendor prices the CELL'S item for a cell-targeted
automation (A12); completion gate routed through the new pendingCostFor,
displays stay pinned by tSYSSCR-14 P3 pending a follow-up. (S2) the vendor's
queued-ship scuttle at order time (0x38ab0, cell byte1==0x17) has no port
analog: the port keeps pending items OFF cells until completion, so the
preempt is a plain queue REPLACE. (S3) vendor ship-name line 0x3df85 (ship
record name via 0x396cc) — port shows the item name "Ship" (ShipInTransit
has no name field, GAP ROW 16). (S4) the vendor progress line on a cell that
is INACTIVE but carries an item (mode-0 in-place construction, 0x3e078
word2==0 leg) — the port's queue model has no cell-resident construction.

## A15 - PORT LANDED (task c, this iteration) — WHAT CHANGED
1. PlanetState.cellAutomated (parallel per-cell flag, cellClasses sizing):
   the vendor cell state WORD bit1. Writers: completion 0x3920d (set),
   abandon 0x38a09 word2:=0 (clear). Readers: popup text prefix, refusal.
2. Campaign::automateCell(star, cell) = fn 0x38840 MODE 2 (gates A11/A5,
   pre-empting queue write A8; silent refusal; popup dismisses either way).
3. Campaign::cellItemAt / cellIsAutomated (slot byte1 / word bit1 view).
4. Campaign::pendingCostFor = the 0x394d8 COST-OPERAND law (A12): price from
   THE CELL'S item byte; x3 only when THAT byte == 35; cell-less queue keeps
   the tSYSSCR-14 pending-item law (seam S4). Completion gate 0x390a3 now
   routes through it. Mode-0 queues (port defers the byte1 write to
   completion) price the pending item -> tSYSSCR-14 x3 preserved exactly.
5. Completion 0x391fe branch: pending item 35 -> set cellAutomated[pending
   Cell], NO item push, NO picker, queue reset (0x39290).
6. placementBlock RULE F (0x38576): item 35 vetoes unless cell ACTIVE, item
   != Ship, not already automated; a PASSING cell exits legal at the rule-G
   own-ACTIVE test 0x385e0 (the 0x385f6/0x385ff item-35 adjacency skip is
   DEAD CODE — its only reachable input was already vetoed; the t418b pin
   "35 exempt on a bare planet" corrected to NotAutomatable).
7. usedPopFor += UPOP(35) while pendingItem==35 (0x38e16: the +0x4c used-pop
   word gets +UPOP(35) every recalc WHILE BYTE[+0x54]==0x23 — the corpus
   "governor 35" rows ARE parked +0x54==35 queues, income-law S14/S-T342;
   the automateCell headroom check adds it back per 0x383dd).
8. squareInfoLines NON-EMPTY-CELL BRANCH (A9, the D43 defect): occupied cell
   shows ONLY "<[Automated ]name>[ on <Colour> Square]" at hold 0xf
   (0x3e054 ebx=0xf); suffix surface-only (0x3dffc jae skip); ruins title
   lives in the EMPTY branch only (0x3df4c je 0x3e12f).
9. ui kPbAutomate: calls automateCell + dismisses UNCONDITIONALLY (vendor
   0x3da8e + parent msg 0x32), same silent-refusal shape as Abandon.
NAMED SEAMS (not modelled, in A above): S1 display seams still price via
buildCostWord pending-keyed (tSYSSCR-14 pins intact; vendor prices the cell's
item for cell-targeted queues — the four display sites 0x39573/0x3bf78/
0x3c669/0x3dd8b read the SAME 0x394d8, so a follow-up should route them
through pendingCostFor too); S2 queued-ship scuttle-on-preempt (0x38ab0);
S3 ship-record name in the popup name line (port shows the item name); S4
cell-resident inactive construction (the vendor mode-0 writes byte1+word2=1
AT ORDER TIME — the port defers to completion; the popup progress line
0x3e07e has no port analog).

## A16 - PORT LANDED, SUITE GREEN (832/0) + THE THREE PIN CORRECTIONS
Suite after the port: 832 tests 0 failed. Three pins encoded pre-measurement
readings and were corrected WITH citations (not relaxed):
1. test_planetview_t418b "35 exempt on a bare planet == None" ->
   NotAutomatable. RULE F (0x38576) RUNS BEFORE rule G's 0x385f6/0x385ff
   adjacency skip and vetoes item 35 on a NON-ACTIVE cell (0x3859c je
   0x385b5). The rule-G skip is DEAD CODE for item 35 (its only reachable
   input was already vetoed). Colony Base 5 keeps the skip (rule F does not
   test item 5).
2. test_automation_tsysscr14 P4 wiring pin now pins
   `ps.buildAcc >= pendingCostFor(int(s))` + the pendingCostFor body
   (delegates non-35 pendings to buildCostWord; prices a mode-2 Automate
   from the CELL'S item byte; x3 only when the priced byte is 35). P2/P3
   (x3 completion gate + display seams for a CELL-LESS pending 35) PASS
   UNCHANGED: with pendingCell -1 (orderProject(star,35) default)
   pendingCostFor delegates to buildCostWord -> 3x COST(35), turns == 3 at
   IND 1. The x3 law is preserved exactly for the shape tSYSSCR-14 measured.
3. test_optionsfilter_tpf6b lambda-window pin: the tPF-6b pin windows
   popupButtonIds( + 2200 chars for the lambda legs; the tPLN2-6 add-back
   comment pushed placementBlock/vendorShipLegAllowed past the window.
   Comment shortened IN PLACE (the pinned legs untouched) - window restored,
   pin passes unmodified.
USEDPOP +0x4c QUEUED-35 CHARGE (0x38e16): usedPopFor now adds UPOP(35) while
pendingItem==35 (the vendor charges +0x4c EVERY recalc while BYTE[+0x54]==35;
the corpus "governor 35" parked rows ARE +0x54==35 queues). The checker
add-back 0x383dd is applied at the three headroom call sites (automateCell,
projectOptionsFor, the ui popup lambda) as `+ (pendingItemFor(star)==35)`.
Bisection proved the charge alone caused the green-cell test regression
(green_cell_boosts_agriplot: free-pop headroom shifted by 1 while a 35 was
queued mid-run); with the add-back at every checker site the suite is green.
EVENT01 COMPLETION NOTICE FOR ITEM 35: the vendor notice gate 0x39117 skips
ONLY item 23 (`cmp BYTE[+0x54],0x17 je 0x3913b`), so an Automation
completion emits "Construction of Automation is complete on <planet>."
(player-only, 0x390b2) BEFORE the 0x391fe effect leg; the port's item-35
completion branch emits it + sets the 0x39131 completionNotice latch.
MODE-0 SEAM CONSEQUENCE (extends S4, named not modelled): the vendor MODE 0
(0x388e2, the selector's immediate place) writes byte1:=35 AND word2:=1
ACTIVE AT ORDER TIME and never queues; the port queues item 35 through the
common completion path, whose item-35 leg now sets the AUTOMATED flag on the
ordered cell instead of placing an "Automation structure" (the vendor's
byte1==35 active cell would render as the item name "Automation"; the port
renders the automated flag). The x3 cost still applies for that shape
(pendingCostFor prices an empty queue-cell as the pending item -> 3x, the
tSYSSCR-14 shape). Corpus witness reconciled: income-law 2538 "item 35 ->
word2 0x3" = a QUEUED 35 completing onto an ACTIVE cell (mode 2), bit0 set
by the earlier build, bit1 OR-ed at 0x3920d.

## A17 - MUTATION CAMPAIGN (port pinned, suite 838/0)
Baseline after the port + test_automate_tpln26.cpp (6 tests): 838 tests,
0 failed. Mutations (each reverted after its run):
  M1 placementBlock RULE F `item == 35` -> `false &&` : KILLED
     (planetgrid_placement_t418b).
  M2 automateCell 0x3859c active-cell gate -> never-fires: KILLED
     (automate_gate_law_tpln26).
  M3 completion leg cellAutomated=1 -> 0: KILLED
     (automate_completion_tpln26 + automate_wiring_pins_tpln26 — the wiring
     pin greps the completion leg's 0x3920d comment line, so it dies too).
  M4 pendingCostFor priced = pendingItem (drop the queue-cell operand):
     KILLED (automate_cost_operand_tpln26).
The popup-text leg (squareInfoLines 0x3df4c fallthrough) is pinned by
automate_popup_text_tpln26 (prefix present/absent + orbital-no-suffix).
