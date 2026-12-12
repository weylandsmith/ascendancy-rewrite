# tNEBRNG-2 — WHERE DOES THE NEBULA-RING SEED COME FROM?
Parent seam: BG2-A (docs/OPEN-QUESTIONS.md OQ-SYSSCR). Generator law closed by
tNEBRNG-1 (docs/re/_wip_tNEBRNG1.md F1-F3): 0x22728 replayed bit-class-exact on
40/40 banked tables via brute-forced seeds (work/tNEBRNG1_seeds.txt, 40 rows).
Remaining question: is the seed PERSISTED anywhere the port could read, or is it
the DOS clock?

Assignment premise (STATE.md tNEBRNG-2): "[ecx+0x48a6] at 0x54f0d is the
game-state seed field; if the vendor stores the seed there, the 40 witness seeds
must appear at DS 0x176b6 in their own save dirs."

## F1 (MEASURED 2026-12-11, static census of work/r331_disasm.txt) — THE
## +0x48a6 PREMISE IS REFUTED. THE FIELD IS A THREE-VALUED FLAG, NEVER A SEED.
Exhaustive grep of the restored image for every `+0x48a6` displacement
(22 hits total, all listed): the field is WRITTEN at exactly three sites and
every write stores a CONSTANT, never a value loaded from elsewhere:
  0x5454b  mov DWORD PTR [ecx+0x48a6],0x0
  0x5988f  mov DWORD PTR [eax+0x48a6],0xffffffff
  0x598c9  mov DWORD PTR [ecx+0x48a6],0x0
The other 19 hits are READS that compare against 0 or 0xffffffff only
(0x5465b cmp,-1 / 0x547b6 cmp edi / 0x54832 cmp edi / 0x5498a cmp ebx /
0x55fcb cmp,0 / 0x563a5 cmp,-1 / 0x5987c+0x598ac+0x598be cmp,-1 / 0x59965 /
0x59bf8 cmp,-1 / 0x59c82 cmp,-1 / 0x59d67 cmp,-1 / 0x59e0b cmp,0 /
0x54f03 test / 0x54f41 test / 0x54ad4 mov edx). No site stores a timer, a
rand() result, or a loaded value into +0x48a6.
Crucially the site the assignment cited as "the seed store" only READS it:
  0x54f03  mov eax,[ecx+0x48a6]
  0x54f09  test eax,eax
  0x54f0b  jne 0x54f30
  0x54f0d  call 0x78273          ; srand(edx) — edx comes from the CALLER, the
                                 ; field is only the gate deciding WHETHER to
                                 ; re-seed
  0x54f12  mov edx,0x1e          ; (set AFTER the call: it is the argument of
                                 ; the NEXT call, 0x5987c)
So [game+0x48a6] is a mode/initialisation flag in the same neighbourhood as
+0x48aa / +0x48b6 / +0x48ba (0x5988f writes 0xffffffff there too, 0x5454b/
0x5455b/0x54567 zero the group). It is NOT the persisted RNG seed and cross-
checking the 40 witness seeds against DS 0x176b6 could never have closed the
seam. (Corroborates the R-t440 note in docs/REFUTED-ROUTES.md that the
"S3.4 +0x48a6 fields" are not a seed store either.)

## F2 — THE REAL srand() INVENTORY (0x78273 = srand: `mov edx,eax; call 0x78249
## -> eax=0x9730; mov [state],edx`; 0x7824f = rand: s=s*0x41c64e6d+0x3039,
## out=(s>>16)&0x7fff; state is the single global DWORD ds:0x9730, whose ONLY
## writer in the whole image is 0x78249's `mov eax,0x9730` accessor + the srand
## store + the rand store — i.e. there is exactly ONE RNG state, no per-object
## seed).  grep "call 0x78273" = 5 sites in the entire image:
  0x213fc  xor eax,eax; call 0x7821c; call 0x78273   -> srand(TICK/CLOCK)
  0x21490  eax = [esp+0x550] from a 0x998-byte block read; call 0x78273
  0x35800  xor eax,eax; call 0x78273                 -> srand(0)
  0x54f0d  edx from caller, gated by the [ecx+0x48a6] flag (F1)
  0x59aa9  xor eax,eax; call 0x7821c; call 0x78273   -> srand(TICK/CLOCK)
0x7821c is the clock helper (0x7b5c0 -> cmp 0x1f4 -> inc [esp] -> 0x7b683): the
same helper tNEBRNG-1 already named. So the ONLY non-clock seed source in the
whole executable is the 0x998-byte block read at 0x21472.

## F3 (MEASURED 2026-12-11, static) — THE SEED SOURCE IS cosmos.txt's SEED
## FIELD, WITH A -1 SENTINEL THAT FALLS BACK TO THE CLOCK. FULL LAW:
The cosmos loader 0x213e0..0x2150f (work/r331_disasm.txt):
  0x213f7  xor eax,eax; call 0x7821c; call 0x78273   ; srand(CLOCK) FIRST
  0x21408  call 0x21a84 (edx=0x8353b)                ; path prefix "DATA\" (DS+0x98b)
  0x2140d  mov eax,0x98d; call 0x77ece               ; fopen DS+0x98d = "cosmos.txt"
                                                       (string table payload 0x8353d, verified in work/ascend_restored.bin)
  0x2141b  jne 0x21442                               ; file present -> parse
           (absent path: 0x2142e call 0x226e4 with edx=0x32=50 stars/ebx=7,
            CLOCK SEED KEPT, then 0x238e8 worldgen)
  0x21472  push 0x998; push eax; call 0x77fe1        ; sscanf(buf, fmt, ...) with
           fmt = DS+0x998 = "%s %d %s %d %s %d"      ; 6 args pushed 0x21442..0x21471
  0x21480  mov ebx,[esp+0x550]                       ; = arg6 = the THIRD %d
  0x21489  cmp ebx,0xffffffff                        ; -1 sentinel
  0x2148c  je  0x21495                               ; -1 -> KEEP the clock seed
  0x21490  mov eax,ebx; call 0x78273                 ; else srand(SEED)
The shipped cosmos.txt (game/ascend00.cob member, extracted copy
extracted/ascend00/cosmos.txt, 51 B, identical in all 5 scratch game dirs) is:
  "STARS    50\nRACES    5\nSEED     -1\n18 4 5 8 9 \n"
so with the shipped scenario the THIRD %d == -1 and THE VENDOR RINGS ARE
SEED FROM THE DOS CLOCK (0x7821c = MSVC time(), tNEBRNG-1). A custom
cosmos.txt with SEED n makes the ring table a pure function of n.
The arg-slot aliasing (0x550 pushed twice) resolves by push order: args are
pushed right-to-left, so [esp+0x550] post-call = the LAST format arg = d3 = SEED.

## F4 (MEASURED 2026-12-11, scripts/tNEBRNG2_seedscan.py over the 40 witness
## save dirs) — THE SEED IS NEVER PERSISTED. THE SAVE SCAN IS NEGATIVE 40/40.
For each of the 40 dirs whose resident ring table yielded a brute-forced seed
(work/tNEBRNG1_seeds.txt + work/tNEBRNG1_tables.json):
  - DS 0x176b6 (= game base DS+0x12e10 + 0x48a6, the field the assignment
    named): value 0x0 in 40/40 saves. Never the witness seed. Consistent with
    F1 of this file: the field is a 3-valued flag (0 / 0xffffffff constants
    only, 3 write sites), not a seed store.
  - full-blob needle scan of every Memory member for the witness seed DWORD
    AND its LCG-predecessor (s-1)*0xEEB9EB65 (true inverse of 0x41C64E6D —
    the assignment's 0xB9B33993 FAILS the round-trip assert in the script):
    ZERO hits in 40/40 blobs. Results: work/tNEBRNG2_seedscan.json
    (40 rows: dir, seed, seed_field_176b6=0x0, lcg_9730, blob_hits={}).
  - the live LCG state ds:0x9730 in saves is post-gameplay junk (e.g.
    0x1ea1d869), never seed-adjacent to the ring witness.
CONSEQUENCE (terminal for BG2-A per the assignment's own MISS branch): the ring
table is PERSISTED (resident in every save, tSYSVIEWBANK-1) but its SEED is
NOT. A replayed/restarted vendor game re-seeds from the clock (or a custom
cosmos.txt SEED line), so absolute azimuths vs an arbitrary vendor game are
NOT recoverable from saved state — CLOSED AS CLOCK-SEEDED. The port's
scenarioSeed() seeding (main.cpp tNAME-1 already models the -1 sentinel:
seedExplicit, main.cpp:52-53,107-109,521-527) is the faithful analogue of the
0x21489 law; no port change needed.
