# tSYSSCR-23 — race-row +0x1aa/+0x1ac/+0x1ae field triple (WIP)

Assignment (spawned by tSYSSCR-22 W3): the row reset helper 0x3e648 initialises
row+0x1aa=18, row+0x1ac=22, row+0x1ae=0 and no doc names them. Readers claimed:
0x3fb60 (+0x1aa), 0x2d042-cluster (+0x1ac), 0x4047d (+0x1ae).

## W1 — THE TRIPLE IS AN UNALIGNED-DWORD MISREAD (static, cited)
The reset helper writes WORDs (work/r331_disasm.txt 50260..50264):
  0x3e64d mov WORD[row+0x1aa],0x12 ; 0x3e656 mov WORD[row+0x1ac],0x16 ;
  0x3e65f mov WORD[row+0x1ae],0x0  (+ 0x3e668 +0x19b=0, 0x3e6a4 +0x1b0=0)
Every "dword reader" of +0x1aa/+0x1ac/+0x1ae shifts the dword right 16 = reads
the HIGH half only, i.e. the REAL fields are the WORDs at +0x1aa, +0x1ac and
+0x1b0; +0x1ae is the LOW half of the dword reads at 0x3fb60/0x4047d and has
ZERO readers of its own (grep "0x1ae]" over the whole 140902-line image =
exactly 2 hits: the reset writer 0x3e65f and the unaligned read 0x4047d).
  0x3fa58 mov edx,[edx+0x1a8]; sar edx,0x10  -> WORD[row+0x1aa]
  0x3fb60 mov edx,[edx+0x1aa]; sar edx,0x10  -> WORD[row+0x1ac]
  0x4047d mov eax,[ebp+0x1ae]; sar eax,0x10  -> WORD[row+0x1b0]
WORD[row+0x1b0] is the DIPVALUES slot the tSYSSCR-22 hook writes at 0x444e9
(8th positional parse = SHIP_PATIENCE, race01.dip value 35), so the reset
helper's 0 there is a default the dip load overwrites; +0x1aa/+0x1ac have NO
writer anywhere in the image except the reset helper (grep "0x1aa]" = 3 hits:
0x220c3 esp-relative, 0x3e64d writer, 0x3fb60 reader) => CONSTANTS 18/22 set at
row reset (plus the wholesale scenario row save/load 0x441e8 rep-movs of 0x1ee).

## W1b — W3 READER ROLE RESOLVED: fn 0x3f758 = AI PER-PLANET BUILD CHOOSER
Chain (cited): aicode.md §2a per-turn decision block 0x3ea54 -> planet-pool loop
0x3ea9f..0x3eade (pool 0x2b057 stride 0x7b count ds:0x3a093, keeps owner==row
&& byte[planet+0x54]==0xff i.e. NO build queue) -> 0x3f130(row->esp+4,
planet->ebp) -> 0x3f758. Gates inside 0x3f758:
 - 0x3f766 item 22 (SHIPYARD, planitem.txt order) availability via 0x3958c
   (return 0xffff = NOT available): if shipyard IS available -> jump 0x3f80b
   (SKIP the orbital arms, go to the SHIP branch); if not -> orbital arms run.
 - ITEM LISTS loaded once per call (0x3f9bd..0x3f9ce): ds:0x67b4 (payload
   0x89364) movs WORD+BYTE -> [esp+0xc..e] = {0x1a,0x1b,0x00} = items
   {26,27,0} = Orbital Shields / Orbital Mega Shields / Factory; and payload
   0x89360 {0x1c,0x1d,0x1e} -> [esp+0x10..12] = items {28,29,30} = Orbital
   Missile Base / Short Range Orbital Whopper / Long Range Orbital Whopper
   (planhelp.txt plitem28/29/30).
 - ARM A (0x3fa2b..0x3fb32): threshold WORD[row+0x1aa] (=18 const, read at
   0x3fa58 as dword[+0x1a8] sar 16) MINUS lane-distance adj (0x3fa0d..0x3fa28:
   v = BYTE[0x45beb + 100*WORD[star+4] + WORD[row+4]] — the aicode.md lane-
   distance table base; adj = 2*(3-v) if v<3 else 0, both arms subtract it),
   compared against (IND+RES)/BYTE[planet+0x59] (divisor clamped >=1 by the
   store-if-zero idiom 0x3fa36); ABOVE threshold -> scan the 3 items
   BYTE[esp+0x10..12] = ds:0x67b4 static = {0x1a,0x1b,0x00} = {26,27,0} =
   Orbital Shields / Orbital Mega Shields / Factory (REQUIRES-255, never
   researchable, inert 3rd slot), keep RESEARCHED ones (planitem REQUIRES
   byte +5 -> research row *0x4b -> 0x7478b row byte+3 bit BYTE[row]), first
   un-queued (0x3958c != 0xffff) -> QUEUE 0x38818.
 - ARM B (0x3fb33..0x3fc40): SAME shape, divisor BYTE[planet+0x58], threshold
   WORD[row+0x1ac] (=22 const, read 0x3fb60 as dword[+0x1aa] sar 16), items
   BYTE[esp+0xc..0xe] = payload 0x89360 movsw/movsb = {0x1c,0x1d,0x1e} =
   {28,29,30} = Orbital Missile Base / Short Range Orbital Whopper / Long
   Range Orbital Whopper (planhelp plitem28/29/30, REQUIRES 9/37/61).
 - SHIP BRANCH 0x3f80b..: planet-special gate 0x39a9c, then item-25 branch
   (pop>2, owner%2==0, IND>20, rng%100<3) and item-24 branch (pop>2,
   owner%2!=0, IND>25, rng%100<2), each gated on not-already-queued -> fn
   0x40358 hull-class chooser: class from research rows 1/19/31 ownership
   (0x40388/0x40397/0x403ad = 0x7478b+0x4b*{1,19,31} byte+3 — the tSYSSCR-9k
   hull-tech datums), clamp turn/100 to [1,8], loop 0x40435: estimate =
   (0x4a41c(planet,turn100)>>16 * [planet+0x15a] + 0x49534(planet,class)) /
   WORD[planet+0x44]; ACCEPT class iff estimate >= WORD[row+0x1b0] (read as
   dword [ebp+0x1ae] sar 16 — THE +0x1ae READER), else dec class and retry
   => SHIP_PATIENCE gates the hull class the AI builds.
 - Bonus same-cluster reader 0x3ee98 (SA_ForcePeace neighbourhood, aicode.md
   6.3 cites the +0x1b2 sibling): WORD[row+0x1b0] >= 50 gates an attitude-floor
   write — SHIP_PATIENCE does double duty as a peace-tendency floor, name
   consistent.
PLANET +0x58/+0x59 = per-planet divisor counters (bytes): writers 0x38ef7/0x38efe
(planet ctor args), 0x3a673/0x3a67a (field-copy ctor), 0x2202f =4, 0x22243/0x2228f
=5 (setup 0x22xxx chain); corpus census (20 banks mid-save, 2294 owned planets):
+0x58 {0:1559,1:381,2:331,3:23}, +0x59 {0:1309,1:454,2:346,3:133,4:32,5:19,6:1}
— small counters, named for completeness (their grow-writers are the 0x38ef7
ctor args; no mid-game incrementer found in the grep of add/inc BYTE +0x58/59
— only the code-segment false positive 0x600de).

## W2 — THE 0x2c/0x2d-CLUSTER "+0x1ac" READERS ARE A DIFFERENT OBJECT (refutation)
0x2cf04 (alloc/init) and 0x2d034 (free) operate on an object whose fields run to
+0x946 (0x2cf0e `add eax,0x90a` / 0x2cf28..0x2cfe4 writes +0x198..+0x946; 0x2d034
frees [ecx+0x1ac] through the 0x2a50c/0x76cd4 free pair). The race row is 0x1ee
bytes, so +0x1ac there is a HEAP POINTER, not the row word. Same for the
0x2dff2/0x2e1f0/0x2e292/0x2e309/0x2e45f and the 0x6e6xx/0x6f2xx/0x702xx/0x70fxx/
0x716xx sites (all in the >=0x94e-object family). The selfplay.md:209 aside
("u16@0x131b4 = race-block intra 0x1ac") is likewise NOT this field:
0x131b4-0x12e16 = 0x39e, not 0x1ac (arith refutation, no re-measure needed).

## W3 — READER CONTEXT: fn 0x3f758 = AI per-planet build decision (row, planet)
Caller chain (cited): 0x3e6e0 (row fn, callers 0x25083/0x250a5) -> 0x3e7bb ->
fn 0x3ea54 (loops the planet pool 0x2b057 stride 0x7b count ds:0x3a093, keeps
[planet+0x57]==BYTE[row] and [planet+0x54]==0xff, 0x3ea9f..0x3eade) -> 0x3f130
(eax=row, edx=planet) -> 0x3f758 (eax=row -> [esp+4], edx=planet -> ebp).
Planet fields read there: WORD+0x44 IND, WORD+0x46 RES (planets-ui.md 54/71),
WORD+0x1e, BYTE+0x57 owner, BYTE+0x58/+0x59 divisor-with-default-1
(0x3fb35..0x3fb3e / 0x3fa2d..0x3fa36: if zero the code STORES 1 back).
THE TWO THRESHOLD TESTS (identical shape):
  A) 0x3fa3a..0x3fb70: eax = (IND+RES)/BYTE[planet+0x58];
     edx = WORD[row+0x1aa] - [esp+0] ; `cmp eax,edx / jle` -> below-threshold
     branch. Above threshold: scan the 3-item candidate list, keep items whose
     research row (0x73e45+id*0x28 -> *0x4b -> 0x7478b byte+3 ownership bit for
     BYTE[row]) is owned, then 0x3830c/0x3958c/0x38818 = availability /
     not-already-queued / QUEUE-ITEM (OQ-014 checker trio).
  B) 0x3fb33..0x3fc40: same with BYTE[planet+0x59] and WORD[row+0x1ac], item
     list = the 3 bytes copied from payload 0x89360 at 0x3f9c3..0x3f9ce
     (bytes 0x1c 0x1d 0x1e = item ids 28,29,30), plus the ds:0x67b4 u16 into
     [esp+0x10] for arm A.
  The threshold adjustment [esp+0] = 2*(3-v) where v = byte
  [0x45beb + WORD[[row+2]+2] + 96*WORD[star+4]] (0x3f9cf..0x3fa1c, v>=3 -> 0):
  a static per-(home,star-distance) table at DATA 0x45beb (payload 0x82bb0+
  0x45beb) — NOT YET DUMPED (this iteration's remaining probe).
  0x4047d (inside fn 0x40358, called from 0x3f86d in the same fn 0x3f758 after
  the item-0x17/0x19 gates): loops a class count ecx down while
  ((0x4a41c(planet,clamp(turn/100,1,8)) >>16) * [planet+0x15a] + 0x49534(planet,
  class)) / WORD[planet+0x44]  <  WORD[row+0x1b0]  — i.e. SHIP_PATIENCE gates
  the AI's ship-class/build choice. (0x40358 also maps research rows 1/19/31
  (ds 0x747d6/0x74d1c/0x750a0 = 0x7478b+0x4b*k byte+3) to class 0..3 — the same
  race-class datums tSYSSCR-9k cited for hull class.)

## W4 — CORPUS MEASUREMENT OF THE TRIPLE (scripts/tSYSSCR23_rowtriple.py, 62 lineages / 1200 saves / 5444 rows)
W1 WORD[row+0x1aa] = 18 in 5444/5444 rows. W2 WORD[row+0x1ac] = 22 in 5444/5444.
W3 WORD[row+0x1ae] = 0 in 5444/5444. => the two AI build thresholds are
corpus-CONSTANTS (never written outside 0x3e648 + the 0x441e8 scenario
rep-movs); naming them "orbital-defence build thresholds (shield arm 18,
weapon arm 22, divisor-normalised (IND+RES)/counter)" is now measured, not
inferred. Port surface already exists: campaign.h:763-764 shieldThreatFor
"+0x59 analog" / orbitalThreatFor "+0x58 analog" (t28 FUN_00038ba4 law); the
thresholds themselves are NOT ported (rewrite has no per-race build chooser —
PLAN A7 engine-side).

## W5 — THE 20/5444 +0x1b0 EXCEPTION IS THE tSYSSCR-19 STABLE EXCEPTION, AND IT EXPLAINS IT
W4 eq=5424 ne=20 (row+1-keyed raceNN.dip DIPVALUES[7]=SHIP_PATIENCE vs
WORD[row+0x1b0]). ALL 20 mismatches = ONE lineage (r1ad-20261011-102543 = the
tSYSSCR-19 exception lineage, saves 41..60, row index 2 only, constant across
all 20 saves). Row 2: row+1=5, +0x19d=16. Decisive probe (this iteration):
the row's FULL DIP ladder words +0x1c9..+0x1db (210,300,370,420,620,780,400,
95,180,...) match race16.dip 10/11 words (0/11 vs race05.dip; the 1 miss =
+0x1d9 BIO_MAXPOSITIVE 0-vs-file-2, byte-slot quirk); every other row in every
lineage matches its OWN row+1 file. => THE DIP LOADER KEYED race16.dip for this
row at setup: +0x19d (the hook's sole-writer byte) holds the FILE KEY actually
used; row+1 was later re-forced to 5 (0x52ccc direct force, dl=0 path re-run)
WITHOUT re-running the param hook. tSYSSCR-19's "stable exception" (row+1 !=
+0x19d, 1/150) is therefore NOT a mystery writer of +0x19d — it is a SECOND
roster pass (0x226e4 re-called from 0x52cb6, then 0x52ccc forces ds:0x12e17=dl)
where the hook fired on the FIRST pass (loading race16 params via row+1=16)
and the row+1 re-force on the second pass did not re-trigger it (hook fires
iff row+1 CHANGES at 0x3e6d0). tSYSSCR-22's "no bypass exists / hook predicts
150/150" stands: the exception is a sequence effect (load-then-reassign), not
a bypass. Port note: port loads dips in roster order (tSYSSCR-21), so it
reproduces the FIRST-pass load; the re-force-without-reload quirk is NOT
ported (vendor-only artefact; named residue, no divergence expected in
normal new-game flows since 0x52ccc re-forces dl=0 only for row 0 in the
setup chain — this lineage shows a mid-sequence re-key).

## W6 — STATIC TABLE/CONST CONFIRMATIONS
- payload 0x89360 = 1c 1d 1e 00 | 1a 1b 00 00 (arm-B items {28,29,30}, arm-A
  {26,27,0}) then 0c 0d 0e 0f 25 00 02 00 — W1b item lists confirmed from the
  payload bytes themselves.
- ds:0x45beb distance table: payload file offset is 0xc879b (0x82bb0+0x45beb
  over the DATA image, NOT raw file 0x45beb — the rowtriple script's raw-file
  slice printed garbage; the in-RAM grid read via base+0x82bb0+0x45beb works,
  W1b lane-distance law unaffected). Script W5 print is cosmetic-only.
- 0x226e4 (setup roster fn) = calls 0x22878, 0x22728, 0x234a4, 0x22ce4 (roster
  draw) then ret; callers 0x2142e/0x214b0/0x24f8f/0x52cb6/0x52dfe — the two
  0x52c/0x52d callers bracket the direct ds:0x12e17 force (0x52ccc) cited
  above; this is the re-key path.
