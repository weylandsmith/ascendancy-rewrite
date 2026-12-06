# tPLN2-1 — D43 planet-screen item 1: clicked-STRUCTURE popup + working Abandon

WIP scratch. Started 2026-12-06 iteration (assigned by STATE.md NEXT ACTION).

## 0. SITTING TRIAGE (first action per steering) — NO NEW SITTING EXISTS

The steering block claimed a new sitting t=1087..1335 because a tail scan of
`work/r1/playcap/live-timeline.jsonl` reported max turn 1335 while the banked
ring `work/r1/bank-t438-ring-2200` maxes at 1086. That inference is WRONG and
this is the t152 trap shape recurring (see the docstring warning in
`scripts/r1_t85g_sitting.py`: the shared accumulating dir replays stale
sitings as if they were new play).

Measured 2026-12-06 08:57 EST by scanning every row's `file_mtime_ns` date
against its turn (`/tmp/scan_tl2.py`, 446,047 rows):

  date        rows    min_turn max_turn
  2026-10-26     6662     1131    1254
  2026-10-28      384        0    1335     <-- the ONLY source of turn 1335
  2026-10-29      919        0    1254
  2026-10-31    32407     1086    1254
  2026-11-01    36050     1086    1255
  2026-11-02    10889        0    1236
  2026-11-03     8823     1086    1255
  2026-11-04     5795     1086    1150
  2026-11-05 .. 2026-11-10  all rows exactly 1086
  2026-11-11     8829     1086    1254   (bank reloads, driven experiments)
  2026-11-12     2503     1254    1254
  2026-11-14        7     1254    1254
  2026-11-20 .. 2026-11-26  all rows exactly 1086
  2026-12-04     1076     1086    1086
  2026-12-05     8819     1086    1086
  2026-12-06     3307     1086    1086

FINDING S-1 [verified by scan]: every row captured since 2026-11-20 is turn
1086 — the SAME turn as the banked ring max. There is NO play beyond t=1086
and therefore NO new sitting to bank. The "new sitting" was an artifact of
taking max(turn) over the whole accumulating timeline, which still contains a
39-day-old outlier day (2026-10-28, 384 rows, max turn 1335) plus the
driven/bank-reload days that reached 1254/1255.

FINDING S-2 [verified]: the events the steering block told me to triage
(t=1254 owner-changes on slots 4/11/12/15/19/21/23, slots 33..37 appear
owner=0, relation row0 [0,1,1,2]->[0,1,2,2] flicker back at t1255, att
600->590 / 487->526 / 473->437) are the ALREADY-ADJUDICATED t1253->t1254
battle sitting from 2026-10-26 — that is literally what
`scripts/r1_t85g_sitting.py` was written to adjudicate (OQ-010/021/023).
Re-running it today re-emits the same stale t1253/t1254 boundary because the
script's DEFAULT_RUN is the shared accumulating dir. Nothing new to bank; the
t1254 war-flicker question stays where the t85g work left it.

FINDING S-3 [harness lesson]: a sitting check MUST filter rows by capture date
(or by `file_mtime_ns` > bank mtime) before comparing max(turn) to the banked
ring max, and MUST report the date of the row that produced the max. Without
that filter the check false-positives forever, because the accumulating
timeline's historical max can never fall below 1335.

FINDING S-4 [verified]: the live capture is RUNNING right now (dosbox-x pid
2836775 with `-time-limit 172800`, watcher pid 2836791, save ring rotating
every ~10 s at 08:57) and the game sits at turn 1086 with no turn advance —
idle, not playing. So no new play data will arrive mid-iteration; proceeding
to the assigned task is safe.

CONCLUSION: the assignment stands. Proceed to tPLN2-1 below.

## 1. Task (from STATE.md NEXT ACTION)

(a) RE the vendor planet-window STRUCTURE popup: what identifies the structure
    on a tile in the save, what text the vendor shows, and the ABANDON message
    path. Name what stays capture-gated.
(b) PORT per measurement + PIN with mutation proof; suite green (790 baseline).

## P1 — THE POPUP fn 0x3d2fe READ VERBATIM (work/r331_disasm.txt lines
## 48815..49090, addresses 0x3d39a..0x3d744). KEY STRUCTURAL FACT THE PORT
## GOT WRONG: THE fn BUILDS BUTTONS ONLY.

 - 0x3d3a1 `mov esi,[ds:0x74528]` / `cmp esi,3` -> key!=3 jumps 0x3d6c1
   (single full-band 'OK' button, getter(0x1e)=30, id 0x33).
 - cl = the cell's ITEM BYTE. 0xff -> 0x3d550 empty-cell Build loop;
   0x17=23 (Ship) -> 0x3d3ce ship legs; ANY OTHER ITEM -> 0x3d506.
 - 0x3d506 `cmp cl,5 / je 0x3d51d`; else append id **0x35 = 53** (registry
   word 'Abandon', tPF-2d D2). So EVERY occupied non-Ship, non-item-5 cell
   gets exactly [53 Abandon, ...58 maybe, 51 Cancel].
 - 0x3d51d: checker 0x3830c(eax=0x43508 world, edx=0x23=35 item,
   ebx=WORD[widget+0xab] cell) pass -> append 0x3a=58 'Automate'.
 - 0x3d591 tail: append 0x33=51 'Cancel' always. Consumer 0x3d5c7..0x3d67e
   builds button records: label = RAW COPY of ds:0x744a0[id] (0x3d5d8
   `mov esi,[esi*4+0x744a0]`, 0x3d5e3.. byte-copy loop into rec+0x20);
   rec+0x45(u16) = the id (SENDMESSAGE payload 0x3d607).
 - n==1 -> 0x3d684 label = getter(30) 'OK' regardless of id.
 - fn tail 0x3d72e: `mov ebx,[widget+0xa7]; call [ebx+0xc]` = virtual repaint.
 - **NOWHERE in 0x3d2fe..0x3d744 is any structure/planitem DESCRIPTION text
   built.** The only text this fn touches is the button labels from the id
   registry. => THE STRUCTURE DESCRIPTION IS A DIFFERENT SITE (the tile-hover
   / info painter), and the port's "square under the structure" popup text is
   the port's own invention layered on the vendor button fn.

## P2 — fn 0x3d2fe HEADER + MESSAGE DISPATCH READ VERBATIM (0x3d2fc..0x3d396)

 - 0x3d319: `ax = WORD[widget+0xab]` = THE CELL INDEX; if ax < 0xffff then
   `cl = BYTE[cell*4 + worldBase+0x10 + 1]` = THE CELL RECORD'S ITEM BYTE
   (cell records are STRIDE 4 at [0x43508->+0x10] + 4*idx, ITEM AT +1).
   Empty cell (index 0xffff) -> cl = 0xff.
 - msg dispatch on dx (0x3d343): <0x33 -> 0x3db06; 0x33..0x34 -> 0x3daae;
   0x35..0x37 -> 0x3d8b0; 0x38..0x39 -> 0x3d8f9/0x3d93d; 0x3a -> 0x3da8e;
   default -> 0x336b4 (framework). Button ids ARE the msg ids:
   51=0x33 Cancel, 52=0x34 Create Colony, 53=0x35 Abandon, 54=0x36 Build,
   55=0x37 Leave Orbit, 56=0x38 Refit, 57=0x39 Invade, 58=0x3a Automate.
 - VTABLE: widget vtable = 0x5e50 (set at 0x3d248/0x3d280 by the window-init
   fn 0x3d240); fn 0x3d2fe = a msg handler of that window class; fn tail
   0x3d72e calls [vtable+0xc] = repaint.

## P3 — THE ABANDON PATH (msg 0x35 -> 0x3d8b0) READ VERBATIM
  0x3d8b0: edx = WORD[widget+0xab] (the cell index)
  0x3d8bc: eax = world ds:0x43508;  call 0x396cc(world, cell) -> eax = SHIP
           AT THE CELL (same call the ship-button legs use at 0x3d40c)
  0x3d8d5: call 0x39894(world=0x43508, eax=ship, ecx=0xa)   <-- THE WRITE
  0x3d8ec: call 0x56ca4(0x7a35c, edx=widget+0x63, ebx=0x32, push 0) = send
           msg 0x32(50) to the PARENT widget (the planet window) with arg 0
           -> the window repaints/closes the popup.
  NO CONFIRMATION, NO REFUSAL PATH: msg 0x35 unconditionally calls 0x39894
  then notifies the parent. Whether the cell is actually emptied lives inside
  0x39894 with arg ecx=0xa — NEXT PROBE: read 0x39894 (what ecx=10 means;
  is it "destroy structure at cell" or "remove ship"?).
  SIBLING HANDLERS for cross-reference: 0x3d8f9 (msg 0x38/0x39 Refit/Invade
  arm: sends msg 0x32 then msg 0x34 with the CELL INDEX as arg); 0x3d93d
  (msg 0x39 leg: call 0x3a174(world, cell, &ebp-0x24) then getter 0x1fba
  text — the invade-confirm text path).

## P3b — FULL MSG DISPATCH MAP of fn 0x3d2fe (0x3db06/0x3db35 legs, verbatim)
  msg 1            -> 0x3d397 button composition (P1)
  msg 2            -> 0x3d747 PAINT (the popup TEXT painter — next probe)
  msg 4,5          -> 0x3d800 ; msg 7 -> 0x3d7b5 ; msg 0x32(50) -> 0x3d80b
  msg 0x33 Cancel / 0x34 Create Colony -> 0x3daae: send msg 0x32 arg 0
                      (ecx=0xa flags) to parent [widget+0x63]. DISMISS ONLY.
  msg 0x35 ABANDON -> 0x3d8b0 (P3 above): 0x396cc -> 0x39894(world,ship,10)
                      then parent msg 0x32. NO confirmation dialog, NO
                      refusal branch.
  msg 0x36 Build   -> 0x3d828 (jb 0x35 leg at 0x3dad2)
  msg 0x37 LeaveOrbit -> 0x3d84c
  msg 0x38 Refit / 0x39 Invade -> 0x3d8f9: sends parent msg 0x32 then msg
                      0x34 WITH THE CELL INDEX (ecx=cell WORD[widget+0xab]).
                      0x3d93d (0x39 arm) builds the invade-confirm text via
                      getters 0x1fba/0x1fc5/0x1fd3/0x1fe1 + race name at
                      0x12e16+race*52*2 (`eax = dl*0x28*2 + 0x12e16` — the
                      T18-family race table, 52 words/race) and a 0x76c79
                      format into a 0x140-byte stack buffer -> [ecx+0xc9a],
                      buttons at [ecx+0xcb1]=0x1c/(+0xcb3)=0x49/(+0xccc)=0x1d,
                      then parent msg 0x32 + 0x56ad4(5) modal.
  msg 0x3a AUTOMATE-> 0x3da8e: call 0x38840(world, ebx=0x23 item 35, edx=cell,
                      ecx=2) THEN parent msg 0x32 dismiss. THE AUTOMATE ORDER
                      CALL IS 0x38840 — a real order, no dialog.

## P4 - CORRECTION TO P3 (dispatch bands re-read byte-exact at 0x3d343..0x3d377)
Band edges: dx<0x33 -> 0x3db06; dx==0x33 -> 0x3daae; 0x34<=dx<=0x36 -> 0x3dad2
(which re-splits: dx<0x35 -> 0x3d828, dx==0x35 -> 0x3d84c, else 0x3dae2);
dx==0x37 -> 0x3d8b0; dx==0x38 -> 0x3d8f9; dx==0x39 -> 0x3d93d; dx==0x3a ->
0x3da8e. THEREFORE (P3's "0x35 -> 0x3d8b0" was WRONG - corrected here):
  0x33 Cancel        -> 0x3daae  parent msg 0x32 arg0 ecx=0xa (dismiss only)
  0x34 CreateColony  -> 0x3d828  parent msg 0x32 arg0 ecx=0xc
  0x35 ABANDON       -> 0x3d84c  (THE ABANDON HANDLER - P5)
  0x36 Build         -> 0x3dae2  parent msg 0x32 arg0 ecx=0xb
  0x37 LeaveOrbit    -> 0x3d8b0  0x396cc(cell)->ship, 0x39894(world,ship,10)
  0x38 Refit         -> 0x3d8f9  parent msg 0x32 then msg 0x34 with cell arg
  0x39 Invade        -> 0x3d93d  confirm-text path (getters 0x1fba/1fc5/1fd3)
  0x3a Automate      -> 0x3da8e  0x38840(world, cell, cl=2, item=0x23) + dismiss
The msg-0x32 ecx PARAM distinguishes WHICH button dismissed the popup (0xa
dismiss, 0xb build-request, 0xc create-colony-request) - the parent planet
window reads it. The port's "54 Build -> open PLANLIST" matches the 0xb leg.

## P5 - THE ABANDON LAW, MEASURED BYTE-EXACT (0x3d84c + fn 0x38840 mode 1)
HANDLER 0x3d84c (msg 0x35 = id 53 'Abandon'):
  1. IF the cell item byte == 0x17 (Ship): 0x396cc(world, cell) -> ship rec,
     then call 0x49d2c(ship)  [ship-side leg, NOT read - SEAM A1]
  2. ALWAYS: call 0x38840(eax=world ds:0x43508, edx=WORD[widget+0xab] cell,
     ecx=1 MODE, ebx=0xff item)   <-- 0x3d86c..0x3d887
  3. send parent msg 0x32 arg 0 ecx=0xa (dismiss). NO confirmation dialog and
     NO refusal UI: refusal is SILENT (the cell simply does not change).
FN 0x38840 MODE 1 (0x389be..0x38a37) - THE DESTRUCTION LAW:
  edi = world+0x10 + 4*cell   (cell record: BYTE+1 = item, WORD+2 = state)
  a. IF BYTE[edi+1] == 0xff (EMPTY CELL) -> 0x38b92: recalc 0x38ba4(world),
     return 0. Abandon on an empty square is a SILENT NO-OP.
  b. ebx = SBYTE[0x73e40 + 40*item + 3] (planitem record stride 40, the same
     table tPLB2 cited for names at +0xa);
     edx = WORD[world+0x4a](maxpop) - WORD[world+0x42](pop).
     IF rec[+3] > (maxpop - pop) AND (WORD[edi+2] bit0 set) -> 0x38b92 REFUSE
     (return 0, recalc only). THE ONLY REFUSAL: an ACTIVE cell (bit0 of the
     cell state word = active; bit1 = automated per tPF-2d D4) whose item's
     population-requirement byte exceeds the current free-population headroom.
  c. ELSE THE DESTROY: BYTE[edi+1] = 0xff; WORD[edi+2] = 0.
  d. IF cell == WORD[world+0x52] (the planet BUILD-QUEUE cell slot):
     WORD[world+0x52] = 0xffff AND BYTE[world+0x54] = 0xff (the queued project
     is cancelled too - the queue slot is keyed BY CELL).
  e. ebp = -1; call 0x38ba4(world) = the planet recalc; return -1.
CELL-INDEX KIND (0x3888b): (cell < WORD[world+0x18]) ? 0 : -1 = SURFACE vs
ORBITAL discriminator (world+0x18 = surface cell count - the SAME threshold
the popup text law uses at 0x3df2e for the "Orbital" line).
MODE LEGS OF 0x38840 (mode in cl): <1 -> 0x388e2 BUILD-ATTEMPT leg (requires
empty cell, item<0x27, pop rule vs planitem rec+4, sets BYTE+1=item and
WORD+2=1 ACTIVE); 1 -> the ABANDON leg above; 2/3 -> 0x38a38 the AUTOMATE leg
(setting requires checker 0x3830c to pass, gated on WORD[+2] bit0 and planitem
rec[+6] bit1); >3 -> recalc only.
PORT LAW: Abandon = clear item+state, cancel the build queue iff it points at
this cell, recalc the planet, refuse ONLY per (b).

## P6 - POPUP TEXT LAW (fn 0x3db80 SQUARE case 0x3de5a..0x3e4db, read verbatim
## 2026-12-06) + STATIC STRING TABLE KEY MEASURED
String getter 0x21a20(idx) reads the RUNTIME pointer table (image base +
0x10ba8, 4B/entry) - NOT static.txt's quoted order. static.txt's "// N"
comments ARE the runtime indices (verified: //59 "Abandon" == msg id 53+6? no:
the msg ids 0x33..0x3a = 51..58 are static.txt ids 57 Cancel, 58 Create Colony,
59 Abandon, 60 Build, 61 Leave Orbit, 63 Invade, 64 Automate MINUS 6 -> the
popup button ids are static-id minus 6 (0x35 Abandon = 53 = 59-6). VERIFIED
pairing: 0x33=51=57-6 Cancel, 0x3a=58=64-6 Automate).
KEY STATIC INDICES (static.txt, verified by quoted-order enumeration):
  46 Husk 47 Primordial 48 Congenial 49 Eden 50 Mineral 51 Supermineral
  75 White 76 Black 77 Red(+78 "industry") 79 Green(+80 "prosperity")
  81 Blue(+82 "research") 83 Orbital 84 "Automated " 85 " on %s Square"
  86 "No progress" 87 "%d day%s until completion" 88 Xenoarcheological Ruins
  89 "%s Square" 90 Orbital-squares help 91 White-squares help
  92 Black-squares help 93 "%s squares increase the effectiveness of
  %s-producing structures." 94 "%s %s Planet" 95 "No One"
  96 "Owned by |%d|%s" 97 "Maximum Population  %d" 98 "Self Managed"
  99 "%s %s: %d per day" 100 "%s will %s in %d day%s."
SQUARE-CASE LINES (0x3df84..0x3e4db):
  - 0x3e0f0: getter 0x57 -> push, 0x76c79 format into ebp-0x102, draw at
    0x2fb38(ax=0x7d3a2 surface, ebx=0x32 y, edx=0, ecx=buf, flags 0,0xffffffff,
    0xffffffff) - the "Automated ... on %s Square"/progress line.
  - 0x3e12f: IF cell flag bit3 (0x8) AND BYTE[0x7458e]==player: getter 0x58
    else sprintf(getter 0x59 "Owned by |%d|%s"? - args [ebp+0x66] owner) ->
    draw y=0x14.
  - 0x3e1b5: IF cell flag bit3 -> done (0x3e4db). ELSE cell-index kind:
    idx < WORD[world+0x18] surface: getter 0x5a (0x3e1dd, "Maximum
    Population" line uses [ebp+?]); kind==1 -> 0x5b; kind==0 -> 0x5c ...
    (the square-type color line: 75 White/76 Black/77 Red/79 Green/81 Blue
    chosen from cell flag low 3 bits at 0x3e211 `and al,0x7`).
NOTE: 0x7d3a2 = the popup text surface handle global; 0x7458e = current-player
byte; cell record flag bit3 (0x8) = OWNED flag (bit test `and al,0x8` twice).

## P7 - ABANDON REFUSAL OPERAND CORRECTED (byte-exact 0x389d6..0x389ff, 2026-12-06)
The refusal operand is MPOP (item row byte +3), NOT UPOP (byte +4). Proof:
  - 0x389d6 `mov ebx,[eax*8+0x73e40]` = row dword at BYTE +0; 0x389e9
    `sar ebx,0x18` -> SIGN-EXTENDED byte +3 = MPOP.
  - The BUILD leg 0x38916 `mov eax,[eax*8+0x73e41]` + `sar 0x18` = byte +4 =
    UPOP (income-law.md:521 states this verbatim; income-law.md:587
    "score = item MPOP (skip if byte+3==0)" pins byte+3 = MPOP).
  - REFUSE PREDICATE (0x389e1..0x389ff): edx = WORD[rec+0x4a] (cap) -
    WORD[rec+0x42] (pop); refuse (-> 0x38b92 recalc, return 0) IFF
    signext(MPOP) > (cap - pop) AND (WORD[cell+2] & 1) (cell ACTIVE).
  SEMANTICS: MPOP ADDS to cap (campaign.h: +0x4a = clamp(capBase + sum
  MPOP(active))), so MPOP > cap-pop <=> abandoning would drop cap BELOW pop
  (over-population after demolition). Inactive cells (bit0 clear) abandon
  freely even if they carry capacity.
SHIP LEG 0x49d2c = the SHIP DEATH HANDLER (docs/re/combat.md:230 "hull<1 ->
0x49d2c death", :376, pership-spec.md:130/280). So abandoning a Ship cell
SCUTTLES the ship (0x396cc(world,cell) -> ship rec -> death handler), THEN
the general destroy leg runs on the cell. Body of 0x49d2c not read this
iteration (SEAM A1); the death-handler identity is cited from combat.md.
PORT LAW (final): abandon(star,cell):
  1. cell empty -> silent no-op.
  2. item==Ship(23) -> scuttle the ship at that cell (port analog: erase from
     orbiters_, SEAM A1 for the death-handler internals).
  3. signext(MPOP[item]) > storedCapFor(star) - (int)pop AND cell active ->
     SILENT REFUSE (no state change; vendor recalcs and returns 0).
  4. else remove item+itemCell; if pendingCell==cell: pendingCell=-1 AND
     pendingItem=-1 (0x38a19/0x38a1f); recalc.
  UI: msg 0x35 dismisses the popup UNCONDITIONALLY after the call (parent msg
  0x32 arg0 ecx=0xa at 0x3d888..) - refusal is silent, popup still closes.

## P8 - POPUP TEXT LAW COMPLETES (0x3df84..0x3e0f0, 2026-12-06) - ANSWERS TASK (a)
The SQUARE-case text painter (fn 0x3db80 case SQUARE, tPLB2 mapped the case
dispatch) DOES name the structure, via the item-name getter 0x394d8:
  - 0x3df85 `cmp ecx,0x17` cell item == Ship -> 0x396cc(cell)->ship rec,
    0x76c79 format (ship name line), getter 0x54.
  - 0x3e08f `call 0x394d8` (THE ITEM-NAME GETTER, income-law.md:451 "the item
    table base 0x73e40"), 0x47010 (string intern), `cmp eax,0xffff` guard,
    then getter 0x56 -> the AUTOMATED line: getter 0x53 "Orbital" (surface/
    orbital test `cmp dx,WORD[rec+0x18]` 0x3dff c), getter 0x54 "Automated ",
    getter 0x55 " on %s Square" (0x3e006 leg) composed with 0x76c79 and drawn
    via 0x2fb38 at surface 0x7d3a2.
  - getter indices used by the SQUARE case: 0x4b..0x51 (terrain type names),
    0x52, 0x53 Orbital, 0x54 "Automated ", 0x55 " on %s Square", 0x56, 0x57,
    0x58, 0x59 "Owned by |%d|%s" (0x3e17c), 0x5a (max-pop line leg 0x3e1dd).
  => VENDOR POPUP TEXT = square-type line + owner line + max-pop line +
     (automated ? "Automated <item-name> on <square-type> Square" : nothing).
     The STRUCTURE NAME appears ONLY inside the "Automated ..." line - a
     NON-automated structure is NOT named in the popup text. (This answers
     D43 item 1 (a): the vendor describes the SQUARE and names the structure
     only when automated; the port's current popup text is directionally the
     vendor's, not an invention of a structure description.)
CAPTURE-GATED RESIDUE (a): the exact pixel layout of the text painter
(0x2fb38 y-coords 0x32/0x14 seen; full y-ladder unrecovered) and getter 0x56/
0x57/0x58 string VALUES (runtime pointer table, static.txt index law noted
P6). NOT needed for the Abandon port.

## P9 - PORT LANDED (2026-12-06 iteration) + MUTATION PROOF 4/4
CODE:
 - Campaign::abandonCell(star, cell) NEW (campaign.cpp after orderProject):
   the 0x38840 mode-1 law verbatim (empty -> false; Ship leg erases the
   orbiters_ record for the star (SEAM A1); MPOP refusal gate mpop >
   storedCapFor - pop -> false SILENT; erase items/itemCells entry; if
   pendingCell == cell clear pendingCell AND pendingItem; return true).
 - ui.cpp popup button band: kPbAbandon now CALLS abandonCell(planetStar,
   planetCell) and dismisses the popup UNCONDITIONALLY either way (vendor
   0x3d84c sends parent msg 0x32 after the call regardless of outcome);
   kPbAutomate stays REFUSED (no governor-set order model - unchanged seam).
 - Test surface added: addItemAtCellForTest / setPopForTest (the existing
   *ForTest idiom).
 - Port mapping note: the port's items vector holds ACTIVE slots ONLY, so
   the vendor's active-bit conjunct in the refusal gate is always true here;
   the refusal gate reduces to the MPOP test alone.
TESTS rewrite/tests/test_abandon_tpln2.cpp (5 pins, registered in CMake):
   removes_item_and_frees_cell / empty_cell_is_silent_noop /
   refuses_when_mpop_would_drop_cap_below_pop (Habitat row 3 MPOP 3: pop =
   cap-2 REFUSES, boundary pop = cap-3 ALLOWS - pins the STRICT >) /
   cancels_build_queue_keyed_at_the_cell / ship_cell_scuttles_the_orbiting_record.
   SUITE: 795 tests, 0 skipped, 0 failed (790 baseline + 5 new).
MUTATION PROOF (each mutant built + full suite):
   M1 refusal-gate removed -> CAUGHT (refuses_ pin, both CHECKs)
   M2 queue-cancel removed -> CAUGHT (cancels_build_queue pin)
   M3 ship-scuttle removed -> CAUGHT (scuttle pin)
   M4 empty-cell returns true -> CAUGHT (noop pin)
   (first M4 attempt mutated `if (idx < 0)` to `if (false && ...)` = UB, not
   a semantic mutant; re-run as `return false`->`return true` = CAUGHT.)
CAPTURE-GATED RESIDUE (honest seams left open):
   SEAM A1: 0x49d2c ship-death-handler internals unread (identity cited from
     combat.md:98/230); port analog = erase orbiting record.
   SEAM A2: the popup TEXT painter y-ladder (0x2fb38 y-coords 0x32/0x14 seen,
     full ladder unrecovered) and getter 0x56/0x57/0x58 runtime string values
     (runtime pointer table; static.txt comment indices per P6).
   STRUCTURE-NAME-ONLY-WHEN-AUTOMATED is the vendor text law (P8): the port's
     square-info popup already describes the SQUARE; naming a non-automated
     structure in the popup is NOT vendor behaviour - the D43-1 defect text's
     "describe the STRUCTURE" premise is REFUTED for the non-automated case.
