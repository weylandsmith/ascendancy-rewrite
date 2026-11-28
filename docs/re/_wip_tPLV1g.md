# tPL-V1g — BIG GREY SQUARE AROUND TINY PIPS (D34) — WIP

## P0 SITTING CHECK (2026-11-28)
live-timeline.jsonl newest mtime Nov 26 00:30 (unchanged since tBUILD-LOCK's
check; turn 1335 baseline). No new sitting; assignment stands.

## P1 WHAT THE CODE ACTUALLY DOES (refutes the assignment's premise)
The assignment guessed "the ELSE branch draws BOTH (big underlay + pip)".
FALSE at ui.cpp: the pass-3 overlay (ui.cpp ~2729..2845) is ALREADY strictly
exclusive — one diamond per cell, size from tileOverlayHalfExtents(inset).
Pixel probe on a fresh tPF3b_witness.sh shot (seed 5, size 2, factory on
cell): per-cell path probes show inset-path 260/260 (drawn) on ADJACENT
cells and 48-80/260 (not drawn) on non-adjacent cells. Pass 3 is exclusive.

## P2 THE REAL MECHANISM: PASS 2 (full-boundary class-colour outline)
ui.cpp PASS 2 (line ~2700) draws the FULL (34,17) diamond boundary in the
class pen for EVERY valid cell. Default class pen = pal 12 = conv(202,202,202)
= GREY. On a non-adjacent tile the user sees: grey full-boundary diamond +
tiny pip inside = "larger grey squares around them" (D34 verbatim match).

## P3 WHY PASS 2 HAS NO VENDOR BASIS (F11 misread — overturned with evidence)
- F11's 28/28 full-boundary hit score was measured on t254
  (work/r1/screens/t254/02_planet_detail.png) — a FULLY BUILT planet where
  every tile carries a structure sprite whose base PLATE draws the diamond
  edges. The hits were structure-art plate edges, not a vector pass.
- The paint function 0x3bb19..0x3c335 has exactly THREE 0x5bf71 call sites
  (tPF-3b census): 0x3bd1d inset, 0x3be13 tiny, 0x3bec4 HOVER-only
  (full-size, pal 150, gated word[ebp+0xac]==slot). F11 itself said any
  full-boundary lines "must come from elsewhere" — that elsewhere is the
  structure sprites.
- DECISIVE COUNTER-EVIDENCE: the user's own vendor refcap
  scratchpad/planet-screen-iter-433-v-original.png (side-by-side, RIGHT half
  = vendor original, SPARSE planet): non-adjacent tiles show ONLY the tiny
  pip; NO full-boundary outline anywhere on empty tiles; adjacent tiles show
  the class-coloured inset diamond (blue visible near the structures).
  Pixel verification in progress (P4).
- t254 dense planet is consistent: plate edges == full boundary, so the
  capture cannot distinguish a vector pass from plate art; the SPARSE refcap
  can, and it says NO pass-2 lines.

## P4 FIX (ship)
DELETE pass 2 from the planet paint (ui.cpp). Passes kept: pass 1 fill,
pass 3 inset/tiny exclusive, structure art, selected-tile outline (port
affordance, matches the vendor HOVER full diamond 0x3be53 shape law).
Pin updates: test_tileoverlay_tpf3b pass-2 wiring CHECK -> replaced by a
source-scan pin asserting the full-boundary line pass is GONE from the
painter (four SDL_RenderDrawLine full-boundary calls absent outside the
hover/selection sites). Mutation: re-add pass 2 -> pin catches.
Witness: tPF3b_witness.sh re-run + disjoint-geometry test (non-adjacent
cell: pip px present, full-boundary px = terrain/no line) per the
assignment's F7-style pattern.

## P5 WITNESS + MUTATION RESULTS (2026-11-28, shipped)
- Suite: 637/637 0 fail after pass-2 deletion + pin rewrite
  (test_tileoverlay_tpf3b #4 now COUNTS the full-boundary line pattern —
  survives at exactly 1 site, the selected-tile affordance — and NEGATIVELY
  pins the pass-2 class-pen product; statement-anchored, comment-safe).
- Mutation M1 (re-add pass 2): pin FAILS on BOTH new CHECKs
  (full_lines==1 -> 5 sites; pass-2 pen product returns). 2 failed as
  expected. Restore copy-back + md5 OK (d53602b5...), rebuild after restore.
- Witness tPF3b_witness.sh RC=0 (overlay pass still visible: 377 black +
  18 green + 54 blue class px off the full lattice on tiny paths).
- Disjoint-geometry test (fresh shot, per-cell path probe, pen = not-teal):
  ALL 10 pip-only ("tiny") cells score 0-33/49 full-path hits (planet-
  picture background; the few nonzero cells sit beside structure-adjacent
  cells whose inset pen runs near the shared boundary — no per-cell line
  pass exists any more), while inset cells score 132-196/196.
  "PIP-ONLY CELLS WITH FULL-BOUNDARY LINES: NONE". The D34 symptom is gone
  at the mechanism.
- Refcap probe banked as scripts/tplv1g_refcap_probe.py (prints the
  per-cell full/inset table; TOTAL full 143 comes ONLY from the two
  structure-adjacent cells' plate crossings; the 10 pip-only cells are
  0/196 both paths).
- F11 annotated SUPERSEDED in _wip_tPF3.md (attribution error, not
  measurement error). planets-ui.md needed no edit (never named pass 2).

