# research tree — `restree.txt` measurement
Source: `extracted/ascend00/restree.txt`, 4766 bytes, CP437, CRLF, 0x1A EOF (terminates the last row mid-line). Produced by `scripts/restree_probe.py`. All facts below are [verified] by this probe unless marked otherwise.

## 1. Grammar [verified]
```
row := NAME field0 cost prereq* 255      (whitespace-separated; '^' joins words in the display name)
file := count-line row+
```
- count line = `66`; data rows = **106** = **66** main-tree rows (Mixed-case names) + **40** variant rows (ALL-CAPS names). The count line counts the main tree only.
- every row's last integer is the terminator 255; self-prerequisites: 0; duplicate prereqs within a row: 0
- **field0**: == 0 on all 66 main rows; on variant rows takes values [0, 1, 2, 3, 4]. File-level semantics remain unknown, but the field is DEAD DATA at runtime — see §6c: the exe never loads rows past the count line. (OQ-013 CLOSED 2026-10-06r.)
- **cost = field1**.
- **prereqs = fields[2:-1]** as 0-based indices into the whole row list (effectively the main tree; see below).

## 2. Why field1 is cost and fields[2:-1] are indices (controls)
- reading fields[2:-1] as indices: in-range True, acyclic True, roots 7/106, depth-spread up to 17. A real prerequisite graph.
- CONTROL — reading fields[1:-1] as indices (cost folded in): acyclic **False**, in-range False. Fails; this is what crashed the first probe (RecursionError). The 10-multiple cost column read as indices creates cycles -> the reading is refuted.
- file order is NOT a topological order: 3 prereq references point forward (e.g. row 5 Environmental^Encapsulation lists 6:Xenobiology). Loaders must resolve by index, not by sequence.

## 3. Main tree (66 techs) [verified]
- roots: 3: Orbital^Structures, Tonklin^Diary, Xenobiology
- costs: 19 distinct, 50..400; histogram {50: 4, 70: 2, 75: 3, 80: 1, 90: 7, 100: 8, 110: 12, 120: 9, 130: 1, 140: 6, 150: 2, 160: 2, 170: 2, 180: 1, 200: 1, 230: 1, 240: 2, 300: 1, 400: 1}
- depth: max 17, mean 7.88; prereq-count histogram {0: 3, 1: 35, 2: 28}
- forward references exist (see section 2), so index != position-in-progress.

## 4. Variant block (40 ALL-CAPS rows) [verified facts, role inferred]
- cost is **uniformly 20** on all 40 variant rows (main tree: 50..300).
- field0 in 0..4 with histogram {0: 8, 1: 11, 2: 7, 3: 6, 4: 8}.
- all variant prereqs point into the main tree: True (none point at other variant rows) -> variants are leaves that extend the tree.
- variant names are unique file-wide (duplicates: 0); 4/40 variant names match a main-tree name in spaced form, and 4/66 main-tree names have a caps variant.
- [inferred] This matches a per-configurable-substitution table: 40 cheap (cost 20) techs gated by a small category index. Which game concept field0 selects (species? difficulty? expansion content?) is **OQ-013** — the file alone cannot say; 21 species vs field0 range 0..4 makes 'species index' doubtful.

## 5. Full table (global row id; f=field0, c=cost)
```
  0 f=0 c=50   Orbital^Structures           <- -  d=0
  1 f=0 c=50   Interplanetary^Exploration   <- 0:Orbital^Structures  d=1
  2 f=0 c=50   Tonklin^Diary                <- -  d=0
  3 f=0 c=90   Spacetime^Surfing            <- 1:Interplanetary^Exploration, 2:Tonklin^Diary  d=2
  4 f=0 c=100  Superconductivity            <- 2:Tonklin^Diary  d=1
  5 f=0 c=50   Environmental^Encapsulation  <- 6:Xenobiology  d=1
  6 f=0 c=90   Xenobiology                  <- -  d=0
  7 f=0 c=120  Spectral^Analysis            <- 2:Tonklin^Diary  d=1
  8 f=0 c=90   Advanced^Interferometry      <- 7:Spectral^Analysis  d=2
  9 f=0 c=100  Power^Conversion             <- 3:Spacetime^Surfing  d=3
 10 f=0 c=100  Advanced^Chemistry           <- 5:Environmental^Encapsulation  d=2
 11 f=0 c=140  Momentum^Deconservation      <- 3:Spacetime^Surfing  d=3
 12 f=0 c=140  Gravity^Control              <- 3:Spacetime^Surfing  d=3
 13 f=0 c=120  Molecular^Explosives         <- 7:Spectral^Analysis, 9:Power^Conversion  d=4
 14 f=0 c=140  Hyperlogic                   <- 6:Xenobiology, 8:Advanced^Interferometry  d=3
 15 f=0 c=180  Cloaking                     <- 8:Advanced^Interferometry  d=3
 16 f=0 c=110  Gravimetrics                 <- 12:Gravity^Control  d=4
 17 f=0 c=70   Strong^Force^Weakening       <- 9:Power^Conversion  d=4
 18 f=0 c=160  Light^Bending                <- 12:Gravity^Control  d=4
 19 f=0 c=230  Advanced^Exploration         <- 14:Hyperlogic, 21:Mass^Phasing  d=6
 20 f=0 c=100  Diplomatics                  <- 14:Hyperlogic  d=4
 21 f=0 c=100  Mass^Phasing                 <- 16:Gravimetrics  d=5
 22 f=0 c=100  Positron^Guidance            <- 13:Molecular^Explosives  d=5
 23 f=0 c=100  Gravimetric^Combustion       <- 16:Gravimetrics, 22:Positron^Guidance  d=6
 24 f=0 c=150  EM^Field^Coupling            <- 18:Light^Bending  d=5
 25 f=0 c=110  Subatomics                   <- 22:Positron^Guidance  d=6
 26 f=0 c=80   Planetary^Replenishment      <- 5:Environmental^Encapsulation, 23:Gravimetric^Combustion  d=7
 27 f=0 c=130  Momentum^Reflection          <- 11:Momentum^Deconservation, 25:Subatomics  d=7
 28 f=0 c=140  Hyperradiation               <- 24:EM^Field^Coupling, 27:Momentum^Reflection  d=8
 29 f=0 c=150  Plasmatics                   <- 25:Subatomics  d=7
 30 f=0 c=110  Energy^Redirection           <- 28:Hyperradiation  d=9
 31 f=0 c=100  Large^Scale^Construction     <- 19:Advanced^Exploration, 23:Gravimetric^Combustion  d=7
 32 f=0 c=75   Level^Logic                  <- 14:Hyperlogic  d=4
 33 f=0 c=75   Star^Lane^Anatomy            <- 29:Plasmatics, 30:Energy^Redirection  d=10
 34 f=0 c=75   Stasis^Field^Science         <- 28:Hyperradiation  d=9
 35 f=0 c=140  Coherent^Photonics           <- 30:Energy^Redirection  d=10
 36 f=0 c=70   Superstring^Compression      <- 29:Plasmatics  d=8
 37 f=0 c=110  Murgatroyd^Hypothesis        <- 32:Level^Logic, 36:Superstring^Compression  d=9
 38 f=0 c=90   Matter^Duplication           <- 27:Momentum^Reflection, 36:Superstring^Compression  d=9
 39 f=0 c=90   Energy^Focusing              <- 35:Coherent^Photonics, 37:Murgatroyd^Hypothesis  d=11
 40 f=0 c=90   Scientific^Sorcery           <- 37:Murgatroyd^Hypothesis  d=10
 41 f=0 c=90   Advanced^Fun^Techniques      <- 20:Diplomatics  d=5
 42 f=0 c=110  Repulsion^Beam^Tech          <- 39:Energy^Focusing  d=12
 43 f=0 c=110  Hyperwave^Technology         <- 28:Hyperradiation, 39:Energy^Focusing  d=12
 44 f=0 c=160  Fergnatz's^Last^Theorem      <- 40:Scientific^Sorcery  d=11
 45 f=0 c=110  Thought^Analysis             <- 32:Level^Logic  d=5
 46 f=0 c=140  Inertial^Control             <- 33:Star^Lane^Anatomy, 38:Matter^Duplication  d=11
 47 f=0 c=170  Nanoenergons                 <- 43:Hyperwave^Technology, 44:Fergnatz's^Last^Theorem  d=13
 48 f=0 c=170  Hypergeometry                <- 44:Fergnatz's^Last^Theorem  d=12
 49 f=0 c=110  Teleinfiltration             <- 43:Hyperwave^Technology, 45:Thought^Analysis  d=13
 50 f=0 c=110  Hyperdrive^Technology        <- 33:Star^Lane^Anatomy, 49:Teleinfiltration  d=14
 51 f=0 c=110  Microbotics                  <- 38:Matter^Duplication  d=10
 52 f=0 c=110  Ecosphere^Phase^Control      <- 26:Planetary^Replenishment, 48:Hypergeometry  d=13
 53 f=0 c=110  Hyperwave^Emission^Control   <- 43:Hyperwave^Technology  d=13
 54 f=0 c=200  Nanopropulsion               <- 47:Nanoenergons, 50:Hyperdrive^Technology  d=15
 55 f=0 c=240  Nanodeflection               <- 46:Inertial^Control, 56:Nanofocusing  d=15
 56 f=0 c=240  Nanofocusing                 <- 47:Nanoenergons  d=14
 57 f=0 c=400  Doom^Mechanization           <- 49:Teleinfiltration, 53:Hyperwave^Emission^Control  d=14
 58 f=0 c=120  Snooping                     <- 45:Thought^Analysis, 53:Hyperwave^Emission^Control  d=14
 59 f=0 c=120  Megagraph^Theory             <- 44:Fergnatz's^Last^Theorem  d=12
 60 f=0 c=120  Self^Modifying^Structures    <- 51:Microbotics, 56:Nanofocusing  d=15
 61 f=0 c=120  Advanced^Planetary^Armaments <- 31:Large^Scale^Construction, 35:Coherent^Photonics  d=11
 62 f=0 c=120  Accel^Energy^Replenishment   <- 54:Nanopropulsion, 59:Megagraph^Theory  d=16
 63 f=0 c=120  Gravity^Flow^Control         <- 54:Nanopropulsion  d=16
 64 f=0 c=120  Action^At^A^Distance         <- 49:Teleinfiltration, 59:Megagraph^Theory  d=14
 65 f=0 c=300  Illusory^Machinations        <- 56:Nanofocusing, 62:Accel^Energy^Replenishment  d=17
 66 f=2 c=20   INFORMATION^SYSTEMS          <- -
 67 f=4 c=20   BIO^RESEARCH                 <- -
 68 f=0 c=20   ION^POWER                    <- -
 69 f=1 c=20   ORBITAL^STRUCTURES           <- -
 70 f=4 c=20   XENOBIOLOGY                  <- 1:Interplanetary^Exploration
 71 f=0 c=20   ADVANCED^POWER^DISTRIBUTION  <- 2:Tonklin^Diary
 72 f=1 c=20   CELESTIAL^ARMS               <- 3:Spacetime^Surfing
 73 f=3 c=20   HIGH^EFFICIENCY^PRODUCTION   <- 0:Orbital^Structures, 5:Environmental^Encapsulation
 74 f=1 c=20   INTERPLANETARY^DRIVE         <- 2:Tonklin^Diary, 6:Xenobiology
 75 f=4 c=20   XENOARCHEOLOGY               <- 4:Superconductivity
 76 f=4 c=20   CROP^ENGINEERING             <- 1:Interplanetary^Exploration
 77 f=0 c=20   ADVANCED^POWER^GENERATION    <- 5:Environmental^Encapsulation, 8:Advanced^Interferometry
 78 f=1 c=20   STAR^DRIVE                   <- 8:Advanced^Interferometry
 79 f=1 c=20   SHIPS^OF^WAR                 <- 6:Xenobiology, 8:Advanced^Interferometry
 80 f=0 c=20   HYPERRADIATION               <- 11:Momentum^Deconservation
 81 f=3 c=20   MEGAPONICS                   <- 7:Spectral^Analysis, 10:Advanced^Chemistry
 82 f=3 c=20   ADVANCED^ROBOTICS            <- 7:Spectral^Analysis
 83 f=1 c=20   HYPERRADITION^DRIVE          <- 14:Hyperlogic
 84 f=1 c=20   ADVANCED^SPACE^STRUCTURES    <- 13:Molecular^Explosives, 17:Strong^Force^Weakening
 85 f=2 c=20   INTENSE^HYPERSCANNING        <- 14:Hyperlogic
 86 f=1 c=20   ADVANCED^SHIP^ARMAMENTS      <- 13:Molecular^Explosives
 87 f=4 c=20   HABITATRY                    <- 15:Cloaking, 16:Gravimetrics
 88 f=3 c=20   AUTOMATION                   <- 16:Gravimetrics
 89 f=0 c=20   HYPERRAD^POWER               <- 14:Hyperlogic
 90 f=4 c=20   HIGH^DENSITY^EXISTENCE       <- 22:Positron^Guidance
 91 f=4 c=20   XENOLOGY                     <- 4:Superconductivity
 92 f=2 c=20   ADVANCED^XENODIPLOMACY       <- 25:Subatomics
 93 f=3 c=20   TERRAFORMING                 <- 21:Mass^Phasing
 94 f=1 c=20   HIGH^EFFICIENCY^SHIP^DESIGN  <- 18:Light^Bending, 20:Diplomatics, 23:Gravimetric^Combustion, 24:EM^Field^Coupling
 95 f=2 c=20   ADVANCED^RESEARCH^TECHNIQUES <- 0:Orbital^Structures, 7:Spectral^Analysis
 96 f=4 c=20   CLONING                      <- 15:Cloaking, 23:Gravimetric^Combustion
 97 f=0 c=20   NANOATOMIC^PARTICLES         <- 23:Gravimetric^Combustion, 29:Plasmatics
 98 f=2 c=20   NANOATOMIC^COMMUNICATIONS    <- 28:Hyperradiation, 31:Large^Scale^Construction
 99 f=3 c=20   NANOATOMIC^ENGINEERING       <- 28:Hyperradiation, 31:Large^Scale^Construction
100 f=2 c=20   MEGASCANNING                 <- 32:Level^Logic
101 f=1 c=20   NANOATOMIC^ARMAMENTS         <- 33:Star^Lane^Anatomy
102 f=2 c=20   ADVANCED^ESPIONAGE           <- 26:Planetary^Replenishment, 32:Level^Logic
103 f=1 c=20   ADVANCED^INVISOLOGY          <- 32:Level^Logic, 33:Star^Lane^Anatomy
104 f=0 c=20   NANOENERGONS                 <- 33:Star^Lane^Anatomy
105 f=0 c=20   PLANETARY^CONVERSION         <- 27:Momentum^Reflection, 38:Matter^Duplication
```

## 6. LIVE TABLE LAW — CLOSED 2026-10-06r (OQ-013)

Three independent evidence lines below (6a code, 6b cost arithmetic, 6c census);
none is an inference from another.

### 6a. The loader: `FUN_00046870` (work/ascend_restored.bin, body 0x46870..0x46ae9)
Found by pointer law, not guessed: the payload holds exactly one
`restree.txt` string (payload file offset 0x85014, inside a cluster with
`..\research.cpp` at 0x85032..0x85052 — the research module's own string pool).
The only u32 in guest RAM pointing at it sits at guest-phys 0x205d23, and
0x205d23 - P0(0x1bf450) = 0x468d3, which is inside this function. Exactly two
callers (`get_xrefs_to` total 2): `FUN_00022ce4` (new-game init) and
`FUN_00046fa0` (serialize into .gam, reached from the save writer
`FUN_00025604` whose stride families 0x60/0x7b/0x1ee were tied to the live
record table on 2026-10-06). Load-once guard: global [0x00074740], tested at
0x468a5, set to -1 at 0x46ab9. Entry clears the 100-slot capacity (100*75 =
0x1d4c bytes) and sets each slot's byte 69 to 0xFF.

Record = **75 bytes (0x4b)**; table base = address of the count u16, name at
base+2. Field map from the DISASSEMBLY (the C pseudocode's `ushort*` arithmetic
is not trustworthy — its `+0x25`/`+0x45` are word-indexed):

| offset | width | field | instruction |
|---|---|---|---|
| base+0 | u16 | count, clamped `min(parsed,100)` | 0x4690b store; 0x46913 `CMP EAX,0x64`; 0x46918 cap |
| base+2 | 60 B | name, `^` -> 0x20 | 0x46a0a `CMP byte [EDX+0x2],0x5e` -> 0x46a10 `MOV ...,CL` (CL=0x20 from 0x46930); scan `i<0x3c` |
| base+62 | u16 | **runtime cost** (see 6b) | 0x469bc `MOV word [EDI+0x3e],AX` |
| base+64 | <=5 B | prereq row indices, 0xFF-terminated | 0x469dd `MOV byte [EBX+0x40],AL`; 0x469f2 `CMP EDX,0x5` |
| base+69..72 | 4 B | child list, second pass | 0x46a35 `CMP EBX,0xff` (free slot); 0x46a44 writes 0xFF to 69+k+1; 0x46a48 `MOV byte [EDX+0x45],AL` (AL = row index) |
| base+76 | u8 | file field0 | 0x4698f `MOV byte [EDI+0x4c],AL` (format 0x2476, first output) |

Second pass, verbatim from 0x46a21..0x46a48: for each row `j` in file order, for
each prereq `q` of `j`, write `j` into q's first slot k<4 whose byte 69+k still
reads 0xFF. Reproduced against live RAM: **66/66 rows exact, 0 mismatches**.

### 6b. MEASURED COST LAW — the runtime cost is NOT the file cost
The row loop (0x4691d..0x46a15) carries a running multiplier in EBP:
```
EBP = -0x14                       (0x4691d, = -20; before the loop)
if (row > 10) cost *= EBP         (0x46992 CMP 0xa; 0x46999 IMUL EAX,EBP)
if (cost > 65000) cost = 65000    (0x469a4 CMP 0xfde8; 0x469ae)
store cost at base+62             (0x469bc)
EBP += 2                          (0x4693b, loop tail, AFTER the store)
```
=> **runtime_cost(row) = file_cost for row <= 10, else file_cost * (2*row - 20),
clamped to 65000.** Re-executing that loop reproduces the captured RAM costs for
**66/66 rows with zero mismatches**. Multipliers are 2, 4, 6, 8 ... for rows 11,
12, 13, 14; no shipped row reaches the clamp (largest product: row 57,
400 * 94 = 37600). Worked examples from the captures: row 11 Momentum
Deconservation 140 -> 280; row 15 Cloaking 180 -> 1800; row 30 Energy
Redirection 110 -> 4400; row 65 Illusory Machinations 300 -> **33000**.

The file column survives nowhere else: the verbatim u16[66] cost sequence
appears nowhere in guest RAM and nowhere in the payload, so the scaled value at
base+62 is the only cost the game holds. Two consequences for a rewrite: charging
the file column makes late techs ~100x cheaper than the original, and
"cheapest available tech" is not the same choice on the two scales — selection
must compare runtime costs too.

### 6c. In play = the 66 main rows; the 40 variants are never loaded
The row loop is bounded by the count line (66, cap 100), so rows 66..105 — every
ALL-CAPS variant — are never parsed. Checked by census rather than by trusting
that reading:
- Tool `scripts/r1_restree_law.py` (added 2026-10-06r): anchors on row 0's name,
  walks stride 75, hard-codes no address, and exits 0 only if the 6b law
  cross-checks >=90% of the located rows.
- **27 slots x 13 banked captures** (`work/r1/r1deep-*`, `r1ad-*`, `r1sav-*`,
  turns 0..9): main rows present **66/66** in every slot; variant rows
  **0/40** — under both the `^` and space spellings, and multi-word substring
  probes (`ADVANCED PLANETARY`, `CROP ENGINEERING`, `TERRAFORMING`, ...) are
  also zero.
- RAM names are the **space-substituted** forms: `^` is a file-level display
  joiner replaced by 0x20 at load time, so a research name in RAM never contains
  `^` (0 hits across the loaded block).
- The vendor's mid-game save `game/resume.gam` carries the same stride-75 table
  (count u16 = 66 at file offset 180, scaled costs included) and its
  4950-byte research block is **byte-identical (0 diffs)** to a fresh-campaign
  RAM copy. So this table is static definition data, not research progress —
  who-researched-what lives elsewhere: MAPPED 2026-11-07 t326 (income-law.md
  S-T326) — per-race owned-mask byte at ds:0x7478e + 0x4b*i, bit (1<<race),
  count word ds:0x74744 (law from cheat body 0x47828 verbatim; census
  scripts/r326_precensus.py; semantics corroborated via prereq-closure, not
  proven — 10 deep-tree edges violate strict-AND, see S-T326.2).
- Weak corroboration only: no extracted table *names* a variant tech (40 spaced
  variant names searched in gizmos/static/cosmos/names/help -> 0 hits). This
  proves little — the 66 main-tree names score 0 in the same files, so the test
  cannot discriminate. What closes the question is the loader bound plus the RAM
  census. `planitem.txt`'s RESEARCH-REQ column is deliberately NOT cited:
  parsing that file's variable-width name column is OQ-014's open work and every
  quick parse attempted here misaligned it.

### 6d. Rewrite upgrade (2026-10-06r)
- `rewrite/src/game/research.h`: `Tech::runtimeCost()` implements 6b (file
  `cost` retained as the file column; the row index is captured at parse time
  because the multiplier keys on FILE row order, not on a filtered index).
  `available()`'s default flips `includeVariants` **true -> false** per 6c.
- `rewrite/src/game/campaign.cpp`: researchPhase queries main-tree-only
  (:265), the player's cheapest-tech comparison (:271-272) and the FreeResearch
  pick (:551, :554) compare `runtimeCost()`, and the completion charge test
  (:283) uses `runtimeCost()`.
- Pins: `research_runtime_cost_law_measured` (280/1800/4400/37600/33000, the
  clamp branch, and "55 of 66 rows scale") and `research_variants_are_not_in_play`
  (default `available()` yields no variant rows, and exactly the 3 main roots on
  an empty empire). 86 tests, 0 failed. Gate green. Seeded seed-2024 headless
  campaign still wins Control, turn 145 (was 148) — the research curve moved, as
  it should have.
- Residue, stated not papered over: the file-level meaning of variant field0
  (0..4) is still unknown, but it is dead data — rows past the count line never
  reach memory, so no runtime behaviour can depend on it.


## 7. tRS-B1 SET-PROJECT HANDLER LAW (2026-11-24, D26 "I can't set any projects")

The research-window UI function spans payload 0x41e34..0x47eb0 (single
function per work/functions_full.tsv; disassembly window
work/tRS_reswin_fn.asm). The set-project path is TWO-STAGE:

(a) SELECT (sub 0x47478, entry via the msg-arm call at 0x47da5 guarded by
    dword[win+0x35]!=0): scans the projected node table (100 slots stride
    0xc at win+0x143, zero-init loop 0x470c1..0x470ed, count checked
    against WORD[0x74744] at 0x4715d) from the LAST row downward; per node
    k: legality call 0x46d3c FIRST (0x474e8), then the bounds legs
    0x474fb..0x4752d — x word [winptr+0x5f1+2k] and y word [+0x6b9+2k],
    each sar 16, reject `jle` at centre-25 and `jge` at centre+25 on BOTH
    axes => accept iff |dx|<=24 AND |dy|<=24: an INCLUSIVE +-24 SQUARE,
    fixed size, NOT scaled with any radius. First hit wins (0x4752f->0x47533);
    store word [win+0x9db]=row ONLY if different (0x4753a), and a change
    clears dwords 0x764bc/0x764c0 to 0xffffffff (0x4754f/0x47555).
(b) COMMIT (0x47d99..0x47e43, msg arm dx>3): word [win+0x9db]==0xffff ->
    no-op; then OWNED gate (row+0x47 owned-mask dword >>24, race bit
    [0x7458e]) -> reject 0x47718; then LEGALITY call 0x46d3c (ebx=0xffff
    terminator) -> reject; then `mov word [specnum*2+0x76492],ax` (0x47e34,
    the t91 human-picker writer) + call 0x4fb30 with eax=0x78638 (side
    effect UNRECOVERED — named seam TRSB1-B) + the two scratch clears again.

FUN_00046d3c VERBATIM (0x46d3c..0x46dde): already-owned -> FALSE; else the
<=5 prereq bytes row+0x40 (0xFF terminator) must EVERY one have the race bit
set in [prereq+0x47]>>24 -> legality = ALL-prereqs-owned AND not-owned.
The port's setStudy() conjunction (researchview.cpp) matches gate-for-gate;
the queue field is DAT_00076492 == the SAME table as the AI picker target
(aicode.md S3b, t91 field identity 0x74744+0x1d4e).

PORT DELTA shipped tRS-B1: the hit box. The pre-tRS-B1 port hit-tested a
DISC of the ring radius (r30 scaled by perspective) — WRONG in both
directions vs (a): missed the square corners, accepted axis points 25..29.
researchview.cpp researchHit() now uses kResHitHalf=24 (inclusive square on
the PROJECTED centre). Pin test_researchhit_trsb1.cpp (mutation M-R1 half
25 CAUGHT, M-R2 disc CAUGHT; suite 515->516/0). Live witness
scripts/tRSB1_witness.sh VERDICT PASS (log "ui research study
Superconductivity"; right-panel green text px 0->854 — the t268 blank-at-
rest panel is the feedback canvas; gold Study rim 0->320 near the click).

D26 ATTRIBUTION [inferred, not a closure]: the click->queue loop is alive
in the port since t408; what the vendor communicates and the port did not
is WHICH disks are clickable ("empty disks represent technologies you CAN
CHOOSE TO STUDY" — help reswin ln1668-1690: clickability is the disk's
CONTENT, and the vendor's node art comes from restree.shp pictures). The
tree DRAW (tRS-V1) carries that half: layout generator FUN_0004709c
(work/tNGS_gen1/2.asm) + the projected table + per-node art.

SEAMS: TRSB1-A scan order first-hit(high->low, legality-gated) vs port
nearest-among-hits — equivalent while pitch 78/96 keeps the +-24 boxes
disjoint (pinned premise in the test); TRSB1-B call 0x4fb30(0x78638)
unrecovered; TRSB1-C the vendor SELECT-vs-COMMIT split means an illegal
click never even sets the selection word (the port collapses both into
setStudy — same observable outcome, no separate dossier state).

## 8. tRS-V1 TREE-GEOMETRY LAW (2026-11-24, D26 "the tree not being drawn
correctly"). FULL WORKING RECORD docs/re/_wip_tRSV1.md (P1-P9); this is the
distilled law. Generator = FUN_0004709c reswin init (asm work/tNGS_gen1/2.asm
+ fresh capstone windows work/tRSV1_proj0.asm, work/tRSV1_proj.asm of the
same function 0x4709c..0x48f80).

(a) FILE BRANCH DEAD: init opens 'reswin.txt' (ds:0x24b0 pool VERIFIED);
    absent in the shipped tree => generator branch 0x471f9 is the vendor law.
(b) DEPTH LAW = iterative relaxation over the <=5 prereq bytes (record
    stride 0x4b at census 0x74784): A[row] = max(A[p]+1) once every prereq
    has a final value; rows retry across passes until no pass marks an
    unmarked prereq. Converges to the LONGEST-CHAIN depth == the port's
    researchDepth (MEASURED replay: 66/66 rows, esi = maxdepth+1 = 18
    columns, max 17 — agrees §3).
(c) PLACEMENT LAW = A CHAIN OF CIRCLES, one per depth column k in [0,esi):
    C[k] = rows at depth k (measured [3,4,3,5,6,5,3,4,2,4,4,4,4,4,5,3,2,1]).
    Column angle acc = 240 + 30*k DEGREES. Per node i in column (file order):
    Y = 30*k + 15*(i&1); radius = R0(k) for i==0 else 23, where R0(k)=23 iff
    (k even AND C[k]>1) OR (k odd AND C[k]==2), else 4; X=0, Z=radius;
    node angle = acc + i*(360/d) accumulated by REPEATED FLOAT ADDS after
    each write (d = C[k], except odd k with C[k]>2 -> C[k]-1: the vendor
    quirk that such columns do not close the circle). Rotation primitive
    0x5324c VERBATIM (degrees, pi/180 ds:0x88b88): (X,Z) -> (X sin+Z cos,
    Z sin - X cos); with X=0 at call time: X = R sin(t), Z = R cos(t).
    KEY CORRECTION (self-caught, _wip P1c): the operand at 0x47367 is
    byte[esp+k] == C[k] (the count array zeroed at esp+0), NOT A[k] — the
    C-reading is the only one under which the divisor is never 0.
(d) CAMERA LAW (0x470ef call 0x203b8, args VERIFIED): fov 30, near 1, far
    1e5, half-width 320 => focal = 320/tan(15deg) = 1194.19 px (0x203e4:
    320/tan(fov*pi/180 * 0.5), fptan 0x77562, pi/180 pool 0x884b0, 0.5 pool
    0x833a4); position (0,0,-150) (0xc3160000). World = (X, Y, Z) via the
    row-major affine 0x53324 (VERIFIED); perspective 0x53374 (the tNGS-S5
    primitive) writes the u16 screen words at win+0x5f3+2k / win+0x6bb+2k ==
    the HIGH HALVES of the u32s the hit law reads at +0x5f1/+0x6b9 (lea pair
    0x47fe3/0x47fe9) + centres 240/235 + pan word [win+0xd3].
    CONSEQUENCE (arithmetic of the cited law): scale 1194.19/(Z+150) in
    [7.0,9.2] => the 18-column tree spans FAR beyond the 470x426 window —
    THE VENDOR SCREEN IS A PANNED WINDOW onto the tree (t252 capture
    corroborates: 3 disks + lines running off-frame). OPEN LEG (named,
    uncited): 0x53374's arg roles (which push is the focal factor) — diff
    vs cosmos call site 0x285bb (tNGS cycle-1 pinned) FIRST.
(e) DRAW-SCOPE LAW (0x48566): ONLY rows passing FUN_00046d3c (the frontier:
    all-prereqs-owned AND not-owned) are drawn; ancestors exist in the table
    for the prereq LINES only. Line = projected endpoints each shifted
    +27 px Y (0x48334/0x48353 `0x1b`), palette 0x6b - clamp(round(0.25*
    (win+0xe7 + depth word [win+0x783+4k])), -3, +3) (z-shaded).
(f) ART LAW: node ring = 'data\resring.shp' (pool 0x850bc VERIFIED, sole
    refs 0x48476/0x487b6), 4 records = frames 0..3 by the state law
    0x483fa..0x48470: 1 default; 0 iff row==studied AND not owned; 3 iff
    owned; 2 (SELECTED, gold path 0x5caac) iff row==word[win+0x9db].
    S13 CORRECTION (tPF-10, 2026-11-26): word[win+0x9db] is the HOVER row
    (not a selection latch), frame 2 is MEASURED bright blue (76,157,198),
    and the frame-2 write is LAST (overrides 0/3) — see S13.
    S8.2 DIMS CORRECTION (tPR-U, 2026-11-24): the earlier "4 records 29x29"
    was a header-pair reading, NOT the bbox. MEASURED directory (unified
    shp law; record starts 56/1200/2363/3532): bbox quads k1..k3 =
    (-30,-30,29,29) => dims 60x60 by the bbox-diff law, and the port's
    1:1-rendered rings measure 60 px on screen — MATCHING the vendor's
    measured 60 px rings (t252 vs tRSB1 shots, tPR-U P2/P3). Blit stays
    1:1 unscaled (0x5caac row-RLE) — the law is unchanged; only the
    quoted dims number is. The "gold path" label on 0x5caac is an
    INFERRED name, never pixel-witnessed (tPR-U: the selected/studied
    disk renders blue in our capture; ring-colour MEANING is now an
    open human-grading question, PR-checklist item 6).
    'data\restree.shp' = 66 records 24x24 = ONE PICTURE PER LIVE ROW, but
    NO code immediate references its name (the only 'restree' string is
    restree.txt for the text loader 0x468d3) — the picture consumer is
    UNRECOVERED (seam TRSV1-C; the t252 picture-in-disk is real, its
    painter is not yet found).
(g) HIT LAW survives: tRS-B1's +-24 square consumes the SAME projected
    words — unchanged by any layout swap.
(h) BLITTER ANCHOR LAW (tRS-V1d, seam TRSV1c-E CLOSED) [MEASURED, raw asm
    + decompile work/combat_decomp/5caac.c:58-64]: the research draw passes
    the projected word VERBATIM (0x4849f/0x484a5 word[win+0x5f1]/[+0x6b9]
    sar 16, NO centring arithmetic; frame esi==2 -> FUN_0005caac at
    0x484c4, else FUN_0005cf96 at 0x48501), and the blitter composes the
    destination from the record's SIGNED BBOX:
      dest = (bboxL + passed_x, bboxT + passed_y) .. (bboxR + passed_x,
      bboxB + passed_y)   (0x5caac 0x5cd0e..; 0x5cf96 twin 0x5d04b/0x5d057;
      dims/anchor getters FUN_00061058/FUN_0006108c, shp.md S27 law).
    The passed point is an ANCHOR, not a top-left. resring bbox
    (-30,-30,29,29) centres the 60x60 content on the anchor BY CONSTRUCTION
    => vendor drawn-centre == hit-centre. Port fix VERBATIM: blit at
    (x + record().left, y + record().top) (ui.cpp NODES block; the old
    (x-14) was the dead 29x29 dims reading). WITNESS scripts/tRSV1d_witness.sh
    + tRSV1d_ringcentre_census.py seed 5: content bbox (0,0,59,59) about the
    logged centre (397,240), offset (-0.5,-0.5), control +30/+30 crop
    non-full; MUTANT (-15,-15) CAUGHT (bbox (15,15,59,59), +7,+7), restored
    md5 089d35bf2644513f90aae1f62132027a. PINS test_researchanchor_tRSV1d.cpp
    x3 (record centring, source wiring, hit-at-drawn-centre); census v1
    lesson banked: a BRIGHTNESS threshold measures the bright-rim subset
    (art-biased -1.5 px artifact) — measure the CONTENT bbox vs the flat
    field bg instead.

## S8-CORRECTION (tRS-V1b, 2026-11-24) — supersedes S8d/S8e lines it contradicts
Full working record docs/re/_wip_tRSV1.md P6/P10/P11 (raw x87 hand-decode;
capstone in ~/tools/revenv; linear dumps desync on this image).
1. S8d "pan word [win+0xd3]" REFUTED: win+0xd3 == cam+0x28 == the FOCAL
   (320/tan 15deg = 1194.19, 0x203b8/0x203e4) — pointer identity. Projection
   law (both legs perspective-divided, chop-rounding 0x76e08 = RC-forced
   trunc of v+0.5f):
     screenX = chop(1194.19f*vX/Z + 0.5f) + 235   (word win+0x5f3+2k)
     screenY = chop(1194.19f*vY/Z + 0.5f) + 240   (word win+0x6bb+2k)
   0x53374 arg roles CLOSED by callee trace + cosmos diff (0x285bb same
   shape). No pan term exists in the projection.
2. S8e edge law CORRECTED: the prereq line runs (this.x, this.y-27) ->
   (prereq.x, prereq.y+27) (raw bytes 0x48343 `sub eax,0x1b` on the CURRENT
   node at 0x48353's counterpart; the "+27 both endpoints" reading was wrong).
   Colour index = 0x6b - clamp(chop(0.25f*(0.5f*(z_this+z_prereq) + posz)),
   -3,+3), posz = win+0xe7 = camera pos.z = -150; prereq == selected word ->
   index 0xf3 (0x48321).
3. 0x46d3c TRUE-FORM: returns TRUE for OWNED rows WITHOUT the prereq loop
   (0x46d88) — draw scope AND hit scope = OWNED + FRONTIER; Blocked rows are
   drawn by NOBODY and hittable by NOBODY. (tRS-B1's "legality" note was
   imprecise; the not-owned gate lives only in the commit chain 0x47d99.)
4. SCROLL LAW (supersedes the t419 screen-pan reuse): msg 50/51 = camera
   basis yaw +3/-3 deg per pump tick via the dat_764c4 bit-pair latch
   (0x47b44..0x47c42 verbatim, incl the DEAD (0,1) state); msg 52/53 =
   camera posZ += -1/+1 x runtime f32[0x9f108] (value NOT in the restored
   image — seam TRSV1b-A, port default 1.0). DOLLY, not screen translate.
   TRSV1b-A PARTIAL CLOSE (tPF-7): FLOAT[0x9f108] MEASURED 1.0 EXACTLY
   4233/4233 saves — the dolly step is 1 unit per pump tick at default.
5. Rotation 0x5324c raw VERBATIM: X' = X*cos + Z*sin, Z' = Z*cos - X*sin
   (0x7754a = fcos, 0x77556 = fsin, fprem reduce 0x7751e); angle step is
   INTEGER 360/d THEN repeated f32 adds (0x4743d).

S8.1 FOCAL VALUE CORRECTION (tRS-V1c, 2026-11-24). The "1194.19" cited in
   S8(d)/S8-CORRECTION is a transcription slip, NOT a law constant. The
   cited law is 320/tan(15deg): f64 = 1194.2562584; the vendor's f32 chain
   (fptan 0x77562 then fdiv, both single-precision) yields
   1194.2562255859375 (measured with struct round-trip this iteration). The
   port pins resFocal() = 320.0/std::tan(15.0*pi/180) in double and the
   mutation focal->tan(17.5deg) is CAUGHT by tests/test_researchgeom_trsvc.
   cpp. Scale consequences in S8 are unchanged at the cited precision.

## 9. tRS-V2 DISK FILL LAW (2026-11-24, D27 user law: empty -> center
sliver on select -> widens with progress -> full on completion). Working
record docs/re/_wip_tRSV2.md P1-P7; derivation RAW-STEPPER cited (the
tRSV1b linear dump desyncs in this region).
  (a) THE PICTURE CONSUMER (seam TRSV1-C CLOSED at code level): inside the
      reswin per-row draw loop (FUN_00041e34), AFTER the prereq line loop
      and BEFORE the ring blit, 0x48383..0x483f7: per-row value q =
      [esp+0x120]; if q==0 SKIP (no picture); else Q = (int16)q << 16
      (shl edx,0x10 = shift 16), qdiv = Q / 20 (signed idiv ebx=0x14),
      shapeId = FUN_0001fc34(cache 0x9f10c, slot word [0x6fd82]), then
      FUN_0005d5a1(shapeIdPtr, p2=[esp+0x154], p3=[esp+0x144], x=projX
      sar16, y=projY sar16, 0x48c44, 0, scaleU=qdiv, scaleV=qdiv, flags=1).
      The library at slot word 0x6fd82 = the 66-record per-row picture
      library (file data\\restree.shp, extracted/ascend01/data/restree.shp;
      READ sites 0x476c6/0x483dd/0x4873b/0x48785, no direct static writer -
      bulk-registered by the shape loader).
  (b) Q LAW (0x481aa..0x48239 VERBATIM): row = [esp+0x128]; rec = row*0x4b
      (table base 0x74744 = the count u16, OQ-013); raceBit = [0x7458e].
        q = 0;                       ; unowned AND not-studied -> EMPTY
        if dword[rec+0x47]>>24 has raceBit:  q = 20;   ; OWNED -> FULL
        else if row == word[0x76492 + 2*race] (the STUDIED/selected word,
             set verbatim 0x48130..0x48141, the tRS-B1 specnum field):
             q = (word[0x764a0+2*row]*18) / word[rec+0x3e] + 2;
             clamp q to [-17, +17];
      word[rec+0x3e] = the RUNTIME cost (S6b law, base+62/0x3e) - the
      divisor is the SCALED cost, not the file cost. dword[rec+0x47] is the
      SAME owned-mask field the ring-frame law reads at 0x4841d (consistency
      check: owned rows get ring frame 3 AND fill 1.0). Negative clamp is
      dead for real inputs (progress u16 >= 0 => q >= 2); ported verbatim.
  (c) WIPE SHAPE (DERIVED, not guessed): FUN_0005d5a1's scaled branch
      scales the whole source record by scaleU/scaleV about the passed
      ANCHOR (the S8(h) blitter anchor law; dest = record signed-bbox +
      anchor), clipped to the node rect. Both axes receive the SAME q/20
      factor => a uniform CENTER-OUT RADIAL SCALE: at select (progress 0)
      q=2 -> 0.10 of the picture (the central sliver the user sees APPEAR
      ON SELECT); q grows 2 -> 17 as progress 0 -> cost (scale 0.10 ->
      0.85 — the clamp legs 0x48222/0x48234 fire AFTER `add eax,2`, so the
      studied branch NEVER reaches 20; tRS-V2p recheck 2026-11-24 corrects
      the earlier "grows to 1.00 as progress -> cost" phrasing); the last
      15% is the OWN-completion JUMP 17 -> 20 (0.85 -> 1.00) at
      0x481ce; owned -> 1.00 = FULL DISK.
      NOT an angular wedge: no angle term exists anywhere in the cited
      chain. 16.16 pins (recomputed tRS-V2p against the cited truncating
      idiv q<<16/20: the earlier 0x19a9/0x6988/0xd9f9 were transcription
      slips — 0x19a9=0.1002, 0x6988=0.4123, 0xd9f9=0.8516 match no q):
      q=2 -> 0x1999; q=11 -> 0x8CCC; q=17 -> 0xd999; q=20 -> 0x10000.
  (d) UNRECOVERED LEGS (named, not stubbed): ~~the writer of word[0x764a0+
      2*row] (the per-turn research progress accumulator)~~ CLOSED tRS-V2w
      (see (e): FUN_00046aec, field identity 0x74744+0x1d5c==0x764a0 per
      t91); the exact
      arg roles of 0x5d5a1 p2/p3 (decompiler regparm mapping suspect; the
      0x48c44 immediate sits in the code region). Endpoints (a)+(b) close
      the user-law behavior regardless; port spec docs/re/_wip_tRSV2.md P7.
  (e) PROGRESS-ACCUMULATOR WRITER LAW CLOSED tRS-V2w (raw-stepper
      work/tRSV2w_46aec.asm = FUN_00046aec verbatim; turn call site
      0x25028 mov eax,0x74744 / 0x2502f call — t91's site):
      (1) per-turn RES bucket[race] rebuilds from zero: + word[planet+0x46]
          per owned planet (0x46b80/0x46b84), plus +1 per planet NOT owned
          by the current-turn player iff byte[0x13bc4]==2 AND that planet's
          RES word < 15 (0x46b5b..0x46b77; live gov == 1 in 20/20 saves =>
          DEAD in the shipped scenario).
      (2) APPLY 0x46bcd..0x46c1b: bucket==0 -> je 0x46c02 adds NOTHING;
          else progress word[0x764a0+2*row] += TRUNC((bucket+1)^0.85)
          (0x3feb3333:0x33333333 == double 0.85; pow 0x78a90, chop 0x76e08,
          fistp 0x46bfe). Completion cmp progress >= word[rec+0x3e] ->
          owned mask +0x4a/+0x4b |= 1<<race, target 0x76492[r] := 0xffff,
          progress := 0, event 0x55a60 iff human (0x46c7e).
      (3) target==0xffff -> progress := 0 EVERY turn (0x46b90).
      CONSEQUENCES: the S9 q law's input is a COMPRESSED accrual — the
      player's first ~117 turns on headless seed 5 run bucket 0 (home RES
      channel 0 by income-law T34; measured --dbg-res), so q=2 for many
      turns is FAITHFUL, and the port's old RAW add over-accrued for every
      bucket >= 2. Ported campaign.cpp researchPhase + incomeAndGrow; pins
      tests/test_resapply_trsv2w.cpp x4 (mutation-verified M1 pow->raw,
      M2 round, M3 strict-<, M4 zero-gate); instrument --dbg-res. Witness
      scripts/tRSV2w_witness.sh VERDICT PASS (grown fill q 2->3, seed 5,
      --autoplay). SEAM TRSV2w-A: the port KEEPS progress across a
      re-queue where the vendor zeroes it (0x46b90 leg unmodelled).


## 10. tPF-7 CONTROL LAW — HOLD-WITHOUT-LATCH + PUMP 0x3a AT ~29/s (2026-11-26)
D28 items 16/17/18 ("rotation too slow / buttons latch / scroll does
nothing"). Full working log docs/re/_wip_tPF7.md P1-P7; headline laws:
- PRESS TABLE (0x47b44..0x47c42, masks 0xf7/0xfb/0xfd/0xfe) was already
  ported faithfully — the complaint was NEVER the press table.
- RELEASE LEG (the missing half): framework msg 0x38/0x39 -> handler
  0x47d3b `latch &= ~mask` clears the released control's bit pair; press
  tail 0x47c48 (kind ebp==4) SCHEDULES that release via 0x5669c. Vendor
  help resmove states the resulting feel verbatim: "Use the right mouse
  button if you want to move or rotate continuously." Port: SDL_BUTTON_UP
  -> ResCam::releaseRot/releaseMove (resHold tracker, ui.cpp).
- PUMP = msg 0x3a (NOT cosmos's 0x3b), self-scheduled at reswin init
  (0x47713 -> 0x56374 with INTERVAL 0) and fired by the framework loop
  0x56608 (`cmp DAT_000a2044,[slot+0x12]`; repeat-add interval=0 => fires
  every pass). LOOP RATE derived from two cited measurements: live cosmos
  pump 58.5 deg/s (tNG-S S30-X5) / 2 deg cosmos delta (t416 F2) = 29.25
  passes/s => kPumpMs=34. The old kSpinTickMs=1000 rested on a t302 MISREAD
  ("within ~1 s" first-fire latency, flagged 'NOT yet a law') -> research
  controls ran 29x slow (same family as the tNG-R S28 30x cosmos defect).
- FLOAT[0x9f108] (pump magnitude multiplier) MEASURED = 1.0 EXACTLY in
  4233/4233 banked saves (scripts/tPF7_zoomscale_census.py); the earlier
  "~0 denormal" note (_wip_tNGS S12) was an offset misread.
- SHIPPED + PINS: test_rescontrols_tpf7 x4, suite 572->576/0/0; MUTATION
  5/5 CAUGHT (M1 cadence 1000: 4 fails; M2 release no-op: 11; M3 pair-bleed:
  3; M4 wiring removed: 2; M5 press polarity: 22; M5 first draft anchored
  the .h but pressPair lives in researchview.cpp — anchor the DEFINITION).
- WITNESS scripts/tPF7_witness.sh VERDICT PASS (seed 5): hold 4.75 s = 58
  centre re-logs (~12/s logged-change floor, cadence leg), freeze after
  clickup <= 1, no sticky latch after a plain click, latch 0 0 logged.
  Four existing research witnesses migrated to xsend clickdn/clickup +
  POLLLED hold (the sleep-6 idiom assumed the sticky 1 s latch).
- SEAMS: TPF7-A CLOSED tPF-7a (S16: param law + press-table fix); TPF7-D
  CLOSED tPF-12 (S15 negative); tPF-7b shipped e43fc2e; user item 16
  "feel" ruling may still land via a grade page (TPF7-C).

## 11. tPF-8 OPENING-RESEARCH + REST-VISIBILITY LAW (2026-11-26, D28 item 21)

THE LAW (three legs, all cited):
  (a) START MASK: the vendor begins with ZERO known techs for every race.
      MEASURED [verified]: mask byte ds:0x7478e + 0x4b*i (the field the
      legality predicate 0x46d3c reads via dword[rec+0x47]>>24, tPF-8 raw
      disasm work/tPF8_legal.asm: owned-bit short-circuit 0x46d88; else
      all-prereqs-owned loop 0x46d91..0x46dd3, 0xFF-terminated = vacuously
      legal for roots) is 0x00 for all 66 rows x 8 races in 72/72 boot
      captures; progress words ds:0x764a0 all 0; studied words ds:0x76492
      = 0xffff (scripts/tPF8_startmask_census.py). The production-ring
      matrix saves show 0x0f on the roots LATER (races own them via play).
  (b) DRAW/EDGE GATE [verified, raw work/tPF8_gate.asm + tPF8_edge.asm]:
      loop head 0x48524 reads row word[win+0x913+2k]; 0x48566 calls
      0x46d3c(THIS row); je 0x48504 skips the ENTIRE body (shape word q,
      prereq-edge loop 0x48275..0x48383, study chip, node blit). An
      illegal row paints NOTHING. Edge(row->p) additionally requires
      0x4829f legality(p). => edge exists iff BOTH endpoints legal.
  (c) REST-CAMERA FRAME [inferred from cited constants; witnessed]: roots
      are column k=0 (Y=30k+15*(i&1) in {0,15}); y = chop(1194.256*Y/Z+0.5)
      +240 over Z_cam in [127,173] gives 240..381 — INSIDE the RESWIN clip
      (7,46)-(476,472). Witness centres (63,239)/(406,239)/(234,343).

CONSEQUENCES: at game start the screen is EXACTLY three root disks (rows
0 Orbital Structures, 2 Tonklin Diary, 6 Xenobiology), zero lines, zero
other circles — the direct theorem of (a)+(b), i.e. D28 item 21 verbatim.
The frontier is clickable WITHOUT dollying (seam TRSV1c-D CLOSED: the
off-frame-at-rest frontier was the port's wrong owned set, not the camera).

PORT DEFECT FIXED: campaign.cpp constructor granted ownedTech rows 0/1/2
to every owner — an uncited pre-t45 default ("banked open"). Now deleted;
pins test_starttech_tpf8 x5 (zero mask, frontier=={0,2,6}, zero edges +
anti-vacuity, roots on-frame, retired-name + both-edge-gate wiring).
Mutation 4/4 caught (scripts/tPF8_mutate.sh). Witness
scripts/tPF8_witness.sh + tPF8_rest_census.py VERDICT PASS (seed 5: first
available centre row 0 at (64,240), no dolly; exactly 3 ring comps n=828,
0 strays). tRSB1 re-run PASS (study row 0, panel-green 0->754).
Census crop law: exclude y=46 (header line) and y>=456 (panel row) —
chrome the tree law does not constrain.
OPEN RESIDUE (named): early-AI lethality on smoke seeds (seed 42 Extinct
t10) — the zero-mask start changes early dynamics; finiteness holds on all
recorded runs (PLAYTHROUGH tPF-8 block), per-seed outcomes are not law.

## S12 STRAY-TEXT LAW (tPF-9, 2026-11-26) — D28 item 13
The research/planet chrome paints NO hint labels. "click: set project"
(PLBUILD strip idle arm) and "Esc: return to galaxy" (every-screen
bottom-left) were PORT INVENTIONS: absent from the vendor ship
(game/ascend.exe + all .cob strings-negative for the phrases), absent from
the 433 composite vendor half (vision, full-frame + two full-res crops),
and the draw loop 0x48165..0x485b5 has 13 calls, ALL shape/line
primitives, ZERO text callsites (work/t91_code_disasm.txt). Both deleted
in ui.cpp; transient set-project feedback ("list open: pick one" /
"picked: ...") kept behind `if (projectOpen || planetPick >= 0)`; Escape
ROUTING (t252) untouched. Pins tests/test_strays_tpf9.cpp; witness
scripts/tPF9_witness.sh (census trap: RESWIN frame border gray
(120,120,120) sits inside kDim +-40 — corner boxes must start x>=16).

## S13 HOVER-WORD LAW (tPF-10, 2026-11-26) — D28 items 19/20
word[win+0x9db] is a HOVER tracker, NOT a click latch (sub 0x47478
VERBATIM, work/tRS_reswin_fn.asm 0x47484..0x47555): it re-hits the
projected table from the MOUSE words [0x484ec]/[0x484f0] (minus window
origin) on EVERY framework msg — all switch arms AND the default 0x47b33,
which the interval-0 pump msg 0x3a (tPF-7) drives ~29x/s — stores the
legality-gated row under the cursor or 0xffff off any disk, and writes the
word ONLY on change (0x4753a/0x47548). The commit chain (0x47d99) only
READS it. Frame law 0x483fa..0x48470 (work/tPF8_gate.asm): frame 2 is the
LAST write (0x48460..0x4846b), so a hovered disk of ANY state (owned or
studied) draws frame 2; the edge 0xf3 arm (0x48314) keys on the same word.
COLOUR MEASUREMENT (the port's OWN decode plane, 828 px — the tRSV1d
witness n; tools/shp_pngdump's raw .idx is a PARTIAL 197-px walk for this
lib, do not pin from it): resring k0 mean (170,108,75) WARM, k1 (63,99,145)
dim, k2 (76,157,198) BRIGHT BLUE (brightest frame), k3 (171,104,99).
D28 item 20 "hover -> highlighted blue" = frame 2 [verified]; the pre-
tPF-10 "gold path 0x5caac" label was a MISREAD of the blitter CHOICE at
0x484c4 (frame 2 is blue at pixels). Item 19's "click turns yellowish"
maps [inferred] to the WARM k0 studied ring the disk settles into after
the commit + cursor leaves — no yellow frame exists in the lib; vendor
day-20 repro stays user-time-gated (D30). Re-entry clears the word
(0x476f2) — the vendor persists NOTHING of the ring highlight across
screens; persistence = the studied row DAT_00076492 (frame 0 + disk fill
q + panel text), already ported.
PORT FIX: resSel re-driven by SDL_MOUSEMOTION + the resCam pump leg via
resHoverWord (researchview.h inline, store-on-change verbatim); click leg
uses the same helper (vendor re-hit 0x47da5), the bare latch is gone.
Pins tests/test_hoverselect_tpf10.cpp x4 (word law incl 0xffff leg,
frame last-write order, colour measurement, ui wiring); mutation 5/5
scripts/tPF10_mutate.sh; witness scripts/tPF10_witness.sh +
tPF10_hover_census.py VERDICT PASS seed 5 (hover 827 changed px / blue
545->789, off-disk clears to idle render, re-entry re-acquires; log legs
hover 0 -> -1 -> study). HARNESS: run_tests CHECK does not return — a
substr(find-token npos) in a wiring pin ABORTS the whole suite (mutation
M3 round 1); guard window extractions after a find CHECK.

## S14 RESEARCH-SCREEN CHROME LAW (tPF-11, 2026-11-26) — D28 item 22
"The mineral framing is missing from this screen."

(a) NOT A SHAPE LIB. The TYPE-100 STATENUMBER-20 header
    (windows.txt:1756-1758 DATA\20RES.SHP) binds the PAN-BUTTON lib:
    20res.shp decodes to 6 records, k0 16x31 + k1..k5 ~15x31 (scripts/
    tPF11_res_frame.py) — the arrow faces t391 named, nothing window-sized.
    RESWIN SHAPEFRAME 0 composes no frame. The "mineral framing" is the
    CODE-DRAWN full-screen chrome family (statusbg.h precedent t417b).
(b) MEASURED LAW on work/screens/t252/research_open_game.png (scripts/
    tPF11_chrome_measure.py + tPF11_panel_edges.py; full numbers
    _wip_tPF11 P3): perimeter texture bands texfrac 1.000 (x0..6,
    x633..639, y0..6, y473..479 — bottom resumes y473, y472 measured
    BLACK in the field span, ONE ROW LOWER than the status band); header
    speckle y8..36 x8..630 (same six non-text colours as the t3 status
    census); divider ramp y38..45 then BLACK (the status y46 SOLID
    (33,56,57) tail and the x7 border line are STATUS-ONLY — x7 y48..470
    measured (0,0,0) 423/423, y46 BLACK 580/580).
(c) RIGHT PANEL BORDER: left texture band x477..484 continuous y46..433
    (331/331 per col x477..483 in y100..430; x485 BLACK), interior
    x485..632 black, bottom WELL x477..639 y434..472 (the pan buttons
    paint over it), top edge inside the ramp rows (tex runs reach x639 at
    y38..42). Table kResChromeBands (7 bands) in statusbg.h; the t408
    gray (90,90,110) panel rect and the tan header box + gray kLane
    interior rect are REFUTED port inventions (vendor: no line there).
(d) SPECKLE SHARES: research header census (0,0,0) 47.1% vs the status
    kSpeckle weights 34.9% — the status capture has row content under its
    header; the six non-text COLOURS match, so the port reuses
    statusSpeckleAt verbatim [inferred same generator; the per-screen
    share delta is named, not modelled].
(e) SHIP: ui.cpp research arm (black interior + resChromeTex + speckle +
    ramp 38..45 via resRampColourAt x8..476); tan-box + kLane-rect
    conditions decline kScreenResearch; pins tests/test_reschrome_tpf11.cpp
    x5 (incl ui.cpp wiring window-pin); MUTATION 5/5 CAUGHT (M1 band
    membership 11, M2 ramp-43 status-mode 1, M3 arm unwired 1, M4 loop
    leaks y46 2, M5 bottom band y472 1 — anchored at the .h inline table),
    md5-verified restore (4a554e96/95395ebe/606a0994). WITNESS PASS seed 5
    (scripts/tPF11_witness.sh: bands/speckle/ramp/black-split/panel/well
    all census-PASS at rest AND after Escape re-entry; vision confirms).
    CENSUS TRAP (tPF-11): the port's textureColourAt family includes DARK
    mottle cells ((12,12,12),(24,49,40)) — the vendor-bright min>=40
    classifier reads them as unpainted; band census = non-black frac.
(f) TPF5-A GATE AUDIT: the tPF-5 note "help.shp-k0 FRAME SHIP gated on
    OQ-005/D1" is STALE — OQ-005 CLOSED t367 by the D1 USER RULING
    (OPEN-QUESTIONS:25-27, ruling verbatim DECISIONS.md:192-196, "accept
    all 41"); no gate stands on shipping decoded frame art. TPF5-A itself
    (INDICATOR-popup lib) stays open — this iteration answers the RESEARCH
    screen only.

## 15. FRAMEWORK TICK/FIRE-LOOP LAW (tPF-12, 2026-11-26) — closes S10 seam TPF7-D
Full working log docs/re/_wip_tPF12.md P0-P6. Headlines:
- FIRE LOOP 0x56608 VERBATIM (slot-count guard caller 0x54812; cmp
  DAT_000a2044,[slot+0x12] 0x56666; interval re-add 0x5663b): it contains NO
  WAIT. For INTERVAL-0 slots (both pumps, P4/P5) the cadence IS the
  main-loop pass rate — there is no vendor period constant between the pump
  and the loop, and the tick DAT only arms the first fire / paces nonzero
  slots. A "direct fire-loop period" tighter than the banked wall-clock spin
  bands does not exist to be lifted.
- TICK LAW: fn 0x53d84 `inc [0xa2044]; ret` is the SOLE increment site (whole-
  image u32 scan; sole pointer 0x8b35c in callback table {0x6cec0,0x53d84,
  0x650ec}; zero-reset 0x545af at run init). Installer 0x74b36 registers the
  table via extender service 0x66241 (param 0x600, thunk 0x78cfd->0x7c3a4) —
  NO rate literal at the install site (extender-config side).
- TICK RATE MEASURED 94.7 +-0.3 ticks/s (bank-play-20261111 ring saves,
  pointer-law read of DAT_000a2044 vs 10.009 s autosave mtimes;
  scripts/tPF12_tick_census.py, work/r1/tPF12_tick_census.out; second run dir
  91.5/s). NOT 18.2 Hz, NOT 1000 Hz.
- FPS-DUDE METER (fn 0x55020, string ds:0x895ec verbatim): sprintfs
  1000/(ticks per 10 calls) — the vendors' own overlay displayed the
  main-loop rate, i.e. the loop rate was machine-dependent BY DESIGN and
  actively watched. Meter state words rest at 0 in 100/100 saves (counter
  resets after sampling, 0x55068) — expected, not producer-absence.
- CONSEQUENCE: Camera3d::kFireLoopMs=34 / ResCam::kPumpMs=34 stand as the
  port's rate MATCHING the observed vendor feel (S28-X3 direct 28-33 fires/s
  + S30-X5 29.25+-0.5/s both contain 34), explicitly NOT a lifted constant.
  TPF7-D CLOSED with this negative; a tighter capture (>29 Hz yaw sampling)
  is only worth queuing behind a landed feel complaint (TPF7-C).

## 16. tPF-7a RELEASE-PARAM LAW + PRESS-TABLE CORRECTION (2026-11-26)
Closes the S10 seam TPF7-A (per-msg release-mask split). Full working log
docs/re/_wip_tPF7a.md P1-P6. Headlines:
- THE SPLIT IS A PARAM, NOT AN ID: reswin's only release producer is msg
  0x38 (sole `mov ecx,0x38` in the image, 0x47c67 — the press tail
  0x47c48); ids 56/57/58 in windows.txt belong to COSMOSWnd buttons
  (CENTERHOLO/TOGLANES/TOGSHIPS ln336/354/390; msg-id space is per-window,
  do not conflate — same trap as the tPF-7 pump 0x3a-vs-0x3b note). The
  press arms msg 0x38 with queued PARAM = 1 after a MOVE press (msg 52/53)
  and ebp VERBATIM = 4 after a ROT press (0x47c54 `mov eax,ebp` precedes
  the 0x34/0x35 cmps; the earlier "(? 1 : 0)" phrasing mis-stated the
  else-value).
- DISPATCH VERBATIM CHAIN (the seam's ebp-role question): queue writer
  0x5669c stores param at slot+0xa; one-shot walker 0x56798 leg-1 loads
  `mov ecx,[slot+0xa]` (0x5683d) and calls 0x56ca4, which does `mov ebx,
  ecx` and invokes the widget vtable [w+0xa7]+8; handler entry 0x47614
  `mov ebp,ebx`. => ebp == queued param verbatim, so 0x47d3b's
  `latch &= ~ebp` masks ~1 (MOVE GATE bit0) or ~4 (ROT GATE bit2) and the
  DIRECTION bit survives the release. Walker guard banked: leg-1 needs
  (filter&mask)!=0 where mask bit0 = (grab word 0x484dc == -1) — the
  queued release fires only while no widget holds the mouse grab.
- PRESS-TABLE DEFECT FOUND + FIXED (the iteration's real prize): the
  exhaustive vendor-model pin caught the shipped pressPair having the two
  pairs' (1,1)-state legs SWAPPED. Raw immediates (own hexdump
  _wip_tPF7a P4): pair A legs (msg 50/52) `and 0xf7`/`and 0xfd` clear DIR
  => (1,1)->(1,0) FLIP; pair B legs (msg 51/53) `and 0xfb`/`and 0xfe`
  clear GATE => (1,1)->(0,1) DEAD. The old table had A(1,1)->DEAD,
  B(1,1)->(1,0) — a MISREAD inherited from _wip_tPF7 P2 line 76
  contradicting its own line 72/73, and pinned wrongly by
  test_researchgeom_trsvc (corrected in place). Vendor feel: RIGHT/DOWN
  press twice KILLS motion; LEFT/UP press twice FLIPS direction.
- EQUIVALENCE (why pair-clear release stays): gate-clear (vendor) and the
  port's pair-clear are indistinguishable to every consumer — the pump
  tests the gate bit FIRST (0x47c8e/0x47cd6 je-skip) and every press leg
  with gate clear re-normalises dir. Exhaustive pin: 256 raw latch bytes
  x 6^4 op sequences, zero mismatches (test_releaseparam_tpf7a).
- SHIP + PINS: pressPair corrected (researchview.cpp:279), comments cited
  (.h), test_releaseparam_tpf7a x3 added (param law, exhaustive
  equivalence, press-leg fidelity), test_researchgeom latch pins
  re-anchored; suite 595->598/0/0. MUTATION 2/2 CAUGHT (M1 old swapped
  table: 10 fails; M2 release-pair swap: 27). WITNESS tPF7_witness.sh
  VERDICT PASS post-fix (hold 60 re-logs/4.76 s, freeze-after-release 1,
  no sticky latch).

## 17. tRS-SC SCROLL LAW — [win+0xe3] IS CAMERA POSITION Y (2026-11-27,
D32-L4 "the up/down buttons on the research screen are supposed to scroll up
and down, not zoom in and out"). Working log docs/re/_wip_tRS-SC.md P0-P4.

(a) NO SEPARATE SCROLL MSG EXISTS (the assignment's honest-negative branch
was NOT taken — the msg tree says more): the reswin handler dispatch tree
0x47aa1..0x47b41 was read EXHAUSTIVELY. Arms: 0xc/0xd scale the pump
multiplier GLOBAL f32[0x9f108] (guards qword[0x24fc]/f32[0x850a0]);
0x21/0x2e/0x46 are debug owned/studied editors; 0x47 -> 0x47a53 writes
[win+0xe3]=-100.0; 0x48-0x4f,0x51 -> 0x47a7a writes [win+0xe3]=1e15
(0x49742400) — a scroll-to-start/scroll-to-end idiom; the press arms are
msg 50..53 (0x32-0x35). The hotkey dispatcher 0x54d18 (key word [0x484c4],
tree read in full) has NO reswin leg at all. So the buttons the user
pressed ARE msg 52/53 and the vendor's scroll IS the move-pair pump.

(b) FIELD-ROLE CORRECTION (the defect): the camera struct base is win+0xab
(0x470fe lea eax,[ebp+0xab] -> 0x203b8); the POSITION triplet is cam+0x34
== win+0xdf/0xe3/0xe7 (0x20414 negates it into the affine translation
t=-pos). INIT 0x4710e-0x47123: mov [eax],0 / [eax+4],0 / [eax+8],0xc3160000
=> x=0, y=0, z=-150.0 — the -150 immediate lands at win+0xe7, NOT +0xe3.
The move-pair pump leg 0x47cd0..0x47d12 fadds +-1.0*[0x9f108] into +0xe3 =
POSITION Y; win+0xe7 has ZERO write sites in the entire reswin asm window
(grep census work/tRS_reswin_fn.asm). The tree is a helix along world Y
(Y=30k+15(i&1), X/Z radius <=23), so the pump SLIDES the display along the
helix axis — a list scroll — while the port's old posZ dolly changed DEPTH
= zoom. Port fix: ResCam gains posY (rest 0.0); tick pumps posY; the
projection vY = world.y - cam.posY (0x53374 consumes the affine output
verbatim; centres 240/235 unchanged, research.md S8d).

(c) PER-PAINT CLAMP LAW (newly found, previously unported): draw fn 0x47eac
block 0x47ef1..0x47fc3 — min=max=worldY(row 0) (win+0x147 = first record's
+4; world array win+0x143 stride 0xc, INIT 0x4716b..0x471e3 writes it from
the generator); loop every row PASSING THE 0x46d3c DRAW SCOPE (0x47f40)
tightening min/max; then posY=clamp(posY,min,max) (0x47f89: below-min ->
min, above-max -> max, mov [ebp+0xe3]) BEFORE 0x53374 writes the words the
hit sub consumes. SEED law: min/max start from row 0's Y whether or not row
0 passes scope (stale-seed clamp, ported faithfully). Port: resClampPosY
(researchview.cpp) called at the ui.cpp paint site before projecting.
Corroboration: the 1e15/-100.0 hotkey writes only make sense against this
clamp (they saturate it to the ends).

(d) SHIP + PINS + MUTATIONS + WITNESS: press/release law UNCHANGED (tPF-7
hold semantics intact); pins test_resscroll_tRS_SC x4 (field roles,
slide-not-scale per-row z2 invariance, clamp law incl seed + scope, paint
wiring source-pin) + three existing tests re-anchored (t419 dolly block,
trsvc dolly block, tpf7 move-pair block, tpf7a equivalence uses posY);
suite 627->631/0/0. MUTATIONS scripts/tRS_SC_mutate.sh M1-M4 ALL CAUGHT
(M1 posZ-dolly revert=18 fails, M2 clamp neutered=7, M3 paint wiring
commented=2, M4 vY drops posY=17), restore md5-ok x4. WITNESS
scripts/tRS_SC_witness.sh rc=0 seed 5: RESMOVEDOWN hold 2 s -> row 0's
centre 64,240 -> 64,112 (15 pump lines, monotone UP-slide, X CONSTANT 64
throughout), freeze 0 lines after clickup. The vendor feel: the display
slides down the helix revealing later columns; nothing scales. TRAP: at
game start the frontier is the depth-0 ring (Y=0), so posY=0 sits AT the
clamp bound and BOTH buttons are legitimately inert until techs are owned
— witnesses must hold RESMOVEDOWN: at posY=0 the UP pair is
clamped at min (row-0 seed) and legitimately inert, while DOWN
travels to the frontier's top Y (fresh game: depth-0 rows Y in {0,15} ->
~100 px of slide, matching the witness 128 px).

## 18. tSYSSCR-11 (2026-12-03) — THE TWO OWNED-MASK BYTES: KNOWN vs SEEN (OQ-016 residue (1) census)
Zero-capture census over 4478 decoded saves (scripts/tSYSSCR11_maskcensus.py;
samples tSYSSCR11b/c/d/e/h; pointer law member = B + 0x82bb0 + X, turn word
via the H-map law B + 0x254e10 - 0x1bf450 — the data-segment law reads 0
there, banked pitfall). Full working notes docs/re/_wip_tSYSSCR11.md.

F1 OFFSET IDENTITY (resolves the three-way doc discrepancy): the cheat body
0x47828 read `mov ch,[eax+0x7478e]` + post-increment write
`mov [eax+0x74743],ch` (= 0x74743+0x4b*(i+1)) and the legality reader 0x46d73
`mov eax,[esi+0x4b*i+0x47]; sar 0x18` (esi=0x74744) all land on the SAME
byte 0x7478e + 0x4b*i = rec+0x4a. t326's offset was right; the "three
offsets" scare was the post-increment spelling.

F2 TWO BYTES, TWO SEMANTICS. rec+0x4a (0x7478e+0x4b*i) = KNOWN: read by
every gameplay gate (legality 0x46d3c@0x46d73, AI picker 0x4004f, gizmo/gift
gates 0x3f54b/0x3fa99/0x3fb9b/0x4a4a9/0x4dcff, steal counter 0x43f12, disk
fill 0x481ba). rec+0x4b (0x7478f+0x4b*i) = SEEN-BY-RACE: EXACTLY ONE reader
in the image, 0x4843d `mov eax,[eax+0x7478c]; sar 0x18` -> ring frame 3 at
0x48452. WRITERS: both set at research completion 0x46c4d/0x46c5d and free-
tech grant 0x46f5f/0x46f64; A ONLY set by StealResearch 0x43f3c (gate 0x43f26
holders>=2) and the debug-gated bodies 0x4785f/0x478f7 (gate
`cmp DWORD ds:0x10ba0,0; je skip` — flag MEASURED 0 in 266/277 ordinary
saves, 0xffffffff only in bank-t261/dbg debug saves; read via the
data-segment law). B is CLEARED for the LOCAL race only (ds:0x7458e) across
ALL rows by the research-window msg arm 0x47d7f (`cmp dx,2/jbe 0x47721`) ->
loop 0x47749..0x47759 (and ~(1<<race) over count-word rows) — UNGATED. =>
0x4b is the "NEW technology" badge: set at acquisition, wiped when the
research window handles msg 2 (tSYSSCR-12 CORRECTION: msg 2 ONLY — the
0x47624 dispatch `cmp dx,6/jb 0x47d7f` feeds 0x47d7f's `cmp dx,2/jbe
0x47721`, so msg==2 enters the clear loop and msg==3 routes to the 0x47aa1
sub-dispatch; msg 2 = the WINDOW-HIDE message: fn 0x30f40 msg>5 arm sends
it to children behind the visibility-flag gate 0x30f71, and RESWIN's own
msg-1 arm 0x47679 is the lib-load INIT — clear-on-HIDE, NOT on-open; the
t252 capture shows a k3 badge WHILE the window is open, which open-clear
could never show). MEASURED population asymmetry (255-317
games): B STRICT SUBSET OF A (0 B-only bits everywhere); AI races B==A
EXACTLY (r2 4711/4711, r3 3142/3142; r1 4866/4886 — the 20 exceptions ALL
inside the steal gate holders>=2 set); local race A=11115 vs B=12 (6/317
saves carry race-0 B=2 = freshly acquired, window not since opened; onset
witness bank-t261-final-1150 t1136 row 58 'Snooping' A+B co-set with target
word already 0xffff = the grant signature).

F3 CORRECTION to S8(b)/S13: ring frame 3 is keyed on the SEEN byte (dword
0x7478c top byte), NOT "the SAME owned-mask field" — at 0x4843d the read is
[eax+0x7478c] (rec+0x4b) while the owned test at 0x4841d reads [eax+0x7478b]
(rec+0x4a). Frame esi chain verbatim 0x483fa..0x48470: 1 default; 0 iff
row==studied([esp+0x134] <- 0x48141) AND NOT owned; 3 iff SEEN byte bit;
2 hover override LAST. SIBLING CORRECTION (0x46d3c return value, banked
wrong in S7 as "already-owned -> FALSE"): VERBATIM 0x46d81 mov ebp,0xffff
ffff / 0x46d86 test mask,bit / 0x46d88 je (not-owned -> prereq loop) /
0x46d8a jmp 0x46dd5 returns ebp — OWNED -> TRUE (0xffffffff); not-owned +
all prereqs owned -> TRUE; missing prereq -> 0. So 0x46d3c = OWNED-OR-LEGAL.
Consequences: (a) the S7/S8(e) drawn-set wording "only rows passing 0x46d3c
= frontier" is right in EXTENT (drawn = owned ∪ frontier = complement of
blocked; port ui.cpp "Blocked rows are NOT DRAWN" matches) but the function
itself is not a frontier predicate; commit-time rejection of owned rows is
the SEPARATE OWNED gate 0x47718 (port setStudy matches behaviourally);
(b) frame 3 (SEEN) is therefore reachable ON OWNED rows — but every owned
local-race row has B CLEARED whenever the research window proc handles msg
2 (arm 0x47d7f `cmp dx,2; jb 0x47e44; jbe 0x47721` -> clear-all-B loop
0x47749..0x4776a, then invalidate calls 0x336b4 + 0x56434(0x41=client rect)
and RET — the arm does NOT fall through to the dx<=7 select arm 0x47797;
msg 2 = WINDOW HIDE per the 0x30f40/0x3cb00 parent->child hide-propagation
pair, tSYSSCR-12 F1b), so the STEADY-STATE tree draws owned rows
with frame 1 (k1 dim blue-grey) and frame 3 (k3 warm red-brown) shows ONLY
rows acquired since the window was last touched = a NEW badge. Weak capture
corroboration: work/screens/t252/research_open_game.png field crop has ONE
k3-family cluster (~43 px within tol 60, bbox x233..284 y111..164) while
k1-family pixels are widespread — one NEW node, not one red ring per owned
row. [inferred] the cluster is a frame-3 node (palette collision possible);
pixel-level node attribution needs the tPR-U composite workflow.
PORT CONSEQUENCE (named tSYSSCR-11, LANDED tSYSSCR-12 — see S19): rewrite
resNodeFrame(row,studied,owned,hover) mapped owned->3; the vendor maps
SEEN->3 with SEEN cleared on window HIDE. The port therefore painted k3 on
every owned node where the vendor paints k1 except for just-acquired rows.
Fix shape (offline-portable): per-row NEW flag in the port's research model
(set at research completion / grant / steal — the three A+B or A-only
writers; cleared on research-screen input event), resNodeFrame keys frame 3
on it; pins test_hoverselect_tpf10.cpp frame-colour pins stay valid (they
pin colours, not the state mapping). OQ-SYSSCR seam list + STATE NEXT ACTION.

F4 CENSUS VERDICTS (OQ-016 residue (1) "does the port's known-tech seeding
need the field"): NO. (i) count word == 66 in 4478/4478 saves; variant rows
66..99 mask bytes ZERO in 4478/4478 (widens 6c from 27x13 slots to the whole
corpus); (ii) BOOT LAW: 872 saves at turn<=1 have the mask ALL ZERO for
every race — the port's zero-seed (campaign.cpp tPF-8 block) is
measured-correct at corpus scale (tPF8 had 72); (iii) monotonicity: ZERO bit
re-clears across 317 multi-save runs (A never unset outside the debug
bodies); (iv) prereq strict-AND over the full 4478-save census: 31,130
violations / 377,169 checks (8.25%), 15 distinct (row,pre,race) triples on
rows [30,39,46,49,50,55,56,58,62,64] races {0,2} — ALL
explained by the two prereq-free grant writers (free-tech FUN_00046e84 per
aicode.md t203 S1, StealResearch 0x43eec), which the port already
reproduces prereq-free (campaign.cpp:2305/:2404); the mask is the legality
INPUT, not a legality invariant; (v) the port models A as ownedTech[o][t]
— the right byte (every gate reads A). No port change for seeding; the only
delta is the F3 display seam.

## 19. tSYSSCR-12 (2026-12-03) — S6 SEEN-BADGE SEAM PORTED (frame 3 = SEEN byte, cleared on window HIDE)
S18's named port delta is LANDED. The law re-verified in bytes this session
(_wip_tSYSSCR12 F1-F3) plus one CORRECTION (F1b): the clear arm 0x47721
runs on msg 2 ONLY (0x47624 dispatch: msg<=6 -> 0x477e4, msg 3 -> 0x47aa1
sub-dispatch), and msg 2 is the WINDOW-HIDE message — fn 0x30f40's msg>5
arm sends msg 2 to the child window behind the visibility-flag gate
(0x30f71), fn 0x3cb00 (data-ref 0x889bc) forwards msg 6 -> child msg 2 /
msg 7 -> child msg 1 = the show/hide propagation pair; RESWIN's own msg-1
arm 0x47679 is the lib-load INIT and msg-7 arm 0x47797 the child-create/
SHOW arm. The badge is therefore visible from acquisition until the player
LEAVES the research screen (the t252 capture shows a k3 badge while the
window is open — clear-on-open could never show it).
PORT (all landed + pinned): Campaign::seenTech_ (rec+0x4b analog, zero-seed
per the 872/872 BOOT LAW); writers = researchPhase completion + freeTech-
GrantFor set BOTH bytes (0x46c4d+0x46c5d / 0x46f55+0x46f64), StealResearch
stays A-ONLY (0x43f3c); clearSeenTechFor(owner) = msg-2 clear-all arm, fired
from the ui
loop on the research->away TRANSITION EDGE (level-triggered would wipe
badges acquired while away — completions land on the map screen);
TechNode.seen + resNodeFrame(row,studied,owned,seen,hover) frame chain
verbatim 0x483fa..0x48470 (0-leg = studied AND NOT owned — 0x4842c jumps
PAST the 0-set when owned, so studied+owned+unseen = frame 1; 3 iff seen,
ungated; 2 hover LAST). PINS test_seenbadge_tsysscr12.cpp x4 + the two
existing frame-pin tables corrected (owned steady-state 3->1); SUITE 741/0.
MUTATION 5/5 CAUGHT (tSYSSCR12_mutate.sh: pre-fix owned->3 law, ui arg
swap-back, edge-guard dropped, completion writer dropped, clear-body
inverted; restore md5-verified). WITNESS tSYSSCR12_witness.sh PASS
(--dbg-seen-tech hook + change-only "ui research badges/badgepos" log):
open with badge row 0 -> warm k3 family 487 px at the badge centre; Escape
(hide edge) + reopen -> badge line EMPTY, warm->blue transition 349 px,
k1 dim ring back. MUTATE-SCRIPT TRAP re-hit (tSYSSCR7c law): an inline
function lives in the .h — patch the file that HOLDS the body or the
assert fails silently and the run reports the unmutated build.

## 20. tSYSSCR-15 (2026-12-04) — RESEARCH-WITNESS FIXTURE LAW: CLICK THE ADVERTISED CENTRE, NEVER A STATIC GRID

The pre-tRS-V1c fixture click law in scripts/t408_research_witness.sh
(y=76, x=40+d*96, d=0..6 — the retired 2D derived grid) is DEAD: the tree is
the 3D projection (researchNodeScreen via 0x53324/0x53374 + ResCam), so no
static coordinate is legal. The fixture failed 'no study line' at HEAD with
the PRODUCT FINE (measured tSYSSCR-15: app alive, research open, zero hits —
diagnosis before fix, per the assignment).

FIXTURE LAW (both t408 and t419 fixed identically): read the product's own
advertisement line
    "ui research center <row> <x> <y> available|offframe"
(ui.cpp: FIRST Available node whose centre is inside the RESWIN clip rect
7..476 x 46..472, re-logged on camera/state CHANGE) and click (x,y); on
'offframe' nudge with RESMOVE-DOWN (578,465) until a centre is advertised.
The fixture follows the product instead of re-deriving the projection.
MEASURED seed 5: advertised (64,240) row 0 -> click -> 'ui research study
Orbital Structures'.

SECOND ROT ROOT (independent of the layout): the script's pan assertion
grepped 'ui research pan' — a signature that NEVER EXISTED in the product
(git log -S 'ui research pan' hits only the script; the pan buttons log
'ui research latch R M' per the t416 latch law, ui.cpp ResHit latch printf).
Fixed to 'ui research latch'.

WITNESS HEALTH LAW (generalises): a witness fixture must consume the
product's advertised coordinates/log signatures, never re-derive geometry or
invent grep strings — re-derived geometry rots silently the day the layout
law is upgraded, and gate.sh does not run these scripts. t419 carried the
same dead scan (fixed in the same pass; VERDICT PASS re-run).

## 21. tRES2-2 (2026-12-06) — TREE CONNECTOR-LINE LAW: THE PROJECTED WORD IS
## SIGNED, AND THE EDGE GATE IS DRAW-SCOPE ONLY (D43 research item 2)
User law: "when scrolling down, the lines to the previous technologies
disappear (they should stay as the previous circles scroll off the screen),
and it often draws extraneous lines going straight down that connect to the
top of the circle." Working record docs/re/_wip_tRES22.md T1..T5 (raw
capstone dumps work/tRES22_edge.asm, tRES22_proj.asm, tRES22_line.asm via
scripts/t442_disasm.py; stack-slot normaliser scripts/tRES22_stacknorm.py).

(a) EDGE DRAW (draw fn 0x47eac, edge loop 0x48275..0x48383): one line per
    prereq byte (0xff-terminated, <=5), GATE = 0x46d3c on the PREREQ ROW ONLY
    (0x48298; illegal -> 0x482ec skip-and-continue) inside the outer loop's
    own 0x46d3c gate (0x48566). THERE IS NO ON-SCREEN VISIBILITY GATE on
    either endpoint — an ancestor scrolled above the window STILL gets its
    line. Endpoints 0x48327..0x48367: (this.x, this.y-27) -> (prereq.x,
    prereq.y+27) (0x48353 sub 0x1b CURRENT / 0x48334 add 0x1b PREREQ — the
    S8-CORRECTION direction confirmed at raw bytes), colour 0x6b - clamp(chop
    (0.25*(0.5*(z_this+z_pre)+posz)),+-3), prereq==hovered word -> 0xf3.
(b) THE PROJECTED WORD IS SIGNED. 0x53374 STORES 16 bits (`mov word[ebx],ax`
    0x533b4 after `add word[ebx],ax` 0x533cb adds the 235/240 centre; args
    VERBATIM focal win+0xd3 / 0xf0 / 0xeb / X-array win+0x5f3 / Y-array
    win+0x6bb, ret 0x14). EVERY consumer reads it back SIGNED: dword load TWO
    BYTES BELOW the word array + `sar 16` (draw path 0x48327/0x4832f and
    0x48337/0x4833f, node blit 0x48496..0x484a5, HIT sub 0x474fd/0x47503 +
    0x47514/0x4751a vs the signed mouse dwords ds:0x484ec/0x484f0). A node
    projected above the window reaches the line primitive as a NEGATIVE
    coordinate (e.g. world Y=0 at posY=100, vZ=150 -> -556), never +64980.
(c) THE LINE PRIMITIVE 0x5bf71 CLIPS PER-PIXEL, NEVER BY SEGMENT. Rect arg =
    the WINDOW STRUCT +4 (caller 0x48369 lea [ebp+4]; [win+4]=surface,
    +8=W, +0xc=H, +0x10.. clip x0,y0,x1,y1 = RESWIN 7,46,476,472 from
    windows.txt). Clamp lo=max(rect,0) (0x5bf94/0x5bfa7), hi=min(rect,W-1/
    H-1) (0x5bfba/0x5bfca); the ONLY reject (0x5bffb, -2) tests the CLAMPED
    RECT against ITSELF (hi<lo) — never the segment; the raw endpoints are
    kept (0x5c006..0x5c015 adds the raw rect origin back) and the rasteriser
    clips per-pixel. THAT is why vendor lines keep running to the window edge
    as circles scroll off.
(d) THE PORT DEFECT (both symptoms, ONE cause): researchview.cpp u16wrap read
    the word UNSIGNED (uint16_t(v&0xffff)) — y=-556 became +64980 — so the
    ancestor end landed far BELOW and the segment ran straight DOWN out of the
    child's top (symptom 2), while the port's invented `!visible` skip on the
    prereq endpoint dropped the line that should run up through the top edge
    (symptom 1). SDL2 2.32.4 RenderDrawLineBresenham pre-clips only against
    the VIEWPORT bbox (SDL_render.c:2852..2872) and rasterises under
    renderer->clip_rect, so passing the signed endpoint reproduces the
    vendor's edge-clipped line exactly under the existing RESWIN clip
    {7,46,470,427}.
(e) PORT: resVendorWord = int16_t(v&0xffff) (store law word, read-back law
    sar 16) at both projection sites; edge gates = legal&&legal via
    resPrereqEdge (0x48566 && 0x48298), NO visibility skip; endpoints from
    resPrereqEdge (0x48353/0x48334 offsets). PINS tests/
    test_researchedge_tres22.cpp x5 (signed word incl. the -556 worked
    example; endpoint/gate law; clip law incl. rect-degeneracy-only reject;
    scrolled-line-survives regression; wiring greps). MUTATION 5/5 CAUGHT
    (scripts/tRES22_mutate.py; M4 note: an added reject clause
    hi<0||lo>479 SURVIVED as a TRUE EQUIVALENT mutant — after the clamps it
    can never fire — replaced by the clamp-removal mutant). Suite 822/0
    (817 baseline + 5; tPF8's wiring pin reseated from the refuted `.visible`
    grep to the measured legal&&legal gate).

## 22. t631-RSSCROLL (2026-12-17) — THE PUMP'S RATE IS THE FIRE-LOOP PASS
## RATE; A TIMER POLLED ON THE PAINT GRID QUANTIZES UP (D-notes Research-3)
The scroll LAW was already the vendor's (S10/S17: press latch 0x47b44..,
release 0x47d3b, pump msg 0x3a interval-0, step +-1.0*[0x9f108] into
win+0xe3). What was wrong was DELIVERY: MEASURED 19.8 pumps/s against the
pinned 34.19 ms law. Cause: the port's pump blocks sit inside the paint
block (ui.cpp tPF6-CPU `if (!paintNow) continue`, 16 ms grid), so a
`now-last >= 34` threshold is only TESTED once per paint pass (~25 ms on the
research screen) and a single tick per gate fires every SECOND pass —
2x25 = 50 >= 34 — quantizing the pinned period up to ~50 ms. The vendor has
no paint grid (fire loop 0x56608, one caller 0x5481e — t631-ADVSPD W4): one
pass = one tick, rate IS the period. The same quantization hit the
cosmos/system-view dials (2 deg/pump t416 F2 -> 39.6 deg/s delivered vs the
58.5 deg/s measured law). FIX (ui.h pumpTicks): catch-up delivery —
n = floor(elapsed/period) ticks, cap 2 (a stall drops the backlog; the
vendor loses stalled motion rather than fast-forwarding), stamp advanced by
n*period so the remainder carries. Constants untouched. POST-FIX 30.4 ms
median gap = 32.9 pumps/s (band 29.25 +-0.5). INSTRUMENT LAW (banked, cost
an iteration): counting change-only log lines over a timed HOLD measures the
resClampPosY travel bound (15 world units at seed 5 turn 0), NOT the rate —
sample line ARRIVAL TIMESTAMPS over an unclamped leg (rotate) instead.
Pins test_pumpcatchup_t631rsscroll.cpp x3, mutation 4/4 (incl. the
sysview-reads-cosmos-stamp mutant this edit introduced mid-flight).
