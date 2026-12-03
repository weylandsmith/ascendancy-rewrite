# tSYSSCR-9K WIP — S3b RESIDUE R2: DESIGN->ART RECIDX (offline search)

ASSIGNMENT (STATE.md tSYSSCR-9K): close R2 or name the data blocker.
R2: rec33 (design 12 at [+0x10]? — t9G recorded "design [+0x10]=12") paints
art smship19 rec 3 = [rec+0xa7]>>24 == 3. Port carries the witness CONSTANT 3.
FIT BAR: reproduce art recidx 3 for rec33 AND >=1 further ship from banked
saves, from save bytes or a vendor table. Else R2 = DATA-BLOCKED with the
exact residual named.

PRECONDITIONS: playcap byte-exact 10,512,108,087 B / 2026-11-26 00:30:25 =
baseline, no new sitting; r1_t85g_sitting.py correctly NOT run.

PRIOR FACTS (cited, carried in):
- t9G F50: rec33 member 0x27eebf = ship base 0x27c11d + 33*0x162;
  [+0x54]>>16=0 owner race0; [+0x58]=4 kind; [+0x59]=0x256945 Crell;
  [+0x10]=12 ("design"); [+0xa7] byte3 = 3 = SHIP-ART RECIDX (F25);
  T17[race]=19 -> smship19 lib.
- ships.md S18 (t184, MEASURED 1234/1234 rows 20/20 saves):
  CAP dword[rec+0x15a] == u16_live(0x6842 + 2*hull) where
  HULL = dword[rec+0xa7]>>24. So THE BYTE IS ALREADY NAMED IN THE LEDGER:
  hull index. cap table {10:956, 15:20, 25:258} over the playcap corpus.
- NAME law (ships.md S18): hull-name string DAT_00078484 + hull*0x14,
  stride-2 copy into rec+0x34, SKIPPED for player-designed ships
  (byte3[rec+0x31]!=0 && owner hi16 == player race).
- t17 (ships.md S10): starting-ship design table stride 0x1ee, count
  [table+0xd86]>>16 (scenario chain param+0x18247 stride 0x7b).
- 4 phantom designs {0x143b000,0x1440000,0x1448c00,0x144ac00} (t184) =
  design-pointer VALUE space observed in ships.

HYPOTHESIS H1 (the cheap one, falsifiable in one probe): [rec+0xa7]>>24 IS
THE HULL INDEX, and the hull index IS THE ART RECIDX directly (hull k ->
smship{race}.shp rec k). The t9G "design [+0x10]=12" note may be the design-
record pointer's low bits or a different field; the 4 phantom design values
0x143b000.. end in 0x000 = pointer-ish, so [+0x10] may be a POINTER to the
design record (design table stride 0x1ee) while [+0xa7]>>24 is the hull
SMALL-INT. If hull values across the corpus span 0..N and match smship*.shp
record counts, H1 closes R2 as a READ (art recidx = hull byte, already in
save bytes).

H2 (if H1 fails): design->hull mapping via the design record: [+0x10] as a
pointer -> design record field = hull idx (design table stride 0x1ee;
t17 says designRec+0xd = name ptr).

PROBE PLAN (offline, banked saves only):
P1 census: every valid ship record (kind==4, owner<20) in bank-t1086-preplay
    + bank-play-20261111-t377: [+0x10], [+0xa7]>>24, [+0x31] byte3, name@+0x34,
    cap@+0x15a, filled@+0x15e, [+0x52] birth, [+0x54] owner, [+0x59] star.
    Cross-tab hull x design x cap x name.
P2 cap-table cross-check: read live 0x6842 word table from saves; verify
    cap == table[hull] re-derives (t184 law) -> confirms hull reading.
P3 design-record read: deref [+0x10] via pointer law (member = value+0x88),
    dump stride-0x1ee table, find hull field.
P4 vendor table hunt (only if needed): smship*.shp record counts per race;
    hull-name string table DAT_00078484+hull*0x14 in saves.

FINDINGS:
F0 (setup): restored image VA==file offset (r1_0x54_writer_sweep.py law);
    capstone via ~/tools/revenv (from capstone import Cs).

F1 (P1 census, 60.sav full 107-slot scan; NOTE t184's n=hi16([0x43489])=30
RANGE CLAMPS SHORT — valid records exist at indices 31..33, scan ALL 107):
  ship-table valid records 30 (kinds 4x3, 5x23, 3x4 — matches t9F F49).
  [rec+0x10] = SMALL INT design index: {2,4,6,12} only (rec33 f10=0xc=12 =
  t9G's "design 12" CONFIRMED; rec1/rec13 race-1 ships f10=2/4).
  [rec+0xa7] = PACKED: byte3 = hull small-int 0..3, LOW 24 BITS = pointer-ish
  (0x436000..0x44ec00 and 0xc20000..0xc4ec00 clusters, all 0x800-aligned).
  DECISIVE: rec7 a7=0x1448c00 (hull 0) vs rec8 a7=0x3448c00 (hull 3) — SAME
  low-24 design pointer 0x448c00, DIFFERENT hull byte => byte3 is NOT part of
  the pointer; it is per-ship state. hull->cap pairs across corpus: (1,10)
  consistent w/ t184 cap table.
  rec33: f10=12, a7=0x3c47000 hull=3, cap=25, name@+0x34 (witness 'Escutcheon
  B'); rec1/rec13 hull=1 name@+0x34='Medium' = HULL NAME (ships.md S18
  DAT_00078484+hull*0x14 copy law) => hull 1 IS named 'Medium' from the hull
  table = hull idx == size class CONFIRMED independent of art.
  => THE ART RECIDX [rec+0xa7]>>24 IS THE HULL INDEX (t184 already named it;
  cap law (hull=3,cap=25) x witness art rec 3 agree). R2's real residue =
  DESIGN->HULL: how hull byte3 is set when a design builds a ship.

F2 (static writer census, capstone full code segment [0x14bb0,0x82bb0) of
work/ascend_restored.bin): mem-DEST writes with displacement +0xa7 = ONLY
0x1561c/0x15654 (imm 0x5850), 0x1abe6/0x1ac21 (imm 0x88498/0x58e8) = WINDOW
CLASS vtable stores, NOT ship records. The t184 note "ship-side writer
0x49359" is the SLOT-RING INIT CLEAR loop (lea edx,[eax+0xaf]; ebx+=7;
[ebx+0xa4]=ff,[ebx+0xa5]=cx,[ebx+0xa7]=ecx(0) = slot +3 dword zero —
FUN_0004929c init-clear, 24 slots) — writes ZERO, not a hull value. => the
ship [rec+0xa7] dword is written via COMPUTED address (build path copy) —
the field enters the ship record wholesale, per t184's build/init law.

F2b CENSUS CORRECTION (60.sav): hull byte3 values are 1,2,3 (0x1c49c00>>24=1
— rec1 'Medium' hull=1 NAME MATCH ships.md S18 hull-name law; rec33 0x3c47000
-> hull 3 cap 25; kind4 rows 40/40 hull=1). Low-24 of [rec+0xa7] is a 0x800-
aligned POINTER-ish value; rec7 0x1448c00 hull1 vs rec8 0x3448c00 hull3 share
low-24 0x448c00 with DIFFERENT hull bytes -> byte3 is NOT part of a linear
pointer value; it is packed state. [rec+0x10] is NOT a design index: ships.md
S18 recalc law says [ship+0x10] := hull base [+0x14] = HULL POINTS (t9G's
'design 12' label was a misread; rec33 hull-points 12, rec1 2).

F3 (HULL-CLASS CROSS-VALIDATION, 60.sav, two INDEPENDENT save-byte laws):
  (a) CAP TABLE live 0x6842 u16s = [5,10,15,25,0,...] (raw 000005000a000f00
  190000000...): cap == u16(0x6842+2*hull) holds 32/32 valid records THIS save
  (hull1->10 x27, hull2->15 x1, hull3->25 x4) and t184 measured 1234/1234
  corpus-wide. rec33 hull=3 -> cap 25 EXACT (record cap 25).
  (b) HULL-NAME TABLE DAT_00078484+hull*0x14 raw contiguous strings:
  hull0='Small' hull1='Medium' hull2='Large' hull3='Enormous' (4 entries,
  hull4+ zero). AI-owned ships (own 1/2, name-copy NOT skipped) carry
  name@+0x34 == 'Medium' == table[hull] for their hull byte 1 — 12/12 AI
  records in 60.sav MATCH. Player ships carry custom names ('Escutcheon B',
  'Excelsior B', 'Eregion B'...) per the skip law.
  => [rec+0xa7]>>24 IS THE HULL SIZE CLASS 0..3 (Small/Medium/Large/Enormous),
  independently confirmed by cap law + name law. THE ART RECIDX = HULL CLASS.
  (c) [rec+0xa7] low-24 = design pointer (0x800-aligned heap); rec7
  0x1448c00 vs rec8 0x3448c00 share low-24 with DIFFERENT byte3 -> byte3 is
  packed state (hull), not pointer bits. t9G's 'design [+0x10]=12' is
  HULL POINTS (recalc law [ship+0x10]:=[hull base +0x14]): rec33 hp=12,
  rec1 hp=2. hp does NOT determine hull (hp6 -> hull1 rec7 AND hull2 rec31):
  hull is a design-RECORD attribute, copied into the ship at build.
  (d) STATIC WRITER CENSUS (F2): no direct code write of [reg+0xa7] with a
  hull value (only 4 window-class vtable imms + the 0x49359 slot-init ZERO
  loop) -> the dword enters via the build-path struct copy; t184's cited
  init law READS byte3 at 0x49556 to set cap, so byte3 is set BEFORE init —
  by the build/design-apply copy (design-record attribute at ship creation).

F4 (CODE LAW, capstone work/ascend_restored.bin 0x14d7a..0x14d87, INSIDE the
witnessed ship-row arm 0x14d07 (t9G live esi=rec33)):
  0x14d7a mov ebx,[ebx+0xa7] ; 0x14d84 sar ebx,0x18 ; 0x14d87 call 0x2fed0
  = THE ART RECIDX ARGUMENT IS byte3 OF THE SHIP RECORD, passed straight to
  the 0x2fed0 centering call. The t9H witness constant 3 WAS rec33's byte3.
  (0x14d90..0x14da2 = the T17[race] team-block selector, t9I law, same block.)
  => R2 IS A READ, NOT A DECODE: the save carries the art recidx per ship at
  [rec+0xa7]>>24 (byte 3 of the dword at record offset 0xa7, stride 0x162,
  table ds:0x3a095). THE 'design 12 -> art 3' PREMISE WAS A FIELD MISREAD:
  [+0x10] = HULL POINTS (t184 recalc law [ship+0x10] := hull base [+0x14];
  rec33 hp=12, rec1 hp=2, rec31 hp=6), NOT a design index.

F5 (CORPUS CROSS-VALIDATION, scripts/tSYSSCR9k_crossval.py, 5 banks
(bank-t1086-preplay, bank-play-20261111-t377, bank-t1096,
dbg-tSYSSCR9gA-a1-20261203-021902/save, bank-t1254), 780 kind-4 rows):
  CAP LAW cap[rec+0x15a] == u16_live(0x6842+2*hull) HOLDS 780/780 with
  hull = [rec+0xa7]>>24 (hull histogram {1:580, 2:20, 3:180}; cap table
  measured live [5,10,15,25,0...] raw 000005000a000f0019000000).
  AI NAME LAW name@rec+0x34 == DAT_00078484+hull*0x14 HOLDS 360/360 non-
  player rows (hull names 'Small','Medium','Large','Enormous' at hull 0..3,
  table zeros at hull 4+ = exactly 4 classes).
  DISTINCT SHIPS (rec,a7,name) across banks include hull-3 'Stradivarian'
  rec0, 'Excelsior B' rec5, 'Enterprise B' rec8, 'Guarnarian' rec10,
  'Stainer' rec14, 'Guandagnini' rec28, 'Gofriller' rec34; hull-2 'Ignatz B'
  rec31; hull-1 'Medium' AI rows + player-named hull-1 'Adirondack',
  'Erebor', 'Escutcheon', 'Sparrowhawk', 'Ipshitz', 'Ichor', 'Aztec',
  'Erchamion', 'Ignatz'. THE FIT BAR IS MET WITHOUT A 2ND WITNESS: art
  recidx = save byte3 reproducible for EVERY ship in every bank (rec33=3 +
  >=1 further ships at hulls 1/2/3), and byte3's MEANING (hull class) is
  independently validated by two orthogonal save laws 780/780 + 360/360.
  The low-24 of [rec+0xa7] is the design pointer (t184 'UI dialogs store
  design-image pointers there'); byte3 OVERWRITES pointer byte 3 = packed
  hull class (rec7 0x1c48400 hull1 vs rec8 0x3c48000 hull3-style packing
  persists across saves = saved state, not runtime garbage).

F6 (ART-LIB DOMAIN, extracted/ascend01/data/smship*.shp all 21 libs): EVERY
smship lib has EXACTLY FOUR records; rec0 dims garbage (first-offset quirk of
the header walk), recs 1/2/3 dims MONOTONIC GROWING (smship19: rec1 96x42,
rec2 116x59, rec3 145x65 = the t9H witness blob dims EXACT). FOUR records ==
FOUR hull classes (Small/Medium/Large/Enormous, cap table [5,10,15,25]) —
THE ART RECORD INDEX IS THE HULL CLASS, lib domain 0..3 agrees with the hull
domain exactly. hull=3 -> rec3 = witness rec3 (145x65 at dest 471,320).

F7 (BUILD-PATH CODE LAW, capstone 0x40358 FUN_00040358 -> 0x49534):
FUN_00049534(eax=rec, edx=kind) head: [rec+0xaa]=dl kind; kind<4 ->
0x49556: cap[rec+0x15a] := (dword[0x6842 + 2*(sar([rec+0xa7],0x18))]) >> 16 —
hull byte3 READ AT INIT (t184 law re-verified verbatim THIS session). The
build caller 0x40358 class gate: race-class datums 0x747d6/0x74d1c/0x750a0
byte3 bit per race -> class word 0..3 (error msgs 0x2a428 '5ad'/'5c3'/'5ca'
= "no ship classes" bounds) -> call 0x49534(esi=rec, ecx=class).
CONCLUSION (R2 CLOSED AS A READ + DERIVED LAW):
  art recidx == hull class == byte3 of [rec+0xa7] (per-ship SAVE state,
  stride 0x162 table ds:0x3a095); domain 0..3 == the 4-record smship lib;
  hull class independently validated by cap law 780/780 + AI-name law
  360/360 across 5 banks; the port must read the byte, not carry the
  constant 3. The t9G 'design [+0x10]=12' label was a FIELD MISREAD: +0x10 =
  HULL POINTS (t184 recalc [ship+0x10]:=[hull base +0x14]). DESIGN->HULL
  CHOICE (which class a design gets) = the build class word from the
  race-class datums + the design dialog (0x4eabd reader region); NOT needed
  for the row paint (the byte is IN the save) — named as residual for OQ-019.
