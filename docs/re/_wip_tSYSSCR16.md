# _wip_tSYSSCR16 — HOME-ORBIT NAMING DECISION (tSYSSCR-13 (B) queued candidate)

Assignment (STATE NEXT ACTION): decide (a) port the 0x239af draw so home-orbit
naming matches the vendor distribution, or (b) close as NAMED NON-PORT.
Gate for (a): "the RNG-draw ORDER at home placement is citable from the vendor
sequence (0x239af neighbours), else the draw would be invented sequencing."

## F0 — CITATION OF THE 0x239af NEIGHBOURHOOD (banked disasm work/r331_disasm.txt
lines 17080..17420; function 0x238e6..0x23dfc; NO Ghidra spin needed)
Per STAR RECORD (outer loop 0x23d89: bound `mov eax,[state+0x3333]; sar eax,0x10;
cmp eax,ebx; jle 0x23df0` = star count; record stride 0x60 at 0x23d6e/0x23d71):
 1. 0x23da4 `call 0x7824f; idiv 5; inc edx; clamp<=5` -> nplanets = rng%5+1
    stored [esp+0xf4]. Drawn for EVERY star record (loop tail 0x23deb jumps to
    0x23955 body; first entry 0x23941 jmp 0x23d89 -> falls into 0x23da4).
 2. 0x23955..0x23973 race-row scan (stride 0x1ee): `cmp ecx,[eax+0xd]` — the
    t295 home-pointer join; on match `[esp+0x108] = race index` (0x23975).
    Guard 0x23962/0x2396c skips the scan for star idx >= [state+0xd86]>>16.
 3. 0x2399b..0x239ad: k-slot zeroed, then `test ecx,ecx / jl 0x239c9` — THE
    K-DRAW IS GATED: a star that is NOT a race's home star consumes NO draw.
 4. 0x239af `call 0x7824f; sar edx,0x1f; idiv esi(=n); mov [esp+0xf8],edx` ->
    k = rng % nplanets (0-based orbit index of the home planet).
 5. Per-planet sub-loop 0x23a7c..0x23d1c (count = n): 0x23a86 `idiv 5` size idx,
    0x23a97 `idiv 11` terrain row — TWO draws per planet record.
 6. 0x23aaa..0x23af1 THE CONSUMER OF k: `cmp [esp+0x108],0 / jl skip` (not a
    home star) then `cmp k([esp+0xf8]), planet-idx([esp+0x114]) / jne skip`;
    on match copies 21 dwords from 0x88f90 and 21 from 0x88fe4 to stack and
    indexes BOTH by `mov dl,[race_row+7]` = SPECNUM -> tPL-D1 tables
    (T1 size idx / T2 terrain row, 85/85 measured tpld1_spec_home.py).
    => k selects WHICH ORBIT RECORD of the home star receives the spec home
    size-class + terrain row. The tPL-D1 law's consumer site is now CITED
    (it was previously measured statistically only).

VERDICT ON THE GATE: the draw order IS citable at instruction level —
per star record: n-draw (0x23da4) -> home-owner scan (no draw) -> k = rng%n
(0x239af, home stars ONLY) -> per-planet size/row draws (0x23a86/0x23a97) with
the k-th record overridden by the spec tables. BRANCH (a) IS LICENSED.
Honest note that survives: the port keeps ISOLATED streams (homeLcg_ vs
worldLcg_, campaign.cpp:446-452 t295/t195 precedent) because the vendor's
seed-injection/interleave across the setup chain is UNMEASURED — so the port
reproduces the DRAW LAW (one draw per home star, modulus = that star's
nplanets, uniform remainder) and the CONSUMER semantics (the k-th orbit record
is the home planet: spec tables + its name), NOT the vendor's stream position.

## F1 — PORT SIDE (read, pre-change)
- mapgen.cpp:181 names every planet `pool[i] + " " + roman(p.index+1)`;
  maxPlanets=5 (mapgen.h:66, "orbit numerals never exceed V" — matches the
  vendor clamp 1..5 at 0x23dbd).
- The port has ONE PlanetState per STAR (planets_[star]); the display sites
  that name "the owner's planet of a star" all take index 0:
  campaign.cpp:1239-1240 (free-pop event "Colony <name> has free population"),
  campaign.cpp:1368-1369 (Laboratory notice), ui.cpp:878-879 (notice goto),
  statuslist.cpp:102 `out.push_back({s.id, s.planets.front().index})` ->
  row name resolved at ui.cpp:1128 / 2755 / 4493 via s.planets[key.planetIndex].
  statuslist.cpp:97-100 documents the default: "the row's name is the system's
  first planet name [documented default: the port has no per-orbit ownership]".
- pickHomeStars (campaign.cpp:435-468): per-owner rejection draw on homeLcg_
  (`homeNext() % n`, gate, mark) — homeLcg_ sole consumer today.
- homeStarFor(owner) accessor exists (campaign.h:318).

## F2 — DECISION + SHAPE
(a) PORT. homeOrbit_[owner] = homeNext() % nplanets(homeStar_[owner]), drawn
AFTER pickHomeStars (stream-safe: pickHomeStars draws precede it, nothing else
consumes homeLcg_). New accessor homeOrbitFor(owner). Display: one helper
(the star's HOME orbit index if the star is the viewer's home star, else 0)
consumed by the four naming sites, so the home world reads "X <roman(k+1)>"
exactly as the vendor's k-th record is named. Residual NAMED NON-PORT: the
COLONISED-star orbit index (vendor colonisation path unmeasured) stays index 0.

## F3 — LANDED (tSYSSCR-16)
Code: campaign.h homeOrbit_ member + homeOrbitFor()/colonisedOrbit() accessors
+ private pickHomeOrbits(); campaign.cpp pickHomeOrbits() (one homeNext()%n per
owner after the star rejections) + the two event-name sites (free-pop event15,
Laboratory event01) now name colonisedOrbit(star); ui.cpp notice goto-planet;
statuslist.cpp statusPlanets row key; sysview.cpp systemRowList LOOP B row.
The five sites previously hard-coded planets[0]/planets.front().
Pins tests/test_homeorbit_tsysscr16.cpp x5 (suite 748 -> 753/0):
P1 domain (k in [0,n)) + spread over 200 seeds x owners (>=3 distinct orbits,
nonzero share > 1/4 — kills the always-orbit-I default); P2 determinism per
seed + cross-seed variation; P3 naming roman(k+1) + statusPlanets/sysview row
keys agree with colonisedOrbit + non-home owned star keeps 0; P4 wiring
text-pins (draw site, both campaign event sites, three ui sites, no stale
&galaxy_.stars[s].planets[0]); P5 BEHAVIOURAL: the free-population notice text
carries the DRAWN orbit name and NOT the orbit-I name (kills wiring mutants
that the text-pin alone would catch only incidentally).
MUTATION scripts/tSYSSCR16_mutate.py: 7/7 CAUGHT (M1 draw->0, M2 wrong
modulus, M3 accessor pinned 0, M4/M5/M6 display wiring x3, M7 both event-name
sites), AFTER-RESTORE GREEN, 5 touched files md5-verified; M7 caught by the
BEHAVIOURAL P5 pin (text-pin alone would have been the only catcher — added
before the re-run per skill rule 4/12). First campaign run aborted at M3
PATCH-MISS (accessor body lives in campaign.h — skill rule 12 anchor-in-header
trap); restored statuslist.cpp from snapshot md5-verified, re-ran clean.
WITNESS HEALTH (research.md S20 law applied proactively): tPROJNONE_witness.sh
grepped the literal 'ui status select Amoroso I' — seed 5 now draws Amoroso II
(measured: seed5 home star Amoroso, nplanets 2, orbit 1); anchor relaxed to the
star BASE name; witness re-run VERDICT PASS (pair-witness round 4). Full
scripts/ sweep: it was the ONLY fixture grepping an orbit numeral.
LEDGER: OQ-016 row block appended; row status UNCHANGED (D3 adjudication
pending) — this closes the tSYSSCR-13(B) queued DELTA, not the row.
HONEST NEGATIVE: zero vendor witness of a home-orbit NAME was captured (the
law is the tSYSSCR-13 chi2 census + the cited 0x239af/0x23aaa static sequence,
not a screenshot of "Icarus III"). Stream POSITION remains unmeasured (named
non-port, t295 precedent) — the port reproduces the DRAW LAW and the CONSUMER
semantics, not the vendor's RNG stream position.
