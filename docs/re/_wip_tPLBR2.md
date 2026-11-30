# tPLB-R2 — re-derive the build-loop witness lattice against the CURRENT tile law (LANDED 2026-11-29)

Task (STATE.md NEXT ACTION, found by tHALT-1):
scripts/tPLB1b_buildloop_witness.sh was RED at HEAD — its tilepx geometry had
drifted from tileHitFor/tileCenter. Fix tilepx + restore the witness green.

## Root cause [verified]
scripts/tPLB1b_tilepx.py `px()` carried the SUPERSEDED t418 F2 shorthand
    x = 110 + 34c + 17r ; y = 410 + 17c - 34r
which TRANSPOSES the two cursor axes. The app law (tPL-V1 F1/F3,
rewrite/src/ui/planetview.cpp:198-214 tileCenter) is
    X = 410 + 34*col - 34*row ; Y = 127 + 17*col + 17*row
(the 17*col+17*row axis is Y; anchor top vertex + (0,17) folded into the 127).
tileHitFor (planetview.cpp:236-258) is the same law's diamond test
17|dx| + 34|dy| <= 578 over valid cells — so the old witness pixels landed in
the interstice field between diamonds of the CURRENT lattice and logged NO hit
line at all. The witness's three-leg verdict (refuse/order) then failed on the
MISSING lines, not on any placement-law bug: the placement code itself was
fine. Offline replay of both laws over seed 5's size-2 grid (23 cells): the
new law self-hits every cell centre; the old law's pixels hit nothing.

## Fix [shipped]
- scripts/tPLB1b_tilepx.py: px() -> tileCenter verbatim (410+34c-34r,
  127+17c+17r); header rewritten citing the drift + the measured check.
  Cell addressing (cum+C walk, B-table offsets, row/col adjacency probes)
  unchanged — it always matched gridRowCol/gridCellFor.
- The witness script itself needed NO change (it consumes tilepx output).

## Measured witness at HEAD (seed 5 scratch, --campaign 1 --seed 5)
scripts/_wip_tplb_r2_probe.sh (affance probe, kept in scripts/):
  home-cb cell 6 size 2 surf 23
  click (410,263) [cell 6 centre] -> "ui planet tile 6 selected (White Square ids=51)"
  click (376,246) [cell 5 centre] -> "ui planet tile 5 selected (Black Square ids=54,51)"
  PLBUILD -> row 0 -> Factory pick -> click cell 5 -> "ordered" (active CB neighbour, 0x386fe)
scripts/tPLB1b_buildloop_witness.sh (full three-leg):
  tiles adjacent=444,246 nonadjacent=444,212   (cells 3 / 0 under the new law)
  PASS pick sets the project (no order yet)
  "project Factory (rejected, cell refuses: no active neighbour)"  -> PASS rule G 0x386fc
  "project Factory (ordered)"                                      -> PASS 0x386fe
  VERDICT PASS
Note the refuse leg is NON-vacuous on seed 5 (cell 0 is a valid surface cell,
non-adjacent to CB cell 6), so both arms of the adjacency law are witnessed.

## Sibling-census sweep (fix the class, not the site)
grep over scripts/ for the transposed pattern found THREE other files holding
old-law formulas: t418b_mutate.py (the OLD law is its deliberate MUTANT
target — correct as-is), tplv1_lattice_witness.py + tplv1f_census_v2.py (the
old law is their deliberate REJECTED-arm in a law-comparison census — correct
as-is), and t418b_witness_census.py (samples centre pixels for the flat
pal-150 fill that tGREY-1 DELETED — the whole script is retired-by-tGREY-1,
left untouched as a historical tool). No live consumer of the wrong law
remains.

## Ledger
No OQ row touched (tPL tracks none). Honest negative under strict-close:
open=[OQ-016, OQ-019] unchanged. Gate exit 0, ledger audit OK post-change.

## Trap for the ledger (generalised)
WITNESS HELPERS SILENTLY ROT when the app law they mirror is superseded: the
failure surfaces as MISSING log lines, which reads like a product bug. Rule:
a witness helper that mirrors an app formula must name the law VERSION in a
comment (done here) and, when a task supersedes a law, grep scripts/ for the
old formula (`grep -rn '<old expr>' scripts/`) as part of the landing sweep.
