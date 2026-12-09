# tSHIPYARD-5 (2026-12-09) — the design record's persistence + the HULL-tab readout

Assignment: STATE.md NEXT ACTION tSHIPYARD-5. Three questions: (F1) does the
vendor persist the design record and what do the slot stride bytes mean;
(F2) which stride bytes do the vendor's READERS actually read (decides what
the port must store); (F3) what does the HULL tab draw as the hull name.

## F1 — THE DESIGN RECORD IS THE SHIP RECORD; THE CORPUS PERSISTS IT (scripts/tSHIPYARD5_slots.py, RC=0, 4141 saves / 70810 owned rows)

There is no separate "design file": the design record IS the ship record
(rec+0xab ring inside the stride-0x162 row that `ShipSave` already parses), so
vendor persistence == the ship-array save. Measured over the whole 4141-save
corpus (locator = r1_t101 anchor, identical to scripts/r1_t184_inv_law.py):

  * saves carrying >=1 occupied slot: 2716/4141; occupied slots 702,104 of
    1,770,250 read. Designs are persisted, not session-only, in the vendor.
  * STRIDE IS 7, NOT 9 — settled from data, not from the disassembly alone:
    the filled-invariant `filled == count(byte0 != 0xff over 0..cap)` holds
    70810/70810 with the cap INCLUSIVE (the t184 phantom-slot law) and
    70580/70810 exclusive. A stride-9 ring cannot satisfy either.
    (tSHIPYARD-3 F2's first draft said stride 9; F5's correction to 7 is the
    one the corpus confirms.)
  * CAP histogram {10: 64912, 15: 46, 25: 5852}; FILLED {5..11, 17,19,21..25}.
  * Occupied-slot index distribution is NON-MONOTONIC: index 2 = 65260,
    3 = 62564, 4 = 59859, 5/6 = 38361/38381, then 7 = 67875, 8 = 70626. So a
    hull's silhouette genuinely leaves middle cells empty — the mask lattice
    (tSHIPYARD-3 F4/F5) is real in saved data, not just in the pick algebra.
  * 48 distinct 25-slot byte0 signatures; the modal design
    [1c 1c 11 2b 01 ff ff 49 2b 01 ff...] x7950 is an AI starter kit.

## F2 — WHAT THE SLOT'S STRIDE BYTES +1..+6 ARE: ONE READER, MEASURED

Static (recursive walk, /tmp/designfam.txt = scripts/tSHIPYARD2_disasm.py over
0x49074 0x4929c 0x49534 0x49624 0x49698 0x496e4 0x49714 0x49768 0x497a8
0x49acc 0x4a41c 0x4a4e0 0x4a658 0x4a6b6 0x40d1c 0x4e6f8):

  * EVERY design-family accessor touches ONLY slot byte +0xab (the gizmo id):
    init 0x4929c/0x4934b, place 0x496cc, remove 0x496fd, fill-first 0x49678,
    scans 0x4973e/0x49795/0x497f2, recalc 0x49b36/0x49b91 (`[ebx+0xa8] sar 24`
    is the SAME byte at +0xab), upkeep 0x4a6d6, paint 0x4e8c0. A byte-pattern
    sweep for disp32 in [0xac,0xb2] over the code region finds 74+23+83+42+48
    hits but they belong to OTHER structures' offsets (window/record fields);
    inside the ring-walking functions the only small-disp accesses are
    0x4a6f9 and the record-level [edx+4]/[edx+8] stat writes at 0x49b59/0x49be8.
  * THE ONE STRIDE-BYTE READER: upkeep walk 0x4a6b6..0x4a727 —
      0x4a6cf add ebx,7                      ; stride 7 CONFIRMED in a reader
      0x4a6d6 mov dl,[ebx] ; cmp dl,0xff     ; empty slot -> next
      0x4a6e0 imul edx,0x6a ; add edx,0x7650c ; gizmo row
      0x4a6e9 test [row+0x33] & 0x20          ; module is a POWER DRAWER?
      0x4a6f9 cmp dword [ebx+3], -1           ; *** SLOT +3..+6 == -1 ***
      0x4a6fd jne next                        ; else NO upkeep drawn
      0x4a700.. subtract [row+0x36] from [rec+0x88] power; if [row+0x32]==1
                also add [row+0x56] to [rec+0x90]
    So slot+3..+6 is a CHARGE/AVAILABILITY dword: -1 = "draws upkeep now";
    anything else makes the module upkeep-invisible this turn.
  * u16 at slot+1 is read by NOTHING in the design family (0 readers).

Runtime census (scripts/tSHIPYARD5_slotfields.py, RC=0, same 4141 saves):
  charged (dword[+3] == 0xffffffff) = 10,922 of 702,104 occupied slots, and
  it is GIZMO-SELECTIVE, not random:
      0x0c  10830/16314 charged (66.4%)   0x09  46/12072 (0.4%)
      0x0f     46/736 (6.2%)              all 27 other ids: 0 charged
  u16[+1] histogram over occupied slots {0: 580281, 1: 109208, 2: 543, 3: 12072}
  and it is per-GIZMO CONSTANT for 27 of 30 ids (0x00..0x03 -> 1, 0x09 -> 3,
  0x0a/0x0b/0x0c/... -> 0); only gizmo 0x06 mixes ({0: 55, 2: 175}).
  CONSEQUENCE FOR THE PORT (the assignment's "store what the READERS read"):
  byte 0 (gizmo id) is mandatory, the +3 charge dword is READ by the vendor
  (upkeep gate) so it is real persisted state, and u16[+1] is derived-from-
  gizmo state no reader consults — the port must NOT invent meaning for it.

## F3 — THE HULL-TAB READOUT IS `RACE "DESIGN NAME"` (measured, scripts/tSHIPYARD5_hullname.py RC=0, 4141/4141 saves)

The design-screen repaint block 0x4ebe5..0x4ec30 (reached from the repaint
dispatch 0x4e6f8; the block is SKIPPED when `[win+0xab] == 0x784d4`, i.e. the
static working copy, or when the dirty stamp `[win+0x22f] != -1`):

    4ebe5 lea eax,[ebp-0x3e] ; push eax          ; the SUFFIX buffer
    4eb7e mov edx,[0x43508] ; call 0x4a41c       ; design-status query
    4ebaf cmp eax,-1 -> je 0x4ebe5               ; status -1: draw NOTHING
    4ebbb/0x4ebc2 eax = pool 0x1c (status==1) else pool 0x1d
    4ebc7 call 0x21a20      ; pool 0x87 -> the inner format string
    4ebdd call 0x76c79      ; sprintf([ebp-0x3e], pool0x87, pool0x1c|0x1d, edx)
    4ebe5 lea eax,[ebp-0x72]; push eax           ; dest buffer
    4ec25 push 0x281e                            ; "%s \"%s\"%s"  (file 0x853ce)
    4ebec mov eax,[[ebp+0x46]+0xab] ; add eax,0x34 ; arg = DESIGN NAME rec+0x34
    4ebf7 mov dl,[0x7458e]           ; player race index
    4ec00 eax = 247*race ; dl = byte[0x12e17 + 2*eax]   ; race -> table index
    4ec13 eax = 20*idx ; add eax,0x74590                ; stride-20 NAME TABLE
    4ec30 call 0x76c79  ; sprintf(buf, "%s \"%s\"%s", RACENAME, rec+0x34, suffix)

MEASURED TABLES (all 4141 saves identical — a scenario-load constant):
  DAT 0x78484 stride 0x14 (the HULL-name table 0x49534/0x49838 copies from):
      hull0 "Small", hull1 "Medium", hull2 "Large", hull3 "Enormous".
      (The static image at 0x78484 is CODE — t43 stale-DAT law — so only the
      save witness counts; 0x49370 builds it at load from pool indices 0x83..86.)
  DAT 0x74590 stride 20 (the table the readout indexes): the 20 RACE names —
      Minions, Snovemdomas, Orfa, Kambuchka, Hanshaks, Fludentri, Baliflids,
      Swaparamans, Frutmaka, Shevar, Govorom, Ungooma, Dubtaks, Capelons,
      Mebes, Oculons, Arbryls, Marmosians, Chronomyst, Chamachies.
      So the readout's FIRST %s is the RACE name, not the hull name.
  DESIGN NAME rec+0x34: 40608 rows carry the HULL-CLASS NAME verbatim
      ("Medium" on every hull-1 row) and the 2696-row bank carries player
      names (Adirondack, Excelsior B, Erebor, Enterprise B, Erchamion,
      Sparrowhawk, Ignatz, Escutcheon, Ipshitz, Ichor, Aztec, ...). That is
      the 0x49534 name-copy law witnessed end-to-end: the default design name
      IS the hull-class name, and the redesign re-copy 0x49838 (unconditional,
      tSHIPYARD-3 F10) overwrites a player name with the new class name.
  ANSWER TO THE ASSIGNMENT'S QUESTION: the HULL tab does NOT draw the bare
  hull-class name — it draws `<race> "<design name>"`, the hull-class name
  appearing only because it is the design's DEFAULT name.
  UNMEASURED SEAM (named, not guessed): the third `%s` (suffix) is
  sprintf(pool[0x87], pool[0x1c|0x1d], status) — pool indices 0x1c/0x1d/0x87
  resolve through the runtime pointer table at 0x10ba8 (0x21a20
  `mov eax,[ecx*4+0x10ba8]`), which is RELOCATED data, so the strings are not
  readable off the static image. The status query 0x4a41c([0x43508]) selects
  pool 0x1c when it returns 1 and 0x1d otherwise, and suppresses the whole
  readout when it returns -1.

## F4 — THE PORT SIDE: THERE IS NO CAMPAIGN WRITER AT ALL (the real blocker)

The assignment assumed a `ShipInTransit` serialiser to extend. Measured:
  * `grep ofstream|fwrite` over rewrite/src: the ONLY writer is
    formats/cob.cpp (extracting data archives). No campaign-state writer exists.
  * ui.cpp:1191 (Alt-S in-campaign) prints "ui save seam: no campaign writer
    (t382)"; vendortext.cpp:561 draws "Writing slots is not implemented (no
    campaign writer)" on the SAVE screen. Observer is read-only BY CONTRACT
    (observer.h:13 "serializeRecord is NEVER called").
  * The ONE vendor-format writer that exists is ShipSave::serializeRecord /
    writeShipRecords (t366 write-back-into-existing-member, idempotence
    pinned), which today writes the ring's CIDX BYTE ONLY
    (shipsave.h "only the cidx byte at +0xab+7*i is written").
  So design-slot persistence for the PLAYER is blocked on the campaign-writer
  seam (t382), not on the design model. What this iteration CAN close is the
  vendor-format round-trip: the charge dword at slot+3 is a measured vendor
  READER input (0x4a6f9), so a parse->write cycle that drops it is a
  lossy-format bug — fixed and pinned this iteration.

## F5 — THE READOUT'S STRING POOL AND THE RACE NAME TABLE (scripts/tSHIPYARD5_readout.py, RC=0)

The readout's format string is passed as a RAW pool offset (push 0x281e at
0x4ec25), not through the 0x21a20 pointer table: file bytes at obj1+0x281e =
`%s "%s"%s` (payload 0x853ce) — the OQ-011 pointer law (immediate =
payload_file_offset) applies to string immediates, while 0x21a20's
`mov eax,[ecx*4+0x10ba8]` resolves INDEXED strings through a runtime pointer
table (count [0x12e0c] = 191 MEASURED; entries are tail-shared — pool[0x85]
= "rogress)" is a tail of "(No Progress)", so an index may point mid-string).

MEASURED (save dbg-tSYSSCR9b-a4-20261202-160230/save/41.sav, B=0x1bf4d8):
  pool[0x87] = "y%s)"  pool[0x1c] = "s you the title of %s"
  pool[0x1d] = " you the title of %s"   (the suffix sprintf's args)
  HONEST READING OF THOSE THREE: the pointer table's entries are TAIL-SHARED
  (pool[0x85]="rogress)" is a tail of "(No Progress)", pool[0x83]="roject:"
  of "rent Project:"), so an index can point mid-string; composing
  sprintf("y%s)", "s you the title of %s") yields "ys you the title of %s)",
  which is NOT English. So the pool INDEX SPACE the readout uses is not the
  one this table resolves for indices 0x1c/0x1d/0x87 (the table holds 191
  entries and its own body overlaps its lowest entries — 0x252c30+191*4 =
  0x252f2c while entry[0] = 0x252ec8). THE SUFFIX TEXT IS UNRESOLVED and is
  NOT ported. Named seam, not a guess.
  DAT 0x74590 stride 20 = the 20 RACE names (Minions..Chamachies) — the
  readout's FIRST %s target table, indexed 20*dl where
  dl = byte[0x12e17 + 494*[0x7458e byte0]] (0x4ebf7..0x4ec1f: 247r then *2).
  In that save [0x7458e] dword = 0x694d0000 (byte0 = 0) and
  byte[0x12e17+0] = 19 -> "Chamachies"; the table's first 20 race entries are
  [19,2,11,0,9,255,255,0,0,38,255,254,0,0,37,1,205,0,0,0] — NOT a race
  permutation (255/254/205 appear), so the 494-byte-per-race table's meaning
  is UNRESOLVED and the first %s is NOT ported either.
  WHAT IS SETTLED and therefore what the port draws: the SECOND %s is the
  DESIGN NAME at rec+0x34 (0x4ebec `mov eax,[[ebp+0x46]+0xab]; add eax,0x34`
  — the record pointer, NOT the 0x784d4 static working copy, since 0x4eb62
  `cmp ebx,0x784d4; je 0x4ebe5` skips the whole block for the static copy),
  quoted with the pool-0x281e format `%s "%s"%s`, and the block is SUPPRESSED
  entirely when the 0x4a41c cost query returns -1 (0x4ebaf `cmp eax,-1;
  je 0x4ebe5`) or when the window's dirty stamp [win+0x22f] != -1 (0x4eb74).


## F7 — CORRECTION TO F1 (found by re-reading the census tail after committing): CAP IS AN INCLUSIVE MAX INDEX, NOT A COUNT

F1 says "the filled invariant holds at 7*idx on 70,810/70,810 rows". That is
TRUE ONLY FOR THE CAP-INCLUSIVE FORM. scripts/tSHIPYARD5_slots.py printed BOTH:
  filled == count(byte0 != 0xff over slots 0..cap-1)  -> OK 70580 BAD 230
  filled == count(byte0 != 0xff over slots 0..cap)    -> OK 70810 BAD  0
The 230 exceptions are fully characterized by scripts/tSHIPYARD5b_phantomslot.py
(RC=0, same locator/ownership filter as tSHIPYARD5_slots.py):
  ALL 230 are cap=10, filled=11, strict count 10; the slot at index == cap holds
  gizmo 43 (0x2b) with charge 0; NOTHING is occupied beyond index cap in ANY row
  (past-cap census empty across all 70,810 rows); hull class is 1 (Medium) for
  all 230; they live in 6 banks only — t261-drive (100), t288-probe-rel-a0
  20261103-104942 (60), tTITLE-w-20261130-061828 (55), t260-loadstate (5),
  t288-probe-dbg-a0 (5), t288-probe-rel-a0-110123 (5) — 214 banks have ZERO.
  The 5 affected ship rows in t261-drive/save/41.sav are rows 2,4,11,12,15, all
  named "Medium" (the DEFAULT hull-class name, i.e. never renamed by a player)
  with IDENTICAL slot patterns (29,29,17,43,6,71,71,73,36,73,43 at indices 0..10).
LAW (corrected): `filled` counts occupied slots over indices 0..cap INCLUSIVE.
A hull therefore legally carries cap+1 modules, at index == cap. This is exactly
the phantom slot the PLACE writer admits — 0x4969b is a SIGNED `jg` on
`cell > [design+0x15a]`, so cell == cap passes (tSHIPYARD-3 F2 already recorded
it as "idx==cap ADMITTED"); the corpus now shows the vendor's OWN saves contain
such ships, so it is live state, not a theoretical off-by-one.
WHO WRITES IT: NOT the grid pick. The pick's ordinal counts DRAWN cells only
(paint 0x4e934 increments the slot counter on drawn cells, tSHIPYARD-3 F2/F4),
and the Medium mask popcount is 10, so a click can only yield ordinals 0..9. The
11th module therefore arrives by a NON-UI path — the AI's ship designer is the
obvious candidate but is NOT measured here (NAMED SEAM: producer of the
index==cap slot is unmeasured; a UI click cannot produce it).
STILL PROVEN BY THE SAME CENSUS: the STRIDE is 7 (both invariant forms are
computed with 7*idx and the inclusive one is exact on every row, plus the
writers' `lea edx,[ebx*8]; sub edx,ebx` and 0xab + 7*25 == 0x15a boxing). The
F1 STRIDE claim stands; the F1 wording overstated which form held, and is
corrected here.
PORT CONSEQUENCE (checked, no bug): the port's placeDesignGizmo already refuses
`cell > kCap[hullClass]` (campaign.h:774, 0x4969b verbatim), so it admits
cell == cap exactly like the vendor, and its pick can only emit 0..cap-1 exactly
like the vendor's — so the port reproduces both halves. ShipSave round-trips all
25 slots unconditionally, so a cap+1 ship survives a parse->write cycle; pinned
by shipsave_phantom_slot_survives_roundtrip_tshipyard5. NOTE the vendor's own
overflow this law implies: on an Enormous hull (cap 25) a placement at index 25
would write slot bytes 0xab+175 == 0x15a, i.e. OVER THE CAP DWORD — unreachable
from the UI (max ordinal 24) and not produced by any observed save; the port
guards it with the array bound and does NOT reproduce the overflow.

## F6 — WHAT THE PORT SHIPS THIS ITERATION (measured-backed only)

1. DESIGN NAME (rec+0x34). Measured law: the field defaults to the HULL-CLASS
   NAME — DAT 0x78484 stride 0x14 = {Small, Medium, Large, Enormous} (4141/
   4141 saves identical), and 40608 of 46k+ live rows carry that class name
   verbatim while a 2696-row bank carries player names (Adirondack, Excelsior
   B, Erebor, ...). Redesign 0x49838..0x49867 re-copies the class name
   UNCONDITIONALLY (tSHIPYARD-3 F10), so CHANGING THE HULL RENAMES THE DESIGN.
   Port: ShipInTransit gains designName (default = the hull-class name for
   hullClass), setOrbiterHullClass re-stamps it on every accepted change
   (0x49838 law), and the design screen draws `"<designName>"` — the readout's
   measured second %s. The first %s (race-index table law) and the suffix are
   NAMED SEAMS (F5), not drawn.
2. VENDOR-FORMAT SLOT ROUND-TRIP. 0x4a6f9 (`cmp dword [ebx+3], -1` inside the
   upkeep walk 0x4a6b6..0x4a727) makes slot bytes +3..+6 a real READER input:
   a module draws upkeep power only when that dword == -1. The corpus proves
   the field is live, not padding: 10,922 of 702,104 occupied slots hold -1,
   and it is gizmo-selective (0x0c 66.4%, 0x0f 6.2%, 0x09 0.4%, all other ids
   0.0%). ShipSave::Record therefore gains ringCharge (per-slot dword, parsed
   from +0xab+7i+3) and serializeRecord writes it, so a parse->mutate->write
   cycle can no longer silently drop the upkeep gate. The u16 at +1 has NO
   reader in the design family (0 hits across the 16-function walk) and is
   per-gizmo constant for 27 of 30 ids ({0:580281, 1:109208, 2:543, 3:12072})
   — NOT modelled (cited-only patch law), and the write-back-into-existing-
   member contract preserves those gap bytes untouched.
