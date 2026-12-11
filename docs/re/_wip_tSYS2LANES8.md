# tSYS2LANES-8 WIP — the vendor per-star LANE-CAP table (0x88f76 image == 0x63c6 DS)

Assignment: docs/STATE.md NEXT ACTION tSYS2LANES-8 (residue named by
tSYS2LANES-7 F3). Static disasm work/r331_disasm.txt + exe-image/save-RAM
measurement + port to rewrite mapgen.

## F1 STATIC — the "two tables" are ONE table; [star+0] is the index; cap semantics
MEASURED (scripts/tSYS2LANES8_table1.py, work/ascend_restored.bin):
  0x88f76 - 0x82bb0 == 0x63c6 EXACTLY. The obj0 code site 0x21b2c uses the
  PAYLOAD-FILE/image displacement 0x88f76, the obj1 sites 0x21b45/0x23e96/
  0x23f1b/0x24590 use the DATA-SEGMENT displacement 0x63c6 — same WORD table
  (pointer-law offset relation, OQ-011). There is no second table.

TABLE VALUES (image 0x88f76, WORDs, scripts/tSYS2LANES8_table1.py):
  idx  0  1  2  3  4  5  6  7  8  9 10 11 12 13   then 0,4,0,3,0,4,0,3,...
  val  6  6  6  6  4  4  4  4  4  4  3  3  3  4   (alternating zeros = the
  NEXT table begins; the 14-entry reading is the working hypothesis, to be
  confirmed against the star-type count.)

SITE SEMANTICS (all four re-read verbatim this session):
- FIND-OR-CREATE 0x21ad8 (shared by generator AND group pass):
    0x21ae6  eax = [starA+0x42]>>16 == WORD [starA+0x44] = lane COUNT;
             assert 0x2a428(0x7f,0xa64) if count<0 || count>=6  (so the count
             fits the table's max 6 — the assert bound 6 == table max, law).
    0x21b06  same assert on starB's count.
    0x21b26  edx = [starA+0x0]  (star record dword 0 = TYPE INDEX — the field
             r1_star_table.py banked as name-0x1c "small per-system value
             (5 Aglarond, 11 Pindentry, 7 Syzygifer, 4 Drollwell)", semantics
             unverified until this task);
             di = WORD [type*2 + 0x88f76]; 0x21b36 cmp ax(count),di ->
             EQUAL => return 0 (REFUSE, no lane).
    0x21b41  same for starB via the DS form [type*2+0x63c6]; equal => return 0.
    0x21b5c  only THEN calls allocator 0x24834 (adjacency guard inside);
    0x21b77/0x21b85  inc WORD [starA+0x44] and [starB+0x44] on success.
  => CAP LAW: a lane is refused iff EITHER endpoint star's lane count already
     EQUALS cap[type]. Count is the TOTAL degree (every lane, generator or
     connector, increments +0x44).
- GENERATOR 0x23e00: 0x23e92/0x23e96 skip candidate star B when
  count==cap[type]; 0x23f15/0x23f1b skip star A likewise. Respects the cap.
- GROUP/CONNECTOR PASS 0x2446c candidate loop 0x24544..0x245a2:
    per group member: ebx = [member+0] (type);
    0x24558  ebp = DWORD [ebx*2+0x63c4] >> 16 == WORD [ebx*2+0x63c6] = cap
             (same table again — 0x63c4 is the dword whose HIGH half is the
             cap WORD, NOT a third table);
    0x24573  remaining = cap - count;
    0x2458a  if remaining <= [esp+0x66]>>16 (threshold carried in) skip member;
    0x24590  candidate accepted: bx = cap[type] - [member+0x44], kept as the
             best-remaining candidate.
    0x245a4  if NO candidate (edi==0) -> assert 0x2a428(0x614,0xc4a).
  => THE GROUP PASS DOES NOT BYPASS THE CAP. It selects bridge members BY
     remaining slack (cap - degree) and the actual lane creation goes through
     the SAME find-or-create 0x21ad8, which refuses at cap. The tSYS2LANES-7
     port premise "connectors bypass the per-type degree cap" is REFUTED:
     the vendor respects the cap for connectors too (and asserts if a group
     has no member with slack).

## F2 MEASURED (scripts/tSYS2LANES8_table1.py) — THE TABLE VALUES
work/ascend_restored.bin WORDs at 0x88f76 (== DS 0x63c6), 20 words:
    6 6 6 6 4 4 4 4 4 4 3 3 3 4 | 0 4 0 3 0 4 0 3 ...
The trailing alternating zeros are the NEXT table (image 0x88f92 onward). The
MEANINGFUL RUN is 13 entries, and the index domain MEASURED from live saves is
exactly 0..12 (F3) — so the table is 13 words:
    type  0  1  2  3 | 4  5  6  7  8  9 | 10 11 12
    cap   6  6  6  6 | 4  4  4  4  4  4 |  3  3  3
Monotone non-increasing: the four "big" star classes get 6 lanes, the middle
six get 4, the three "small" get 3. RAM CROSS-CHECK: WORDs at DS+0x63c6 in
EVERY banked save == the image bytes (scripts/tSYS2LANES8_measure.py: 0 table
mismatches in 20 saves; tSYS2LANES8_measure3.py: 0 in 643 saves). The table is
STATIC vendor data, not scenario-randomised.

## F3 MEASURED (scripts/tSYS2LANES8_measure3.py over EVERY bank dir: 643 saves,
## 32150 star samples) — THE INDEX AND THE BINDING
- INDEX SEMANTICS: the cap index is the star record's DWORD at record+0x00,
  record base = star NAME - 0x1c (tSYS2LANES6 key law). That field is what
  r1_star_table.py banked as "name-0x1c small per-system value (5 Aglarond,
  11 Pindentry, 7 Syzygifer, 4 Drollwell) [semantics unverified]" — it is the
  STAR CLASS INDEX, domain 0..12 measured (13 distinct values, matching the
  13-entry table). Vega = 11, Pindentry = 11, Smorgasbord = 0, Corpuscle = 4.
- THE CAP BINDS: max observed lane degree per class NEVER exceeds the table
  value (tSYS2LANES8_measure3 T4/T3 table printed per class: class 4 maxdeg 4
  cap 4, class 11 maxdeg 3 cap 3, class 0 maxdeg 4 cap 6, ...). Class 4 is
  SATURATED at its cap in 623 star-samples (Corpuscle 4/4 in every bank) —
  the cap is not slack, it actually bites.
- [star+0x44] IS NOT THE DEGREE (honest negative). The word at record+0x44 is
  the length of the per-star lane-pointer slot array at record+0x2c (the
  structure r1_star_table.py banked as "name+0x10 u32[3] sub-struct pointers
  into a pool of stride-0x27" — that pool IS the lane pool: DS+0x16147 =
  game base 0x12e10 + 0x3337, and the slot values are POINTER-VALUE-LAW
  (t298): lane record mem addr = slot value + 0x88 (Vega slots 0x258147 /
  0x258516 / 0x258786 -> +0x88 -> pool lane 0 / 25 / 41, all stride-39
  aligned). It diverges from the endpoint degree in BOTH directions (Vega
  count 3 vs degree 2; Barataria count 2 vs degree 4) so it is a CREATION
  counter, not a live-degree: 0x21b77/0x21b85 inc it on every lane the
  find-or-create CREATES, and the save-restore loop 0x26176..0x26222 rebuilds
  it from the lane array (lane+0/+4 hold star INDICES in the save file and are
  converted IN PLACE to record pointers starbase+idx*0x60, starbase =
  game base+0xdb5 = DS+0x13bc5 == name0-0x1c EXACTLY — an independent
  confirmation of the record-base law), so a mid-session lane change moves the
  degree without moving the count. THE CAP GATES THE CREATION COUNTER, which
  is what 0x21b28/0x21b41 read.

## F4 MEASURED (scripts/tSYS2LANES8_measure4.py — 643 saves / 32150 star
## samples, EVERY bank dir) — CAP LAW CONFIRMED + KEY-LAW CORRECTION
With the endpoint key corrected to RECORD = endpoint + H (pointer-value law
t298; the tSYS2LANES6 key `name = endpoint - 0x1c` was off by 0xC0 = TWO star
strides — it mapped each endpoint to the record two slots earlier), the full
census is CLEAN on all four tests:
    T1 count [rec+0x44] == endpoint degree            0 violations / 32150
    T2 slot array [rec+0x2c+4k]+H -> incident lane     0 bad      / 32150
    T3 degree <= cap[class] AND table RAM == image     0          / 32150
    T4 unresolved lane endpoints ("phantoms")          0
CORRECTION TO tSYS2LANES6 G3c: the "5 phantom endpoints at empty star-array
slots -1/-2" were an artifact of the off-by-0xC0 key — they are the lanes of
the FIRST stars of the array (indices 0/1), which the old key pushed below the
array start. The component/redundancy conclusions of tSYS2LANES6 F4 SURVIVE
(uniform relabelling is a graph isomorphism: components, degrees, and the
0/8-redundancy law are preserved); only the phantom-slot story was the key bug.
CAP TABLE MEASURED (class -> max lanes), 13 entries, class = [star_rec+0x00]:
    class 0-3: 6   |   class 4-9: 4   |   class 10-12: 3
Observed maxima per class never exceed it, and it BITES: class 9 saturates at
4 in 623 star-samples, class 11 at 3 in 2532, class 12 at 3 in 1266, class 5
at 4 in 20, class 8 at 4 in 40, class 10 at 3 in 20. (tSYS2LANES8_measure3's
wrong-key run showed class 4 sat=623 / class 9 sat=0 — the same 623 stars,
mislabelled: the corrected run is the authority.)

## F5 STATIC (work/r331_disasm.txt, read this session) — WHERE THE CAP BINDS
- GENERATOR 0x23e00 (per-cluster pass): 0x23e92/0x23e96 skip candidate star B
  when count(B) == cap[class(B)]; 0x23f15/0x23f1b skip star A likewise. The
  generator's ONLY per-star gate is the TABLE cap (integer) — there is no
  per-star mean gate in the vendor code.
- FIND-OR-CREATE 0x21ad8 (the SOLE lane allocator, single caller chain from
  both passes): refuses (returns 0 at 0x21b39/0x21b4d/0x21b67) when EITHER
  endpoint's count == cap[class]. Both passes therefore respect the cap; the
  group pass 0x2446c does NOT bypass it — its candidate loop 0x24544..0x245a2
  SELECTS by remaining slack (bx = cap[class] - count, 0x24590, skipping
  members whose remaining <= the carried threshold) and then walks other
  groups for the nearest member (0x245b9..0x24697), and every creation still
  goes through 0x21ad8. THE tSYS2LANES-7 PORT PREMISE "connectors bypass the
  per-type degree cap" IS REFUTED. If no group member has slack the pass hits
  assert 0x2a428(0x614,0xc4a) at 0x245a4 — the vendor treats an unslackable
  group as a bug, i.e. with its own generator it never happens.
- ASSERT BOUND: 0x21af0/0x21b10 assert count < 6 before the table read — the
  table max 6 is the asserted bound (count is also the slot-array length,
  array +0x2c..+0x43 = 6 slots = the table max, structure-consistent).
- CONSEQUENCE FOR THE PORT: the port's per-endpoint MEAN gate (tSYS2LANES-7
  "deg+1 <= mean(type)") is NOT the vendor gate and is measurably wrong:
  F4 measured vendor stars at degree 4 with cap 4 (class 9 saturated in 623
  star-samples, class 4 maxdeg 2/cap 4, class 0 maxdeg 4). A mean gate of
  floor(mean)<=2 can never produce a degree-4 star. The vendor gate is the
  TABLE cap; the total-degree target stays the port's (named) analogue of the
  generator's target accumulator.

## F6 PORT (this iteration)
mapgen.h: laneClassCap(type) = the measured table {6,6,6,6, 4,4,4,4,4,4,
3,3,3} (image 0x88f76 == DS 0x63c6, 13 entries, class domain 0..12 measured
0..12 in 32150 star-samples). CLASS IDENTITY [inferred, tier-consistent]: the
vendor class index (star record +0x00) and the port's starstat TYPE_ index
share the domain 0..12, and the cap TIERS align exactly with the starstat
mean-lanes tiers — types 0-3 (means 2.57-2.62) cap 6, types 4-9 (2.05-2.20)
cap 4, types 10-12 (1.62-2.04) cap 3; a per-class percentage match on the two
observed maps is too small an n to be more than suggestive.
mapgen.cpp: greedy pass gate = deg < laneClassCap(type) BOTH endpoints
(replacing the mean gate, F5); connector pass gets the SAME gate (F5: the
group pass does not bypass), with a named fallback that ignores the cap ONLY
if capping would leave the galaxy disconnected (the vendor's assert path —
0x245a4 — means this never fires on vendor maps; the test pins that it never
fires over 40 seeds).

## F6b MEASURED CORRECTION (scripts run this session, 2 unique vendor maps) —
## THE HEAD LAW: generator lane count == star count EXACTLY
The tSYS2LANES5/6 census law "flag == index >= n_stars" (34 banks + tutorial)
means the GENERATOR appended exactly n_stars lanes: campaign 50 stars / 50
head lanes + 8 connectors (58 total), tutorial 50/50 + 6 (56 total). Verified
this session on the two unique maps in the bank corpus
(bank-play-20261111/49.sav 50/8, bank-t273-tutorial645/48.sav 50/6): head ==
n_stars in 2/2. CONSEQUENCE: the vendor TOTAL mean degree is
2 + 2*connectors/n = 2.32 (campaign) / 2.24 (tutorial) — the §4.4b "2.225"
band was the starstat lanes-COLUMN mean, and the vendor total already sits
above it once connectors are counted. The port's old density target
(sum of per-type means, deg+1 <= mean gates) was a double-count: it capped
per-star degree by the MEAN (not the vendor gate, F5) and produced mean
2.0-2.28 only because the mean gate throttled heads the vendor leaves free to
grow to cap 6. PORT NOW: head lanes == starCount EXACTLY (cap-gated greedy),
then capped Kruskal connectors; realised port mean 2.36-2.72 over 40 seeds
(connector count 9-18 vs the vendor's 8 — the vendor head graph has 7
components, the port's distance-greedy head has more; connector-count parity
is a NAMED SEAM, the head COUNT law is exact).

## F6b PORT LANDED (this iteration) — what the tests proved
1. mapgen.cpp greedy gate = cap table on BOTH endpoints (0x21b36/0x21b45
   analogue); connector pass gets the SAME cap (0x24590/0x21b36 analogue) with
   an assert-analogue uncapped fallback that must never fire; HEAD LAW head
   lanes == starCount EXACTLY (F6b above). Port mean degree now 2.36..2.72
   over 40 seeds (vendor 2.32/2.24; port connector count 9..18 vs vendor 8 —
   NAMED SEAM: the vendor head graph is per-cluster (7 components), the port
   head is distance-greedy, so the port lands more bridges).
2. TESTS (rewrite/tests/test_laneconn_tsys2lanes7.cpp, 2 new):
   lane_class_cap_table_tsys2lanes8 (table verbatim + tier law + clamp);
   lane_class_cap_binds_generated_galaxies_tsys2lanes8 (no star exceeds
   laneClassCap(type) over 40 seeds, an independent capped-Kruskal from the
   head set always reaches 1 component = the assert path never fires, the cap
   saturates on some star somewhere = a looser gate is caught). MUTATION-
   VERIFIED 4/4: greedy gate off-by-one (deg>cap) -> 81 fails; connector pass
   cap removed (the REFUTED bypass premise) -> 44 fails; table value 6->7 ->
   3 fails; head target n-1 -> 3 fails. COLLATERAL: the retired mean-gate band
   2.225+-0.35 in test_mapgen + the laneconn band are REPLACED by the head-law
   identity mean == 2 + 2*conn/n + the 2.0..2.8 band (the old band was the
   starstat lanes-COLUMN mean, heads only — the vendor TOTAL 2.32 already sat
   above its centre); test_control_t291's flood seed moved 2 -> 1 (topology
   changed; sweep V=60 seed1 / 13 seed2 under the new generator, wiring pin
   unchanged). Suite 900/0.
3. WHAT DID NOT CHANGE: the vendor's exact per-map topology is not reproduced
   (the port's distance-greedy head != the vendor's cluster generator); the
   cap table, the head law, and the connector cap law are what this task
   ports. The vendor connector count (8/6) and the 7-component head structure
   stay NAMED SEAMS (the cluster generator itself is a separate, larger law).
