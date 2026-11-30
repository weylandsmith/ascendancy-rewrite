# tAI-FREEZE — two-arm freeze census (seed 3) — 2026-11-30

Assignment (STATE.md NEXT ACTION): seeds 3/5/31 end UNRESOLVED past 4000t
with star counts FROZEN from ~t1000 (seed 3: 7 player stars, ai 6 2 14 12 2 7
at t1000..t4000 — docs/re/_wip_tAI-launch.md S5). Instrument one 2000t seed-3
run's per-owner ind_ + launch-gate inputs (temporary print, removed before
ship, FC_DEBUG/--dbg-res precedent) and name which gate goes permanently
false. TWO ARMS post-tAI-DIPFIX:
  (A) idle 2000t seed 3 — census per-owner ind_, shipyard queue state,
      launch counts every 100t.
  (B) --player-war-at 50 2000t seed 3 — same census.
DECIDE: freeze is REAL (needs a fix) iff stars freeze in arm B while both
empires still have ships+IND. If they only freeze in arm A, the "freeze" is
the documented peaceful-idle (§23.5/§23.6 diplomacy.md) and the row closes
ADJUDICATED with the census cited. Budget <=1 session.

## S0 LAUNCH-GATE INVENTORY (read from code, cited to lines, 2026-11-30)
expansionPhase() campaign.cpp:1720-1834 — the ONLY launch site:
  G1 hops<=0 continue (1756)            — driveHopsFor: best researched Drive
       gizmo level/2 clamp [1,3] (ships.md §3). hops 0 iff NO drive tech legal.
  G2 ind_[o] < shipCost break (1759)    — stockpile gate; NOTE it BREAKS the
       owner's whole star loop, so one low-IND turn kills ALL launches that turn.
  G3 !hasYard continue (1764)           — source star needs a Shipyard item
       (ships.md §1). Yard enters AI queues ONLY via the tAI-LAUNCH channel
       (selector campaign.cpp:1337-1368, gates: no-yard, IND>=4-or-vacancy<5,
       turn>170-or-gov2, tech row0 owned).
  G4 target taken (1781-1785)           — owned star or already-targeted:
       skipped, frontier expands THROUGH it.
  G5 !lanePassable (1786-1789)          — SA_BlockStarLanes: skipped, frontier
       expands through.
  G6 frontier empty at depth d (1775-1800) — if `next` is empty, expand is
       empty, loop runs d..hops with nothing, break at d==hops. NO launch.
       This is the "galaxy full / all known stars ringed" shape.
Also relevant upstream: the yard CHANNEL gate ind0<=0 continue (1306) and
selector only running when no queue (1296-1302); buildPhase completion sets
items (queue consumes turn).

## S1 INSTRUMENT (temporary; --dbg-freeze flag; REMOVE BEFORE SHIP)
Per owner per 100t print: ind_, cumLaunch (cumulative launches), launches
this window, yards (stars with Shipyard), yardPending (stars queueing Yard),
hops, owned stars, and per-window gate tallies: g2low (turns owner hit ind<
cost), g3noyard (owner-turns with zero yard stars), g5blocked (targets
lane-blocked), g4taken, g6nofrontier (windows where an owned yard star had an
empty frontier). Plus war state player-vs-o.

## S2 RUNS (executed 2026-11-30, instrumented binary, ZERO-DELTA verified:
## `--campaign 300 --seed 3` stdout identical with/without --dbg-freeze)
- arm A idle: `--campaign 2000 --seed 3 --dbg-freeze` -> no victory (also
  re-run 4000t -> no victory). /tmp/fz/armA.txt, armA4k.txt
- arm B war: `--campaign 2000 --seed 3 --player-war-at 50 --dbg-freeze` ->
  VICTORY Extinct t1174 (capture Verithil t1174). /tmp/fz/armB.txt
- Each 2000t run = 1.5s wall. 14 census lines/run/100t x 7 owners.

## S3 CENSUS FINDINGS (arm A = the freezing arm; t = census print, window
## tallies reset per print)
1. THE FREEZE GATE IS G4 (target-taken), NOT an economy or yard gate.
   At t1000..t4000 every AI owner shows, per 100-turn window:
   ind 7k..530k MONOTONIC GROWTH (never spent: g2low=0, launches=0),
   yards 2..20 built (pend 0-2), hops 1-3, and g4taken 3300..15300 hits
   (~33-153/turn = every frontier star visited is owned/claimed) with
   g5blocked=0 g6dead=0. The frontier partition is COMPLETE: every star in
   range of every yard is owned or fleet-targeted, so the launch loop at
   campaign.cpp:1781-1785 skips everything and never reaches a launch.
   Last colony event t1173 (owner 5 Alpheratz); star counts 7 2 12 20 5 3
   frozen t~1200..t4000 exactly as the tAI-launch S5 census measured.
2. Expansion PHASES OUT rather than hitting a wall: cum launches 6/1/11/19/
   4/2 (owners 1..6) accrued between t~250 (first drive tech: hops flips
   0->1..3 around t200-400; o4 cum 5 by t400) and t~1173, then zero. The
   galaxy (~50 stars) saturates: 43 colony events total arm A.
3. o0 (idle PLAYER) never launches: hops=0 forever (headless player queues
   nothing -> no research -> no drive tech), own=1 always. That part is the
   scripted-idle-player artifact, not an AI gate.
4. ARM B DISCRIMINATOR (the assignment's decision rule): with player war at
   t50 the run RESOLVES — VICTORY Extinct t1174, conquests continuing through
   the end (o4 yards 12->15 and territory changes t900->t1100, capture events
   to t1174). Stars freeze ONLY in the idle arm. Per the assignment rule:
   "if they only freeze in arm A, the freeze is the documented peaceful-idle
   and the row closes as adjudicated with the census cited."
5. NOTE: arm B star counts at t1000 are IDENTICAL to arm A (7 2 12 19 4 3) —
   the scripted war changes conquest/victory, not the colonisation schedule
   (colonisation claims are war-independent in the launch law).

## S4 VERDICT
FREEZE IS NOT A BUG: no launch gate goes permanently false by defect. The
idle freeze is SATURATION (G4: galaxy partitioned, all frontier targets
taken) inside the documented peaceful galaxy (diplomacy.md S23.5/S23.6: AI
drifts up, never declares war; idle player has no war economy). Unresolved-
past-4000t is the CORRECT outcome for an unattended game: there is no law
that ends a peaceful saturated galaxy. With hostility (arm B) the same seed
resolves finite. Row closes ADJUDICATED at the census.
SECONDARY OBSERVATION (not this row, bank for a future one): saturation at
~50 stars with 43 colonies means late-game idle AIs sit on 2-20 yards with
hundreds of thousands of unspent IND; if a future row wants late-game AI
aggression, the chooser/war law (S23 corpus) is the lever, NOT the launch
loop. No action taken here.

