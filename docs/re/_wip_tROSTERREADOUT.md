# tROSTERREADOUT (2026-12-13) — the design readout's race-name PREFIX, shipped

Assignment: STATE.md queue row "ship the readout race-name PREFIX". The readout
format is pool 0x281e `%s "%s"%s` (race, designName, suffix); the suffix half
shipped with tSHIPYARD-6 (designBuildSuffix); this iteration ships arg1.

## F1 — THE NAME TABLE AT DAT 0x74590 IS SPECNUM-INDEXED AND CONSTANT
## ACROSS THE WHOLE CORPUS (scripts/tROSTERREADOUT_names.py, RC=0)

Measured 2026-12-13 over the banked save corpus (81 distinct
(race byte, index row, name table) combos; the tSHIPYARD6 census saw 79
because its dump stopped at 20 names and the bank has since grown):

* (a) DAT 0x74590 slots 0..20 are BYTE-CONSTANT across every combo (the only
  slot that varies is 21, which is NOT a race slot — the shared name pool
  bleeds research fragments in past index 21: 'bital Structures' etc.).
* (b) names[0..20] equal static.txt's quoted race block (lines 302-323, the
  pool's "// 101-121" block, Minions..Nimbuloids) in file order — verified
  programmatically, True.
* (c) EVERY combo's PLAYER slot (byte +1 of dip row [0x7458e]) resolves to a
  real race name — 0 failures. The combo tSHIPYARD-6 F5 filed as
  "out-of-table at index 20" is NOT bad: index 20 is Nimbuloids, the 21st
  race (race20.dip "NIMBULOIDS - SA_IndustryBoost"), readable verbatim at
  0x74590+20*20 in work/r1/bank-t273-tutorial645/save/41.sav.

## F2 — THE INDEX IS THE PLAYER'S SPECNUM, WHICH THE PORT ALREADY MODELS

Verified disasm (Ghidra, ascend_restored.bin, this iteration):
    0x4ebf7 mov  dl,[0x7458e]          ; the player's dip-ROW index (owner 0)
    0x4ec00..0x4ec08  eax = 247*race (shl5/sub/shl3/sub)
    0x4ec0c mov  dl,[eax*2+0x12e17]    ; == byte[0x12e16 + 0x1ee*race + 1]
                                       ; (0x1ee = dip row stride, aicode 7.3)
    0x4ec13..0x4ec1f  eax = 20*dl + 0x74590
    0x4ec24 push eax                   ; arg1 of the 0x4ec30 sprintf
    0x4ebe5 lea eax,[ebp-0x3e]  push  ; arg3 = suffix buffer
    0x4ebe9 mov eax,[[ebp+0x46]+0xab] ; add 0x34 -> design NAME = arg2
    0x4ec25 push 0x281e               ; format "%s \"%s\"%s" (obj1 0x853ce)
    0x4ec2a lea eax,[ebp-0x72]; push  ; dst
    0x4ec30 call 0x76c79              ; sprintf
The dip row's byte +1 IS the row's SPECNUM (writer 0x3e6bc: row+0 = row,
row+1 = specnum — speciesRosterDraw's own cited law, income-law.md
S-TSYSSCR20/21). So arg1 = raceName(playerSpecnum), and the port ALREADY
models playerSpecnum as Campaign::speciesRoster()[0] (campaign.h:473-481,
tSYSSCR-21: "Index 0 = playerSpecies"). The modal combo (x3318) confirms:
race byte 0, row byte+1 = 19 -> names[19] = "Chamachies", and selfplay.md
records that scenario's R0 = Chamachies.

The queue row's claim that "Campaign carries no species roster" is STALE
(speciesRoster() exists since tSYSSCR-21) AND the arg3-suffix claim is stale
(tSHIPYARD-6 F1/F3 closed it: pool 0x1c/0x1d/0x87, designBuildSuffix ships).
The whole format `%s "%s"%s` therefore ships complete.

## F3 — THE PORT SHIPS kRaceNames + designReadout()

* campaign.h gains kRaceNames[21] (the measured DAT 0x74590 table ==
  static.txt 101..121), next to kHullClassNames.
* shipdesign.h gains designReadout(raceName, designName, days) ==
  the pool-0x281e format verbatim.
* ui.cpp readout site: prefix via kRaceNames[speciesRoster()[0]] (the vendor
  reads byte+1 of the player's dip row == the player specnum; the roster's
  index 0 IS that value); stale "Campaign carries no species roster" comment
  replaced.
* NOT the dipName path: raceNN.dip headers give UPPERCASE/variant spellings
  ("SNOVEMDOMAS", "KAMBUCHA") — the readout's table is the static.txt
  spelling ("Snovemdomas", "Kambuchka"), measured byte-exact in saves. The
  title screen's speciesNameAt (dipName) is a DIFFERENT vendor string and
  stays as-is.

## F4 — BUILD, PINS, MUTATIONS

* rewrite/src/game/campaign.h: kRaceNames[21] (the measured table).
* rewrite/src/ui/shipdesign.h: designReadout(raceName, designName, days) —
  the pool-0x281e format verbatim (suffix call folded inside; the 0xffff
  no-estimate case keeps prefix+name, loses only the suffix, per 0x4ebaf).
* rewrite/src/ui/ui.cpp paint site: prefix = kRaceNames[speciesRoster()[0]]
  (fallback playerSpecies() if the roster is empty; out-of-domain -> empty
  prefix, never seen in 81/81 combos); stale "Campaign carries no species
  roster" comment replaced with the cited law.
* Pins rewrite/tests/test_readoutrace_trosterreadout.cpp (3 tests, registered
  in rewrite/CMakeLists.txt): table by name AND slot, format strings incl.
  the no-suffix case, and the paint-site wiring scan. MUTATIONS: stripping the
  quotes from designReadout CAUGHT 5 CHECK failures; hardcoding
  kRaceNames[pspec] -> kRaceNames[0] CAUGHT 2. The existing
  designdays_wired_into_the_readout_tshipyard6 pin scanned for
  "designBuildSuffix(" at the paint site — that call moved inside
  designReadout(), so the pin now scans designReadout( (suffix TEXT law stays
  pinned by designdays_suffix_text_tshipyard6). Suite: 929 tests, 0 failed.
* CHANGELOG.md: one player-terms line under 2026-12-13.
