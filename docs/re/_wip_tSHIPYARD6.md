# tSHIPYARD-6 (2026-12-09) — the design screen's COST/STAT readout

Assignment: STATE.md NEXT ACTION tSHIPYARD-6 — the last unread half of the
design-screen paint block 0x4ebe5..0x4ed7c (D44 item 9 "the cost/stat readout").

## F1 — THE READOUT'S POOL INDICES RESOLVE; tSHIPYARD-5 F5 CONTRADICTED A LAW
## THAT WAS ALREADY CLOSED (aicode.md §2h, t96)

PRIOR ART, stated up front so nobody re-derives it: docs/re/aicode.md §2h
(t96 FINAL BANK) already CLOSED the getter law — "getter(n) == nth quoted
string of static.txt", with FUN_000218b4's init (opens pool-rel 0xa1f = file
0x835cf "static.txt", 200-byte records via 0x340e8, quote-strip + \n unescape,
arena 0x10ec8..0x12e08, cap assert 200) and a LIVE dump of 191 entries matching
the file in order. THE GETTER LAW WAS NOT THE OPEN QUESTION.

What was open, and what tSHIPYARD-5 F5 got wrong: F5 dereferenced the table's
POINTERS INSIDE A SAVE and got garbage (`s you the title of %s`, `y%s)`), then
concluded "the pool INDEX SPACE the readout uses is not the one this table
resolves". It IS the right table; THE ARENA BYTES ARE NOT SAVED. In save 41 the
table at 0x10ba8 and its count [0x12e0c] == 191 persist, while the arena range
they point into (0x252ec8..) reads as unrelated runtime bytes. Dereferencing a
saved pointer table into an unsaved arena is the error, and it is the kind of
error this loop makes — if a table is documented as RUNTIME-BUILT from a file,
READ THE FILE. The writer, measured
(scripts/tSHIPYARD5_disasm_range.py 0x218b4 0x21a20, whole function):

    0x218c0 mov eax,0xa1f ; call 0x206c0          ; OPEN resource 0xa1f
    0x218cf test eax,eax ; jne ok ; assert 0x197 @0x835da
    0x218e3 mov esi,0x10ec8                        ; arena cursor (dst)
    0x218e8 mov [0x12e0c],0                        ; entry count = 0
    0x218f5 loop: assert [0x12e0c] < 200 (0x1a5 @0xa36)
    0x21912 mov edx,esp ; mov eax,edi ; call 0x340e8   ; READ ONE RECORD
    0x2191b mov edx,0x835f2 ; mov eax,esp ; call 0x775aa ; CASE-INSENSITIVE cmp
    0x21927 test eax,eax ; jne not_end             ; == "end" -> STOP
    0x2193b cmp byte[esp],0x22 ; jne skip          ; record must start with '"'
    0x2194e mov [eax*4+0x10ba8],esi                ; table[count] = cursor
    0x21975 scan: '"' terminates; 0x0a terminates;
                  '\' + 'n' -> 0x0a ; '\' + X -> X ; else copy
    0x2197c on closing quote: count++ and the record ends
    0x21a08 mov [0x12e08],-1                       ; "initialised" latch
  Resource 0xa1f = file offset 0x835cf = the literal "static.txt" (verified in
  work/ascend_restored.bin), and 0x835f2 = the terminator literal "end\n".
  So: POOL INDEX = the Nth quoted record of extracted/ascend00/static.txt
  whose first byte is '"', non-quoted lines skipped WITHOUT consuming an index,
  cap 200, terminated by a record starting "end".
  ONE NEW MECHANICAL DETAIL beyond §2h: A RECORD IS NOT A LINE. 0x340e8 hands
  back a record and 0x21975 scans for the closing quote, so a string longer
  than the record width CONTINUES onto the next file line. Splitting the file
  on CRLF alone truncates exactly four entries (indices 90, 174, 176, 177) and
  shows up as exactly four pointer-delta mismatches in the check below; joining
  the continuation lines takes the check to 190/190.

VERIFIED THREE WAYS (scripts/tSHIPYARD6_pool.py, RC=0):
  * emulating that loader over extracted/ascend00/static.txt yields EXACTLY
    191 entries — matching the runtime count [0x12e0c] = 191 measured in saves
    by tSHIPYARD5_readout.py. Independent confirmation the emulation is right.
  * the POINTER DELTAS in a banked save match len(entry)+1 on 190/190
    consecutive pairs (the arena is a bump allocator, so ptr[i+1]-ptr[i] must
    equal the stored length plus its terminator). This validates the STRING
    BYTES without ever reading the arena — which matters because the arena
    bytes are NOT stored in the save (tSHIPYARD5_readout.py read garbage
    there, which is what produced the 'y%s)' nonsense). Getting 190/190 needed
    one non-obvious loader detail: a RECORD IS NOT A LINE — 0x340e8 hands back
    a record and 0x21975 scans for the closing quote, so the four long strings
    (indices 90, 174, 176, 177) CONTINUE ONTO THE NEXT LINE; splitting on CRLF
    alone truncates them and yields exactly 4 delta mismatches.
  * the file's own `// N` index comments agree on 116/116 indices they cover,
    once multi-line records are joined the same way.

THE THREE READOUT INDICES, RESOLVED:
    pool[0x1c] (28) = ""              (empty string)
    pool[0x1d] (29) = "s"
    pool[0x87] (135) = " (%d Day%s)"
Neighbours for calibration (all from the same emulation, all cross-checked
against the file's `// N` comment where one exists):
    0x1a "Selected System"   0x1b "%s Intelligence"   0x1e "OK"
    0x83 "Small" 0x84 "Medium" 0x85 "Large" 0x86 "Enormous"   <- the hull-class
        names tSHIPYARD5 F3 found at DAT 0x78484 are pool 0x83..0x86, so the
        pool index space IS the one the readout uses; tSHIPYARD5's save-side
        deref was simply reading a stale/relocated arena.
    0x88 "(%s %s Planet)"  0x89 "Self-Managed"  0x8a " - No Progress"
    0x8b " - %d day%s until completion"  0x8c "Building %s%s"
CONSEQUENCE: the readout's third %s composes as
    sprintf(buf+suffix, " (%d Day%s)", DAYS, DAYS==1 ? "" : "s")
i.e. the suffix is a BUILD-TIME ESTIMATE, not a title. tSHIPYARD-5's
"ys you the title of %s)" non-English reading is REFUTED — it was a bad deref
of a non-persisted arena. Cross-check the same law from the other direction:
0x1c/0x1d are the SAME plural pair docs/re/ability-fire-tres23.md:134 and
_wip_tPF2.md:96 already use as "%d day%s" plural ("getter(28)\"\"/getter(29)\"s\""),
which independently confirms 0x1c = "" and 0x1d = "s".

## F2 — THE COST QUERY 0x4a41c: STRUCTURE WAS BANKED, THE VALUES WERE NOT

PRIOR ART: docs/re/ships.md §18 "COST SIDE" already banked the STRUCTURE —
"per-hull cost table live 0x687c (4 dwords) via FUN_0004a41c -> FUN_0004a3d4;
production loop multiplies by CAP at 0x40454" — and OQ-019's closed portion
already banked that gizmo +0x46 IS the gizmos.txt Industry column (the t16
cost-hack closure: the only write to +0x46 is the loader's own parse store).
WHAT WAS MISSING, and is supplied here: the four VALUES in the hull table, and
the corpus confirmation that the loaded +0x46 equals the file column for all
76 rows. Recursive-descent (scripts/tSHIPYARD6_disasm.py == tSHIPYARD2_disasm.py over
0x4a3d4/0x4a41c, RANGE 0x40000-0x70000) gives the whole cost function:

    FUN_0004a3d4(design in eax)                     ; MODULE COST SUM
      4a3e3  ecx = [esi+0x15a]                    ; cap (the INCLUSIVE max idx)
      4a3ec  cmp edx,ecx / jge 0x4a412            ; loop is i < cap  EXCLUSIVE
      4a3f0  edx = i*7 + esi                      ; slot ring STRIDE 7 (t5 F1)
      4a3f5  cmp byte[edx+0xab],0xff / je next    ; empty slot skipped
      4a3fe  edx = [edx+0xa8] >> 24               ; slot byte0 = gizmo id
      4a40a  ebx += [edx*0x6a + 0x76552]          ; += gizmo row +0x46 dword
    FUN_0004a41c(design in eax)                    ; TOTAL DESIGN COST
      4a424  mov esi,0x687c ; 4x movsd -> stack    ; per-HULL cost table (4 dw)
      4a42d  edx = [eax+0xa7] >> 24               ; hull class 0..3
      4a436  edx = [esp + edx*4]                  ; hull cost
      4a439  call 0x4a3d4 ; 4a43e eax += edx      ; TOTAL = hull + sum(modules)
  NOTE the EXCLUSIVE bound: the phantom slot at index == cap (t184/ships.md
  PHANTOM-SLOT law) is counted by [rec+0x15e] FILLED but NOT by the cost sum.
  0x4a3d4 is the same walker the upkeep path uses at 0x4a6b6 (stride 7) but
  with the cap test done differently — cost excludes idx==cap, upkeep's
  charged-dword gate handles it separately.

MEASURED (scripts/tSHIPYARD6_cost.py, RC=0, 4141 saves):
  * THE PER-HULL COST TABLE at image 0x687c (4 dwords) =
        hull0 Small 70 | hull1 Medium 170 | hull2 Large 240 | hull3 Enormous 410
    IDENTICAL in 4141/4141 saves (single distinct value). It is LOAD-TIME data
    in the relocated image, so only the save witness counts (t43 stale-DAT law)
    — and the witness is unanimous.
  * GIZMO COST FIELD = gizmo row +0x46 (base 0x7650c, stride 0x6a). Read over
    all 76 loaded rows in all 4141 saves: ZERO variation, and the 76 values are
    EXACTLY the Industry column of extracted/ascend00/gizmos.txt row order
    (comparison script this iteration: file_ind == save_ind for all 76 rows,
    True). Row 0 Mass Barrage Gun 15, row 15 Nanoshell 200, row 76 rows total.
    This is an INDEPENDENT confirmation of t185 T1 (loaded row order == file
    order) using a different column than the names.
  * Total design cost over 70,791 owned-ship rows (hull hist
    {Small 64939? NO — hull class hist: 1:64939, 3:5806, 2:46}): modal totals
    440 (x8042), 470, 550, 730, 445, 345 — all multiples of 5, consistent with
    the module/hull tables being multiples of 5.

## F3 — THE READOUT'S THIRD %s IS A BUILD-TIME ESTIMATE, AND THE SUPPRESSION
## GATES SKIP ONLY THE SUFFIX, NEVER THE NAME (correction to tSHIPYARD-5 F3/F5)

Call site 0x4eb98..0x4ebe2, read in order (cdecl, right-to-left pushes):

    4eb98  xor ebx,ebx
    4eb9a  mov bx, [edx+0x44]      ; IND  (destination planet industry)
    4eb9e  mov dx, [edx+0x50]      ; ACC  (accumulated production bank)
    4eba2  and edx, 0xffff
    4eba8  call 0x47010            ; eax = DAYS (edx=ACC, ebx=IND, eax=cost)
    4ebad  mov edx, eax            ; keep days for the printf arg
    4ebaf  cmp eax, 0xffff
    4ebb4  je  0x4ebe5             ; NO-ESTIMATE -> SKIP THE SUFFIX ONLY
    4ebb6  cmp eax, 1
    4ebbb  mov eax, 0x1c           ; days == 1 -> pool[0x1c] = ""
    4ebc2  mov eax, 0x1d           ; else      -> pool[0x1d] = "s"
    4ebc7  call 0x21a20            ; resolve through the static.txt table
    4ebcc  push eax                ; arg = pluraliser "" / "s"
    4ebcd  push edx                ; arg = days
    4ebce  mov eax,0x87 ; call 0x21a20 ; " (%d Day%s)"
    4ebd8  push eax                ; format
    4ebd9  lea eax,[ebp-0x3e] ; push eax
    4ebdd  call 0x76c79            ; sprintf(suffix, " (%d Day%s)", days, plural)
    4ebe5  ... sprintf(main, "%s \"%s\"%s", RACE, designName, suffix)

FUN_00047010(cost=eax, IND=ebx, ACC=edx) — measured disasm:
    47013 eax = 0xffff
    47018 test ebx,ebx / jle 0x47029     ; IND <= 0 -> 0xffff (NO ESTIMATE)
    4701c ecx = cost - ACC
    4701e edx = ecx-1 ; eax = (ecx-1); sar edx,31 ; fdiv: eax = (ecx-1) idiv IND
    47028 eax += 1                       ; == ceil((cost-ACC)/IND) for cost>ACC
    47029 cmp eax,1 / jge keep / eax = 1 ; clamped at 1 day minimum
  So DAYS = max(1, ceil((design_cost - accumulated_production) / IND)), and
  0xffff (the "no estimate" sentinel) when IND <= 0.

*** CORRECTION TO tSHIPYARD-5 F3/F5 (both were wrong in the same direction):
  tSHIPYARD-5 recorded "the block is SUPPRESSED entirely when the 0x4a41c cost
  query returns -1 (0x4ebaf `cmp eax,-1; je 0x4ebe5`)". The compare at 0x4ebaf
  is `3d ff ff 00 00` = CMP EAX, **0x0000ffff**, not -1, and it guards ONLY the
  suffix sprintf at 0x4ebc7..0x4ebe2 — 0x4ebe5 (the name sprintf) is the JUMP
  TARGET, so it always runs. Same for the other two gates: 0x4eb62
  `cmp ebx,0x784d4; je 0x4ebe5` (static working copy) and 0x4eb74
  `cmp ecx,-1; jne 0x4ebe5` (dirty stamp) both jump INTO the name line. So:
  the NAME LINE `RACE "Design"` ALWAYS PAINTS; the three gates only suppress
  the "(N Day(s))" suffix. The port currently draws the name unconditionally,
  which is CORRECT, and now gains the suffix.
  Also note 0x4ebaf's sentinel comes from 0x47010's IND<=0 path, so the
  readable rule is: NO SUFFIX WHEN THE DESTINATION HAS NO INDUSTRY.

## F4 — THE FIVE STAT ROWS ARE BAR GRAPHS FED BY THE DESIGN RECALC 0x49acc

PRIOR ART: OQ-019's closed portion already banks "cat-switch copies
Level->+0x52/56/5e/62, generator Power->+0x66 (§6)", so the gizmo-side field
IDENTITIES were known. WHAT IS NEW HERE is the other end of the wire: that the
design-screen paint block's five dwords ARE the fields 0x49acc writes, that the
paint advances each bar by stat*14/4, and that bar 3 is SEEDED from the hull
([rec+0x14]) rather than summed from modules.

The paint loop 0x4ecf7..0x4ed78 draws 15 blits (0x5caac) whose X advances by
`stat*14/4` (0x4ed3d `imul edx,edx,0xe` then the signed /4 pair) — so the five
dwords the block loads from the design record are BAR LENGTHS, not numbers:

    0x4eca3 eax = [[win+0xab]+0xab] -> [eax+0x00] -> [ebp+0x1e]   bar 1
    0x4ecb1 eax = [rec+0x04] -> [ebp+0x22]                        bar 2
    0x4ecc0 eax = [rec+0x10] -> [ebp+0x26]                        bar 3
    0x4eccf eax = [rec+0x20] -> [ebp+0x2a]                        bar 4
    0x4ecec eax = [rec+0x18] -> [ebp+0x2e]                        bar 5
  ([ebp+0x1e..0x2e] are LOCALS of the repaint frame, which is why a save census
  of "the [ebp+0xe] scratch" read all zero — tSHIPYARD-5 F5's dead end. The
  values come from the DESIGN RECORD, not a scratch block.)

FUN_00049acc (the design recalc, recursive walk scripts/tSHIPYARD2_disasm.py
0x49acc RANGE=0x49a00-0x49d80) ZEROES the record's stat fields then
accumulates one gizmo row per occupied slot (stride 7, bound `[rec+0x15a]`,
0x49ba2..0x49bae `inc esi / cmp esi,[edx+0x15a] / jge` — EXCLUSIVE):

    49ad7  [rec+0x00] = 0 ; [rec+0x04] = 0 ; [rec+0x20] = 0 ; [rec+0x24] = 0
           [rec+0x18] = 0 ; [rec+0x1c] = 0 ; [rec+0x28] = 0 ; [rec+0x2c] = 0
           [rec+0x30] = 0
    49ae4  eax = [rec+0x14] ; 49b29 [rec+0x10] = eax   ; HULL BASE for bar 3
    per occupied slot (gizmo row = 0x7650c + 0x6a*id):
      49b57  [rec+0x00] += [giz+0x52]
      49b61  [rec+0x04] += [giz+0x56]
      49b6c  [rec+0x10] += [giz+0x5e]
      49b77  [rec+0x20] += [giz+0x62]
      49b82  [rec+0x18] += [giz+0x66]
      49b89  if byte[giz+0x32] == 2: [rec+0x1c] += [giz+0x36]
      49b97  if slot gizmo id == 0x47: [rec+0x28] = -1
  MEASURED gizmo-row field identity (scripts run this iteration on save 41.sav,
  76/76 rows compared against extracted/ascend00/gizmos.txt columns):
      giz+0x36 == the file's POWER column  (61/76 nonzero, exact column match)
      giz+0x46 == the file's INDUSTRY column (76/76, exact — this is F2's cost)
      giz+0x4a == SPEC1 (15/76 nonzero, exact)   giz+0x4e == SPEC2 (3/76, exact)
      giz+0x52 nonzero on the WEAPON rows only (rows 0..9: 1,2,4,4,1,4,6,4,10,
        13) ; giz+0x56 on SHIELD rows 10..15 ; giz+0x5e on DRIVE rows 16..20 ;
        giz+0x62 on SCANNER rows 21..26 ; giz+0x66 on row 27.. (the category
        blocks are the file's Cat column runs). So the five bars are
        WEAPONS / SHIELDS / DRIVES / SENSORS / UTILITY totals, seeded for the
        drive bar by the hull's [rec+0x14].
  WHICH BAR IS WHICH LABEL is the named seam: the labels are drawn by the
  0x5caac blit family from a sprite record (0x1fc34 mgr 0x9f10c slot [0x6fd8a]),
  i.e. ART, not text, so the bar->label pairing needs the sprite lib, not more
  disassembly. The VALUES are fully determined by the recalc above.

## F5 — ARG 1 OF THE READOUT IS THE PLAYER'S RACE NAME (the 494-byte table is
## the DIPLOMACY ROW, and its byte +1 is the race-name index)

The 0x4ebf7..0x4ec1f index arithmetic is
    dl = byte[0x12e17 + 2*(247*[0x7458e byte0])]  ==  byte[0x12e16 + 0x1ee*r + 1]
because 247*2 = 494 = 0x1ee — the STRIDE OF A DIPLOMACY ROW (aicode.md 7.3
"esi = 0x12e16 + ds:0x7458e * 0x1ee (LOCAL race row)", diplomacy.md:96 same
0x1ee law). So the readout reads THE PLAYER'S OWN DIPLOMACY ROW, OFFSET +1,
and indexes the stride-20 name table with it:
    eax = 5*idx*4 = 20*idx ; + 0x74590      (0x4ec13..0x4ec1f)
tSHIPYARD-5 F5 called this table "not a race permutation (255/254/205 appear)"
and left it UNRESOLVED. MEASURED (scripts/tSHIPYARD6_readout.py, RC=0, 4141 saves): the row is
per-SCENARIO (79 distinct (race byte, index row, name table) combos across the
corpus, i.e. one per saved scenario/race arrangement), and in 79/79 combos the
PLAYER's index resolves to a real non-empty name in the 20-name table (0
out-of-table hits). Modal row x2696 resolves slot 0 -> "Chamachies" — the 2696-save modal row
[19,2,11,0,9,255,255,0,0,38,...] resolves slot 0 -> names[19] = "Chamachies",
and docs/re/selfplay.md:34 independently records that scenario's R-index list
as [Chamachies, Orfa, Ungooma, Minions] — R0 = Chamachies. So the readout's
FIRST %s IS THE PLAYER'S RACE NAME, reached through the diplomacy row rather
than a race-indexed array, which is why it is not a permutation of 0..19 (the
unused slots hold 255/254/205 = out-of-table markers; only the slots of the
scenario's live races are filled).
CONSEQUENCE FOR THE PORT: arg1 needs the player's race name, which the port
models as its own race identity — NOT a re-derivation of the 494-byte row.
The full row->name map stays a named seam (79 rows, per-scenario, no scenario
loader in the port).

## F6 — THE READOUT'S PIXEL ANCHOR IS CALLER-STACK, NOT A DAT SCRATCH (this
## CORRECTS tSHIPYARD-5 F5, which conflated two different things)

tSHIPYARD-5 F5 said the stat rows "anchor off [ebp+0xe], a runtime scratch the
saves do not carry (block @0x6978 reads all-zero in every banked save)". Those
are TWO DIFFERENT THINGS and only one of them is the anchor:

  (a) THE STAT-ROW X ORIGIN IS [ebp+0xe], AND NOTHING IN THIS FUNCTION WRITES
      IT. Both a recursive walk of the repaint (scripts/tSHIPYARD2_disasm.py
      0x4e6f8, RANGE 0x4e400-0x4ed00) and a linear sweep of the frame
      (scripts/tSHIPYARD5_disasm_range.py 0x4e6f8 0x4eda0) find EXACTLY ONE
      reference: 0x4ed24 `mov eax,[ebp+0xe] ; add eax,0x27` -> the bar-row X.
      The frame base is set at 0x4e6fd/0x4e705 (`mov ebp,esp` then
      `sub esp,0xf4` AND `sub ebp,0x82`), so [ebp+0xe] == caller's
      entry-esp MINUS 0x74 — i.e. it reads the CALLER'S LOCALS, not a DAT
      scratch and not this function's locals. That is why a save census found
      zeros: there was never anything there to find, and the earlier guess that
      DAT 0x6978 was "the scratch" was a coincidence of both reading zero.
      THE ANCHOR IS THEREFORE A CALLER-SUPPLIED RUNTIME VALUE: to pin the bar
      geometry one must walk the CALLERS of 0x4e6f8 (the window paint
      dispatch), not the saves. NAMED SEAM, and the seam is now correctly
      located.
  (b) THE TEXT STYLE TEMPLATE IS THE DAT 0x6978 COPY, and it feeds the TEXT
      draw, not the stat rows: 0x4eb46..0x4eb5c `mov esi,0x6978 ; mov ecx,0xc ;
      rep movsd [ebp-0x3e] ; movsw` copies 50 bytes into the frame buffer that
      0x4ec51 then copies 20 bytes of ([ebp-0xa]) to 0x7d3aa for the 0x2fb38
      text drawer. Its static image content is a 12-dword+word table
      (00 b50b02 ec200710 f90c0282 ...) and it reads ALL ZERO in save 41, so it
      too is runtime state.
  CONSEQUENCE, unchanged and still actionable: the readout's PIXEL POSITION
  needs live RAM (a caller argument and a runtime style block), so it stays a
  named seam and the port keeps drawing at the panel's top-left. No capture is
  funded per the assignment's item (3): D41 is unanswered
  (docs/DECISIONS.md:1175 revive-or-leave-down) and the scripted-mouse capture
  class is budget-spent (REFUTED-ROUTES.md:465-467).
