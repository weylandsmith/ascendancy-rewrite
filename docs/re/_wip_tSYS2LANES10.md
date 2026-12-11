# tSYS2LANES-10 WIP — the vendor group/connector pass 0x2446c: which extra
# links, and how many.

Assignment: docs/STATE.md NEXT ACTION tSYS2LANES-10 (residue named by
_wip_tSYS2LANES9.md F3: the vendor tail is 5 merges + 3 redundant on the
campaign map, 5 merges + 1 on the tutorial, and the merge-only Kruskal port is
short by exactly that). Reused laws: cap table + key law (_wip_tSYS2LANES8.md),
truncated-distance metric + head generator + head<=n (_wip_tSYS2LANES9.md).
Static source: work/r331_disasm.txt lines 17507-18111 (0x24018 group builder,
0x241fc group flood, 0x2446c connector pass), caller 0x234a4 lines 16792-16825.

## F1 STATIC — THE CONNECTOR PASS IS A *LOOP* DRIVEN BY A PACKED MAP PARAM,
## AND EACH PASS ADDS EXACTLY (n_groups - 1) LANES, ONE PER GROUP PAIR.
The caller 0x234a4 (work/r331_disasm.txt:16792) is the whole map-lane
generator, and it is NOT straight-line:

    0x234b5 memset(game+0x3337, 0, 0x168c)      ; zero the lane pool
    0x234bf WORD [game+0x49c3] = 0              ; lane count = 0
    0x234c8 call 0x23e00                        ; THE HEAD GENERATOR (once)
    0x234cd WORD [game+0x32dd1] = 2             ; LOOP HEAD
    0x234d6 if ((DWORD [game+0x32dcf]) >> 16) <= 1: goto done   ; 0x2349e
    0x234e4 for star in 0..n-1: WORD [starrec+0x06] = -1        ; clear owners
    0x2350c call 0x24018                        ; rebuild groups + centroids
    0x23513 call 0x2446c                        ; one connector pass
    0x23518 jmp 0x234d6                         ; loop while param>>16 > 1
So 0x234a4 = "generate head lanes, then run K connector passes", where
K-1 = (DWORD [game+0x32dcf]) >> 16 - 1. The parameter is PACKED: 0x32dcf is
read as a DWORD and split with `sar eax,0x10` everywhere it is used
(0x234d6, 0x244a6, 0x2420e, 0x25b93) — high WORD = this pass counter, low WORD
= something else (0x244a6 only ever tests the high word). NO WRITE TO 0x32dcf
APPEARS ANYWHERE IN THE DISASM WINDOW (grep 0x32dcf: 5 sites, ALL reads at
0x234d6/0x2352a/0x2420e/0x244a6/0x25b93) — so it is initialised by the
map/loader path outside this window; MEASURE IT FROM SAVES (its runtime value
is the whole K of the law).
  *** THIS IS THE ANSWER TO "WHY 8 AND NOT 5": a second pass over already
  connected groups cannot produce a merge, it can only produce a REDUNDANT
  link. n_groups-1 edges per pass, and the passes after the first are exactly
  the redundant edges tSYS2LANES-9 F3 found. ***
  Consistency check on the flag: 0x2446c sets lane+0x23 bit0 (0x247f7) on
  EVERY lane it creates, and the head lanes are flagged too on both vendor
  maps (tSYS2LANES9 F3: flag == index >= n_stars) — because the head lanes
  were created BEFORE 0x32dd1 was set to 2 ... [MEASURE: what sets the flag]

## F1b MEASURED/CORRECTED — [game+0x32dcf]>>16 IS *THE GROUP COUNT*, NOT A
## PASS COUNTER. The DWORD at 0x32dcf and the WORD group counter at 0x32dd1 are
## THE SAME TWO BYTES (0x32dcf + 2 == 0x32dd1), so every `sar eax,0x10` on the
## DWORD is just reading the group count. scripts/tSYS2LANES10_state.py reads
## 0x32dcf = 0x00010000 in BOTH bank maps (hi16 = 1, lo16 = 0) and
## [0x32dd1] = 1 group with mean_group 50 == n_stars: the post-generation
## end-state of a fully-connected lane graph, which is exactly the loop-exit
## condition. No write to 0x32dcf/0x32dd1 exists outside 0x234cd (set 2),
## 0x24070 (inc per flood root), 0x24081-adjacent memset-zero of the group
## table (0x2402f zeroes game+0x30701..0x32dd1, i.e. the table but NOT the
## count WORD, which 0x2402f's preceding instruction zeroes explicitly), and
## 0x26271/0x262e9 (the save/load serializer at 0x25b93 reads it back).
CONSEQUENCE — THE PASS LOOP IS DATA-DRIVEN AND SELF-TERMINATING:
  0x234cd sets count = 2  -> FORCES AT LEAST ONE CONNECTOR PASS unconditionally
  loop exits when the rebuilt group count reaches 1.
So K (passes) = the number of rebuilds needed to reach one component, and each
pass emits ONE LANE PER GROUP (not n_groups-1 — see F3 correction below):
  campaign: 6 head components -> pass 1 emits 6 lanes; if 2 components remain,
            pass 2 emits 2 more -> 8 total (the measured tail).
  tutorial: 6 head components -> pass 1 emits 6 lanes and reaches 1 component
            -> 6 total (the measured tail).
That is the shape that explains "8 and 6, not 5": a pass can create a
REDUNDANT edge because the adjacency matrix game+0x32ddb is NOT reset between
passes (nor within one) — it is only memset by the head generator at 0x23e1b —
so a later group's lane can close a cycle an earlier group's lane just opened.

## F2 STATIC — GROUP RECORD LAYOUT (stride 0x19e) AT game+0x30701
0x244d3 `add eax,0x30701` then `imul group_index, 0x19e`:
  +0x000 .. +0x18f   member pointer array: DWORD ptrs to STAR RECORDS
                     (0x24551 [esi+eax*4] -> 0x24554 [eax] deref -> star rec)
  +0x190            WORD member count (0x2452b/0x24545/0x247b3)
  +0x192            f64 group CENTROID (0x240c0 sums member x/y/z then
                    0x2413a divides by count; 0x245ff `lea eax,[ebx+0x192]`)
  [MEASURE: stride 0x19e and the +0x190/+0x192 fields from a save]
Group BUILDING (0x24018): zeroes a 0x26d0-byte group table (0x2402f), then for
each star whose OWNER WORD [starrec+0x06] == -1 (0x24061) calls the flood
0x241fc and increments the group count [game+0x32dd1] (0x24070). So groups ==
connected components of the CURRENT LANE GRAPH, and the owner word is
[starrec+0x06] (the same field the caller clears to -1 at 0x234f8 each pass).
0x241fc is a recursive flood: sets [star+6] = group index (0x2420a), then walks
the star's lane slot array [star+0x2c+4k] -> lane record -> [lane+4] = the
OTHER endpoint (0x2425c/0x2425f) and recurses on every unowned neighbour
(0x24250/0x2426c). Group count [game+0x32dd1] is set to 2 by the caller at
0x234cd BEFORE the builder runs, and the builder increments it per flood root.
  [MEASURE: does the builder overwrite or start from 2? 0x24081 zeroes
   0x32dd5 (a member-total accumulator), NOT 0x32dd1 — so the count at
   0x234cd must already be reset. MEASURE [game+0x32dd1] in saves.]

## F3 STATIC — ONE PASS, VERBATIM (0x2446c), reads as:
  0x24487 assert [game+0x32dd1] != 0                       (0x2a428 0x5f2)
  0x244a6 if (([game+0x32dcf]>>16) == 1) return            ; nothing to do
  0x244be n_groups = WORD [game+0x32dd1]
  0x244d3 grpbase = game + 0x30701
  0x244dc loop i = 0 .. n_groups-1:
    0x2450a eax = ([esi+0x18e]>>16) / ([game+0x32dd3]>>16)   ; idiv, group
                                            TOTAL-SLACK / divisor — RESULT
                                            DISCARDED (0x24519 zeroes
                                            eax/edx). DEAD CODE — see F5.
    0x2452b best_slack_member = none; hub_dist = 0x1869f (99999) at 0x2451d/54
    0x24544 member loop k = 0 .. count-1 (0x24545/0x2453c):
        cap   = WORD [[member]+0x63c4 >> 16]      ; = cap table (0x63c4>>16
                                                   == 0x63c6 entry, tSYS8)
        slack = cap - WORD [member+0x42]          ; 0x24565/0x24573
        if slack <= best_slack: next member        ; 0x2458a jle  -> STRICTLY
                                                   ; greater slack wins, so
                                                   ; EARLIEST member wins ties
        else best_slack = WORD [cap_table[cls]] - [member+0x44]  ; 0x24590
             best_member = member                  ; 0x24599
    0x245a4 if best_member == 0: assert 0x2a428(0x614,0xc4a)   ; no-slack grp
    0x245d2 CROSS loop j = 0 .. n_groups-1, j != i (0x245d7 skips own group):
        m = group[j].member[k]
        d = TRUNC(sqrt(|centroid(group i) - pos(m)|^2))   ; 0x245ff..0x24679
            (0x76da0 sqrt, 0x76e08 frndint RC=11 TRUNCATE — tSYS9 F2 law)
        if d < hub_dist: hub_dist = d; hub = m            ; 0x24681 jge skips,
                                                   ; so EARLIEST wins ties
    0x2469d if hub == 0: assert 0x2a428(0x628,0xc58)
    0x246b2 inner loop t = 0 .. count(group j_of_hub)-1 (bound [ecx+0x190]):
        m = group[j_of_hub].member[t]
        if ADJ[hub][m] != 0: continue              ; 0x246e4 adjacency matrix
        cap = WORD[[m]+0x63c4>>16]; if cap - [m+0x42] == 0: continue  ; 0x2479c
        d = TRUNC(sqrt(|pos(hub) - pos(m)|^2))     ; 0x24707..0x24798
        if d < hub_dist: hub_dist = d; best_m = m  ; 0x247a4 jge skips
    0x247c0 if best_m == 0: assert 0x2a428(0x641,0xc66)
    0x247dd create lane (best_member, best_m) via 0x21ad8
    0x247f7 lane+0x23 |= 1        ; THE CONNECTOR FLAG
    0x247fb star_a+0x18 |= 1; 0x24808 star_b+0x18 |= 1   ; a star-side flag
  So ONE PASS emits exactly n_groups-1 lanes, one per group i>0 paired with a
  group-i member: SOURCE = the member of group i with MAXIMUM SLACK
  (cap - [star+0x42]), tie -> lowest member index; TARGET = the nearest
  (truncated 3D) member of the hub's own group that is NOT already adjacent
  and still has slack, tie -> lowest member index. [MEASURE]

## F4 STATIC (this iter, 2026-12-11) — FULL PASS TRANSCRIPTION + LOOP LAW.
### F4a CORRECTION to F1/F3: 0x32dcf>>16 IS THE GROUP COUNT ITSELF, and one
### pass emits n_groups lanes, not n_groups-1.
  0x30701 + 0x26d0 == 0x32dd1, so the group builder's memset
  `mov WORD [eax+0x26d0],0` at 0x2402f zeroes THE GROUP COUNT WORD, and the
  builder then `inc WORD [edi+0x32dd1]` once per flood root (0x24070). The
  caller's `mov WORD [ecx+0x32dd1],2` at 0x234cd is therefore NOT a seed: it
  only forces ONE entry into the loop whose test at 0x234d6 reads the same
  word. Loop shape (0x234a4, lines 16792-16818):
      count = 2                          ; 0x234cd  (force first pass)
      LOOP: if (count <= 1) goto done    ; 0x234d6
            for star: [star+0x06] = -1   ; 0x234e4 clear owners
            build groups                 ; 0x2350c -> count = #components
            ONE connector pass           ; 0x23513 -> creates count lanes
            jmp LOOP
  The pass's outer loop is `i = 0 .. n_groups-1` (init [esp+0x6c]=0 at 0x244c5,
  bump-and-test at 0x2480c..0x24823 `jl 0x244dc`) and EVERY iteration ends at
  0x247dd `call 0x21ad8` (create lane) + 0x247f7 `or BYTE[lane+0x23],1`.
  => tail lanes = C_1 + C_2 + ... where C_k = components at pass k.
  ARITHMETIC FIT (measured by tSYS2LANES9_flag): campaign C1=6 -> pass1 6
  lanes leaves C2=2 -> pass2 2 lanes -> 8 total = 5 merges + 3 redundant
  (2 cycles in pass1, 1 in pass2). Tutorial C1=6 -> pass1 6 lanes reaches
  C2=1 -> stop -> 6 total = 5 merges + 1 redundant. Both measured tails fit
  with NO free parameter. [inferred from static + the tSYS9 tail census; the
  per-edge WHICH is what the sim must prove]

### F4b SOURCE SELECT (0x2452b..0x245a4), per group i:
  best_slack starts 0 ([esp+0x68]=0 at 0x24532, compared as [esp+0x66]>>16).
  for k = 0..count_i-1 in GROUP MEMBER ORDER:
      slack = (WORD[class*2+0x63c6]) - (WORD[star+0x44])   ; 0x24590/0x24597
      (0x24558/0x24565 compute the same slack as [class*2+0x63c4]>>16 minus
       [star+0x42]>>16 — the same two WORDs, since WORD@0x44 == DWORD@0x42>>16)
      if slack <= best_slack: next        ; 0x2458a jle -> STRICTLY greater
      best_slack = slack; src = member    ; so FIRST member wins ties
  No member with slack>0 -> assert 0x2a428(0x614,0xc4a) at 0x245a4 (release
  build: logged, execution falls through with src=0 — never observed).

### F4c HUB SELECT (0x245d2..0x24697): hub group j = argmin over j != i of
  TRUNC(sqrt(|pos(src) - CENTROID(group j)|^2)), centroid = group+0x192/0x196/
  0x19a as THREE FLOATS (not f64: 0x24605/0x2460f/0x24619 fsub three DWORDs),
  computed at 0x240a1..0x2416x as sum-of-floats * (1/count) (fild count; fld1;
  fdivrp = REVERSE divide -> 1/count; fmul). Strict `jge skip` at 0x24683 so
  the LOWEST group index wins ties. Distance is from the SOURCE MEMBER's own
  position, not group i's centroid.

### F4d TARGET SELECT (0x246b2..0x247b2) over members m of the HUB group only:
  skip if ADJ[src][m] != 0 (0x246e4, matrix game+0x32ddb indexed by
  WORD[src+4]*100 + WORD[m+4], the SAME matrix the head generator set at
  0x23e3a and 0x24834 keeps updated both ways)
  skip if cap(class(m)) - WORD[m+0x44] == 0 (0x2479c `je`)
  d = TRUNC(sqrt(|pos(src)-pos(m)|^2)) (0x76da0 sqrt, 0x76e08 frndint RC=11
      TRUNCATE — tSYS9 F2 law reused, not re-derived)
  keep if d < best (0x247a4 jge skip, best starts 99999 at 0x24514/0x24521,
      reset per group i) -> FIRST member wins ties
  then 0x247dd create(src, m) via 0x21ad8 -> lane+0x23 |= 1 (the connector
  flag), star_a+0x18 |= 1, star_b+0x18 |= 1.
  NOTE [ecx+0x190] is NOT a threshold: it is the hub group's MEMBER COUNT
  (group stride 0x19e, count WORD at +0x190) — the WIP's open question.

### F4e GROUP BUILD 0x24018 + FLOOD 0x241fc (needed for the tie-break ORDER):
  groups = connected components of the CURRENT lane graph, discovered by
  scanning stars in INDEX ORDER (0x2404b..0x2407f over [game+0x3335] stars,
  owner word [star+0x06] == -1 starts a flood); group index = discovery order
  (0x2420a writes the current count). Member ORDER inside a group is the DFS
  PRE-ORDER of 0x241fc: append self (0x24400 appends at [grp+0x190] and incs
  the count), then walk the star's lane slots [star+0x2c + 4k] in SLOT ORDER
  (slot order = lane CREATION order, 0x21b73/0x21b81), visiting endpoint
  [lane+0] first then [lane+4] (0x24241..0x2426c), recursing into each.
  Group record: stride 0x19e, members = DWORD ptrs at +0x00..+0x18f (assert
  count < 100 at 0x2443c; assert group index < 24 at 0x2440c — release-logged,
  not enforced), count WORD +0x190, centroid f32 x/y/z +0x192/0x196/0x19a.
  Member cap assert 0x2443c fires at 100 members; campaign/tutorial groups
  measured 50 members in one group (tSYS2LANES10_state.py) so it is not hit.

### F4f CREATE 0x21ad8 REFUSALS (0x21b39/0x21b4d -> 0x21d95 returns 0):
  refuses if WORD[A+0x44] == WORD[classA*2+0x88f76] (the STATIC cap table the
  head generator also uses) or WORD[B+0x44] == WORD[classB*2+0x63c6] (the
  runtime cap copy). Both are compared against the same CAP[] the head sim
  already validated, so the sim needs no second table.

## F5 MEASURED — THE LAW REPRODUCES BOTH VENDOR TAILS EXACTLY, IN ORDER.
scripts/tSYS2LANES10_sim.py (this iter) replays F4 on top of the VENDOR head
edges of the two bank maps. Result:
  campaign 49.sav : sim tail 8 (passes n_groups 6 then 2) == vendor tail 8,
      SET EQUAL 8/8 AND CREATION-ORDER EQUAL:
      Oslo-Mukwonago, Vernunft-Buntrusol, Smorgasbord-Zilker, Phoebe-Willy,
      Feculon-Sarsaparilla, Philadelphia-Shlupp, Corncob-Millitrin,
      Vernunft-Atropos
  tutorial 48.sav : sim tail 6 (one pass, n_groups 6 -> 1) == vendor tail 6,
      SET + ORDER EQUAL:
      Hurble-Smorgasbord, Bosporus-Chloros, Icarus-Nougat, Sarsaparilla-Icarus,
      Ungridge-Bindacia, Zilker-Bob
  The three campaign "redundant" edges and the tutorial's one are REPRODUCED,
  not special-cased: pass 1 of 6 groups creates 6 lanes of which 4 merge and 2
  close cycles (Phoebe-Willy, Philadelphia-Shlupp), leaving 2 components, so
  the loop runs a second pass creating 2 more (1 merge Corncob-Millitrin, 1
  cycle-closer Vernunft-Atropos). Tutorial: pass 1's 6 lanes reach one
  component, loop exits, and Sarsaparilla-Icarus was already a cycle-closer
  inside pass 1.
  WHAT MAKES IT WORK (the three things a merge-only Kruskal tail gets wrong):
   (1) one lane per GROUP per pass (n_groups lanes, not n_groups-1) — the
       extra lane is what closes a cycle;
   (2) the source is MAX-SLACK (cap - degree) within the group, first member
       wins ties, NOT a nearest-neighbour/minimum-edge rule;
   (3) the target is the nearest hub-group member BY TRUNCATED 3D DISTANCE
       subject to ADJ==0 and slack>0 — the hub group is chosen by distance to
       the group's CENTROID, so the target group and the target member are
       chosen by two DIFFERENT distance metrics.
  THE LOOP TERMINATES BY DATA, NOT BY A COUNTER: 0x234cd's `WORD[game+0x32dd1]
  = 2` only forces one entry (0x30701+0x26d0 == 0x32dd1 so the group builder's
  memset at 0x2402f zeroes the count and 0x24070 incs per flood root); the
  loop re-runs while the rebuilt component count > 1, and each pass can only
  reduce it, so K = the number of rebuilds needed to connect the map. K is
  therefore DERIVED, not a parameter: campaign K=2, tutorial K=1.
  ADJ IS NEVER RESET INSIDE THE LOOP (memset only at 0x23e1b in the head
  generator; 0x248db/0x24902 set it per created lane) — that is WHY a later
  group in the same pass can close a cycle a previous group just opened.
  MEASURED RESIDUAL: none on these two maps. Both tails are reproduced
  edge-for-edge in creation order, so the row's "must reproduce WHICH extras"
  bar is met on the available evidence (2 maps, 14 tail edges).

## F6 MUTATION BATTERY (scripts/tSYS2LANES10_sim.py variants, 2026-12-11) —
## WHICH CLAUSES THE TWO VENDOR MAPS ACTUALLY CONSTRAIN. Each row breaks ONE
## clause of F4 and re-runs the two-map reproduction (campaign / tutorial):
  A hub group chosen by nearest MEMBER instead of centroid  -> tutorial MISMATCH
  B source = first member with slack instead of MAX slack   -> BOTH MISMATCH
  E zero-slack target skip (0x2479c) removed                -> campaign MISMATCH
  G one lane per pass = n_groups-1 instead of n_groups      -> campaign MISMATCH
  H loop runs ONE pass instead of until one component       -> campaign MISMATCH
  K hub distance from group i's centroid instead of the
    SOURCE MEMBER's position                                -> BOTH MISMATCH
  NOT discriminated by these two maps (clause kept because the disasm says so,
  but no tie/binding case occurs in 14 vendor tail edges):
  C target tie-break first-vs-last-wins; D hub tie-break;
  F adjacency skip 0x246e4 (no candidate pair is already adjacent here);
  H' resetting ADJ between passes; J trunc-vs-round on the TAIL metric
  (tSYS9 F2 proved truncation load-bearing on the HEAD metric; the tail's
  distances happen to have no boundary case in these maps).
  => The law's load-bearing core, as measured: max-slack source, centroid-hub
  chosen from the source's own position, per-group lane emission, the repeated
  pass loop, and the zero-slack target skip. Everything else is transcription
  fidelity without a current witness — do NOT cite C/D/F/J as measured.

## F7 PORTED (2026-12-11). rewrite/src/game/mapgen.cpp connector pass
REPLACED: the merge-only Kruskal completion is gone; the pass is the F4
transcription (groups in flood-discovery order, members in DFS pre-order over
lane-creation order, max-slack source, centroid hub, nearest non-adjacent
non-full hub member, capped create, loop until one component). Measured on the
PORT over 200 seeds x 50 stars (scripts/probe_tsys2lanes10_port.cpp):
  head mean 49.77 (unchanged — head pass untouched), tail mean 6.54 (was 4.92
  merge-only; the vendor's two maps are 8 and 6), redundant tail edges mean
  1.62 (vendor: 3 and 1), mean degree 2.252 (was ~2.19; vendor 2.32/2.24),
  0 duplicate lanes, 0 disconnected galaxies, 0 seeds with an empty tail.
  Suite: 904 tests, 0 failed. test_laneconn_tsys2lanes7 check (2) (the
  merge-only invariant, relabelled a PORT-ONLY invariant by tSYS2LANES-9) is
  RE-ANCHORED to the measured tail-shape law nConn >= headComps-1, and
  tests/test_laneconn_tsys2lanes10.cpp adds the DISTINGUISHING pin: at least
  one seed's tail must contain a cycle-closer (a merge-only implementation
  FAILS it — mutation-verified: skipping cycle-closing edges makes
  seeds_with_closers == 0 and the test fails, reverting makes it pass).
  RESIDUE (honest): the vendor tail is reproduced edge-for-edge on TWO maps
  only; the pass count K and the redundant-edge COUNT are emergent, and the
  tie-break clauses C/D/F/J above have no witness in those 14 edges. A third
  map with a different K would be the next witness if a save bank ever yields
  one.
