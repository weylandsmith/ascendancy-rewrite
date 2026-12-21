# diplomacy — `.dip` files [verified; extends OQ-009]
Sources: `extracted/ascend00/player.dip` (human species) and the 21 `raceNN.dip`. Vendor comment in each: everything above `DIPVALUES` is commentary. Produced by `scripts/ui_probe.py`; gate 3k.

## 1. Weight schema [verified 2026-10-04, all 21 race files]
- all 21 `raceNN.dip` share **one 15-key** DIPVALUES set (asserted). `player.dip` (the human species) carries a strict **8-key subset** — asserted. The 6 race-only keys are the mood-oscillation model: BIO_MAXNEGATIVE, BIO_MAXPOSITVE, BIO_PERIOD, BIO_SIN_HALF_X, BIO_SIN_TWICE_X, BIO_SIN_X, NEG_PLAYER_TURNS.
- PARSE TRAP: values can be NEGATIVE (`BIO_MAXNEGATIVE` is negative in all 21 files; `BIO_SIN_*` in several). An `isdigit()`-style numeric filter SILENTLY drops those keys — this probe's own first revision did exactly that (assertion `set(player) < set(race)` caught it: the race set came up missing BIO_MAXNEGATIVE). Correct parser: `-?[0-9]+`. (scripts/dip_probe.py has always parsed them correctly; 15 keys, docs/re/ai-data.md.)
- envelope per key (min, max, distinct across 21 races):
  - ACCEPT_ALLIANCE         500 .. 800      (11 distinct)  player=200
  - ACCEPT_PEACE            200 .. 530      (12 distinct)  player=100
  - BIO_MAXNEGATIVE          -5 .. -1       ( 5 distinct)
  - BIO_MAXPOSITVE            1 .. 5        ( 5 distinct)
  - BIO_PERIOD              180 .. 800      (14 distinct)
  - BIO_SIN_HALF_X           -5 .. 3        ( 8 distinct)
  - BIO_SIN_TWICE_X          -2 .. 2        ( 5 distinct)
  - BIO_SIN_X                -3 .. 4        ( 7 distinct)
  - BREAK_ALLIANCE          420 .. 750      (15 distinct)  player=170
  - DECLARE_WAR             130 .. 450      (12 distinct)  player=70
  - NEG_PLAYER_TURNS         43 .. 319      (18 distinct)
  - PROPOSE_ALLIANCE        680 .. 900      (10 distinct)  player=250
  - PROPOSE_PEACE           300 .. 670      (11 distinct)  player=150
  - SHIP_PATIENCE            35 .. 145      (13 distinct)  player=100
  - START_ATTITUDE          310 .. 620      (15 distinct)  player=100
- [inferred, clearly labelled] `BIO_PERIOD`/`BIO_SIN_*` + `BIO_MAXPOSITVE`/`BIO_MAXNEGATIVE` describe a per-species sinusoidal mood cycle (period in turns, amplitude split pos/neg); `NEG_PLAYER_TURNS` gates how long a negative state sticks. The rewrite implements exactly that documented model; exact phase arithmetic is runtime-blocked (R1).

## 2. DA_* dialogue templates [verified]
- template counts: {'race00.dip': 15, 'player.dip': 15} (race00 vs player)
- substitution tokens across bodies: {'y': 12, 'm': 2, 's': 4, 't': 9} — semantics per token are inferred from context (%m = my species, %y = your species, %s = star system name, %t = third-party species), but the full token table is runtime-blocked -> OQ-015. The rewrite implements exactly the tokens observed in data and leaves unknown ones literal.
- the AI evaluation ORDER that picks which DA_ message fires remains in the exe (R1); the rewrite ships a documented behaviour-plausible order (discover > propose > accept/break > trade > declare-war) and will re-check against R1.

## 4. Loader law banked (OQ-015 probe t10, 2026-10-07) [verified static]
- Name-table census (ck005, pointer law member B+0x82BB0+X, table image 0xa0f8,
  stride 50, count 471 @0x10a70): exactly 22 .dip entries — player.dip idx25,
  raceNN.dip idx26..46 (indices contiguous).
- Section-key strings (restored image): `RACE%02d.DIP` @0x847d9/0x84da0,
  `PLAYER.DIP` @0x847e6, `ACTIONS` @0x8480d, `RESPONSES` @0x84815,
  `END DIPLO` @0x8481f (owner strings `..\negwnd.cpp`, `..\race.cpp`,
  `..\raceneg.cpp`). Only `RESPONSES` (0x84815) has a direct u32 code ref:
  0x372b0 inside FUN_00037268 — other keys are referenced indirectly
  (pool-relative imm law did not apply here; do NOT re-scan).
- FUN_00037114 (v1-named .dip loader): guards race indices <= 0x14 (21 races,
  DAT_00006775 / DAT_0007458e pair = (me, other) or (other, me)); loads each
  party's dialogue only when the cached id at [obj+0xb9]/[obj+0xbb] (u16 high
  half test >>0x10) mismatches — on-demand per-pair caching.
- FUN_00037268: reads three sections (keys 0x1c5d, 0x1c65=`RESPONSES`-adjacent,
  0x1c6f) via line-helper 0x7892a into pools, stride **128** (loader
  `SHL EAX,0x7`; renderer FUN_00036ed8 independently uses `param_2*0x80` —
  earlier "112" in this section was my arithmetic slip, corrected 2026-10-07
  t11), cap 0x7f (127 entries), selecting AI-vs-player pool base by EDI:
  ACTIONS AI 0x705e8 / player 0x71c78; RESPONSES-pair 0x70d68 / 0x723f8;
  helper 0x776f0 stores each line.
- Capture corroboration (ck005 + ck010, byte-identical region): heap text at
  phys 0x39e267 holds the parsed DA_ templates in FILE ORDER
  (DA_Discover, DA_DiscoverAskHelp, DA_DeclareWar, DA_ProposeAlliance,
  DA_TradeStarlanes, DA_TradeStars, ...) == load order == pool index order.
- NOT found (clean negatives, do not re-run image scans for these):
  zero `DA_` bytes in the static image (templates are data-file-only); the
  selection/priority logic does NOT live in the loader — the loader only
  populates pools. Weighted choice lives in the negwnd/raceneg AI paths fed
  by the 15 DIPVALUES weights (docs/re/ai-data.md).

## 5. Renderer + queue + dispatch laws (t11, 2026-10-07) [verified static]
- Renderer FUN_00036ed8 (regparm3: EAX=param_1 negotiation ctx, EDX=param_2
  template idx, EBX=perspective): pool selection CONFIRMS stride 0x80 —
  param_3==0 (response): EBX==0 -> 0x723f8, else 0x70d68; else (action):
  EBX==0 -> 0x71c78, else 0x705e8. Entry = base + idx*0x80.
- %token substitution law (measured byte-dispatch on template byte after
  '%'): 0x6d 'm' -> own-species name: DAT_00074590 + nameIdx*0x14 where
  nameIdx = byte(&DAT_00012e17 + DAT_00006775*0x1ee) (player side) resp.
  DAT_00007458e variant (other side); 0x79 'y' -> swapped pair;
  0x73<=b<0x74 's' -> star-system name field *(int)(&DAT_00013000 +
  idx*0x1ee) + 0x1c; 0x74<=b<0x75 't' -> third party name, via negotiation
  pair table DAT_000066d8 + ([param_1+0xbd]>>0x10)*2 when (EBX==-1 &&
  param_3==-1), else DAT_00013000 chain. Species name records stride 0x1ee,
  names are 20 bytes (stride 0x14) at DAT_00074590. Exactly {m,y,s,t} —
  v1's data-side token census is now corroborated by CODE.
- Message queue (negotiation obj): count u16 +0x8c7, entries at +0xc7 stride
  8, capacity init u16 0x1d (29) @0x363f1; reset FUN_00032fdc: count=0,
  +0xcb=0, +0xcd=0, +0xcf=0xffff, +0x8dd=[obj+0x10]-1.
- Event dispatch FUN_0003634a(ctx, event u16, param_3): event 0/1 dialogue
  open -> build/alloc negotiation objs (+0xab,+0xaf,+0xb3), cap 0x1d, load
  .dip via FUN_00037114, then AI-vs-human branch on species byte
  (&DAT_00012fff)[playerIdx*0x1ee] == 0x0e: AI path FUN_00044848 ->
  FUN_00036cd8 (render queue, max loop DAT_000701f4 entries at 0x701e0+1,
  u32 packed type = >>0x18 indexes ACTIONS-pool base 0x71c68... note
  0x71c68 vs 0x71c78: render base is 16 lower — header word per pool, no
  claim) -> FUN_00036ea4; human path FUN_00044e20 -> FUN_00036dd4 ->
  FUN_00036e6c. event 4..5 gated 0xAD<EBX<0x148 && 0x144<param_3<0x1D9 ->
  FUN_0004fb30 + FUN_000369a4. event 0x1c01 -> FUN_00032f34 + FUN_00036a90.
- CHOOSER (AI message pick) = FUN_00044848: switch on byte
  [param_1+0x1c0+param_2] — Ghidra truncates its jumptable (bad-data).
  NEXT: raw jumptable recovery (disassemble_bytes past 0x44848, manual
  table decode), NOT re-deriving the loader.

## 6. FUN_00044848 decoded = offer-state setter, NOT the DA_ chooser (t11)
- Entry shuffle (regparm3): ESI=ctx, EBP=sx(param_2), race-record base
  EDI = 0x12e16 + 494*EBP (0x1ee stride law again); always writes 0xe byte
  to out-param [EBX] (human-species marker).
- Switch var: byte [ctx + 0x1c0 + idx]; guard JA>3 -> 0x44a29; jump-mode
  `JMP [EBP_disp + disp32]` with encoded disp32 0x2fc88 (EH-prologue bytes
  live there in-file; the ACTUAL case dwords sit at RESTORED 0x44838:
  {0x448a2, 0x448cd, 0x448bc, 0x44959} — the encoded-vs-materialised
  mismatch is the known 143-not-simple-fixups class; do NOT re-scan for a
  second table).
- Case bodies (read through 0x448e4): case0 = vendor error 0x2a438
  (EBX=0x126 line 294, msg 0x22ca); case1 writes bytes 2 then 3 into the
  race record and reads [0x12e10]-[0x74734]; case2 writes byte 0xd,
  returns 2; case3 @0x44959 not yet read.
- Conclusion so far: this is the treaty/offer state machine on the race
  record (marker bytes 2/3/0xd), keyed by per-(ctx,idx) state byte. The DA_
  MESSAGE CHOOSER is elsewhere; candidates queued: FUN_00044a44 (callee of
  the 0xe-gate just above), and the packed type writer for queue entries
  ([obj+0xc7] stride 8, type u32 >>0x18 indexes the ACTIONS pool @0x71c68+16
  per FUN_00036cd8).

## 7. DA_ action chooser FUN_00044a44 — MEASURED selection law (t12)
CALLER LOCATED t12: Ghidra's caller list is empty but the raw CALL exists —
`E8 6F 02 00 00 @0x447d0` (relative target 0x44a44, verified byte row
0x447d0..0x447e9: CALL / MOV BL,AL / CMP AL,0xe / JZ 0x44713). Post-call
caller law: AL==0xe -> JZ epilogue 0x44713 (NO message queued); otherwise
DL=player idx ([0x7458e]), EDI==DL required to continue, action byte stored
[ESI+0x1e9] @0x44801 (negotiation obj), then msg box 0x7a35c via 0x55a60
with EDX=2. Ghidra never formed the owning function (0x446d9-ish head, ep
0x4482d..0x44836) — another caller-attribution gap, raw bytes authoritative.
Call site: `CALL 0x44a44 @0x447d0` (inside the AI branch; Ghidra
get_function_callers returns [] here — caller attribution gap at 0x447d0,
raw bytes are the authority). Gate after return: AL==0xe -> JZ 0x44713
(no message); other values flow into the queue as the entry type.
Record layout (race-diplo record ptr param_1, per-target idx param_2):
state byte [+0x1c0+idx]; per-target attitude i16 [+0x1b2+2*idx]; power-ish
u32 [+0x1b0+?] (hi-byte compared); cadence divisor u32 hi [+0x1c5];
thresholds i16 [+0x1c9], [+0x1cd], [+0x1cf], [+0x1d3]. [unverified] which
DIPVALUES key each threshold comes from — next leg.
Return value == DA_ ACTIONS pool index (file order, §4 census):
- state==1: att < [rec+0x1c9] AND tech-word DAT_00013b9c[idx*6] hi > 2
  -> 2 (DA_DeclareWar); elif [rec+0x1d3] < att -> 3 (DA_ProposeAlliance).
- state==2: (no direct return; falls to cadence block; state==2 also means
  eligible as third party in loop 3 -> caller gets 9).
- state==3: [rec+0x1cd] < att -> 0xd (13 DA_OfferPeace); elif att <
  [rec+0x1cf] -> 8 (DA_BreakAlliance).
- Cadence block (gated DAT_00012e10 % (rec+0x1c5 hi) == 0 AND idx ==
  DAT_0007458e AND state != 2): roll = RNG FUN_0007824f() % 100.
  - roll < 0x50 (80), three third-party loops in ORDER over races
    (count DAT_00013b96 hi-word), rel matrix (&DAT_00012fd6)[me*0x1ee+other]:
    loop1: other.state==2 && rel==3 -> 10 (DA_BreakAllianceWithOtherRace),
    loop2: other.state==3 && rel==2 -> 7  (DA_OfferPeaceToOtherRace),
    loop3: other.state==2 && rel==1 -> 9  (DA_DeclareWarOnOtherRace),
    each also requires other alive (DAT_00012e19 chain != -1) and
    other != me, other != target. [unverified] rel enum semantics (1/2/3).
  - then if [rec+0x1c9] <= att: bonus +0xf when state==3;
    trade ladder in ORDER, each needing its FUN predicate nonzero:
    (rec+0x1cd hi)+10 < power hi && roll > 0x5c (92) && FUN_000465fc ->
    6 (DA_TradeResearch); [rec+0x1cf] < att && roll > 0x57 (87) &&
    FUN_00046428 -> 5 (DA_TradeStars); (rec+0x1d3 hi)+0x14 < power hi &&
    roll > 0x4f (79) && FUN_00046258 -> 4 (DA_TradeStarlanes).
- else -> 0xe (14 DA_NoDipAction).
State-byte semantics {1,2,3} NOT yet mapped (writers next leg; do not guess
in code). Rewrite decideDipAction stays the documented default until the
state/threshold mapping lands; its order (alliance@hi vs war@lo) matches
state==1's dual-threshold shape but NOT the cadence/roll/trade machinery.

## 8. Field map: DIPVALUES -> record offsets (OQ-015 t13, MEASURED)
- Loader FUN_00044290 (raceneg.cpp owner): opens `RACE%02d.DIP` (pool imm
  0x21f0 -> decoded from banked RAM pool base P=0x242088 via soundfx.txt
  anchor 0x2a08; `%s %d` format strings at pool 0x2216..0x22b5, 6-byte
  pitch, verified verbatim in ck005 RAM), sequentially scan-parses the
  DIPVALUES lines POSITIONALLY into fixed record offsets:
  +0x1c9,+0x1cb,+0x1cd,+0x1cf,+0x1d1,+0x1d3,+0x1d5 (i16), +0x1b0 (i16),
  +0x1d7,+0x1d9,+0x1db (i16), +0x1dd,+0x1e1,+0x1e5 (float), +0x1c7 (i16).
  After each of the first six it enforces strictly ascending, else vendor
  error 0x2a428.
- Positional mapping == canonical key order (proved two ways: loader is
  positional + every one of the 22 .dip files lists its keys as an IN-ORDER
  SUBSEQUENCE of DECLARE_WAR, ACCEPT_PEACE, PROPOSE_PEACE, BREAK_ALLIANCE,
  ACCEPT_ALLIANCE, PROPOSE_ALLIANCE, START_ATTITUDE, SHIP_PATIENCE,
  BIO_PERIOD, BIO_MAXPOSITVE, BIO_MAXNEGATIVE, BIO_SIN_X, BIO_SIN_HALF_X,
  BIO_SIN_TWICE_X, NEG_PLAYER_TURNS [verified regex over all 22 files]).
  => +0x1c9=DECLARE_WAR, +0x1cb=ACCEPT_PEACE, +0x1cd=PROPOSE_PEACE,
  +0x1cf=BREAK_ALLIANCE, +0x1d1=ACCEPT_ALLIANCE, +0x1d3=PROPOSE_ALLIANCE,
  +0x1d5=START_ATTITUDE, +0x1b0=SHIP_PATIENCE, +0x1d7=BIO_PERIOD,
  +0x1d9=BIO_MAXPOSITVE, +0x1db=BIO_MAXNEGATIVE, +0x1dd/0x1e1/0x1e5 =
  BIO_SIN_X/HALF/TWICE (floats), +0x1c7=NEG_PLAYER_TURNS.
- Chained-ascending check: first six values strictly ascending in 21/21
  race files (matches the loader's six enforced comparisons).
- Chooser §7 thresholds REKEYED: state1 declare-war iff att < DECLARE_WAR
  (and tech-word DAT_00013b9c[race*6] hi > 2); state1 propose-alliance iff
  PROPOSE_ALLIANCE < att; state3 offer-peace iff PROPOSE_PEACE < att;
  state3 break-alliance iff att < BREAK_ALLIANCE. Cadence divisor reads
  byte [rec+0x1c5] hi-half — NOT a DIPVALUES field (packs with an adjacent
  runtime u32; unmapped, non-blocking for the selection ORDER).
- Cross-check vs rewrite decideDipAction (v1): thresholds and directions
  MATCH the original for all four primary branches; original comparison is
  STRICT (PROPOSE_ALLIANCE < att, PROPOSE_PEACE < att) where the rewrite
  used >= at the two propose sites -> upgrade to strict (t13 code site).
  Original declare-war additionally gates on per-race tech level; rewrite
  DipPolicyState carries no tech field — documented extension, not copied.
- STATE-BYTE +0x1c0 writers: disp-scan sees only stack-slot writes
  (0x19eef, 0x1d71e are [ESP+0x1c0]); record writes go through computed
  pointers (FUN_00044848 family) — relationship-state semantics belong to
  the negotiation-state family (OQ-012(a)), NOT to selection order.

## 9. Trade predicates + cadence REKEY — MEASURED (t14, 2026-10-08)
Same-shape gates behind the §7 trade rungs; state byte == 3 short-circuits
PAST all checks (predicate returns true when allied posture). PASS <=> ALL:
- DA_TradeStarlanes gate FUN_00046258: starlane table 0x16147 stride 0x27
  (count u16 [0x177d3]), owner byte [+0x20] per-race bits; mine = records
  with my bit, theirs = with target bit.
  PASS <=> mine >= 5 (@0x462e2 `CMP EAX,5`; bytes 83 F8 05)
       AND mine/total <= 0.9  (FCOMP qword pool 0x2432 @0x4630f DC 1D 32 24
          00 00; JBE pass direction -> FAILS iff ratio EXCEEDS floor)
       AND mine/theirs <= 2.0 (FCOMP pool 0x243a @0x4632e DC 1D 3A 24 00 00;
          theirs clamped >=1 first).
- DA_TradeStars gate FUN_00046428: star table 0x13bc5 stride 0x60 (the
  OQ-012(a) star table), owner byte [+0x17].
  PASS <=> mine >= 3 AND mine/total <= 0.9 (pool 0x2442)
       AND mine/theirs <= 1.6 (pool 0x244a).
- DA_TradeResearch gate FUN_000465fc: tech table 0x74746 stride 0x4b,
  owner byte [+0x45].
  PASS <=> mine >= 5 AND mine/total <= 0.85 (pool 0x2452)
       AND mine/theirs <= 1.7 (pool 0x245a).
  Pool doubles read verbatim from banked ck005 RAM at P=0x242088 (§8
  anchor law). Semantics [inferred]: the AI offers an exchange only when it
  holds a real stake (min count) without dominating the commodity — a
  >floor share or a big multiple of the partner's holdings kills the offer.
- CADENCE REKEY (u32>>0x10 aliasing correction to §7): the "divisor
  [rec+0x1c5 hi]" IS the u16 at +0x1c7 == NEG_PLAYER_TURNS (§8 map): the
  block fires iff `turn % NEG_PLAYER_TURNS == 0`
  (DAT_00012e10 % (dword[0x1c5] >> 0x10) == 0). §8's "packs with adjacent
  runtime u32; unmapped" note RESOLVED — +0x1c5/0x1c6 are the low half of
  the dword load.
- "power hi" in §7 likewise aliases the target's ATTITUDE word:
  dword[0x1b0 + 2*idx] >> 16 == word[0x1b2 + 2*idx]. RUNGS REKEYED:
  research rung = BREAK_ALLIANCE + 10 < att (dword[0x1cd]>>16 = word[0x1cf]);
  stars rung = BREAK_ALLIANCE < att (direct short cmp);
  starlanes rung = START_ATTITUDE + 20 < att (dword[0x1d3]>>16 =
  word[0x1d5]).

## 10. Session-matrix window census + RETRACTION (t77b, 2026-10-12)

Static re-read (objdump, authoritative): the chooser entry at 0x447ba is
`cmp BYTE PTR [ebp+0x1c0],0 / JE skip` — the chooser runs ONLY when the
relation-state byte is NONZERO (0 = no active relationship: matrix cell
default/self). What the nonzero values MEAN is NOT settled by the banked
corpus: §7 pairs state 1 with DA_DeclareWar/DA_ProposeAlliance, state 3
with DA_OfferPeace/DA_BreakAlliance, and the third-party loops pair the
SAME matrix cells with both break-alliance and declare-war actions; no
injective enum ({war, allied, ?}) fits every rung from idle data alone,
and the corpus contains NO value other than 1. State-enum semantics are
therefore OPEN sub-items, capture-gated (need a session that fights
and/or accepts an alliance).

CORRECTION TO AN EARLIER §10 DRAFT (same turn, retracted before any code
site depended on it): a raw census of the window base 0x12e16 stride 0x1ee
across 945 banked idle slots reported an off-diagonal relation census of
{0,1}-only with 'war pairs present at turn 0'. Those readings ARE NOT
TRUSTED: (a) 0x12e16 static base was never re-validated per-run by an
independent law in those slots (heap can relocate; the t56b BASE-DRIFT
hazard law applies); (b) 'state 1 = at war' contradicted the chooser gate
above — caught by cross-audit, so the state semantics in the draft are
VOID; (c) a follow-up drift-filter rerun mis-implemented the row test and
returned a meaningless all-drifted result (noted so nobody re-reads the
first census as confirmed).

What IS kept: the window STRUCTURE law (attitude i16 +0x1b2+2t, state byte
+0x1c0+t per row 0x1ee) stands from §7's static decode; START_ATTITUDE
values (310..620) genuinely appear in that window in banked RAM. Closing
the OBSERVED state-transition law (contact->war fires, alliance formation)
needs a campaign that actually fights/accepts — capture-gated like OQ-021,
banked in BLOCKED.md. OQ-023 ledger status unchanged (open, W-B engine
gate, 'no RE unknowns for selection ORDER').

## 11. FIRST BANKED TRANSITIONS (t85b, playcap multi-sitting capture, races Chamachies=player/Orfa/Ungooma/Minions)

The user-run playcap (work/r1/playcap, turns 37..1131, 28k trusted
observations after the t85b streaming/dedup/stale-instance laws — see
scripts/r1_stream.py) produced the FIRST real relation transitions. Distinct
nonzero cell values across the whole trusted stream: {1, 2} (rec matrix and
third-party mirror move together, cell-for-cell).

Player-stated actions (user): declared war on the Minions and proposed an
alliance with the Orfa around in-game day 887 (manual slot 3 saved then).
Banked transitions at that boundary (t887->t888, wall 10-19 15:17..15:21):
  * rec[Chamachies->Minions] 1->2 AND rec[Minions->Chamachies] 1->2
    (reciprocal, sustained >240 turns to the end of capture; att 318/318,
    far below both DW thresholds 210/290 — so state, not attitude, carries
    the war: per §7 a state-1 cell with att<DW would re-fire declare-war
    every cadence, which is NOT what a war looks like).
  * rec[Chamachies->Orfa] stays 1; attitude i16 jumps 315 -> 595 in the SAME
    boundary and holds ~600 for the rest of capture (live t=1131 slot:
    att=600; Orfa ACCEPT_ALLIANCE=570, PROPOSE_ALLIANCE=750).
WORKING ADJUDICATION [inferred from banked transition + player statement;
one campaign, n=1 each]: 2 = AT WAR; 1 = peacetime/no active relationship
(pre-war EVERY pair sat at 1, so 1 cannot mean allied); alliance state does
NOT appear in the +0x1c0 cell — the Orfa proposal shows ONLY as the attitude
bonus (+280, sustained). If true, 'allied' is carried elsewhere (candidate:
the chooser's state-3 rows are what the ORIGINAL sets on alliance formation
— unobserved here; or a separate all-you-can-see alliance table). What is
NOT banked: an ACCEPTED alliance transition, peace, break-alliance — those
transitions remain capture-gated.
Cross-empire AI wars banked the same 0->1 pattern with no player action
(Orfa<->Ungooma t536->541, Chamachies<->Minions t566->567, Orfa<->Minions
t642->643, Ungooma<->Minions t719->720, Chamachies<->Orfa t791->792,
Chamachies<->Ungooma t1016->1017): AI contact fires 0->1 BOTH directions on
one turn boundary. None of these AI 0->1 cells ever advanced to 2 without
the player's declared war, supporting state 2 being set by an actual
war-declaration action, not by hostile attitude alone.
CAVEAT (why older drafts of this §11 were wrong): the raw stream contains
12.5k stale-instance rows (a second dosbox picking up an older save, always
rewinding); diffing in file order fabricates bounce transitions
(780->692->782). All numbers above use scripts/r1_stream.py trusted order.

## §12. t85c adjudication: alliance REJECTION explained, campaign race window

Player testimony (2026-10-22, this campaign): the Orfa NEVER accepted the
alliance; war was indeed declared on the Minions at the manual-save-3
boundary. Banked stream + §7 threshold law adjudicate both:

* ACCEPTANCE GATE IS THE AI-SIDE CELL. The proposal bonus landed on
  att[Chamachies->Orfa] (315->595 at t887->888, held ~600 to t1131) but
  att[Orfa->Chamachies] peaked ~485 (t908..964) and decayed to 451 by
  t1131 — ORFA's own ACCEPT_ALLIANCE=570 (its row th) was NEVER crossed.
  A player-initiated PROPOSE does not move the AI-side attitude, so
  re-proposing at att 451/570 cannot flip the decision [inferred from the
  banked two-cell trajectories; n=1]. The §7 chooser law is CONSISTENT:
  no accept fired, no accept was due.
* CAMPAIGN RACE WINDOW n=4, CONSTANT. Every trusted row t=37..1131
  (28,843 rows) carries n=4, names [Chamachies, Orfa, Ungooma, Minions];
  ship-array owner census ever-seen = {0(player), 1(Orfa), 2(Ungooma),
  3(Minions)} + 65535 free-record. The player-visible "Nimbuloids" is
  NOT in the campaign window (race20 holds SA_IndustryBoost, help.txt
  L2476; the only static.txt hit is flavor prose). Nor is Frutmaka
  (race08, SA_RepelAlienShips "warp alien ships out of your colonies'
  stars"). Therefore the "continually repelled in the red link" CANNOT be
  a Nimbuloid or Frutmaka ability firing [verified against the window +
  ability table]. Closest documented effect: UNGOOMA (owner 2, the power-
  rival present at the contested link, 8-9 ships at war end) holds
  SA_BumpShipsInLanes "bump all ships in star lanes backward to their
  stars of origin" — the player's stuck ships were exactly in a lane.
  [INFERRED attribution; un-modelled red-lane/territory rules are the
  alternative.] Verify cheaply next sitting: read the live relation
  window (n + names); if the game shows a 5th race on screen while the
  window says 4, the window law (not the memory) is wrong.

Frame-to-frame DIRECTION-REVERSAL census (displacement >25u two frames in
a row, dot<0; the kinematic signature of a bump/warp-back), whole capture:
  owner 0 (player): 454 reversals / 885 moves   owner 1 (Orfa): 263/394
  owner 2 (Ungooma): 256/372                    owner 3 (Minion): 62/101
  during the Minion war (t>=888): 246 / 91 / 115 / 3.
Honest reading: reversals are roughly PROPORTIONAL to movement for every
owner, so kinematics alone cannot isolate WHO fired the lane ability —
the attribution above rests on the ability table (in this window only
Ungooma holds any lane effect). One open adjudication the player can close
in ten seconds: read the four RACE NAMES off the in-game diplomacy screen.
Memory decodes row 2 as "Ungooma"; if the screen instead shows
"Nimbuloids", the +0x1c0 window NAME decode (not the player's memory) is
wrong and §12's attribution flips to whoever the screen names — the row
STRUCTURE (att i16 @+0x1b2+2t, state byte @+0x1c0+t, stride 0x1ee) is
unaffected either way.

§12 CHECK RESOLVED (player, 2026-10-22): the in-game race names match the
memory decode — "Ungooma" is correct; the earlier "Nimbuloids" was a
typo by the player, not a decode failure. The +0x1c0 window name-byte law
is therefore VALIDATED by testimony, the campaign really is n=4
[Chamachies, Orfa, Ungooma, Minions], and the red-link repulsion
attribution (only Ungooma holds a lane effect, SA_BumpShipsInLanes)
stands with no surviving alternative race candidate. Nimbuloids and
Frutmaka: confirmed ABSENT.
UI INVENTORY (player): the game-screen buttons are Planets, Ships,
Research, Special Ability, Species — NO score screen, NO diplomacy button
(contact/alliance flows are reached through map interaction).


## §13. STATE-ENUM WRITER LAW — OQ-023 RESIDUAL BOUNDED STATICALLY (t180, 2026-10-28)

The t85g-named route nobody ran (find code storing imm 3 into the relation
cell) is RUN AND ANSWERED. Method: one linear objdump of code object 0
[0x14bb0,0x82bb0) over work/ascend_restored.bin (t60 file-provenance law),
grepped at mnemonic level for stores to the cell displacement, cross-checked
against scripts/r1_t107_writers_full.py 0x1c0 (independent encoding-
enumeration + function-start boundary verification). CORRECTED 2026-12-21
tNOTATION-1-AUDIT: the two methods do NOT return the same site set. The
enumerator generates SIB forms with scale=00/index=100 only, i.e. it can emit
`[base+disp]` but never `[base+index+disp]`, so it misses 9 of the 27 writers
to +0x1c0 — and the 9 it misses ARE the relation-matrix cell writes themselves
(a matrix cell is base+index): 0x274f8, 0x45572, 0x45584, 0x455d6, 0x455e8,
0x4562f, 0x45641, 0x4570c, 0x45722 (e.g. `mov BYTE PTR [edi+eax*1+0x1c0],3`).
Measured 2026-12-21 with scripts/tNOTATION1_writes.py, which decodes the SAVE's
runtime code bytes and enumerates no opcodes: 26 record writes + 9 `[esp+0x1c0]`
stack slots (0x18bf2 0x19a74 0x19eef 0x1d71d 0x1d77a 0x25b06 0x4552e 0x4ace4
0x4ad10; the `fld` at 0x4ad47 is a read). The objdump leg DID find the
base+index sites, and OQ-023 was closed on a live state-3 observation, so the
§13 LAW STANDS — only the "same site set" cross-check claim was false.
Authority for future "[reg+DISP] has no writer" claims is
scripts/tNOTATION1_writes.py, not r1_t86/r1_t106/r1_t107.
Tools: scripts/r1_t180_state3_writers.py (census),
scripts/r1_t180_switchtbl.py, scripts/r1_t180_offer_switch.py (switch tables).
Raw disasm retained at work/r1/t180/code0.txt (140,902 lines).

### 13.1 The mutation funnel and its two arguments
FUN_000454a4 (0x454a4..0x45c30, exactly THREE callers: 0x36b2f, 0x36c47,
0x4470e) is the relation-state mutator:
    454dd  cmp bl,0xe / ja 0x45c30        ; bl = DA_ index (0..14)
    454ea  lea ebp,[eax*4]                 ; EBP reused as switch index
    45560  jmp DWORD PTR cs:[ebp+0x308b8]  ; cs base +0x14bb0 (R13 law)
                                          ; -> table image 0x45468, 15/15
                                          ; targets inside the body range
The sweep caller 0x446d9..0x4470e establishes the argument law: FUN_00044fc0
(the §6 offer-state setter) is called first, `movsx ecx,al` puts its VERDICT
CODE in cl, and the out-param at [esp+8] (the chosen DA index) goes to bl.
So transition = f(DA index, verdict code). cl provenance is cited for this
caller ONLY; the other two load ecx differently and are not claimed.

### 13.2 ALLIANCE-FORMATION LAW [verified at instruction level, n=0 observed]
FUN_00044fc0 rung for bl=3 (DA_ProposeAlliance), 0x44ffc..0x45029:
    mov ax, WORD [esi + other*2 + 0x1b2]    ; att[self][other]
    cmp ax, WORD [esi+0x1d1]                ; +0x1d1 = ACCEPT_ALLIANCE (§8,
                                            ; loader FUN_00044290 positional)
    jle -> al = 5 (reject)   else al = 4 (accept)
FUN_000454a4 case bl=3 (0x45608) then:
    4561f  cmp cl,0x4 / jne 0x45674
    4562f  mov BYTE [edi+eax*1+0x1c0], 0x3          ; SELF row
    45641  mov BYTE [edx+esi*1+0x1c0], al(re-read)  ; MIRROR row
    45648..66  attitude += 10 on BOTH cells
=> state 3 is written to both cells IFF att > race.ACCEPT_ALLIANCE. This is
causal, not correlative: it explains why 28,843 trusted rows never produced
a 3 (Orfa att 485 peak vs its 570, §12) without needing any new capture.
A second alliance-shaped channel exists at case bl=11 (0x45aa3): requires
cl == 19 (emitted at 0x45420) AND att > (other_att - 10), then writes 3 to
both cells with +5/+5/+0xf/+10/+10 attitude bumps. Its cl provenance is
UNRESOLVED — banked as a lead, not a law.

### 13.3 THE FOUR-VALUE ENUM, each value backed two ways
  0 NO ACTIVE RELATIONSHIP — chooser entry 0x447ba skips the whole dialogue
    rung iff the cell is 0; scenario seeding never writes 0.
  1 PEACETIME / CONTACTED (not allied) — live: pre-war every pair sat at 1
    and AI contact fires 0->1 both ways (§11); static: case bl=0 (0x45567)
    sets 1 while COPYING attitude from [+0x1d5]=START_ATTITUDE (§8); lock:
    consumer 0x44ce0 needs self==2 AND third==1 to emit DA 9
    DA_DeclareWarOnOtherRace, so 1 must be non-allied.
  2 AT WAR — live: player declaration 1->2 reciprocal, sustained 244 turns
    (§11); static: case bl=2 (0x455cb) sets 2 both ways with attitude -40;
    lock: 0x44c71 needs self==3 AND third==2 to emit DA 7
    DA_OfferPeaceToOtherRace, so 2 must be at war.
  3 ALLIED — static formation law 13.2; lock: 0x44c1a needs self==2 AND
    third==3 to emit DA 10 DA_BreakAllianceWithOtherRace, so 3 must be the
    alliance; consumer set exhausts {0,1,2,3} and no other value.
Ordering none < peace < war < alliance is therefore carried by cited
comparators on BOTH the writer and reader sides. The §10 "no injective enum
fits every rung" position is SUPERSEDED: it was derived before the third-
party rungs were keyed, and each rung's state pair is now named.

### 13.4 Two structural laws learned for free
(a) ROW LAW CODE-CONFIRMED: `imul ebx, edx, 0x1ee` at 0x44bf3/0x44c14/
    0x44c62/... plus base constant `mov edi/eax,0x12e16` baked at 0x446bf,
    0x454d4, 0x2748c. Row-relative [rowbase + other + 0x1c0] and absolute
    [other + owner*0x1ee + 0x12fd6] are the SAME cell (0x12e16+0x1c0 =
    0x12fd6). The §10 window structure no longer rests on RAM inference
    alone. Per-run relocation is a separate, untouched capture question.
(b) SCENARIO SEEDING IS A STATE-1 WRITER: 0x27476..0x27511 loops races
    (count WORD ds:0x13b98), copies attitude from [+0x12feb] into both
    cells, writes `mov cl,1; mov BYTE [edi+0x12fd6],cl` and the row-form
    equivalent, skipping the player's own row, gated on ds:0x10ba0 != 0.
    This is the static origin of "pre-war EVERY pair sat at 1".

### 13.5 What is NOT closed (honest scope — strict-close holds)
* No observed cell==3 anywhere in the corpus. 13.2 is an instruction-level
  derivation from static image only; the enum reading in 13.3 is corroborated
  live for 1 and 2 only. A plausible enum is still not a measurement.
* Case bl=11's trigger (cl==19 rung, 0x4536a) unresolved.
* The 0x45xxx cases beyond {0,2,3,8,8',9,9',10,11} are enumerated in the
  switch table but their attitude deltas were not each read.
* cl provenance for callers 0x36b2f / 0x36c47 (non-sweep paths).
OQ-023 therefore STAYS OPEN but is downgraded from "semantics unknown" to
"mechanism derived statically, one live observation of state 3 outstanding".
The capture test is now PRECISE rather than exploratory: raise the target's
attitude above ITS OWN ACCEPT_ALLIANCE (per-race, §8) and propose — cell 3
is then expected in BOTH directions with +10 attitude, and DA 10 should
become selectable against any empire the acceptor is at war with.

Census artefacts worth naming so nobody re-reads them as cells: the tool also
surfaces `mov DWORD PTR [esi+0x1c0],0x1df` @0x2d24f and a reader comparing
against 0x162 @0x260eb. Those are a DWORD store and a non-{0..3} compare, so
they are a DIFFERENT record's +0x1c0/+0x162 fields, not the relation-state
byte (the cell is written byte-wise with imm in {0,1,2,3} and read byte-wise
against exactly {0,1,2,3} — 23/6/20/23 compare sites respectively).

## §15 — t187 LIVE sitting (2026-10-28 23:40 EDT, turns 1255..1335+):
### first WAR->PEACE transition banked; Orfa attitude drifting UP unattended

First-row relation snapshots per turn (scripts/r1_t85g_sitting.py RC=0 on
work/r1/playcap, 45140 trusted pts):
- t1254 row: states0 = [0,1,2,2] AND states2[0] = 2 — the reciprocal 1->2
  war-declaration pair (t85b law re-confirmed in a fresh window), att2[0]
  477->437 (-40 DECLINE penalty consistent).
- t1255 row: BOTH cells are back to 1. This 2->1 direction had NEVER been
  banked (§12 explicitly listed "peace ... NOT banked"). One reciprocal
  WAR->PEACE transition, MEASURED, sustained 0 turns (declared and made
  peace inside the same ~1-turn autosave granularity — player action,
  exact UI sequence untestified).
- STATE-3 CELLS: ZERO across every trusted row t1255..1335
  (scripts/r1_t187_delta.py). Row OQ-023 STAYS OPEN — honest negative.
- NEW UNATTENDED TREND: att[Orfa->Chamachies] (AI side, the row t85g put
  at 526 after the proposal) is DRIFTING UP on its own: 526@1254,
  529@1261, 532@1271, 535@1284 — +3 per ~3-4-turn interval, consistent
  with vendor AI-side trade cadence rather than player action
  (att0[1] is frozen at 590 the whole window, so the player is NOT
  gifting). Linear extrapolation crosses ACCEPT_ALLIANCE=570 around
  t1295-1300 IF the cadence holds. PLAYER ASK (banks the closure):
  propose alliance to Orfa once in-game attitude reads high; acceptance
  writes a cell holding 3 -> row CLOSES.

## §16 — FIRST STATE-3 (ALLIANCE) EVENT BANKED; mid-turn-write methodology law
(t189b merge 2026-10-29 of the pairing-session findings — material produced
alongside iter-111; raw sources work/r1/t188b_findings.md (deleted on merge),
scripts/r1_t187_session.py + scripts/r1_t188_state3_arbiter.py, both RC=0,
over work/r1/playcap. Supersedes iter-110's "no cell3 = measured non-event"
pre-check: correct AT SCAN TIME, but the ring grew and the alliance frame
exists.)

### 16.1 The event (raw-per-row walk, arbiter), t=1335 wall-clock sequence
    23:47:22 atti0=613 state0i=1
    23:47:33 att0i=605 atti0=631 state0i=1
    23:47:43 cell0i=3 celli0=3, att bumps +10/+10 (615/644) — sustained 68 rows
This CORROBORATES the §13 static alliance law end-to-end by capture: state 3
written to BOTH cells IFF att > race ACCEPT_ALLIANCE=570 with +10 on both
cells (§13 case bl=3: write 0x3 to self cell @0x4562f AND mirror @0x45641,
attitude +10 both sides). The flipping comparator is the
AI-side cell atti0 (=631 > 570 at the flip frame); the UI "disposition" the
player reads (605) is the att0i cell. Player testimony matches the frame walk
exactly: proposals refused at UI-disposition 590/595 while atti0 sat BELOW 570
(refusal frames show atti0 526/529/532/535...569), drifting +3/turn unattended
(the §15 gift/trade-drift note), crossing 570 around the 595-proposal,
acceptance landing when atti0=631. The +10/+10 is EXACTLY the §13 bl=3
prediction.

### 16.2 METHODOLOGY LAW (applies to every future sitting adjudicator)
Scripts that take only the FIRST row per turn MISS mid-turn relation writes —
alliance/peace flips happen mid-autosave (the flip here sits inside turn 1335's
autosave cadence at 23:47:43). Adjudicators must walk RAW rows per frame, as
scripts/r1_t188_state3_arbiter.py does; r1_t85g_sitting.py's first-row-per-turn
view is fine for trends but is NOT an event witness.

### 16.3 Enum semantics CLOSED by observed transitions
2=WAR (t85b bank), 1=PEACE (t187 first 2->1 bank), 3=ALLIANCE (this event).
Full enum identity {1,2,3} is now cited by OBSERVED transitions, matching the
vendor RELNAMES@0x89074 ordering (Unknown/Peace/War/Alliance, §t85f
debugflags.md) and the third-party semantic locks (§13). OQ-023's RE-unknown
residual is closed; the row's remaining residual is ENGINE-BUILD (rewrite
still emits only the two-party threshold branch — tracked in PLAN, not an RE
unknown).

## §17 — DIPLOMACY-ON-ATTACK HANDLER FUN_00043a4c CLOSED VERBATIM (t204, 2026-10-30)

Capstone re-verification of 0x43a4c..0x43b0e (work/ascend_restored.bin) plus
the first caller census of the handler; full working detail docs/re/_wip_t204.md.

17.1 LAW (verbatim, corrected against the t87 S2f-b summary):
args EAX=obj=victim's diplo row (0x12e16+0x1ee*r), EDX=attacker race idx,
EBX=STAR RECORD of the engagement location, 0x13bc5+0x60*star_idx (t205
CORRECTION: t204 wrote "species record ... +0x60*r (r=race)" — the table is
per-STAR; dword[record+2]>>16 == the row's OWN star index (measured k<50,
20/20 saves) and the combat caller builds EBX from the ship's +0x59 star
pointer 0x4b81a->0x4b82c->0x4b868; docs/re/_wip_t205.md W1..W4). state=byte[obj+dx+0x1c0]:
state==2 (WAR) -> return 0, NO write. Else d = 10*(MOVSX(byte[0x13bc4])+1) — a
BYTE read (t87 said word; 0x43a99 is movsx dx,BYTE) — doubled (add edx,edx)
iff state==3; word
[obj+2*dx+0x1b2] -= d. CEILING iff state==3 (0x43acc..0x43ae7): cmp new,
word[obj+0x1cf] (=BREAK_ALLIANCE, §8); JLE skips -> iff new is STILL
strictly above the victim's own break line, slam new := line-10. Net effect:
firing at an ALLY always leaves the victim below its break line (either the
-40 already got there, or the ceiling forces it) — an alliance violation is
a guaranteed alliance death, not a probabilistic cooling.
Then BYTE[[dword[edi+2]>>16]+0x48304] |= 1<<byte[obj+0] — the index identity
is the arg-2 record's OWN star index (W4), so [0x48304] is a PER-STAR byte
array (value = mask of victim races fired at at that star), not one global
race-bitmap byte (t205; t206 owns the consumer law: readers 0x4162f/0x42bd2/
0x45e8d/0x4610b/0x46213 + the bit-0 set/clear pair 0x24e84/0x24e39). Return -1.

17.2 CALLERS (E8 byte-pass 0x14bb0..0x8cc83: EXACTLY three, zero packed-u32):
0x4b875 combat damage-apply (fires BEFORE the shield/hull subtraction at
0x4b87a/0x4b888 — the price of FIRING, not of capturing; obj row = the
DAMAGED ship's owner [esi+0x54]>>16, attacker = [esp+0xe]>>16); 0x39fba and
0x3a255 in the planet-event module (esi+0x57 victim race, 0xff sentinel
skips the call; 0x3a255 branches on the -1 return). Direction: the cell is
VICTIM's attitude toward the ATTACKER.

17.3 LIVE CENSUS (pointer law, work/r1/playcap/save/*.sav, 20 saves):
byte[0x13bc4]==1 in 20/20 (=> shipped-scenario subtrahend 20 / doubled 40;
the STATE-assignment's "==2 => 30" claim did NOT reproduce), race count
word[0x13b98]==4 20/20, global [0x48304]==0 20/20 — HONEST NEGATIVE: zero
attacked-bit witnesses in the ring (nobody fired at a non-at-war power in
captured play; t205 re-measured the FULL window 0x48304..+0x3f — all-zero
20/20, so the negative holds under the per-star-array reading too).
[0x13bc4] row-identity RESOLVED t205 (docs/re/_wip_t205.md): it is an ABSOLUTE
SCALAR global (all 8 image-wide references are non-strided scalar byte reads;
zero strided sites on 0x13bc4/0x13bc5-as-base), NOT a table row — the stride-
0x60 table at 0x13bc5 is the per-STAR table (t200 wins; race rows do not live
there). Its scenario semantics (why ==1 gates the "==2" arms) stay open:
needs a save from a scenario where the comparators fire.

17.4 REWRITE: applyAttackDipCost (diplomacy.h/.cpp) verbatim + kAttackDipGovByte=1;
combatPhase wires it at the 0x4b875 position (per engagement resolution,
player-attacker only — two-party projection, gap row 12; AI-AI has no cell);
Campaign::attacked_ byte + attackedMarks() mirror [0x48304] PERMANENTLY (no
clear incl. peace). Pins test_diponattack_t204.cpp x4 (battery/e2e cascade/
alliance violation/ceiling e2e); 128 tests 0 failed; blast radius unchanged
(seed 2024 Control t1255, seed 42 Extinct t979). Gap map row 13 -> MODELLED.

## §18 — ATTACKED-MARK CONSUMER LAW: TWO CHANNELS, NO DIPLO-VALUE FEED
(t206, 2026-10-30; full working detail docs/re/_wip_t206.md S1..S7)

The per-star mark byte [0x48304 + star_idx] carries TWO INDEPENDENT channels
with disjoint producers:

18.1 VICTIM BITS 1..7 — the t204 attack marks. Sole mid-play writer 0x43afa
(S17); sole clear = the scenario-init fill 0x25008 (mov eax,0x48304 / call
0x76e30 inside star-record init 0x24f24, itself called only from 0x55f06).
Consumers (both inside the order resolver 0x41260..0x43270, both gated by
owner == current player [0x7458e]):
  - 0x41610..0x41661: owner's unit at the marked star (unit handle ->
    [h+2]>>16 == star idx) gets status byte |= 0x20 (the "under attack"
    alert marker in the resolver's per-unit stack status table);
  - 0x42b7d..0x42be8 slot-scan: same test (bl = byte[star+0x48304] &
    1<<self-race) makes the scan result nonzero -> unit action-availability
    eligibility (relation==2 WAR rows skip right next to it, 0x42bb1).
VERDICT: consumers are UNIT-ORDER/DISPLAY ONLY — no diplomacy-value feed,
no AI target pick, no emitter reads victim bits. t204's PERMANENT mirror
claim SURVIVES head-on: the 0x4610b/0x4611c pair flagged as a possible
decay/transfer is `cl=[star]; or cl,1; [star]=cl` — an OR-set of BIT 0 only.

18.2 BIT 0 — contact/announcement latch, NEVER written by the attack
handler. Producers/gates (functions 0x45e48..0x465aa and 0x24dd0..0x25108,
both fed from the march body / advance dispatch with the CURRENT STAR
record):
  - 0x45e48 (caller 0x4a90a, ship-owner==player): GATE at 0x45e93 (bit0 set
    -> return, no re-fire); finds undiscovered races (byte[row+0x1c0]==0),
    event code 3/0x14 by star-vision (byte[edi+0x15]|byte[edi+0x14] bit
    player), then fire-then-latch: [star]|=1 at 0x4611c, call 0x55a60
    (EAX 0x7a35c = the event-RING game object, aicode :979/:1042 — not a
    string).
  - 0x46144 first-contact establish (caller 0x4a932, vision-already branch):
    relation byte 0 -> 1 (PEACE init, t187 identity) at 0x461a8 + contact
    bookkeeping (word [rec+0x1d5] -> [row+0x1b2], byte [emp*0x1ee+0x12fd6]
    =1); bit0 gate 0x46213, event codes 8/9, latch AFTER fire at 0x4623e.
  - 0x24dd0 (callers 0x55ed0/0x55f98, eax=0x12e10): CLEARS bit0 on ALL 50
    stars first (0x24e39 AND 0xfe loop, bound u16[dword@0x12e10+0x3335]
    MEASURED 50 == star count 20/20 — address 0x16145 doubles as the live
    star-count word, r206_mark_context_census C1/C2), then walks stars:
    latch 0x24e84, require vision byte +0x15, occupant with owner != player,
    relation [owner*0x1ee+0x12fd6]==2 WAR, u32[occ+0x88]>0 -> [ebp+4]++ and
    nonzero return -> event 0x13. Call-scoped one-notice suppression, NOT a
    permanent star state.

18.3 REWRITE: NO DELTA — attackedMarks()/attackedAt() bookkeeping is
faithful for the channels the rewrite models (no per-unit alert layer, no
contact-notice event queue). Gap row 12's residue SHRINKS: the attacked
bitmap is now measured as display/order-only, so the missing inter-race
ladder no longer owes it an explanation. HONEST NEGATIVE (strict-close,
row stays open): the whole bit-0 machinery has ZERO witnesses in the 20-save
corpus (post-first-contact, nobody-fires scenarios — C3 re-measured
[0x48304..+0x3f] all-zero 20/20); event codes 3/8/9/0x13/0x14 are ring codes
decoded only as "queued announcement".

## 19. t207 — the invasion path's GUARANTEE-WAR clamp (0x3a174, post-handler 0x3a25a..0x3a291)

The invasion/capture resolver FUN_0003a174 (callers EXACTLY {0x3d951,
0x42c8e}; 0x42c8e is the t179 engagement invasion leg) pays the §17
handler at 0x3a255 and then, IFF the handler took its non-war (-1) path:

    di  = WORD row(victim)+0x1c9          ; DECLARE_WAR (S8 positional map)
    cmp di, WORD[row(victim)+0x1b2+2*att] ; the attitude cell attacker->victim
    jge skip
    WORD[...] := DECLARE_WAR - 10

An invasion attempt against a NOT-at-war owner therefore SLAMS the victim's
attitude below its own declare-war line (measured: 200/200 fresh-campaign
non-war pairs sit at START_ATTITUDE 600 > DECL 210, so it always fires),
and the t180 chooser (att < row+0x1c0-state 1's +0x1c9 -> DA_DeclareWar)
then guarantees war. Same line-10 CEILING shape as §17's alliance clamp,
one offset over. Operand identities MEASURED 20/20 playcap saves
(scripts/r207_opinion_census.py): the scale-2 disp [eax*2+0x12fb3]
(eax = 247*a; the compiler splits 494 as 247x) is diplo-row(a)+0x19d —
the t202 ability byte, distribution {0,2,11,19}; 0x12fdf+494v = row(v)+
0x1c9; 0x12fc8+494v+2a = the attitude cell itself (NOT the third-party
matrix this time). Rewrite: guaranteeWarOnInvasion (diplomacy.{h,cpp}),
wired at the combatPhase capture branch (documented under-fire vs an
attempt-time reading — banked _wip_t207 S7e). HONEST NEGATIVE: zero
in-corpus clamp witnesses (mark window all-zero 20/20 — no invasion
against a non-at-war owner executed in captured play). The sibling
caller 0x39f00 (gun bombardment, sole caller 0x4c97f in the gizmo-
attack shared tail) pays §17 fire-and-forget WITHOUT any clamp plus an
item-loss tail — per-ship channels, OQ-019 boundary.
t208 UPDATE: the clamp's POSITIVE end-to-end wiring is now pinned —
invasion_capture_war_e2e_t208 (player = SA_SuperMarines via
CampaignConfig::playerSpecies; industry via setIndustryForTest) runs
capture -> handler -20 -> clamp 320->280 -> chooser DeclareWar (atWar
flipped, post-advance att == 280 - negPlayerTurns/4 exactly; docs/re/
_wip_t208.md). The clamp-vs-repel POSITION question stands unchanged.
t209 UPDATE — POSITION CLOSED [verified, docs/re/_wip_t209.md S5]: the
clamp is ATTEMPT-TIME. Inside 0x3a174 the clamp site 0x3a25a..0x3a291
runs BEFORE the defense score is even counted (shield loop 0x3a2c9..
0x3a325, result select 0x3a327..0x3a33e); success-vs-repel branches ONLY
at 0x3a45c (invmod > shieldscore -> success tail 0x3a46c: event-0xd
announce path + planet+0x67 := [0x12e10]; else activator tail), and the
engine caller 0x42c8e DISCARDS the 0x3a174 return (0x42c93/0x42c97
re-call 0x396cc clobbers EAX; 0x42c9c = ship-identity assert 0xbc4) with
zero order/ship-survival branches on the outcome. => the original pays
the guarantee-war clamp on a REPELLED invasion too; the rewrite's
capture-branch wiring is a DOCUMENTED UNDER-MODEL of that law (per-
attempt wiring = OQ-019 boundary, not authorised without the user's
per-ship decision). OUT-PARAM LAW (S4): 3rd arg EBX = out pointer; sole
writer 0x3a35e `mov [ecx],eax` (value = defense result, FORCED 1 iff the
attacker's ability byte row+0x19d == 0); neither caller pre-inits; the
engine path never reads it, the UI caller 0x3d951 reads ==1 to pick
message 0x1c vs 0x1d (0x21a20 @0x3d9bb).

## §20 — t256b: FULL LIVE n x n MATRIX CENSUS; AI-AI LADDER MEASURED DORMANT;
### ROW-12 DISPOSITION BANKED (2026-11-01)

The gap-row-12 open substance ("no inter-race state ladder") got its first
MEASUREMENT instead of a guess. Instrument: scripts/r256b_relmatrix.py over
work/r1/playcap/live-timeline.jsonl — the watcher's "relation" field already
carries the FULL matrix per slot (r1_playcap_watch.py relation(): states at
row*0x1ee+col+0x1c0, atts i16 at +0x1b2+2col, per-race th, third-party matrix
at 0x12fd6 — no bank dig needed). 65,751 unique relation rows / 24 sessions
(mtime-gap split) / PER-SESSION stale-echo watermark per the t255 law.
Tool pitfalls banked: (1) the relation object sits at line offset ~28800
(AFTER the ~28 KB ship_raw window) — r255d's head[:600]/tail[-260] slices
would MISS it; probe '"states": [[' from offset 600 instead; (2) nested
values are INDENTED JSON ('"n": 4,\n') — int() the comma-delimited slice with
.strip(); (3) "n" precedes "states" in the object, so a rel-slice parse must
derive n = len(states).

MEASURED (n=4 campaign [Chamachies, Orfa, Ungooma, Minions], names validated
§12):
1. STATE VALUE CENSUS over all trusted off-diagonal cells:
   {0: 118,268; 1: 539,740; 2: 90,992; 3: 136}. 52 transitions total.
2. PLAYER-PARTY pairs ever held {0,1,2} (vs Minions/Ungooma war, vs Orfa war)
   and {0,1,3} (the t1335 alliance, §16). AI-AI pairs ever held {0,1} ONLY —
   all six directed AI-AI cells, every session entry, every trusted row.
3. The 0-values are PRE-CONTACT cells (attitude 0); every 0->1 transition
   fires RECIPROCAL with attitude := START_ATTITUDE of the ISSUER observed on
   the issuer cell (e.g. t541 Orfa->Ungooma 0->1 att 0->423 == Orfa
   START_ATTITUDE 420 +/-; t567 Chamachies->Minions 0->1 att 0->320 ==
   Chamachies START 320) — matches the §13.4b scenario/contact seeding writer
   (case bl=0 copies [+0x1d5]=START_ATTITUDE while setting 1). 34 such
   transitions, all 0->1, no 1->0 anywhere.
4. POST-CONTACT AI-AI ATTITUDE BANDS vs the issuer's OWN thresholds (the
   ladder-firing lines): Orfa->Ungooma 409..466, Orfa->Minions 412..440,
   Ungooma->Orfa 256..470, Ungooma->Minions 316..431, Minions->Orfa 307..364,
   Minions->Ungooma 326..383 (348,936 cell-observations). Thresholds are
   STATIC in RAM (min==max across the corpus): DW {Orfa 210, Ungooma 200,
   Minions 290}; ACCEPT_ALLIANCE {570, 600, 600}. ZERO observations below the
   issuer's DECLARE_WAR line and ZERO above its ACCEPT_ALLIANCE line.
   => The inter-race ladder is REAL in state space but DORMANT in this
   campaign lineage: AI-AI attitudes never crossed any rung line, so no AI-AI
   war/alliance transition could fire. This is the 2nd independent corpus
   confirming §11's "AI 0->1 cells never advanced to 2 without the player's
   declared war" (the playcap sittings and the self-play ring are separate
   lineages of the same scenario).
5. Third-party matrix (0x12fd6) mirrors states cell-for-cell per §13.4a —
   census consistent (no divergence rows in transitions).

DISPOSITION (row 12, BANKED — decision, not a default): the rewrite KEEPS the
two-party projection permanently. Rationale, each clause cited:
(a) the ladder's STATE SPACE is already represented where it matters:
    DipPolicyState.atWar/.allied == the row's +0x1c0 byte (2=WAR t85b,
    3=ALLIANCE t189b §16), and war_[][] carries the engine-visible relation;
    what is NOT carried is AI->AI attitude CELLS.
(b) every consumer of an AI-AI cell that the rewrite has a counterpart for
    (applyAttackDipCost 0x43a4c, guaranteeWarOnInvasion 0x3a25a, hatredClamp
    0x440b5 third-party leg) either only exists for player-attacker cells at
    its cited call site (t204: "exists exactly when the attacker is the
    player", _wip_t204 D2) or is already wired as pure static clamp (t256);
    the attacked-bitmap consumer law is display-only (t206 §18).
(c) the measurement above shows the omitted state adds NO observable
    behaviour in any captured lineage (AI-AI cells never left {0,1}; bands
    never crossed a rung line). A rewrite that GUESSED AI-AI attitude
    dynamics (trade drift, mood sine) would ADD behaviour the corpus has
    never witnessed — worse than the documented boundary.
(d) the ladder FIRING law is already cited statically (§13 writer cases +
    third-party rungs 0x44c1a/0x44c71/0x44ce0), so if a future per-ship/
    multi-power model (OQ-019 boundary, user decision) needs AI-AI state, the
    law is in hand — the row's RE residue is nil; what remains is ENGINE
    BUILD, tracked like OQ-023's A7 residual, not an unknown.
Row-12 label corrected in ai-dossier.md accordingly. NO OQ ROW CLOSED
(strict-close: the gap map is a work item; the only live-measured negative
result here is "dormant in captured lineages", which does not close anything).

## §21 — t287 SECOND-CAMPAIGN CORROBORATION + NEGSCREEN POSTURE LAW
### + the "Extinct" row adjudicated (2026-11-03)

Production :9 fresh campaign (t1086, n=4 [Chamachies, Orfa, Ungooma,
Minions]) — a genuinely DIFFERENT lineage from t252/t253 (t1255) and t256b:
player here holds PEACE with Orfa AND Ungooma, WAR only with row 3 (old
campaign: war with Minions AND Ungooma). All reads READ-ONLY, zero turn
drift, zero proposals (Goodbye-only SOP held; 15 RFB clicks, ring t=1086
constant throughout). Screens: work/r1/t287-dip/.

1. NEGSCREEN OPTION SET IS POSTURE-INVARIANT ACROSS CAMPAIGNS at
   peace-adjacent posture: FIVE rows both seeds — Goodbye (hoisted),
   declare-war, propose-alliance, trade-starlanes, trade-stars; PLAYERDIP
   variance-bands IDENTICAL to t253 to the pixel: 327-341/358-367/387-396/
   416-425/448-454, ALIENDIP band 252-262. Orfa line "Uh oh.  What's wrong
   now?" == race02.dip:172 VERBATIM; Ungooma "How can we little Ungooma
   help you?" == race11.dip:173 DR_NoDipResponse with %m substitution
   re-confirmed on a new seed. Goodbye (480,334) closes directly to species
   menu on BOTH campaigns (t252 law replicates).
2. THE 'c' OVERLAY == WATCHER RAM, EXACT, first cross-seed pair: overlay
   lines "0 Biorythym (Neutral) / R0 Unknown 0 / R1 Peace 600 / R2 Peace 318
   / R3 War 318" vs watcher relation row at the same wall-minute: atts row0
   [_,600,318,318], states row0 [0,1,1,2] (0=pre-contact cell prints
   Unknown+0 per §20.3), RELNAMES 1=Peace 2=War per debugflags.md vendor
   table. "STARS CONTROLLED 0" == DAT_482fb=0/50 (t256b S1 reading holds on
   a new seed). Overlay render law MEASURED: 5 text lines at y 37-47/62-71/
   75-84/88-97/101-110 + "STARS CONTROLLED" line y 396-402 (x<127); toggles
   both directions (1329 px per toggle; 'c' and 'C' both arm it).
3. "EXTINCT" ROW ADJUDICATED — the label means ELIMINATED, not a name-table
   quirk, and clicking it CANNOT open NEGSCREEN. Evidence: (a) species-menu
   row 3 prints "Extinct" (4x-zoom verbatim; t252 saw the same string in the
   old campaign); static.txt:53 is a coswnd.cpp string; (b) help.txt:775
   verbatim: "You cannot contact species which are Unknown or Extinct.";
   (c) MEASURED: click (553,139) twice changed ONLY the row highlight
   (4562 px bbox (474,124,633,349) vs species-menu baseline; right half
   never becomes the negscreen layout — pixel-diff vs verified negscreen
   200607 px) — the engine refuses contact exactly as help says; (d) RAM
   still tracks the eliminated race: states[0][3]=2 (WAR), att 318, th row
   present — elimination does NOT scrub the relation matrix; (e) t252's
   INTEL census (ui-runtime.md §6b) listed rows ONLY for Chamachies/
   Ungooma/Orfa — no Minions row — corroborating zero-presence in the OLD
   campaign too. [inferred from (a)-(e)] the display-name slot for an
   eliminated species is replaced by the coswnd "Extinct" string; the
   per-race .dip name survives only in RAM tables. A vision read of a
   dialogue line on the "Extinct" screen ("We are the last of our kind.")
   was REFUTED by 3x zoom (no text anywhere in the strip) — kept here as a
   hallucination warning for future adjudicators, NOT as data.
4. Species-menu row geometry DIFFERS from t252 (rows at y≈61/100/139,
   pitch ~39, vs ~73/140/207): the t252 "(553,73)" hit law does NOT port
   across campaigns — always re-measure bands per sitting (consistent with
   the state-driven layout finding §6c).
5. INPUT LAWS FOR HOVER-ARMED MENUS (root-caused with witnesses, full
   detail docs/re/_wip_t287.md F2/F3): SDL rejects synthetic MotionNotify,
   so xsend warped clicks fire the STALE hovered row — witnessed: xsend
   click (318,333) 'Return to Current Game' at the title menu OPENED THE
   TUTORIAL SELECT (the row a VNC user had last hovered). The fix is a real
   XTEST motion channel: scripts/r287_vncinput.py (RFB 3.3 to the local
   x11vnc :5910; coords == X root; PointerEvent mask is the SECOND byte).
   Keyboard does NOT drive the title-menu highlight (Down x3 = 0 px).
   Production was recovered from this state (tutorial menu -> title ->
   Return to Current Game via verified RFB click) with the RAM campaign
   intact — RESUME.GAM md5 5b382afbb78918 verified untouched, no tutorial
   ever started, zero turn drift.
NO OQ ROW CLOSED (strict-close): every claim above corroborates already-
closed rows (OQ-009/015/023 families) or is an input-channel law outside the
ledger; the one genuinely new engine-behaviour measurement (#3) confirms
help.txt verbatim and reopens nothing.

---

## §22 — tFIRSTCONTACT ARRIVAL-NOTICE + CONTACT LAW (2026-11-28, verified)

Full derivation + verification log: docs/re/_wip_tFIRSTCONTACT.md S1-S13.
Distilled law (all cites work/ascend_restored.bin; strings extracted/ascend00/help.txt):

- DISPATCH (FUN_0004a74c 0x4a8c2..0x4a937, per-ship turn tail): fires ONLY at
  lane-progress==endpoint (0x4a8c2 fcomp [esi+0x9e]); owner==viewer ->
  FUN_00045e48, else iff (byte[star+0x15]|byte[star+0x14])&(1<<viewer) ->
  FUN_00046144.
- STAR LATCH: byte [star-idx table]0x48304 bit 0 gates BOTH legs FIRST
  (0x45e8d/0x45e9b/0x46213), set AFTER the queue (0x4611c/0x4623e); the only
  clearer image-wide is the scenario sweep 0x24e39. => ONE notice per STAR per
  game, not per pair, not per turn.
- CONTACT IS THE NOTICE BODY: EP_FINDRACE 0x45f0f..0x45f52 / mirror 0x461a8
  write state 0->1, attitude := own START_ATTITUDE, pair latch
  [emp*0x1ee+0x12fd6]+r := 1. A pair first met by arrival is state-1 before
  the §18 receive leg's adjacency grant runs the same turn.
- STRINGS VERBATIM (verified at the blocks' OWN headers this iteration):
  event04 @2612 text 2615-2616 (my ship arrives at an unknown race);
  event08 @2699 text 2702-2703 (unknown ship arrives where I am);
  event09 @2723 text 2726 (hostile ship enters; WAR relation).
  TRAP: 2744 is event10 ("The %s have become extinct") — an event09 cite at
  2744/2746 is the off-by-one-block error this audit caught and fixed.
- SA_KnowRaces (ability 4, HANSHAKS): SUPERSEDED BY tHANS-1 (see §24). The
  three consumer sweeps (191,438 instr; dispatcher 0x43b10 keyed row+0x19d-5
  cases 5..0xf only) were correct for the DISPATCHER and the chooser, but the
  ability's consumer is the SCENARIO-INIT loop FUN_00022ce4, which the sweeps
  did not cover. help.txt L1803 "talk to all other races from the start" IS
  live vendor law. The pin know_races_does_not_precontact_tFIRSTCONTACT was
  FALSIFIED by vendor saves and INVERTED to know_races_precontacts_everyone_tHANS1
  (+ know_races_ai_hanshak_seeds_state_only_tHANS1), mutations M1-M5 CAUGHT.
- PORT MODEL (campaign.cpp firstContactPhase, runs BEFORE combatPhase per the
  vendor's march-time ordering): noticeStar_ = per-star latch verbatim;
  contacted_ row 0 = relation state; presence proxy = owns target or a
  lane-adjacent star (documented, no per-race vision bytes port-side).
  The phase adds ZERO rng draws ITSELF, but skipping the adjacency grant
  shifts the visNext() stream (shareLaneVision/shareStarVision draw
  N=rand%mod+1): MEASURED seed 23 Control t1582 -> t1639, finite; recorded in
  record_playthrough.sh's run-B budget note (1600 -> 2000, T202B precedent).
- VERIFICATION STATE (2026-11-28): mutations M1-M6 ALL CAUGHT (restore md5
  7904fe4486a4ed9ffa68eb3a96083daf); LIVE headless witness: event04 fires
  verbatim exactly-once per run across 12 seeds (1..5 fires, never twice at
  one star); LEG B (event08/09) UNREACHABLE headless because the AI NEVER
  LAUNCHES (0 AI launches in 1600t x seeds 2/13/23/777, FC_DEBUG census; AI
  selector never builds a Shipyard, owners sit at 1 star) -- leg B is unit-
  pinned only; the star-latch SUPPRESS path likewise never fires live (all
  observed arrivals hit distinct stars). Honest negatives, not closures.


## §23 — tAI-AGGRESSION: THE VENDOR MOOD-DRIFT WRITER IS DECODED (FUN_0003ef2c);
### THE PORT'S EARLY-WAR CHANNEL IS A DIVERGENCE, NOT FAITHFUL CHOOSER LAW
### (2026-11-28, zero capture)

Task: post-tAI-LAUNCH the port declares war on the player at t143
(FLUDENTRI), t185 (KAMBUCHA), t250 (Orfa), t299 (Minions) with no grievance
it can name. Question: faithful vendor behaviour, or a second unmodelled
channel? ANSWERED BOTH WAYS with cited measurement.

### 23.1 The witness is deterministic (zero re-run)
/tmp/ailaunchB_{2,13,23,42}.log (existing post-fix runs): the four
declare-war turns and the t201 SNOVEMDOMAS alliance are IDENTICAL on all
four seeds. The chooser path draws no RNG, so diplomacy timing is
seed-independent — banked as a fact, it also means one replay proves the
mechanism for every seed.

### 23.2 The port mechanism (static, cited)
START_ATTITUDE > DECLARE_WAR for 21/21 races (measured dump of every
raceNN.dip; envelope 310..620 vs 130..450, §1). A ONE-SHOT mood overlay of
+-1..+-5 therefore cannot reach a threshold from the starting baseline, so
the witnessed wars require the delta to ACCUMULATE: decideDipAction
(rewrite/src/game/diplomacy.cpp:222-251) computes att = st->attitude +
int(mood(turn)) (doubled when m<0), tests thresholds on att, and then
`st->attitude = att` — the per-turn mood delta is folded into the baseline
EVERY TURN. Complete persistent attitude-writer set (grep, exhaustive):
init-at-START (campaign.cpp:290), decideDipAction:251, applyAttackDipCost
(campaign.cpp:2460, needs a player attack), guaranteeWarOnInvasion (2498,
needs an invasion). The seed-23 log has zero attack/invasion events before
t143, so :251 is the only channel that could have fired. Offline replay of
the exact arithmetic over race00..race05 reproduces the witness 5/5:
FLUDENTRI DW t143, KAMBUCHA t185, SNOVEMDOMAS PA t201, Orfa t250, Minions
t299 — and SNOVEMDOMAS BA t628 then DW t648. The replay also shows the walk
is SECULAR, not oscillation: FLUDENTRI attitude reaches -4844 by t4000, and
NO race ever emits ProposePeace again (war is one-way forever).

### 23.3 The VENDOR writer: FUN_0003ef2c (0x3ef2c..0x3f11d; the ONLY call
### site `call 0x3ef2c` in the retained code0.txt window [0x14bb0,0x82bb0)
### is 0x3ea7c, inside the per-race turn chain 0x3ea75/0x3ea7c/0x3ea83/0x3ea8a)
Disassembled from the banked work/r1/t180/code0.txt (t180 retained dump —
no new capture). Law, each leg a cited instruction:
- CADENCE 0x3ef35: `mov eax,ds:0x12e10 / idiv 0xa / test edx,edx / jne
  epilogue` — the drift fires ONLY on turn % 10 == 0.
- PHASE 0x3ef4e..0x3ef63: `mov esi,[rec+0x1d5] / sar esi,0x10` — the §9
  u32>>0x10 ALIAS law applies exactly as before (+0x1c5 dword >> 16 == word
  +0x1c7 = NEG_PLAYER_TURNS): the divisor is WORD[+0x1d7] = BIO_PERIOD per
  the §8 positional map. NO slot ambiguity (the earlier draft of this
  section got it wrong; the alias reading is the only one consistent with
  §8 AND with the values — START_ATTITUDE would make theta a constant).
  `idiv` remainder -> fild: theta = 2*PI * (turn mod BIO_PERIOD) /
  BIO_PERIOD.
- BLEND 0x3ef93..0x3f000: fld [rec+0x1dd]/[+0x1e1]/[+0x1e5] (BIO_SIN_X,
  HALF, TWICE floats per §8) each multiplied by sin(theta * K') via
  call 0x77556 (-> 0x77514 fsin loop), K=ds:0x1ffc=2*PI [verified from
  banked saves], the half-term angle scaled by ds:0x2004=0.5, the twice-term
  by 2.0 (ds:0x2008) — i.e. blend = SX*sin(th) + SH*sin(th/2) + ST*sin(2th).
  NO coefficient-normalisation anywhere (the port divides by |SX|+|SH|+|ST|;
  the vendor does not).
- CLAMP 0x3f004..0x3f061: if blend < 0 add ds:0x200c=-0.5 else add
  ds:0x2004=+0.5 (round-to-nearest bias), then clamp ABOVE by
  fild WORD[rec+0x1d9] (BIO_MAXPOSITVE) and BELOW by fild
  WORD[rec+0x1db] (BIO_MAXNEGATIVE).
- GOV BIAS 0x3f086..0x3f0b3: byte ds:0x13bc4 (the government byte, §17):
  ==2 -> add ds:0x2010=-2.0; ==0 -> add ds:0x2008=+2.0; else -> fld1 (+1.0).
  [verified constants: 41-45.sav all carry 2.0, 0.5, 2.0, -0.5, -2.0 at
  ds:0x1ffc..0x2010, gov byte ==1.]
- WRITE-BACK 0x3f0d4..0x3f114: loop over WORD ds:0x13b98 (race count, ==4
  in the n=4 playcap campaign), skip cells with state byte [ebx+0x1c0]==0
  (NO CONTACT) or alive-chain [row*0x1ee+0x12e19]!=0, and for each surviving
  cell: fild WORD[ebx+edx*2+0x1b2], fadd the blend+bias, call 0x76e08
  (frndint round-to-nearest, income-law.md:52), fistp back into the SAME
  WORD. THE WRITE IS CUMULATIVE — exactly one CUMULATIVE ADD per cadence
  tick, applied to every contacted cell of the race row.
- The player's own row additionally stores the blend at 0x3f06f..0x3f080
  (ds:0x7458c) when [rec]==ds:0x7458e (the human player index) — a display
  mood word, not a relationship write.

### 23.4 ADJUDICATION: the port channel is a DIVERGENCE
Simulating FUN_0003ef2c verbatim (cadence 10, clamp, gov bias) from
START_ATTITUDE with contact at t1, mean drift per cadence tick:
  race          START  DW    gap   gov0(+2)  gov1(+1, measured)  gov2(-2)
  Minions         340  290    50   +2.03      +1.03              -1.97
  SNOVEMDOMAS     340  250    90   +2.01      +1.01              -1.99
  Orfa            420  210   210   +2.01      +1.01              -1.99
  KAMBUCHA        350  250   100   +2.02      +1.02              -1.98
  HANSHAKS        440  150   290   +2.19      +1.19              -1.81
  FLUDENTRI       380  300    80   +2.00      +1.00              -2.00
At the MEASURED gov byte (==1) the vendor drift is POSITIVE for every race:
under the cited law no AI in the seed-23 campaign can EVER reach
DECLARE_WAR by mood drift, at any turn <= 4000. Only the gov==2 bias makes
war reachable, and then at t~253/400/452/504 (Minions/FLUDENTRI/
SNOVEMDOMAS/KAMBUCHA) — not the port's t143/185/250/299, and the port fires
at those turns with gov==1-equivalent arithmetic. The port's error class:
(a) it accumulates EVERY turn instead of every 10th (10x rate), (b) it
normalises the blend by the coefficient sum (shrinking per-tick magnitude to
+-1..5 instead of +-up-to-5 raw with the +-0.5 round bias), (c) it doubles
negative mood (`m*2`, an [inferred] rule) where the vendor's asymmetry is
the +-0.5 rounding bias plus the gov term, (d) it has no gov-bias term at
all, and (e) its drift starts at t1 against a baseline the vendor only
seeds AT CONTACT (§20.3). The t201 SNOVEMDOMAS alliance is the same defect
in the positive direction (the port crosses PROPOSE_ALLIANCE=760 from
START=340 in 200 turns; the vendor needs +420).
CORPUS CROSS-CHECK (scripts/tAIag_war_corpus.py, 188,946 relation rows / 36
sessions, zero capture): every 1->2 (PEACE->WAR) transition in the vendor
corpus is PLAYER-PARTY (16/16, earliest t887, median t1038); 26/36 sessions
enter already at war; ZERO AI-initiated AI->player or AI->AI war
transitions in trusted rows. Unattended drift step census at state-1 cells:
n=1055 steps, mean |d|=4.35, dominant single step -1 (362 positive / 693
negative), steps shared uniformly across a whole row (635/692 row-events
have one delta for all drifting cells — matching a per-RACE-ROW writer,
i.e. 23.3's shape). MAGNITUDE HONESTY: §15 measured Orfa unattended drift
at ~+3 per 10-turn interval, 3x the pure-BIO rate (+1.0/cadence at gov==1),
and the corpus census net is NEGATIVE (attack marks -20, alliance breaks) —
so the BIO channel of 23.3 is ONE contributor among cited others (§9 trade
bumps, §17 attack cost), not the whole attitude economy. That does not move
the verdict: NO cited vendor channel drives attitude DOWN toward
DECLARE_WAR at gov==1 from a contact-seeded baseline without player
hostility, while the port's does on its own at t143.
The raw cadence histogram is flat over turn%10 because
the playcap autosave cadence is ~5-10 turns and the corpus samples turns
1086-1335 densely only inside sittings — the cadence claim rests on the
instruction-level law (0x3ef35), not on the histogram; the histogram is
reported as-is, honestly.
VERDICT (strict-close discipline): the war-half question is ADJUDICATED —
no-grievance early war is NOT faithful chooser behaviour; it is the port's
own un-cited cumulative mood-walk channel. The chooser's shape (no
grievance input: state + attitude + tech-word + RNG cadence, §7) remains
faithful; the ATTITUDE FEED is not. Nothing closes an OQ row (no OQ covers
the drift writer; the law lands here as §23).

### 23.5 WHAT THE FIX IS (and what it is NOT)
Fix is NOT re-tuning the sine to delay the wars — that would be curve-
fitting. The cited-law fix: (1) gate decideDipAction's attitude write to
turn % 10 == 0 (cadence 0x3ef35), (2) drop the coefficient-sum
normalisation and the m*2 doubling, apply raw blend clamped to
[bioMaxNegative, bioMaxPositive] with the +-0.5 round bias, (3) add the gov
term (+2/+1/-2 from cfg_.govByte, already plumbed, campaign.h:178),
(4) seed attitude at CONTACT, not at t1 (§20.3; campaign.cpp:290 currently
seeds at game start). Under (1)-(4) with the measured gov==1, AI mood drifts
UP and early war disappears entirely — the AI then declares war only via the
OTHER cited channels (guaranteeWarOnInvasion 0x3a25a, applyAttackDipCost
0x43a4c, third-party rungs §7), which is exactly what the vendor corpus
shows (16/16 player-party wars, zero AI-initiated). CONSEQUENCE for the
user's feel-grading question: post-fix the galaxy should read peaceful
until provoked, matching the vendor. This is ENGINE BUILD (port the law,
pin it, mutate it) — queue as tAI-AGGRESSION-FIX; NOT done in this
iteration (one task per loop rule).
OPEN RESIDUES (honest): (i) the vendor's per-cell WRITE loop skips
cells with [row*0x1ee+0x12e19]!=0 (alive-chain) — semantics unmodelled
(OQ-023 territory, closed enum but chain field unmapped); (ii) the corpus
histogram cannot confirm turn%10 (autosave granularity), cited statically
only; (iii) whether the vendor's tech-word gate (§7 DAT_00013b9c hi>2) ever
BLOCKS a declaration in play is unmeasured (no live AI declarations exist in
the corpus to check against); (iv) the ds:0x7458c player mood word's UI
consumer is undecoded (display-only assumption, not cited).

### 23.6 THE FIX LANDED (tAI-DIPFIX-R2, 2026-11-29)
Legs (1)-(4) of §23.5 are ported verbatim: AttitudeModel::driftDelta
(cadence 0x3ef35, raw blend, +-0.5 bias, clamp, gov term after clamp) is the
ONLY attitude writer in decideDipAction (campaign wiring passes
contacted_ && cfg_.govByte); the t1 seed loop is deleted and
Campaign::seedContactAttitude fires at ALL THREE contact writers (0x45f13
site, 0x461a8 site, visibilityPhase receive leg). Pins test_dipdrift_taidf
L1-L6; mutations M1-M5 (cadence, bias sign, gov term, contact seed, contact
gate) 5/5 CAUGHT (scripts/tAIdf2_mutate.sh). CONSEQUENCE ADJUDICATED (the
one real decision; doctrine in _wip_tAI-dipfix.md): headless VICTORY requires
player hostility — gate 3l and the playthrough recorder run the scripted
first strike (--player-war-at 50; seed 2024 Extinct t405 MEASURED), the
expansion guard asserts anti-stall facts (launch + territory change) instead
of Victory, and an idle headless run idles PEACEFULLY exactly like the
vendor's unattended game (seeds 2/13, 600t: zero declarations, AI expands).

## §24 — tHANS-1: SA_KnowRaces DISCOVERED-FROM-START IS VENDOR LAW (2026-11-30)
### Scenario-init seeder FUN_00022ce4 final ability loop; D35 user law == vendor law.
MEASURED LAW (full evidence docs/re/_wip_tHANS1.md S1-S3):
- STATE MATRIX (vendor saves, ZERO capture): across 226 early saves (t<=12)
  from four independent fresh campaigns, EVERY pair touching the ability-4
  race holds relation state 1 at t=0 (20/20 touching pairs; Hanshak idx 2 in
  two 7-race campaigns, idx 4 in two 5-race), and NO other pair is nonzero
  (207 saves without an ability-4 race: zero nonzero cells anywhere early).
  State 1 at the first checkpoint before any ship moves => scenario-init seed.
- WRITER FUN_00022ce4 (ghidra decompile), final loop over race rows keyed by
  struct+0x1a3 (== DS row+0x19d ability byte, +6 struct/DS skew): branch
  ability==4 has NO player gate (an AI Hanshak seeds too, unlike the
  ability-3 branch's `race == ds:0x7458e` test). For every other race o:
  row(H) state[o] := 1, att[o->H] := row(H)+0x1d5 (H's own START_ATTITUDE);
  row(o) state[H] := 1, att[H->o] := row(o)+0x1d5 (o's own START_ATTITUDE).
  The attitude law is the t180 contact-transition seeding (diplomacy.md §20.3)
  applied at t0. ck001 arithmetic EXACT: Hanshak START 440 (race04.dip) lands
  on all four cells toward it; 340/440/310/320 (each other row's own START)
  land on the Hanshak's row.
- PORT (campaign.cpp ctor, after the contacted_ zeroing, before seedVisibility):
  for each ability-KnowRaces holder h: contacted_[h][o] = contacted_[o][h] = 1;
  attitude leg ONLY when h == kPlayer (dipState_ carries AI->player cells
  only — with an AI Hanshak both seeded cells sit on rows with no port-side
  home; documented residue). Consequences via EXISTING gates: playerKnows(H)
  true from t0 (campaign.h:255); drift + chooser run for the pair from t1
  (faithful — the vendor drift skips only state-0 cells 0x3f0d4); the Hanshak's
  first ARRIVAL does NOT fire event04 (state!=0 gate == EP_FINDRACE 0->1-only,
  §18). Pins know_races_precontacts_everyone_tHANS1 +
  know_races_ai_hanshak_seeds_state_only_tHANS1; mutations M1-M5 ALL CAUGHT
  (loop-off, holder-guard-off, each direction alone, attitude-off); suite
  679/0/0. DECISION NOTE: the D34 "Hanshak from turn 1 = ruling?" ask is
  DISSOLVED — implementing it is FAITHFUL, no deviation label needed.
