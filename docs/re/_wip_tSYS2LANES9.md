# tSYS2LANES-9 WIP — the vendor lane generator's acceptance law (0x23e00)

Assignment: docs/STATE.md NEXT ACTION tSYS2LANES-9 (residue named by
tSYS2LANES-8 F6b). Static disasm work/r331_disasm.txt + banked-save
measurement + port to rewrite mapgen. Prior laws reused from
_wip_tSYS2LANES6/7/8.md (cap table, key law record = endpoint + H, head law
head == n_stars).

## F1 STATIC — 0x23e00 IS "EVERY STAR PICKS ITS NEAREST ADMISSIBLE PARTNER,
## ONCE, IN STAR-INDEX ORDER". It is NOT a distance-sorted MST and NOT a
## per-cluster pass.
Read end-to-end (work/r331_disasm.txt lines 17354-17505, addresses 0x23e00..
0x24015). ecx = 0x12e10 = game base; n = WORD [game+0x3335] (== ds:0x16145);
star array base = game+0xdb5, stride 0x60.

  0x23e15 lea eax,[ecx+0x32ddb]; 0x23e1b call 0x76e30 (edx=0, ebx=0x2710)
        -> memset(ADJ, 0, 10000)  — ADJ is a 100x100 BYTE matrix at game+
           0x32ddb (row stride 0x64 = 100).
  0x23e2e..0x23e4a
        for i = 0..n-1: BYTE [i*100 + i + 0x32ddb] = 1   — the DIAGONAL is
        pre-set so a star is never its own candidate.
  0x23e64 outer counter A = WORD [esp+0x34] = 0; loop while A < n (0x23e69,
        0x23eca/0x23edb).
  PER-A GATE:
  0x23e7c eax = A; edx = starbase + A*0x60; eax = [edx] = class(A)
  0x23e92 dx  = WORD [edx+0x44] = count(A)
  0x23e96 cmp dx, WORD [class(A)*2 + 0x63c6]  -> 0x23e9e je skip-A
        A AT CAP CREATES NOTHING AT ALL (it is skipped, not retried).
  INNER (B = 0..n-1, 0x23ea0..0x23ee7):
  0x23ea0 esi = 0x1388 (5000)          = best distance, RESET PER A
  0x23eb7 WORD [esp+0x38] = -1         = best candidate index
  0x23ebc ebx = starA + 0x8            = A's f32 x (x/y/z at +0x8/+0xc/+0x10)
  0x23ef4 ebp = game + A*100           = ADJ row A
  0x23f04 cmp BYTE [ADJ[A][B]], 0 -> jne next-B   (already-lane pairs skipped)
  0x23f15 di = count(B); 0x23f1b cmp di, cap[class(B)] -> je next-B
  0x23f3b..0x23fa5 d2 = (Ax-Bx)^2 + (Ay-By)^2 + (Az-Bz)^2 as double
  0x23fa8 call 0x76da0 = sqrt (0x76da7..0x76dc5 = the negative/NaN matherr
        path; 0x76dcb fsqrt is the normal path)
  0x23fad call 0x76e08 = frndint with control word high byte 0x1f -> rounding
        mode 00 = ROUND TO NEAREST (ties to even); 0x23fb2 fistp -> INT d
  0x23fba cmp esi, eax / 0x23fbc jle next-B
        ACCEPT requires d < best, STRICTLY: so the FIRST (lowest-index) B wins
        ties, and the 5000 initial best means d >= 5000 is never accepted —
        an implicit distance ceiling of 4999 on head lanes.
  0x23fc2 esi = d; WORD[esp+0x38] = B
  AFTER INNER:
  0x23fd5 best == -1 -> skip A (A gets NO lane: the degree-0-star path)
  0x23fe7/0x23feb eax = starA, edx = star(bestB) -> call 0x21ad8 (the sole
        find-or-create allocator: cap-checked again at 0x21b36/0x21b45,
        adjacency-checked in 0x24834 at 0x2488b, sets ADJ both ways 0x248db/
        0x248fc, increments both counts 0x21b77/0x21b85)
  0x23ff0 success -> next A; failure -> assert 0x2a428(0x53a, 0xc12).

CONSEQUENCES (static, before measurement):
- AT MOST ONE head lane per star, so head lanes <= n_stars, and the head edge
  set is exactly {A -> argmin_B d(A,B) : A not at cap at its turn, candidate
  set non-empty}. This is why head == n_stars (F, tSYS2LANES8 F6b) — one lane
  per iteration, no iteration appends twice.
- The generator is DETERMINISTIC given (star index order, positions, class):
  no RNG anywhere in 0x23e00..0x24015. The "cluster structure" is therefore an
  EMERGENT property of mutual-nearest-picks (A picks B, B picks A => a 2-cycle
  component), not an input — the group builder 0x24018 runs after.
- DISTANCE IS 3D (x,y,z at star +0x8/+0xc/+0x10), rounded to nearest int. A
  2D port greedy head is not the same function.
- Allocator capacity: 0x2485c/0x2485f — lane pool holds 0x94 = 148 lanes;
  0x24834 returns 0 (refuse) when full.
- The tSYS2LANES-8 statement "the generator distance-sorts or bins candidates
  (0x23d1a..0x23db6)" is superseded: 0x23d1a..0x23db6 is a DIFFERENT function
  (0x23e00 is the generator); inside 0x23e00 there is no sort — it is a linear
  scan keeping the running argmin.

## F2 MEASURED (scripts/tSYS2LANES9_sim.py, scripts/tSYS2LANES9_metric.py) —
## THE ACCEPTANCE LAW IS TRUNCATED-3D-DISTANCE NEAREST NEIGHBOUR: 100/100
Simulating F1 verbatim against the two unique vendor maps in the bank corpus
(bank-play-20261111/49.sav campaign, bank-t273-tutorial645/48.sav tutorial):

    metric hypothesis                      campaign   tutorial
    d = TRUNC(sqrt(dx^2+dy^2+dz^2))          50/50      50/50   <-- THE LAW
    d = round-to-nearest (first guess)       49/50      50/50
    d = raw float, no rounding               49/50      50/50
    d = squared distance                     49/50      50/50
    manhattan-3D                             41/50      42/50
    chebyshev-3D                             42/50      41/50
    2D (xy only)                             17/50      16/50

TRUNCATION IS THE DECISIVE VARIABLE, and it is a STATIC FACT I first read
WRONG: 0x76e08 does `fnstcw; push; mov BYTE [esp+0x1],0x1f; fldcw; frndint`,
so control-word bits 8..11 = 0b1111 -> PC=11 (extended precision) and
RC=0b11 = TRUNCATE TOWARD ZERO. My first transcription read RC as 00
(round-to-nearest-even) and scored 49/50; the single divergence was
campaign Oslo(idx25): Mukwonago d=218.411569 vs Vega d=218.873133 — under
truncation BOTH are 218, a tie, and the strict `jle` at 0x23fbc keeps the
earlier-scanned Vega (index 0 scanned before index 9). Truncation is therefore
load-bearing twice over: it both defines the metric and manufactures ties that
the scan order then breaks.

TIE-BREAK DIRECTION IS ALSO MEASURED, not assumed: flipping `bestd > d` to
`bestd >= d` (highest index wins ties) drops the score to 48/50 + 50/50 =
98/100. So the strict `jle` at 0x23fbc -> LOWEST STAR INDEX WINS TIES is
confirmed by measurement, and ties are COMMON (2 of 50 campaign picks are
ties), not a corner case.

FALSIFIED ALTERNATIVES for the one 49/50 divergence (scripts/tSYS2LANES9_tie.py,
tSYS2LANES9_tie2.py):
  H1 position drift: REFUTED — star (idx,x,y,z,class) tuples are BYTE-IDENTICAL
     across all 20 saves of the campaign bank (max drift 0.0).
  H2 cap saturation at Oslo's turn: REFUTED — Mukwonago (class 5, cap 4) held
     creation-count 2 when Oslo (idx 25) was processed; it was admissible.
  H3 pool order != creation order: REFUTED as an explanation, and a LAW in its
     own right — the head lanes occupy pool slots 0..n_stars-1 in EXACTLY the
     generator's creation order: 50 distinct first-endpoints over 50 head
     edges, every star appears exactly once as a first endpoint, and the sim's
     creation ORDER matches the pool order edge-for-edge (not just as a set)
     under the truncation law.
  METRIC IS 3D, NOT 2D: 2D scores 17/50. The z term is real.

SO THE CLUSTER STRUCTURE IS AN EMERGENT OUTCOME, EXACTLY AS tSYS2LANES-8
GUESSED, AND NOW MEASURED: 0x23e00 is ONE global pass in star-index order
(caller 0x234a4 calls it once, right after zeroing the lane pool at 0x234b5 and
zeroing the lane counter [game+0x49c3]; group builder 0x24018 and connector
pass 0x2446c run AFTER it at 0x2350c/0x23513). The vendor head graph's 6
components are what "every star links to its truncated-nearest admissible
neighbour, once" produces on these two maps — measured 6 components on BOTH
maps by the sim, matching the real maps' 6 exactly (tSYS2LANES6's "7
components" was computed under the off-by-0xC0 key; the corrected-key count is
6, and the sim reproduces it). No cluster input, no RNG, no distance sort.

FULL LAW (what the port must implement):
  for A in 0..n-1:                                   # star-index order
      if count[A] == cap[class[A]]: continue         # 0x23e96
      best = -1; bestd = 5000                        # 0x23ea0/0x23eb7
      for B in 0..n-1:
          if lane_exists(A,B) or A==B: continue      # 0x23f04 (adj matrix,
                                                     # diagonal pre-set 0x23e3a)
          if count[B] == cap[class[B]]: continue     # 0x23f1b
          d = int_trunc(sqrt(dx^2+dy^2+dz^2))        # 0x76da0 + 0x76e08 RC=11
          if d < bestd: bestd = d; best = B          # strict: lowest idx wins
      if best < 0: continue                          # 0x23fd5 -> star gets 0
      create lane A-best                             # 0x21ad8 -> 0x24834
The 5000 initial best is a REAL CEILING (0x23ea0): a star whose nearest
admissible neighbour is >= 5000 units away gets NO head lane. Neither vendor
map exercises it (max head distance observed is far below), so it stays a
static-only reading, not a measured one.

## F3 MEASURED (scripts/tSYS2LANES9_flag.py, both vendor maps, flag byte read
## directly at lane+0x23 bit0) — THE tSYS2LANES6 "TAIL IS THE MERGE SET,
## 0/N REDUNDANT" CLAIM IS REFUTED
The flag law itself reconfirms: flagged lane indices are EXACTLY
[index >= n_stars] on both maps (campaign 50..57, tutorial 50..55), so the
head/tail split by array position is right. But the tail is NOT a spanning
completion:
    campaign  head 6 components -> needs 5 merges; tail has 8 edges:
              5 merges + 3 REDUNDANT cycle-closers
              (Phoebe-Willy, Philadelphia-Shlupp, Vernunft-Atropos)
    tutorial  head 6 components -> needs 5 merges; tail has 6 edges:
              5 merges + 1 REDUNDANT cycle-closer (Sarsaparilla-Icarus)
The old "0/8 and 0/6 redundant" figure (tSYS2LANES6 F4, still quoted in
rewrite/src/game/mapgen.h's Lane comment and pinned by
test_lane_connector_flag_is_the_merge_set_tsys2lanes7 check (2)) is
arithmetically impossible and was never checked: merging 6 components to 1
takes 5 edges, so an 8-edge tail MUST contain 3 cycles. tSYS2LANES8 F4 said
the component/redundancy numbers "survived" the key fix because relabelling is
an isomorphism — true of the graph, but the NUMBER being carried was wrong
before the fix, not just mislabelled.
CONSEQUENCES:
- The vendor's group/connector pass 0x2446c adds MORE THAN a spanning
  completion: exactly (components-1) merges PLUS extra redundant links
  (3 on the campaign map, 1 on the tutorial). Its selection law for the extra
  links is UNMEASURED — named seam, next task.
- The port's Kruskal connector pass is merge-only, so it reproduces the
  vendor's MERGE count (5 on both maps) but not the extra links. Port
  connectors now average 4.92 over 200 seeds (min 1, max 9) against the
  vendor's 5 merges + 3/1 redundant = 8/6 total. The connector-count gap is
  now precisely the unmeasured redundant-link law, not a head-graph defect:
  the port's head graph averages 5.92 components vs the vendor's 6 on both
  maps (measured, scripts/probe run over 200 seeds).

## F4 MEASURED — THE HEAD LAW IS head <= n_stars, NOT head == n_stars
tSYS2LANES8 F6b stated the head law as "head lanes == star count EXACTLY".
That is an OBSERVATION ON TWO MAPS, not the law. The law (F1, static) is
AT MOST ONE head lane per star, so head <= n_stars, with a star getting NONE
when it is already at cap[class] at its own turn (0x23e96 skips A entirely) or
when every candidate is already adjacent/capped (0x23fd5 best == -1 path). On
the two vendor maps no star was capped at its own turn, so head == n there;
over 200 port seeds the transcribed law lands head == n in 157/200 runs and
47..49 in the other 43 (mean 49.77). The pins that asserted headN == n
(test_laneconn_tsys2lanes7 check (6), test_lane_class_cap_binds_..._tsys2lanes8)
are re-anchored to the measured law: headN <= n, and headN == n when no star
hits its cap before its own turn. Mean degree follows: 2*head/n + 2*conn/n,
so the port's mean drops from 2.36-2.72 (forced head == n) to 2.19, against
the vendor's measured 2.32 (campaign) / 2.24 (tutorial) — the remaining gap is
F3's unmeasured redundant tail links.
