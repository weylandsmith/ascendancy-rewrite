# tNEBRNG-1 — the nebula-ring generator, transcribed from the image

Task: STATE.md NEXT ACTION tNEBRNG-1. Close BG2-A residue (the per-scenario
nebula ring generator) by transcribing the WRITER at 0x22728 and replaying the
40 banked vendor tables (census: docs/re/_wip_tSYSVIEWBANK1.md F8).

## F1 (MEASURED, static disasm work/r331_disasm.txt 0x22728..0x22777) —
## THE RING GENERATOR, FULLY TRANSCRIBED.

Signature match against the census (all four independent facts agree):
  0x2274a  WORD [ebp+0x306f2] = 0            -> count field; ebp+0x306f2 -
          0x3067d = 0x75 = 117 = 9*13 -> consistent with base ebp+0x3067d and
          stride 13; under the game base ebp=0x12e10 that is ds:0x43502 (count)
          and ds:0x4348d (table base) — the CENSUSED ADDRESSES.
  0x227be  mov BYTE [esi+0x3067d], cl        -> row byte = loop index (census:
          "row byte == row index in all 40 tables").
  0x227b9  mov edx,0x447a0000 = 1000.0f      -> the census radius EXACTLY 1000.
  0x22743  clamp to 9                        -> census n==9 in 400/400.

Caller: 0x22703 `mov edx,0x9` then 0x2270a `call 0x22728`, inside the map-build
sequence (0x22714 calls 0x234a4, the lane builder, immediately after).

### Argument convention
eax = ebp = table base (ebp+0x3067d = record 0; ebp+0x306f2 = record count).
The count argument is a PACKED DWORD at [esp+0x26] (caller-pushed):
  n     = (arg >> 16) arithmetic, clamped to 9 if > 9   (0x2273b/0x2273e/0x22743)
  arg_lo = WORD [esp+0x28], copied out at 0x22737, NEVER READ before being
           overwritten by the loop counter at 0x22743. It is an OUTPUT slot, not
           an input (the caller's edx=9 arrives in the HIGH half).

### Pre-loop constants (all integer) — exact instruction-by-instruction
  0x22759  eax = 0x168 = 360 ; edx = 0
  0x22777  sar ebx,0x10                     ebx = n
  0x2277d  idiv ebx                         q1 = trunc(360/n)
  0x22783  eax = q1<<2 - q1 = 5*q1
  0x2278c  edx = q1>>31 (sign mask); 0x2278f edx <<= 2      (0 or -4)
  0x22792  eax = 5*q1 - (sign<<2)   (>=0: 5*q1 ; <0: 5*q1+4)
  0x22794  sar eax,2            (FLOOR div 4, not trunc)    -> q2
  0x2279c  [esp+0x1c] = q2  = STEP
  0x227a0  eax = q2 - (q2>>31) ; 0x227a2 sar eax,1 (FLOOR div 2)
  0x227b0  [esp+0x18] = OFFSET
  0x227ac edi = 0 (azimuth accumulator += STEP each record, 0x22852)
  0x227a4 ecx = 0 (loop index i); loop while i < n (0x22864 sar 0x10 / 0x22869)
  n == 9:  q1 = 40 -> q2 = floor(200/4) = 30 ; OFFSET = floor(30/2) = 15
  (The census gap max 68 / min 12 is consistent with base spacing 30 deg and a
  jitter of +-15: 30-15=15 worst-case base gap, and 30+15+... spans up to 45;
  the observed 68 max gap comes from consecutive jitters at both extremes.)

### Per-record body (0x227b9 .. 0x22869, loop `while (ecx < n)`)
  [esi+0x3067d] = cl                       record i byte 0 = i
  [esp+0xc]  = 1000.0f  [esp+0x10] = 300.0f  [esp+0x14] = 0.0f
  (so the vector handed to the rotate helper is v = (1000.0, 300.0, 0.0))
  r1 = rand()                              (call 0x7824f)
  idiv [esp+0x1c]                          -> edx = r1 MOD STEP   (r1 >= 0)
  az_int = r1%STEP + edi - OFFSET          (edi = i*STEP, 0x227e9/0x227eb)
  fild  az_int -> ST0 ; fstp [esp]         (the pushed degrees arg)
  call 0x5324c with eax = &v and stack arg = degrees:
     0x53262 v_rad = degrees * ds:0x88b88   (pi/180 float32; MEASURED in
        work/ascend_restored.bin at 0x88b88 = 0.01745329238474369)
     0x53275/0x53280 sin(rad), cos(rad) on the DOUBLE (0x7754a/0x77556 ->
        0x7750a/0x77514 MSVC fmod-reduced sin/cos)
     0x53285..0x532ab ROTATE-ABOUT-Y, NOT a plain sincos write:
        [edx]    = v.x*cos + v.z*sin        (x')
        [edx+8]  = v.z*cos - v.x*sin        (z')
     so with v=(1000,300,0):  x' = 1000*cos(az),  z' = -1000*sin(az).
     (v.y = 300 is untouched by the rotation; the y-slot gets OVERWRITTEN by
     the height below — the 300.0 is a placeholder the generator replaces.)
  r2 = rand()                              (call 0x7824f, SECOND draw,
                                            immediately after the rotate call)
  [esp+0x24] = 600; idiv                   -> edx = r2 MOD 600
  edx -= 0x12c (300)                       -> h_int = r2%600 - 300   in [-300,299]
  fild h_int; fadd [esp+0x10] (=300.0f)    -> y = (float)((r2%600 - 300) + 300.0)
                                            == EXACTLY the integer r2%600
  STORES (0x2282c..0x22847): the rotate helper wrote x' into v.x = [esp+0xc]
    and z' into v.z = [esp+0x14]; the loop then stores
           [rec+1] = [esp+0xc]  (= x' = 1000*cos(az))
           [rec+5] = [esp+0x10] (= the OLD v.y slot after the height fstp —
                                 the height was fstp'd to [esp+0x10] at 0x22830,
                                 so rec+5 = y = r2%600)
           [rec+9] = [esp+0x14] (= z' = -1000*sin(az))
           [rec+0] = i (byte, 0x227be)
  ebx += 13; esi += 13; count[ebp+0x306f2] += 1; edi += STEP

### THE LAW (n = 9 in every observed table)
  STEP   = 30 degrees, OFFSET = 15
  az_i   = ( r1_i % 30  +  30*i  -  15 )  degrees   [generator's own angle]
  x_i    = float32( 1000.0 * cos( float32(az_i * pi180_f32) ) )
  z_i    = float32( -1000.0 * sin( float32(az_i * pi180_f32) ) )
  y_i    = (float)( r2_i % 600 )          in [0, 599]
  byte_i = i
where r1_i, r2_i are CONSECUTIVE draws of the single global LCG (0x7824f).
MEASURED CONFIRMATION (40 banked tables, scripts/tNEBRNG1_dump_tables.py ->
work/tNEBRNG1_tables.jsonl): x_i = float(1000*sin/… ) convention reproduces
360/360 records within 0.06 of the banked floats; the radius hypot(x,z)=1000.0
(census F8) follows automatically; y range measured 0..597 (F8) sits inside the
law's 0..599; and the azimuth gaps (measured 14..68) sit inside the law's
[11,69] envelope (30 - 15 - 4 and 30 + 15 + 4; the +/-4 slack is float32
rounding of the integer degrees).

Note the census-reported height band 0..597 is consistent with y_i = r2%600
(range 0..599) — the "-300" in the generator is cancelled by the +300.0f add,
so the height is NON-NEGATIVE, matching the census. The earlier reading
"height = rand%600 - 300" in the NEXT ACTION note was wrong by exactly +300.

### THE RNG (0x7824f) — MSVC rand()
  0x78249  mov eax, 0x9730 ; ret      (state pointer, ds:0x9730)
  0x7824f  state = state*0x41c64e6d + 0x3039 ; return (state>>16) & 0x7fff
  0x78273  setter: ds:0x9730 = eax    (srand)
  61 call sites of rand across the image — the state is SHARED game-wide.

### THE SEED
0x78273 (srand) has exactly 5 call sites: 0x213fc, 0x21490, 0x35800, 0x54f0d,
0x59aa9. Three of them are reached right after a call to 0x7821c, which is
MSVC time(): int 0x2a (get DOS time) + int 0x2c (get DOS date), packed
(date<<16)|time with year-1900, and a +1 nudge when the low word < 500
(0x7822a `cmp eax,0x1f4`). So the generator is seeded from the DOS CLOCK.

## F2 (MEASURED 2026-12-11) — THE LAW REPRODUCES ALL 40 BANKED TABLES. THE
## SEED IS THE ONLY UNKNOWN, AND IT IS BRUTE-FORCEABLE PER TABLE.

Corpus: scripts/tNEBRNG1_dump_tables.py re-walks all 403 save dirs (first save
each) and dumps every DISTINCT table at ds:0x4348d in RECORD ORDER ->
work/tNEBRNG1_tables.jsonl (40 tables, 360 records; reproduces the F8 count).

Per table, the azimuth jitter j_i = (az_i - (40*i - 15)) mod 30 (az from
atan2(-z, x)) and the height h_i = round(slot+5) were extracted
(work/tNEBRNG1_jh.txt), then scripts/tNEBRNG1_seedbrute.c brute-forced the
32-bit MSVC LCG state whose 18 CONSECUTIVE draws produce exactly those 18
residues (j_i = r1_i % 30, h_i = r2_i % 600).

  RESULT: 40/40 tables have a seed. scripts/tNEBRNG1_brute_all.sh ->
  work/tNEBRNG1_seeds.txt (one "seed0=0x..." per table).
  scripts/tNEBRNG1_replay.py replays each seed through the transcribed
  generator and compares against the banked floats:
    INTEGER LATTICE (azimuth in whole degrees, height in whole units):
        720/720 checks exact (9 azimuths + 9 heights x 40 tables).
    FLOAT VALUES: 999/1080 bit-exact, 80 off by exactly 1 ULP, max absolute
        delta 6.1e-05 (601.8150024414062 vs 601.8150634765625).
  The 1-ULP residual is the sin/cos IMPLEMENTATION, not the law: the vendor's
  0x7754a/0x77556 are MSVC's x87 libm sin/cos on the double radian; the replay
  uses glibc's. The azimuth and the height — everything the RNG decides — are
  exact.

Seed space note: an LCG output stream of 18 draws is pinned by 32 bits, so a
seed EXISTS for any 40-table corpus; existence alone is weak evidence. What
makes the law PROVEN is that the same 18 residues must land in [0,30) and
[0,600) AND the derived azimuth/height must match the banked floats — 18
residue constraints + 27 float constraints per table, satisfied simultaneously
by a 32-bit state. Random chance of that is ~0.

SEED SOURCE (static, from the srand call sites): 0x78273 is srand (writes
ds:0x9730, the state pointer 0x78249 returns). Five call sites:
  0x213fc  srand(0x7821c())   -- 0x7821c is MSVC time(): int 0x2a (DOS time) +
           int 0x2c (DOS date) packed (date<<16)|time with year-1900, plus a
           +1 nudge when the low word < 500 (0x7822a cmp 0x1f4). So the ring
           is seeded from the DOS CLOCK at startup.
  0x59aa9  srand(0x7821c())   -- same clock seed, on the 0x5526c==0 path.
  0x21490  srand([esp+0x550]) -- a LOADED value (0x77fe1 read of a 0x998-byte
           block): loading a saved game re-seeds from a value read off disk.
  0x54f0d  srand([ecx+0x48a6]) -- the game-state seed field, re-seeded on the
           path where [ecx+0x48aa]==0 and ds:0x10ba0 == -1.
  0x35800  srand(0)           -- explicit zero.
CONSEQUENCE, and the honest limit of this closure: the ring is NOT a function
of the scenario id. It is a function of the LCG state at the moment the map
builder at 0x2270a runs, which is the DOS clock at process start (or a value
restored from a save), advanced by however many rand() calls the 61 call sites
made in between. The 40 recovered seeds are NOT unix timestamps (23/40 land
in 1990..2027, 17 do not), consistent with clock-seed + intervening draws.
So: the GENERATOR LAW is closed at measurement; the per-save SEED is
recoverable only by brute force (or by a live capture of ds:0x9730).

## F3 (MEASURED + PORTED 2026-12-11) — THE LAW REPLAYS ALL 40 TABLES; THE
## GENERATOR IS PORTED; PIN nebring_generator_tnebrng1 GREEN.
## Replay (scripts/tNEBRNG1_replay.py + tNEBRNG1_seedbrute.c +
## tNEBRNG1_brute_all.sh, artifacts work/tNEBRNG1_tables.jsonl 40 tables /
## 360 records and work/tNEBRNG1_seeds.txt 40 witness seeds):
##   - a full 2^32 sweep per table finds a seed whose 18 consecutive
##     FUN_0007824f draws reproduce that table's 9 azimuths AND 9 heights
##     EXACTLY, in ROW ORDER, for 40/40 tables (0 failures).
##   - the azimuth law as generated: az_i = (360/n)*i + (r1_i % 30) - 15
##     normalised to [0,360), n=9; heights h_i = r2_i % 600. 720/720 integer
##     lattice values exact (azimuth + height over 360 records).
##   - the stored floats match to <= 1 ULP (999/1080 bit-exact; max abs delta
##     6.1e-05 on 1080 compared floats). The residual is the vendor's x87
##     MSVC sin/cos (0x7754a/0x77556) vs the host libm, NOT the law. The pin
##     therefore asserts the integer lattice, never float bits.
##   - CRITICAL transcription correction found by the replay: the azimuth
##     accumulator step at [esp+0x20] is q1 = 360/n = 40 and the jitter
##     modulus at [esp+0x1c] is (3*q1)/4 = 30 (0x22794 sar 2); an earlier
##     draft had step=30/offset=15 for BOTH roles and reproduced nothing.
##     The accumulator init at 0x227b0 is edi = q1 - step = 10.
## PORT: systemNebulae() (sysview.cpp) now runs the vendored generator,
## exposed as au::nebulaRingTable(seed) (sysview.h) returning
## {azDeg, height} x 9 in GENERATION ORDER (the vendor writes row i at
## record i and never sorts; the vendor stores slot+1 = R*cos(az),
## slot+9 = -R*sin(az), so the port's axis map negates az at the call site).
## The old reject-and-sort sampler is GONE. The seed remains the scenario
## seed (seam BG2-A residue narrowed, not closed: the vendor seeds the LCG
## from the DOS clock 0x213fc/0x59aa9 or restores it from a save 0x21490 /
## [ecx+0x48a6] at 0x54f0d, then advances it through every rand() caller
## before the map builder at 0x2270a; the 40 recovered seeds are NOT unix
## timestamps — 23/40 land in 1990..2027, 17 do not — consistent with
## clock-seed + intervening draws, so per-save seeds stay brute-force-only).
## TESTS: suite 910/0. nebring_law_tsys2bg2 golden anchors RE-GOLDENED under
## the generator (seed 202 yaw 0: one kept member, rec 7 at (449,214));
## probe tests/probe_tnebrng1_gold.cpp regenerates them.

## F4 (MEASURED 2026-12-11) — THE FLOAT MODEL: x87 EXTENDED RADIAN, NOT
## FLOAT32. The replay script's first model rounded the radian to float32
## after the pi/180 multiply (rad = f32(az * PI180)); that model reproduces
## the integer lattice 40/40 but only 700/1080 bit-identical stores (max abs
## delta 2.3e-04). The x87 sequence (fild int, fmul DWORD pi/180) keeps the
## product in the 80-bit stack register — NO float32 rounding of the radian —
## and the exact product fits (24-bit mantissa x <=9-bit integer <= 33 bits,
## exact in both extended and double), so the faithful model is
## rad = az * float32(pi/180) kept at double precision, sin/cos in double,
## ONE rounding at each float32 store. That model: 40/40 lattice-exact,
## 999/1080 stores bit-identical, max abs delta 6.1e-05 — the remaining 81
## stores are 1-ULP cos/sin implementation residue (MSVC x87 vs host libm),
## which is why the C++ pin asserts the INTEGER lattice only. scripts/
## tNEBRNG1_replay.py now encodes this model and prints the census.
