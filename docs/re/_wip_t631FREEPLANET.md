# _wip_t631FREEPLANET — tech completion must not change planet ownership

Status: IN PROGRESS (opened 2026-12-14, user-reported defect General-4).

## User law (scratchpad/t631-build-notes.txt General-4)
A planet changes owner ONLY by (a) a ship with a colonizer module visiting an
empty planet, or (b) invasion overcoming surface defences (Minions: 1 module).
NO technology completion may confer ownership. Witness: two free planets in
adjacent systems right after completing Advanced Chemistry / Spacetime Surfing.

## F1 PORT ROOT CAUSE (code reading, verified this iteration)
Ownership writers in the port (exhaustive grep `owner_[...] =` in
rewrite/src/game/campaign.cpp): exactly THREE sites —
  1. campaign.cpp:492 pickHomeStars (setup only, race-ordered draw, t295 law)
  2. campaign.cpp:2682 expansionPhase ARRIVAL claim (fleet_ ship reaches an
     unowned target -> owner := ship.owner)  <-- the actor in this bug
  3. campaign.cpp:3657 combatPhase invasion capture (tD34 law)
No researchPhase writer (2560..2675 body has none — orchestrator lead
confirmed). No restree-field writer (suspect (c) dead: OQ-013 CLOSED restree
record = name/cost/prereq-bytes/child-slots at stride 75; there is NO
effect/grant field — "Advanced^Chemistry 0 100 5 255" fields are cost/prereq,
not grants).

THE CAUSAL CHAIN (port): expansionPhase launch loop campaign.cpp:2712
`for (int o = 0; o < owners; ++o)` iterates ALL owners INCLUDING kPlayer.
Gate = driveHopsFor(o) > 0 (campaign.cpp:2815: best researched Drive gizmo
level /2 clamped [1,3]) + a Shipyard at an owned star. The human's hops value
is 0 until the FIRST drive-gating tech completes; completing e.g. Spacetime
Surfing flips driveHopsFor(0) 0->1 and the SAME turn's expansionPhase
auto-launches colonizer ShipsInTransit from the player's shipyard star(s);
the NEXT turn's arrival loop 2682 claims 1-2 adjacent unowned stars.
The user sees "research granted two planets". No player ORDER is ever
required in the port: grep shows no UI path mutates fleet_ targets
(fleetlist.cpp is read-only rows; shipLeaveOrbit has zero UI callers).

## F2 VENDOR LAW MEASURED — 0x40178 HUMAN-HOLD GATE (this iteration,
## scripts/t442_disasm.py over work/ascend_restored.bin, verbatim):
  0x4017f mov edi,eax / 0x40181 mov ecx,edx        ; edi=race ctx, ecx=ship
  0x40183 mov ah,[edx+0x58]                        ; kind byte
  0x40186/0x4018f/0x40198 kind 1/2/5 -> RET (0x402cf)  ; only kinds 3,4 below
  0x401a3 mov edx,[edx+0x54] ; 0x401ab sar edx,0x10 ; ship OWNER (high word)
  0x401a6 mov al,[0x7458e]   ; the LOCAL PLAYER's race byte (identity banked
                             ; aicode.md 7.3 / ability-fire-tres23.md)
  0x401ae cmp edx,eax
  0x401b0 jne 0x402c4        ; NOT the player -> auto-order path
  0x401b6 mov edx,[0x10ba4]  ; AUTOPLAY/NETPLAY flag — MEASURED 0 in 317/317
  0x401bc test edx,edx       ; banked saves (scripts/tRES21_eventflag.py,
  0x401be jne 0x402c4        ;  abilities.md:35, aicode.md 1154)
  0x401c4 mov byte [ecx+0x5d],0   ; HUMAN SHIP: order byte := 0 (HOLD)
  0x401c8 mov dword [ecx+0x5e],edx ; target dword := 0 (edx is 0 here)
  ... ret
  0x402c4 (AI or autoplay): if [ecx+0x5d]==0 -> 0x401d3 = the AUTO-TARGET
  chooser (kind 3 + [ecx+0x28]==-1 -> FUN_0x4105c colonise-target argmax,
  store +0x5d:=2/+0x5e:=target at 0x40224/0x40228; else FUN_0x4aa10
  min-distance helper 0x402b7) — the ships.md §11 AUTO-ORDER LAW.
LAW: every turn the vendor walks the ship list and FORCES the local player's
idle ships to order 0 / target 0 unless the autoplay flag is set; ONLY
non-player races (or autoplay) auto-issue a colonise order. The human's ships
NEVER move or colonise without a player ORDER. This is the vendor half of the
user's General-4 law. Ownership-change sites stay the two banked ones:
transport ARRIVAL store 0x41d64 (tSYSSCR-17) and conquest — never research
(the completion tail 0x46aec..0x46c9 calls ONLY 0x55a60 event post + 0x46cac
first-ship notice, banked tRES2-1; suspect (c) restree grant fields is dead:
OQ-013 CLOSED the record = name/cost/prereq/child-slots, no effect field).

## F3 WITNESS (headless, this iteration): the mechanism reproduces verbatim
`./rewrite/build/ascendancy --headless --campaign 420 --seed 7`:
  [t343] owner 4 researched Advanced Chemistry
  [t344] owner 4 colonised Bodkin
  [t345] owner 4 colonised Nougat
— TWO colonisations on the two turns immediately after a research completion,
exactly the user's General-4 shape (the user's own pair followed Advanced
Chemistry / Spacetime Surfing). The gate that flips is driveHopsFor
(campaign.cpp:2815): gizmos.txt "Star^Lane^Drive" resReq list = restree ROW 3
= Spacetime^Surfing (row index by restree.txt order; "Advanced^Chemistry" row
10 gates further gizmos on the same chain), so completing the drive-gating
tech takes hops 0->1 and the SAME turn's expansionPhase launch loop
(campaign.cpp:2712 `for (int o = 0; o < owners; ++o)` — includes kPlayer)
synthesises coloniser launches from every owned shipyard star; arrivals claim
at 2682 the next turns. No player ORDER exists anywhere in the port (F1), so
for the human this is ownership from research — the reported violation.

## F4 FIX (landed this iteration)
Gate the expansionPhase LAUNCH loop to AI owners: `if (o == kPlayer) continue;`
with the 0x40178 citation (human ships hold unless the autoplay flag
ds:0x10ba4 == -1; measured 0 in 317/317 banked saves). The arrival-claim loop
stays owner-agnostic (a future player ship-order path feeds it; the
fleetPending Extinct wait is unaffected — it reads fleet_/orbiters_).
Vendor-side asymmetry banked: the AI auto-order leg (0x402c4 -> 0x401d3 ->
FUN_0x4105c) is the vendor's own — the port's BFS-vs-argmax divergence there
stays DIVERGENT BY DESIGN (ai-dossier #8); this fix removes ONLY the human
leg, which the vendor FORBIDS at 0x401b0/0x401be.
Player autoplay (the vendor's ds:0x10ba4 == -1 mode) is NOT ported: measured
0 in every banked save; if ever ported it must be an explicit mode, never a
side effect of research.

## F5 VERIFICATION (this iteration)
- PIN rewrite/tests/test_freeplanet_t631.cpp x3 (registered in CMakeLists):
  P1 fixture (player home star 0, unowned stars 1/2, player ALL tech +
  Shipyard + industry 1000) — driveHopsFor(kPlayer) > 0 PROVES the launch
  gate itself is open, then 20 turns: owners of stars 1/2 never become the
  player, no "owner 0 colonised" event, no player transit record. MUTATION
  (gate line deleted, md5 36fae217... before/after restore): P1 FAILS 2 CHECKS
  (starOwner(1)==kPlayer + colonise event) — the pin discriminates exactly the
  removed gate; P2/P3 unaffected as designed.
  P2 AI leg survives (owner 1 with tech+yard+industry colonises star 1/2).
  P3 arrival claim stays owner-agnostic (setFleetForTest player transport to
  an unowned star claims on advance).
- FULL SUITE post-fix: 933 tests, 0 failed (was 930 + 3 new).
- HEADLESS WITNESS post-fix: seed 7 --campaign 420 -> ZERO "owner 0 colonised"
  lines (the 10 colonisation events that remain are AI owners, where the
  vendor's own auto-order leg 0x402c4 applies).
- BLAST RADIUS: gate 3l seed 2024 --player-war-at 50 still resolves —
  VICTORY Extinct via end-xtnc.txt turn 404 (was t405; one-turn drift because
  the player no longer auto-colonises — conquest pacing shifted, victory type
  unchanged, FINITE). PLAYTHROUGH.md regenerated from fresh runs.
- Ledger: NO OQ row owns this defect (playtest-8 General-4 lives in the
  STATE.md queue); open=[OQ-016, OQ-019] unchanged — honest negative, the
  fix closes a user-reported defect, not a ledger row.

## F6 FOLLOW-ON (queued, NOT this iteration)
The port has NO player ship-ORDER path at all (fleetlist.cpp is read-only
rows; shipLeaveOrbit has zero UI callers) — the vendor's human expansion is
ORDER-DRIVEN (0x402c4 chooser is AI/autoplay-only; human orders arrive via
the window message path, the 0x415ca issuer region). Until an order UI
exists (OQ-019 per-ship boundary), the human CANNOT colonise at all in the
port — strictly correct per the vendor law (no order, no colonisation) but
the human-expansion UX gap is a separate queue item (t631 batch: the player
must be able to order a ship, per the user's General-4 law text itself).
