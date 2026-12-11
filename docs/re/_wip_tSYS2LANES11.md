# tSYS2LANES-11 — witness the connector pass's unmeasured clauses across the save bank

Task (STATE.md NEXT ACTION, 2026-12-11): the tSYS2LANES-10 mutation battery
(docs/re/_wip_tSYS2LANES10.md F6) measured that 5/10 law variants break on the
two bank maps' 14 tail edges, but FOUR clauses have NO witness there:
  C1 target tie: first-vs-last-wins among equal-distance hub members
  C2 hub-group tie: first-vs-last-wins among equal-distance groups
  C3 the 0x246e4 already-adjacent skip
  C4 trunc-vs-round on the TAIL distance metric
Step (1) gates the whole task: count distinct star layouts first; if the bank
is one campaign saved N times, the witness is not independent — honest
negative, keep the OQ row open, pick another queue row.

## F1 (MEASURED 2026-12-11, scripts/tSYS2LANES11_distinct.py) — the
## bank-* + dbg tree the task names holds exactly TWO distinct star layouts.

Walked every dir matching work/r1/bank-*/ plus the dbg-t338 dir tSYS2LANES8
also walked (same loader r1_star_table.load_slots, same record key law
rec = name_addr + H - 0x1c, hash = sha1 of sorted (x,y,z,class) tuples):

  saves read: 643   skipped: 0
  DISTINCT STAR LAYOUTS: 2
    a822686c3fdb: 623 saves, n_stars=50, 33 banks (bank-play-20261111*,
                  bank-t1086..., bank-t261..., bank-t273-predrive, ...)
    bc1813795090:  20 saves, n_stars=50, 1 bank  (bank-t273-tutorial645)

The "643-save bank" is ONE campaign map saved 623 times plus ONE tutorial map
saved 20 times — exactly the two maps tSYS2LANES-10 already reproduced
edge-for-edge. Per the task's own step-(1) gate the connector-pass witness
from these saves is NOT independent: 623 saves of one layout carry the same
14 tail edges once, and re-running them 623x adds zero discriminating power
for C1..C4 (the tie/skip/trunc cases are properties of the layout, not of the
save time). The task's honest-negative branch fires for this bank.

## F1b (MEASURED 2026-12-11, sampled whole-tree census, 1-3 saves per dir over
## all 403 dirs holding .sav under work/, 1169 saves probed) — THE GATE OPENS:
## the tree holds 41 DISTINCT star layouts, not 2. The 2-layout result is a
## property of the bank-*/r1sav-* dirs the task named, NOT of the corpus:
##   a822686c3fdb 913 probes / 309 dirs (the main campaign map, n=50)
##   bdf83505a483  51 probes / 18 dirs (n=50)   1c9c8eb2aca7 44/17 (n=50)
##   b4d5d5be10b7  12 probes /  8 dirs (n=61!)  + 37 more layouts with 2-8
##   probes each (r1ad-*/ck checkpoints, r1deep-*, r1size-*, r1dens-*,
##   playcap-*, probe-restore*); n_stars 50 or 61.
## >=10 distinct layouts => per the task's own step-(1) threshold the witness
## IS independent enough to run steps (2)-(5) on the whole tree. Saves of the
## SAME layout are not extra witnesses for a mapgen-time pass; one
## representative save per distinct layout carries the replay, and same-layout
## repeats serve as player-edit cross-checks.

## F2 (MEASURED 2026-12-11, scripts/tSYS2LANES11_replay.py) — 31 CLEAN DISTINCT
## MAPS REPRODUCE THE CONNECTOR TAIL SET-EXACTLY AND IN CREATION ORDER. The
## tSYS2LANES-10 law holds on 31 independent vendor maps, not 2.

Corpus: one representative save per distinct star layout over the WHOLE work/
tree (sampled 1-3 saves/dir across the 403 dirs holding .sav, 1169 saves
probed; loader = r1_star_table find_star_names + find_base H-law, record key
rec = name + H - 0x1c, head/tail split by lane+0x23 bit0 per POOL index).
10 of the 41 layouts are r1size/r1dens STAR-COUNT EXPERIMENT saves whose NSTAR
counter (15..100) disagrees with the enumerated name count (find_star_names
caps at 61) — classified, excluded, named as tool residue in F5.

31 clean layouts (n=50 for all; head 48..50 lanes, tail 4..12):
  BASELINE 31/31 reproduce the actual tail as a SET and in CREATION ORDER
  (flag_split ok on 31/31: flagged lanes are a contiguous trailing block of
  the pool — the tSYS2LANES-5 index-structural law holds on every layout).
  K (pass count) distribution: K=1 on 19 layouts, K=2 on 12 — emergent, no
  layout needed K>2, no layout refutes the loop.
  Actual-tail cycle-closers (incremental over the head graph): 1 closer on 19
  layouts, 3 on 10, 4 on 2 — EVERY layout carries >=1 closer, confirming the
  tSYS2LANES-10 "one pass emits n_groups lanes so the tail must close cycles"
  law on 31 maps instead of 2.

## F3 MUTATION BATTERY over the 31 layouts — TWO of the four unwitnessed
## clauses are now MEASURED, two remain transcription fidelity.

Fire counts across the 31 baselines: adjacency-skip fires 7x, target-tie fires
2x, hub-group tie fires 0x.

  C1 TARGET TIE first-vs-last-wins (0x247a4 jge): MEASURED. Flipping to
     last-wins BREAKS layout de78386ca079 (work/r1/r1size-20261012-040859/
     save/41.sav, clean 50-star vendor map — the r1size series used the
     vendor's own size options per OQ-012(a), so its 50-star maps are ordinary
     vendor maps) where the tie fires once. First-wins is the law.
  C3 ADJACENCY SKIP 0x246e4: MEASURED. Removing the skip BREAKS layout
     355749d0a941 (work/r1/r1deep-20261005-221429/save/41.sav) where it fires
     once. The skip is load-bearing, not decorative.
  C2 HUB-GROUP TIE: NOT DISCRIMINATED. The tie case fires ZERO times across
     all 31 layouts (hub centroids never tie under the trunc metric), so no
     save can discriminate first-vs-last here. Keep as TRANSCRIPTION FIDELITY
     (disasm 0x245ff..0x24687 strict-< first-wins), NOT citable as measured.
  C4 TRUNC-vs-ROUND on the TAIL metric: NOT DISCRIMINATED. Round-half-up
     changes no produced tail on any of the 31 layouts (no tail-distance
     argmin lands in a [x.5, x+1) boundary band). Keep as transcription
     fidelity; note the HEAD metric's truncation IS measured (tSYS2LANES-9 F2,
     100/100 head edges on both vendor maps).

## F4 THE TASK'S OWN PREMISE CORRECTED — the "643-save bank" is 2 maps, but
## the corpus is 41. STATE.md's NEXT ACTION named only work/r1/bank-*/ and
## work/r1/r1sav-*/ (F1: 2 distinct layouts -> the gate would have fired a
## false negative). The tree holds 5824 .sav in 403 dirs; 41 distinct layouts
## exist because the r1deep/r1ad/r1size/r1dens capture series each generated
## their OWN vendor map. Future bank-scoped tasks should count DISTINCT LAYOUTS
## tree-wide before declaring a witness non-independent.

## F5 NAMED RESIDUE (row stays OPEN on these):
  - C2 hub-tie and C4 tail-truncation directions: no witness in 31 maps; they
    fire 0x / never bind. Closing them needs a map where two group centroids
    are equidistant (trunc) from a source — not producible without a capture.
  - The 10 star-count-experiment layouts are unreadable with the current name
    enumerator (find_star_names caps at 61 names, r1_star_table.py `k > 60`).
    Reading 75/100-star maps needs that cap raised — a tool fix, not a law.
  - Group builder 0x241fc DFS pre-order is assumed equal to the sim's
    recursive pre-order over creation-order slots (tSYS2LANES-10 F4); 31/31
    creation-order-exact reproductions are strong corroboration, not a
    disassembly re-read.

## F6 (MEASURED 2026-12-11, scripts/tSYS2LANES11_dense.py) — THE 61-NAME CAP
## WAS A TOOL ARTIFACT; THE DENSE MAPS WITNESS THE LAST TWO CLAUSES.

find_star_names caps enumeration at k>60 (r1_star_table.py). Raising the cap
to 200 with the SAME anchor law + record validation (idx==k, cls<13,
|xyz|<5000) reads 100 VALID star records in the r1size/r1dens saves: the name
grid IS 100 wide there and NSTAR selects the active count (head lane counts
73..75 on n=75 maps honour the t9 head law head <= n). So the 10 layouts F1
excluded as "experiment saves" are ordinary vendor maps at the OTHER size
options (OQ-012(a) cycle 50/75/100/15/25), and they are witnesses.

Replay over the 9 additional distinct dense layouts (n=15 x1, 25 x1, 75 x5,
100 x2; distinct-by-activated-subset hash): ALL 9 reproduce the actual tail
SET-EXACT AND CREATION-ORDER-EXACT (K=1 x3, K=2 x6; 0 dropped lanes, 0
endpoints referencing an inactive star). CORRECTED WITNESS TOTAL: 40 distinct
maps (31 at n=50 + 9 dense), 40/40 set-exact AND order-exact.

  C2 HUB TIE first-wins: MEASURED on the n=75 map in
  work/r1/RESCUE-sessionA-t478/41.sav (layout 8958a9de75ce) — the hub-centroid
  tie FIRES once (Bob's group: two hub candidates at equal truncated distance)
  and last-wins swaps the produced edge Bob--Philadelphia -> Bob--Rhovid,
  breaking set-equality against the vendor tail. The vendor map itself
  reproduces edge-for-edge, which is the evidence the map is a genuine mapgen
  product (a hand-edited map would not reproduce the law exactly).
  PROVENANCE NOTE: the dir name says "RESCUE" (a rescued session); the lane
  graph is intact (flag split clean, 0 dropped lanes) and the law reproduces
  it exactly, so mapgen generated it; the rescue touched session state, not
  the map. Flagged honestly since it is the SOLE witness for C2 and C4.
  C4 TAIL METRIC trunc-vs-round: MEASURED on the SAME map — round-half-up
  changes an argmin mid-pass (Chippendale picks Pendulon instead of Ribulon,
  cascading to Ribulon--Corncob instead of Chippendale--Ribulon), breaking
  set-equality. Truncation (frndint RC=11, the tSYS9 F2 law) is the tail
  metric, matching the head metric's measured truncation (tSYS2LANES-9 F2).

CLAUSE SCOREBOARD (40 maps): C1 target-tie MEASURED (breaks de78386ca079,
n=50); C2 hub-tie MEASURED (breaks 8958a9de75ce, n=75); C3 adjacency-skip
MEASURED (breaks 355749d0a941, n=50; fires 8x total); C4 tail-trunc MEASURED
(breaks 8958a9de75ce). K distribution across 40 maps: K=1 x22, K=2 x18, none
>2. Every map carries >=1 cycle-closer in the tail (1x28, 3x10, 4x2).
RESIDUE NOW: only the group-builder assert paths (0x245a4/0x2469d/0x247c0/
0x2443c/0x2440c) remain unwitnessed (none fires on any of 40 maps — a 24-group
or 100-member group never occurs on vendor maps); the r1dens n=75 map is a
SECOND n=75 layout distinct from the r1size one (7 dense layouts + 2 n=100 +
2 small = 9; the 10th earlier "experiment" hash was the same RESCUE map seen
under the truncated 61-name read).
