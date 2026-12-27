// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// Seeded campaign state + turn loop. Behaviour model and the verified/inferred
// split: docs/re/turnloop.md (cites end-*.txt vendor comments, planitem.txt
// rows, raceNN.dip). Combat laws t89-upgraded to the cited original
// (docs/re/combat.md S2d..S2i: deterministic volley, two-layer clamped
// absorb); aggregate-model caveats in S2i.
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "game/diplomacy.h"
#include "game/economy.h"
#include "game/mapgen.h"
#include "game/research.h"
#include "game/shipsim.h"  // t631-COLONIZE-EXEC: gizmo cidx enum (0x47/0x49)
#include "game/species.h"

namespace ascend::game {

// t365 ENGINE FLIP: the per-ship fleet engine bridge (combatPhase drives it;
// docs/re/_wip_t365.md, ruling D2=(b)). Incomplete here on purpose — the
// shipsim/shipsave headers stay out of the campaign's public surface.
class CampaignFleetBridge;

// Owner ids: 0 = human player (player.dip), 1..kAiCount = AI races
// (raceNN.dip in roster order; windows.txt NUMCONTROLS 7 upper bound —
// docs/re/turnloop.md §2).
constexpr int kPlayer = 0;

enum class Victory { None, Control, Captured, Unification, Extinct, LastAlive };
const char* victoryName(Victory v);
// The end-*.txt file whose vendor comment names this condition
// (docs/re/turnloop.md §1). "" for None.
const char* victoryConditionFile(Victory v);

struct PlanetState {
    // MEASURED pop law (docs/re/income-law.md S6e, R1 threshold-chase capture
    // r1deep-20261007-224831): pop is the +0x42 counter (UPOP units),
    // colonization SETS it to 2; growth increments it +1 per counter wrap;
    // working population shown/used elsewhere = min(pop, storedCapFor()).
    double pop = 2;              // +0x42 analog, colonization :=2 [verified]
    // POP-CAP SEED LAW (income-law.md S10 t29+t33): world-gen @0x37f84..0x37f9e
    // writes capBase = NONBARRENCOUNT/3 + 5 into +0x55 AND +0x4a; recalc
    // then keeps +0x4a = clamp(0..100, capBase + sum MPOP(active slots)) —
    // Colony Base included; flags&4 rows all have mpop=0 so the skip is a
    // no-op (72066/72066 exact, t33 corrected pointer array). capBase is
    // seeded per star at Campaign construction (inline draw law, campaign.cpp ctor).
    int capBase = 0;             // +0x55 analog
    int surfaceCells = 23;       // +0x18 analog (seeded; income-law.md S10)
    // CELL CLASSES +0x00-byte analog per slot (income-law.md T36): the
    // 0x37d80 draw loop writes one class byte per slot — surface slots
    // [0,surfaceCells) from the row chain (barren 0 overrides 2; rng 0..
    // 32767), orbital ring [surfaceCells,+10) forced 1 WITHOUT drawing.
    std::vector<int> cellClasses;
    int growthBoom = 0;          // +0x66 bit0 analog: Lush Growth Bomb fired
    int growthCounter = 0;       // +0x4e analog (PROS-side counter, S6c)
    // tEVENTS-1: the growth tick found pop(+0x42) == used(+0x4c) AT the wrap
    // (gate 0x3935b: the step is about to create the FIRST free pop — an EDGE
    // test, not a level test). Consumed by buildPhase, which owns the
    // event15/event01 precedence latch (docs/re/_wip_tEVENTS.md S3).
    char freePopEdge = 0;
    // t201 EMERGENCY-CHAIN state (FUN_0003fc4c, docs/re/ai-dossier.md S10):
    // +0x67 analog — day stamp read by the Surface-Mega-Shield chain
    // ((day - stamp)/period > shields). The original's per-turn stamp WRITE
    // site was NOT found statically (census r201, honest negative); the
    // rewrite stamps on a chain-C purchase [documented default].
    int emergencyStamp = 0;
    // Chain-A consumed flag: the original arms +0x66 bit1 at world-gen
    // (0x37f7b, same branch that rocks a cell) and chain A CLEARS it when
    // the Xeno dig buy succeeds (0x3fc78). Rewrite arms on the observable
    // trace cellClasses[0] rock [documented default].
    int digQueuedOrDone = 0;
    std::vector<int> items;      // indices into the planitem table (ACTIVE slots)
    // EXPLICIT cell assignment parallel to `items` (surface: index into the
    // surface cells; orbital: surfaceCells + ring index). HOME CB cell:
    // picker-uniform over non-rock surface cells, barren included (t42;
    // picker FUN_0003875c uniform-among-legal-empty, census
    // r1_cb_rank_final.py — the older t40 rank-2..70 envelope was a
    // nonbarren-filter artifact). BUILT-ITEM cell: picker-uniform among
    // legal non-rock EMPTY cells ADJACENT to an active item (rule G,
    // income-law.md S13, census scripts/r1_built_cell_law.py: 0/362
    // final-state violations). Orbital ring slots keep lowest-free
    // [documented default — rule G is surface-only (slot < +0x18), the
    // original's orbital assignment path is unrecovered]. Cell class drives
    // channel bonuses (class-2 home IND=2 x14, class-3 home PROS=2 x6,
    // income-law.md T40).
    std::vector<int> itemCells;
    // CELL STATE WORD BIT 1 = AUTOMATED (tPLN2-6, docs/re/_wip_tPLN26.md
    // A6/A8: the vendor cell record is (byte0 class, byte1 item, word2 state)
    // and bit1 of word2 is set ONLY at 0x3920d — the completion leg of a
    // queued item-35 Automation order (`or BYTE[world+0x10+4*WORD[+0x52]+2],
    // 0x2`, the single bit-1 writer image-wide). OR-only => NO UN-AUTOMATE
    // PATH (0x38a8c refuses a second Automate on an automated cell). The port
    // keeps it as a parallel per-cell flag vector (sized like cellClasses,
    // surface + 10 ring) beside the ACTIVE-only items/itemCells vectors:
    // active == "listed in items", automated == this flag.
    std::vector<char> cellAutomated;
    // BUILD QUEUE (income-law.md S8+t28): pending item id or -1 (original
    // +0x54 == 0xFF) and the industry accumulator (+0x50). The original pays
    // stored IND into +0x50 EVERY turn a pending item exists (tick law
    // 0x39005/0x3907b) and completes when acc >= COST; the selector
    // (FUN_0003f130) runs ONLY on planets with no pending item (caller law
    // 0x3ea: `cmp byte [edx+0x54],0xff; jne skip`).
    int pendingItem = -1;
    // tPLACE-1: the ORDERED CELL (+0x52 WORD analog, -1 == 0xffff). The vendor
    // writes it at ORDER time, not at completion: fn 0x38840 cmd2 leg 0x38af5
    // clears it then 0x38b12 stores the clicked cell for every item WITHOUT
    // table flag bit 0x2 (docs/re/_wip_t406.md P2/P5). Cell-less items keep -1.
    int pendingCell = -1;
    // t631-SHIPINPROG (a) THE PENDING DESIGN'S HULL CLASS. The vendor has no
    // such field because it has no queue pair: it CREATES THE SHIP RECORD AT
    // ORDER TIME (0x3f84b -> 0x40de0 get/create, 0x40e9c stamps kind BYTE[+0x58]
    // := 1 "under construction", 0x3f87b -> 0x39760 stamps the ring-slot
    // marker) and the ship-design window BINDS THAT RECORD (0x3b837 get/create,
    // 0x3b860 call 0x39760(planet, cell), 0x4da32 stores it at [win+0xab]). So
    // the HULL button's writer 0x4953a `mov [rec+0xaa],dl` mutates the
    // MID-BUILD record's class and the orbital paint arm 0x3c968
    // `movsx ax,BYTE [esi+0xaa]` reads that same byte off the record
    // 0x396cc(cell) resolves to — TRIGGER (HULL msg 50 -> 0x4de1a -> 0x4e63c)
    // -> PREDICATE (0x4e67a class 2 needs restree row 19, 0x4e694 class 3
    // needs row 31) -> RESOLVER (0x4953a) -> PRESENTATION (0x3c968) all on ONE
    // kind-1 record. The port creates ShipInTransit at COMPLETION, so mid-build
    // there is no record to bind or read; this field is the queue's copy of
    // [rec+0xaa]. INITIALISED TO 0 "Small" AT ORDER TIME (tP9-SHIPBUILD-B1,
    // docs/re/_wip_tP9SHIPB1.md W6 — the MEASURED vendor seed, superseding the
    // old default 3 which was only ever the tORBITCELLC C3 outcome MODE):
    // the creation chain 0x3b837/0x3f84b -> 0x40de0 -> 0x24918 (the slot scan
    // zeroes edx at 0x24965/0x24985) -> 0x4904c (0x49054 movsx edx,dl ->
    // 0x49059 call 0x49534) -> 0x49534 0x4953a `mov [rec+0xaa],dl` writes
    // class 0, cap [rec+0x15a] := cap_table[0] = 5, and the name copy
    // 0x4956f..0x4958b RUNS on the fresh record (name byte [rec+0x34] was
    // just zeroed by 0x4929c, so the player-skip test fails) stamping
    // DAT 0x78484 + 0*20 = "Small". Presentation witness: the user's vendor
    // screenshot shows a fresh design reading 'Chamachies "Small"' with the
    // five class-0 cell diamonds (_wip_t631SHIPBUILD2 F1). The AI's re-stamp
    // 0x40358 (tier-mask law, _wip_tP9SHIPB1 W3/W4) sits on the AI builder
    // only — the port's AI never queues Ship, so no AI surface exists here.
    // Consumed at completion into ShipInTransit::hullClass.
    int pendingHullClass = 0;
    // t631-SHIPINPROG-A2 THE PENDING DESIGN'S GIZMO SLOTS — the queue's copy
    // of the kind-1 record's slot array (stride 7, gizmo id at +0xab) and
    // filled counter [rec+0x15e]. The vendor's design window BINDS the
    // order-time record (0x3b837 get/create -> 0x3b860 -> 0x4da32 stores it
    // at [win+0xab]), so place 0x49698 / remove 0x496e4 / the cost readout
    // 0x4a41c / the production tick's price 0x394f1 Ship leg all run on ONE
    // record while the ship is still kind 1. The port's record springs into
    // existence at completion, so the queue pair carries the slots here and
    // the completion tail MOVES them onto the born ShipInTransit. Reset
    // per-order next to pendingHullClass; meaningful only while
    // pendingItem == itemId("Ship") (0x40de0 makes a SHIP record — a queued
    // Farm has no [win+0xab] binding and no slot array at all).
    std::array<uint8_t, 25> pendingDesignSlots{{
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff}};
    int pendingDesignFilled = 0;  // [rec+0x15e] analog
    // tP10-SHIPNAME (docs/re/_wip_tP10SHIPNAME.md F2/F5): the NAME the player
    // typed into the ship-name dialog lives IN THE RECORD the design window
    // edits (buffer = [win+0xab]+0x34, dialog 0x55748 binds it IN PLACE at
    // 0x33c34). The port's record mid-build is the queue pair, so the typed
    // name lives here until completion MOVES it onto the born ship (the
    // vendor's 0x49c14 kind 1->3 flip edits the SAME record, so it needs no
    // hand-off; the port's hand-off must carry it or the name evaporates —
    // named residue S16 closed). named=false until the dialog commits once:
    // an unnamed design DISPLAYS the class name (0x49534's creation stamp,
    // ships.md S18). HULL CHANGE overwrites even a typed name (redesign
    // 0x49838..0x49867 copies UNCONDITIONALLY, measured 4141/4141 saves —
    // tSHIPYARD-3 F10).
    bool pendingDesignNamed = false;
    std::string pendingDesignName;
    int buildAcc = 0;
    // TERRAIN WEIGHT-ROW INDEX (+0x16 analog, income-law.md S10 world-gen):
    // the ctor's `rng % 11` draw (0x23a97/aa8), stored t281 because the cited
    // SA_Cornucopia body 0x43de4 SKIPS planets where WORD[rec+0x16]==10.
    // MEASURED (scripts/r1_t281_w16_census.py, two lineages): uniform over
    // 0..10 across owned AND unowned records — NOT a homeworld marker (the
    // t105 §3 [inferred] reading is REFUTED). Row 10 == preset [0,33,34,33],
    // the zero-barren template.
    int terrainRow = 0;
    // (SA_Cornucopia's old `richPros` field is DELETED t281: the cited body
    //  mutates SURFACE CELL CLASSES (repaint {0,1} -> {2,3,4}), whose income
    //  arrives through the T35 per-cell class bonus in channelAccFor — see
    //  abilityPhase and docs/re/_wip_t281.md.)
    // (SA_MoreMaxPop's old `capBonus` field is DELETED t280: the cited body
    // 0x4402a mutates the PRE-CLAMP seed word capBase (+0x55) by +2, not a
    // post-clamp bonus — see abilityPhase and income-law.md S10.)
    // SELECTED-ABILITY byte (+0x54 analogue; income-law.md S14 t45). Full
    // image writer census (scripts/r1_0x54_writer_sweep.py): queue writes
    // the pending item id, completion/demolish clear to 0xFF (-1 here);
    // the ONLY source of a governor value 33/34/35 is the activator
    // mode-3 cell SELECT @0x38b26 over a special item (Endless Party /
    // Scientist Takeover / Automation, runtime-table IDs measured 33/34/35).
    // Corpus: 0/2810 owned records hold 33/34/35 (scripts/r1_governor_
    // census.py, 484 saves) — default -1 mirrors the measured state.
    int governor = -1;
};

// THE HULL-CLASS NAMES (tSHIPYARD-5 F3). MEASURED: DAT 0x78484 + hull*0x14,
// stride-2 chars, 4 entries = Small/Medium/Large/Enormous — identical in
// 4141/4141 banked saves (scripts/tSHIPYARD5_hullname.py). The static image at
// 0x78484 is CODE (t43 stale-DAT law): 0x49370..0x493a8 builds the table at
// scenario load from string-pool indices 0x83..0x86 via 0x21a20. The design
// NAME field [rec+0x34] defaults to this name (build/init 0x49534, ships.md
// S18) and redesign 0x49838..0x49867 re-copies it UNCONDITIONALLY, so a hull
// change renames the design even over a player name. Evidence and the
// readout's unresolved args: docs/re/_wip_tSHIPYARD5.md F3/F5.
inline constexpr const char* kHullClassNames[4] = {"Small", "Medium", "Large",
                                                   "Enormous"};

// THE RACE-NAME TABLE (tROSTERREADOUT). MEASURED: DAT 0x74590, stride 20,
// entries 0..20 BYTE-CONSTANT across 81/81 distinct (race byte, index row,
// name table) combos over the banked save corpus
// (scripts/tROSTERREADOUT_names.py)
// — the same 21 names as static.txt's race block (lines 302-322, pool 101..121,
// Minions..Nimbuloids; race20.dip "NIMBULOIDS"). This is the table the design
// readout's arg1 indexes (0x4ec1f `add eax,0x74590`), so it is the spelling
// the readout must use — NOT the raceNN.dip header spellings, which differ
// ("SNOVEMDOMAS" vs "Snovemdomas", "KAMBUCHA" vs "Kambuchka"). The index is
// the player's SPECNUM: 0x4ebf7 reads byte[0x12e16 + 0x1ee*r + 1], byte +1 of
// the player's diplomacy row, which writer 0x3e6bc fills with the row's
// specnum (income-law S-TSYSSCR20/21) == speciesRoster()[0].
inline constexpr const char* kRaceNames[21] = {
    "Minions",      "Snovemdomas",  "Orfa",        "Kambuchka",
    "Hanshaks",     "Fludentri",    "Baliflids",   "Swaparamans",
    "Frutmaka",     "Shevar",       "Govorom",     "Ungooma",
    "Dubtaks",      "Capelons",     "Mebes",       "Oculons",
    "Arbryls",      "Marmosians",   "Chronomyst",  "Chamachies",
    "Nimbuloids"};

struct ShipInTransit {
    // GAP ROW 16 BOUNDARY (accepted t256c, docs/re/ai-dossier.md S11): this
    // transit-only struct is the rewrite's ENTIRE ship state. The cited
    // per-ship order laws (ai-dossier §5: kind +0x58, stickiness {1,2,5},
    // congregation, 0x220f2 retreat-downgrade; t179 P1 power tie-break,
    // t179 P3 invasion-module carrier) are NOT wireable here and were
    // deliberately NOT stubbed — adding guessed per-ship state would create
    // behaviour the corpus never witnessed (AI kind-2: 0 obs; ACT=2: 17 obs
    // over 1.8M slot-obs, scripts/r256c_shipstate.py). Implement them only
    // inside a real per-ship build (OQ-019), verbatim from §5.
    int owner = 0;
    int from = 0;
    int target = 0;
    // tSYSSCR-9j PAINT-SIDE AGE (vendor [rec+0x52] birth-day analogue, the
    // ONLY field the system-view pip-count law 0x4a96c reads:
    // count = clamp((turn - [rec+0x52])/100, 0, 10), WITNESSED turn 1086,
    // birth 970 -> 1 pip, pitch slot 2 empty (docs/re/_wip_tSYSSCR9j.md
    // F8/F11). NOT AI/order state — the GAP-ROW-16 boundary above stays
    // intact; this field feeds the pip column law only.
    int birthTurn = 0;
    // tSYSSCR-9k PAINT-SIDE HULL CLASS (vendor [rec+0xa7] byte3 analogue).
    // THE ART RECIDX IS THE HULL CLASS (docs/re/_wip_tSYSSCR9k.md F4-F7):
    // ship-row arm 0x14d7a mov ebx,[rec+0xa7]; 0x14d84 sar ebx,0x18 -> the
    // 0x2fed0 centering/blit recidx ARG; byte3 is the HULL SIZE CLASS
    // 0..3 (Small/Medium/Large/Enormous — hull-name table DAT_00078484 +
    // hull*0x14, cap table u16@0x6842+2*hull = [5,10,15,25]) — cap law
    // 780/780 + AI-name law 360/360 across 5 banks (tSYSSCR9k_crossval).
    // Every smship*.shp lib holds EXACTLY 4 records (dims grow with class;
    // smship19 rec3 145x65 = the t9H witness blob). DEFAULT 3 = the
    // Enormous-class witness ship (rec33 'Escutcheon B' hull 3); the
    // aggregate model has no design step, so the class is a per-ship
    // paint-side datum like birthTurn, NOT invented design state.
    // tORBIT-CELL-C (docs/re/_wip_tORBITCELLC.md C1..C5): the field IS the
    // vendor's +0xaa for EVERY owner, measured 21626 live records over 667
    // saves — +0xaa == byte3(u32[rec+0xa7]) 0 mismatches, cap ==
    // u16[0x6844+2*class] 0 mismatches, and rec+0x34 carries the class NAME.
    // The DEFAULT 3 is the HUMAN witness; a non-player record is created at
    // kVendorAiHullClass (see below), not at this default.
    int hullClass = 3;
    // tORBIT-CELL-C AI HULL CLASS = MEDIUM (1), MEASURED 9811/9811 (docs/re/
    // _wip_tORBITCELLC.md C3): across 667 saves and three rosters, EVERY
    // AI-owned ship record (owners 1..4, species 2/9/10/11/13/20, kinds
    // 1/4/5) carries BYTE[rec+0xaa] == 1, and its name field rec+0x34 reads
    // "Medium" 9811/9811 (the 0x49534 class-name copy, which 0x4956f skips
    // ONLY for player-designed ships). Class 0 appears on ZERO records of
    // any owner. WHY is static, not fitted: the production builder derives
    // the class from three scenario tier masks — fn 0x40358 (sole caller
    // 0x3f86d) counts which of BYTE3[ds:0x747d6/0x74d1c/0x750a0] have bit
    // BYTE[type+0] set (0x40388..0x403c3), refuses 0 (0x403cb) and >=4
    // (0x403e4), and hands the count to 0x49534 as the +0xaa writer. Measured
    // mask triples: (15,3,1) in 627 saves -> t0=3,t1=2,t2=1,t3=1 (the human
    // ships span 1/2/3 there: 5643/627/5445); (31,0,0) and (7,0,0) in the two
    // other lineages -> every type maps to class 1, and those banks hold ONLY
    // class-1 records (300 and 60). The AI builds the cheapest tier; the
    // human chooses. The port has no ship-type model (seam W2(a)), so the AI
    // record takes the measured AI class as a constant rather than a guess.
    static constexpr int kVendorAiHullClass = 1;
    // tSHIP-ORBIT (D43 SHIPS-MODEL, docs/re/_wip_tSHIPORBIT.md W1): the
    // vendor's TWO-STATE ship model — kind byte +0x58 == 3 (orbiting) with
    // +0x59 = the PARENT PLANET record, vs kind 4 (in-system) with +0x59 =
    // the STAR record. Store census (work/r331_disasm.txt): kind 3 is
    // written ONLY at build completion 0x49cd6 and landing 0x39859; kind 4
    // at leave-orbit 0x22127 (parent re-points PLANET->STAR), placement
    // tail 0x2202f, and the two no-landing scatter branches. The SYSTEM
    // screen's clip builder 0x1d6bb admits ONLY kind 4 (`cmp BYTE
    // [ship+0x58],0x4; jne skip`), so an orbiting ship is structurally
    // ABSENT from the system object list. Port mapping: orbitStar >= 0 is
    // the kind-3 analog (parent = that star's colonised planet record; the
    // port models one colonised world per star, t406) and lives in the
    // SEPARATE orbiters_ vector — fleet_ holds only kind-4/5 analogs, so
    // the 0x1d6bb filter holds by construction.
    int orbitStar = -1;  // -1 = in transit/in-system (kind 4/5 analog)
    // tPLN2-3 (D43 item 3): the ORBITAL CELL this orbiter's record is hung
    // on — the vendor stores the ship-record index in the CELL's word+2
    // (0x396cc: shipIdx = (WORD[cell*4+2] >> 8) & 0x7f, stride 0x162) and
    // the orbital paint resolves the SHIP RECORD through it (0x3c929). Port
    // analog: the cell number, stamped at build completion from
    // ps.pendingCell (the cell the order took). Paint-side datum like
    // birthTurn/hullClass; -1 = no cell (pre-tPLN2-3 records).
    int orbitCell = -1;
    // tQ11-SHIPARM-PORT FIELD POSITION (docs/re/_wip_tQ11SHIPARMPORT.md):
    // the vendor's [rec+0x9e/+0xa2/+0xa6] float triple — the ship's position
    // in the SYSTEM FIELD frame (star at origin, 160 units/cell, y = the
    // affine's Yw directly: the tQ11BODYLIFT W2 fit reproduces the 13 banked
    // witness ships' screen px and item+0x2f depth EXACTLY through the pinned
    // field affine with y consumed untransformed). This is the MEASURED
    // authoritative position (36 writers, ZERO inside the paint region
    // [0x1a000,0x1f000) while the paint region READS it 7x; 13/13 exact
    // multiples of 32 = the S68 quantizer stamp; the yaw-32 capture's
    // post-paint save is byte-identical to the never-painted live save —
    // _wip_tQ11SHIPARM W1b). NOT part of the GAP-ROW-16 AI/order gap: it is
    // a measured vendor field, and ShipSim::Ship::pos (shipsim.h, the +0x9e
    // analog) already carries the same law for the per-ship engine.
    // DEFAULT (0,0,0) = THE STAR ORIGIN, a DOCUMENTED DEFAULT not a measured
    // law: the cited seed writer is the arrival placement tail 0x21f58 alone
    // (kind-4 writer census, tSHIP-ORBIT W1), and kind-3 birth at 0x49cd6
    // never runs it — so no cited law puts a built ship anywhere else until
    // its first arrival seeds it. The 13 banked in-system witnesses sit
    // 3.6..12.3 cells out because the WALK commits (0x4a89c/0x4a8af, the
    // 0x4a2cf quantizing store) move +0x9e every turn; the aggregate model
    // has no per-turn in-system walk, so a port ship holds its seed (named
    // residue W4(b), _wip_tQ11SHIPARMPORT).
    // Seeded at the ARRIVAL placement leg by seedShipFieldPos (campaign.cpp);
    // leave-orbit does NOT re-seed (0x22127 re-points the parent only).
    float posX = 0.f, posY = 0.f, posZ = 0.f;
    // tSHIPYARD-3 DESIGN SLOTS (docs/re/_wip_tSHIPYARD3.md F2/F10): the
    // vendor's design record carries its gizmos at [design+0xab] with STRIDE
    // 7 (0x496a3 `lea edx,[ebx*8]; sub edx,ebx` = 7*idx — 25 slots x 7 = the
    // 175 bytes up to the cap field +0x15a), slot byte 0 = the GIZMO RECORD
    // INDEX (the paint bounds it < 0x4c = 76 = gizmos.txt rows, 0x4e8cb),
    // 0xff = empty. The cell INDEX is the row-major ordinal among the hull
    // silhouette's VALID cells (pick 0x4d748 popcount law, cross-checked
    // 55/55 against the paint lattice by scripts/tSHIPYARD3_picklaw.py).
    // The port models ONLY slot byte 0 (the gizmo id) + the filled counter
    // [rec+0x15e]; the remaining 6 stride bytes are the vendor's per-slot
    // stats OQ-019 owns and stays open. Init all-empty.
    std::array<uint8_t, 25> designSlots{{
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff}};
    int designFilled = 0;  // vendor [design+0x15e]
    // tSHIPYARD-5 DESIGN NAME (vendor [design+0x34], a 20-byte stride-2 field).
    // MEASURED LAW (docs/re/_wip_tSHIPYARD5.md F3, scripts/tSHIPYARD5_hullname.py
    // over 4141 banked saves): the field DEFAULTS TO THE HULL-CLASS NAME —
    // 40608 live rows carry "Small"/"Medium"/"Large"/"Enormous" verbatim while
    // a 2696-row bank carries player names (Adirondack, Excelsior B, Erebor,
    // Escutcheon, ...). The class names come from kHullClassNames (DAT 0x78484
    // + hull*0x14, measured {Small, Medium, Large, Enormous} in 4141/4141
    // saves; the table is BUILT at scenario load by 0x49370..0x493a8 from pool
    // indices 0x83..0x86, so the static image holds code there — t43 stale-DAT
    // law). Build/init 0x49534 writes it SKIPPED for player-designed ships
    // (byte3[rec+0x31] && owner == DAT_0007458e, ships.md S18); redesign
    // 0x49838..0x49867 re-copies it UNCONDITIONALLY — so changing the hull
    // RENAMES the design even over a player-chosen name (setOrbiterHullClass
    // reproduces that). The design screen's readout prints the field quoted
    // (repaint 0x4ebe5: sprintf pool[0x281e] == `%s "%s"%s`, arg 2 == rec+0x34
    // at 0x4ebec/0x4ebf4). DEFAULT matches hullClass's default of 3.
    std::string designName = "Enormous";
    // t631-SHIPORDER HUMAN ORDER TARGET (final destination star, -1 = no
    // order). THE VENDOR ANALOG is the issued-order target [rec+0x5e] with
    // order-state byte [rec+0x5d] != 0: the issuer FUN_00041260 case-1 arm
    // (0x41adf..0x41b60, docs/re/ships.md S11) stores the lane NEIGHBOUR on
    // the strict descending-distance gradient and RE-ISSUES one hop per turn
    // until the cancel-at-destination branch 0x41a0b..0x41a4a clears +0x5d
    // when +0x5e == focus. The port has no per-ship float position, so it
    // stores the FOCUS (the final target) and re-derives the one-hop step
    // each turn — the same observable behaviour (one lane per turn, stop at
    // the focus). NO RANGE REJECT: S11 SCALE STATUS measured that drive
    // Level NEVER appears in a distance compare on the issue/completion
    // paths (range gates the AI auto-chooser FUN_0x4105c only), so an order
    // to any reachable star is legal regardless of drive tech.
    int orderTarget = -1;
    // tP10-SHIPCMD-L4 POINT ORDER (D48 L4; docs/re/_wip_tP10SHIPL4.md F7/F8).
    // THE VENDOR ANALOG is order-state byte [rec+0x5d] == 7 with the point
    // triple [rec+0x6a/0x6e/0x72] and target [rec+0x5e] := 0 (commit arm
    // 0x1638f: msg 0x326 action 5 writes +0x5d=7/+0x5e=0 and the triple
    // lands at +0x6a/6e/72 via the 0x15d8f common tail; turn-engine case-7
    // arm 0x41c56 re-arms the march queue entry while +0x62==0). These are
    // MEASURED vendor fields, not invented AI state (GAP ROW 16 is about
    // un-witnessed AI state; this trio has a cited writer and consumer).
    // TRANSIENT BY DESIGN: writeShip/readShip stay at kSaveVersion 4 (a
    // version bump would REFUSE every existing save incl. the tP10SHIPCMD
    // fixture — the F2 lesson); a save mid-march keeps the ship's current
    // position (posX/Y/Z already persist) and drops the pending point order
    // (named seam, docs/re/_wip_tP10SHIPL4.md F11).
    bool pointOrder = false;
    float orderX = 0.f, orderY = 0.f, orderZ = 0.f;  // field world units
    // tP10-SHIPCMD-L6 WEAPON-REQUEST BLOCK (docs/re/_wip_tP10SHIPL6.md
    // F3/F7/F10). THE VENDOR ANALOG is the request block the msg-0x322
    // consumer writes at 0x15c63: [ship+0x62]=1 armed, [ship+0x63]=the
    // selected gizmo row record, [ship+0x66]=the clicked target object,
    // [ship+0x67]=sub-action (0 ship / 1 planet / 2 lane). MEASURED FIELDS
    // with cited writers (GAP ROW 16 is about un-witnessed AI state; this
    // block has a TRIGGER->PREDICATE chain, _wip_tP10SHIPL6 F7), and like
    // pointOrder it is TRANSIENT: writeShip/readShip stay at kSaveVersion 4,
    // a mid-attack save drops the pending request (same named seam class as
    // the point order, _wip_tP10SHIPL4 F11). THE FIRE PASS that SPENDS the
    // charge is the 0x4a360 caller with edx=1 (0x16de8 rail family, F8) —
    // its msg-id caller chain is a NAMED OPEN seam, so nothing here consumes
    // these fields yet; they are the ordered-request state, not damage.
    int attackGizmo = -1;   // [+0x63] analog: the armed gizmo id (-1 = no
                            // armed request; the vendor's [+0x62] armed byte)
    int attackTarget = -1;  // [+0x66] analog: target SHIP fleet index; for
                            // sub 1 the PLANET orbit index, for sub 2 the
                            // LANE index (the vendor stores the object
                            // RECORD pointer; the port stores its index)
    int attackSub = -1;     // [+0x67] sub-action (0 ship / 1 planet / 2 lane
                            // — the 0x15bd0/0x15c00 action map, F3)
    // The star a sub-1 (planet) target belongs to: the vendor's [ship+0x66]
    // planet RECORD pointer needs no star, but the port's planet identity is
    // (star, orbit index). -1 for sub 0/2. TRANSIENT like the rest of the
    // block (kSaveVersion stays 4).
    int attackTargetStar = -1;
};

struct CampaignEvent {
    int turn = 0;
    std::string text;
    // tEVENTS-1: the star the notice refers to (-1 = none). The vendor
    // queue entry carries the PLANET RECORD (FUN_00055a60 stores ebx at
    // +0x475e+code*10; the EVENTWIN pump FUN_00055ae8 routes Go^to^Planet from
    // it, message type 0x11 with DAT_00043508 := rec).
    int star = -1;
    // tRESEARCH-EVENT (D38 item 5): the vendor RING TOPIC id when the event
    // is a vendor eventNN notice (-1 = port-internal log line, no modal).
    // 0 == help.txt event00 "%s Science Report: Our researchers have
    // discovered %s." posted at FUN_0x46c8f for the PLAYER research row
    // ONLY (0x46c70 player gate; AI completions post nothing). Buttons per
    // help.txt event00 block: "Go^to^Research" msg 1 + "OK" msg 0.
    // tRES2-1 adds the two research notices that were missing:
    // 21 == help.txt event21 FIRST-SHIP-READY (posted once ever at
    //     FUN_0x46cda after a PLAYER completion once restree rows 0..3 are
    //     all owned — gate FUN_0x46cf0; latch dword state+0x1d6e). help.txt
    //     event21 has ONE button ("OK") — the EVENTWIN pump arms NO goto for
    //     topic 21 (0x55d12 cmp ecx,0x16 falls through the jmp into 0x55d69
    //     with edi=0).
    // 22 == help.txt event22 RUINS DISCOVERY GRANT (posted by the free-tech
    //     grant FUN_0x46e84 at 0x46f8e, player-gated 0x46f77; payload ebx =
    //     picked row, ecx = the dig planet record from caller 0x39162).
    //     Pump arms 0x14 == RESEARCH screen (0x55d12 je leg), button title
    //     "Go^to^Research".
    // 24 == help.txt event24 ABILITY READY (tRES23: the turn tail posts it
    //     for the PLAYER ROW ONLY at exact charge maturity, 0x3e807 `call
    //     0x55a60` with edx=0x18 behind 0x3e7e5 player-gate + 0x3e803
    //     `cmp cad,counter` EXACT equality — once per charge cycle). help.txt
    //     2982..2991: ONE button "OK" msg 0, no goto. This is how the vendor
    //     tells the human the ability is charged: the turn loop NEVER
    //     auto-fires the player (0x3eb2c autoplay gate, toggle 0 in 317/317
    //     saves); the human fires it from the ABILITYWIN dialog.
    int topic = -1;
    // t631-POPUPART: the completed PROJECT ITEM ID for the event01
    // construction-complete notice (vendor event record rec+6 byte, the
    // topic-1 handler's arg3 BYTE[rec+6] at 0x2ad0d feeding both the text
    // %s (planitem name table 0x73e40 + 45*id + 0xa) and the shape-record
    // write records[1]+3 = id at 0x2ad4c). -1 = not a completion notice.
    // docs/re/_wip_t631POPUPART.md W9.
    int item = -1;
    // tP9-NOBUILDPOPUP: the SHIP HULL CLASS for the topic-17 new-ship notice
    // (docs/re/_wip_tP9NOBUILDPOPUP.md W1/W6). Vendor: the build-completion
    // tail 0x49c14 posts ring topic 0x11 (0x49c9d/0x49cce, player-owned only
    // 0x49c8c) and the topic-17 handler 0x2ad76 draws the popup's first shape
    // slot from the SHIP record's hull byte: records[1]+1 := 0x0E + player
    // race (slot-table word[0x6fd44+2i] is IDENTITY, measured) and
    // records[1]+3 := BYTE[ship+0xaa] (the hull class, 0x2adad..0x2adc8).
    // -1 = not a ship notice.
    int shipClass = -1;
};

struct CampaignConfig {
    unsigned seed = 1;
    // tXT-1 FIX (D32): fresh campaigns start at PEACE, not war. Vendor law
    // [MEASURED, docs/re/diplomacy.md §19: 200/200 fresh-campaign pairs sit
    // at START_ATTITUDE > DECLARE_WAR and are NOT at war; §13.3: the AT-WAR
    // writer is the dialogue action case bl=2 0x455cb, "scenario seeding
    // never writes" it; §11: pre-war every pair sat at state 1]. The old
    // arcade default freeForAll=true started every pair at war from turn 1,
    // which let one AI take an idle player's home on dense maps (~t20 on
    // seed 1 stars=100 — the D32 exit-to-title defect) and pre-empted the
    // cited guaranteeWarOnInvasion escalation channel (it no-ops when the
    // victim is already at war). Tests that need war set the flag explicitly.
    bool freeForAll = false;
    int aiCount = 6;            // <= 6: NUMCONTROLS 7 total controls (turnloop.md §2)
    int starCount = 50;         // fresh campaigns measured 5/5 (r1-savestate 06p)
    double initialPop = 2;      // MEASURED: home + colonized planets both
                                // carry pop(+0x42)=2 in the chase capture
                                // while counters accumulate (income-law.md
                                // S6e); UPOP units, not the v1 logistic's
                                // 0..100 scale
    // (popCap field retired t29 — pop caps are per-planet seeded values,
    // income-law.md S10; see PlanetState::capBase / storedCapFor.)
    // Player species (specnum into docs/re/species.md): -1 = human, no SA_
    // (player.dip carries no ability token [verified]). >=0 grants that
    // species' ability to owner 0 like any AI race (docs/re/abilities.md).
    int playerSpecies = -1;
    // t294 (OQ-016 residue 3): terrain weight rows + surface grid + pop-growth
    // scalar. The ORIGINAL loads these from planitem.txt at scenario init
    // (FUN_00037fc0; income-law.md S10 t294 block) — main.cpp fills this via
    // loadTerrainTables(); the default is the measured vendor table (file ==
    // banked runtime == live RAM), NOT a guess.
    TerrainTables terrain = vendorTerrainTables();
    // tNG-B B4: the LIVE value of the global byte[0x13bc4] (the dip-on-attack
    // subtrahend key, diplomacy.md §17.1). The shipped scenario's window-init
    // stores 1 (0x52c86) and the census agrees (==1, 20/20 playcap saves), so
    // the default IS kAttackDipGovByte; a New Game Begin press OVERRIDES it
    // with the atmosphere wheel (vendor 0x52b3c/0x52b44 — the sole wheel
    // writer of the global; main.cpp plumbs NewGameSettings.gov).
    int govByte = kAttackDipGovByte;
};

// Colony income channel stored value (MEASURED law, docs/re/income-law.md
// S6/t18b + t19; battery scripts/r1_income_channels.py). Exposed for the
// pinning test; semantics documented at campaign.cpp definition.
double colonyChannel(int acc, bool firstDoubleActive, bool compress);
// tRS-V2w cited laws (campaign.cpp headers): research APPLY apply-amount
// and the gov-gated freeloader +1. Exposed for pins.
int researchProgressAdd(double resBucket);
int resFreeloaderAdd(int storedResWord, int govByte);
// tP9-RSHOVERETA DISPLAY-RATE LAW (FUN_00046de0 0x46de0..0x46e83, live save
// 49.sav decode, docs/re/_wip_tP9RSHOVERETA.md F7): the vendor's research
// RATE shown in the research pane (call site 0x488f6) and the planet-indicator
// popup (_wip_tPLB2.md:83) is TRUNC((RESsum+1)^0.85), 0 when the sum is 0 —
// RESsum = sum of word[planet+0x46] (storedResFor) over planets owned by the
// race (byte[rec+0x57] match 0x46e2f). The eax arg is IGNORED (0x46de8
// overwrites it). Same shape as researchProgressAdd: the rate shown IS the
// per-turn add. Exposed for pins.
int researchRateFromResSum(int resSum);
// tSYSSCR-14 AUTOMATION x3 COST LAW (FUN_000394d8 0x39545..0x39550, cited
// docs/re/_wip_tSYSSCR14.md F0-F5): the build-cost resolver returns the
// item-table COST word, TRIPLED iff the priced item is 35 Automation
// (0x23). The `cmp si,[PL+0x52]` equality guard is SATISFIED AT EVERY ONE
// OF THE SIX CALL SITES (0x390a3 completion gate, 0x39573 days, 0x3bf78/
// 0x3c669 paint gated on hovered==pending, 0x3dd8b status row, 0x3e08f
// "No progress" where bl is preset 0xff so the leg cannot fire) — the
// resolver only ever prices the PENDING slot, so the port's pendingItem IS
// the guard. Table COST of Automation is 1 (planitem row 35), so the
// vendor charges 3 IND / 3 INDUSTRY-DAYS where the raw table says 1.
// NOT applied to: the ship-launch cost legs (item 23 takes the separate
// 0x17 design-cost branch, x3 unreachable) and the AI selector 70-day
// abort (0x3f6d8 reads the RAW table word, never 0x394d8).
// Item index 35 == Automation: CITED by the vendor help-file mapping
// (extracted/ascend00/planhelp.txt "#Automation" -> "help plitem35", with
// #Endless^Party->plitem33 / #Scientist^Takeover->plitem34 /
// #Terraforming->plitem36 as neighbours) and by the loader row order
// (economy.cpp loadPlanItems reads planitem.txt rows in order; row 35 =
// "Automation" — same index campaign.h:483 governor==35 already uses).
constexpr int kAutomationItem = 35;
int buildCostWord(int tableCost, int item);

// tSYSSCR-21 ROSTER LAW (vendor fn 0x22ce4 tail 0x22f6c..0x22ff6, cited
// docs/re/income-law.md S-TSYSSCR20 + docs/re/_wip_tSYSSCR20.md F2a): the
// owner->specnum roster is a REJECTION SAMPLE, not an ordered assignment.
// row[0] = playerSpecies with NO draw consumed (0x22f8d bl=[esp+0x10]);
// owners r=1..N-1 each draw rng()%21 on the FUN_0007824f LCG form
// (s'=s*0x41C64E6D+0x3039, out=(s>>16)&0x7fff) — modulus stays 21, the
// player's own spec is in the domain and is excluded by the collision scan
// against rows 0..r-1 (0x22fd8..0x22feb), a collision REDRAWS the same
// owner (0x22ff4, r++ not yet executed). L1 Fisher-Yates / L3 shuffle-all
// are REFUTED BY CONSTRUCTION (no swap array, constant modulus). The idiv-21
// modulo bias (32768 % 21 = 8) is FAITHFUL — the vendor idiv has it.
// SEED: the vendor seeds from the DOS clock and RE-SEEDED at every load
// (0x213fc<-0x7821c; 0x59aa9) so vendor-parity seeds are IMPOSSIBLE to
// reproduce (tSYSSCR-20 F4/F5: corpus replay is a proven negative). The
// portable object is the LAW + DISTRIBUTION (uniform ordered distinct
// subset of the 20 non-player specs); the port draws on its OWN seeded
// stream: state := seed ^ kRosterStreamSalt (salt applied INSIDE this fn so
// no caller can diverge; isolated-stream precedent homeLcg_ ^0x295 /
// colonLcg_ ^0xc012 — the salt value itself is a named non-port, the vendor
// stream position is clock-seeded and unwitnessable).
// playerSpecies == -1 (human, no vendor analogue): row 0 = -1 collides with
// nothing, AI draws span the full 0..20 [documented default — no vendor
// capture of a species-less game exists].
// PREFIX PROPERTY (law consequence, pinned tSYSSCR-21): owners draw in
// order 1..N-1 from one stream, so roster(k owners) is a prefix of
// roster(k' owners), k<k' — a caller may load per-owner parameters for a
// clamped owner count and owner i+1 keeps the same spec.
inline constexpr uint32_t kRosterStreamSalt = 0x5205u;
// `seed` is the GAME seed (cfg.seed); the salt is applied here.
std::vector<int> speciesRosterDraw(uint32_t seed, int ownerCount,
                                   int playerSpecies);

// tSHIPYARD-5-SAVE (D40 save writer, docs/re/_wip_tSHIPYARD5SAVE.md): the
// serializer in game/camsave.{h,cpp} needs the private inventory below — the
// inventory IS the save format's field list (one source of truth, no 60-getter
// surface). Public API + guards documented in game/camsave.h.
class CampaignSaveReader;
bool writeCampaignState(const class Campaign& camp, std::vector<uint8_t>* out);
bool readCampaignStateInto(class Campaign& camp, class CampaignSaveReader& in,
                           std::string* err);

class Campaign {
public:
    // tSHIPYARD-5-SAVE: the serializer sees the private inventory below (the
    // format field list IS that inventory; keeping it a friend avoids a
    // 60-accessor public surface that could drift from the file format).
    friend bool writeCampaignState(const Campaign& camp,
                                   std::vector<uint8_t>* out);
    friend bool readCampaignStateInto(Campaign& camp,
                                      class CampaignSaveReader& in,
                                      std::string* err);
    friend bool campaignStateEqual(const Campaign& a, const Campaign& b,
                                   std::string* what);

    // All tables must be loaded and well-formed; errOut on failure. Home
    // stars are assigned deterministically: player first, then each AI takes
    // the star maximising min-distance to already-assigned homes (tie ->
    // lowest id). [documented default policy]
    Campaign(const CampaignConfig& cfg, Galaxy galaxy, const ResearchTree* tree,
             const std::vector<PlanetItem>& items, const std::vector<Gizmo>& gizmos,
             std::vector<DipFile> aiDip, std::string* errOut);
    // Same, with explicit species abilities: abilities[i] is the SA_ of the
    // race behind aiDip_[i] (owner i+1); size must equal aiDip.size() or be
    // empty (empty = derive from dip header tokens, which leaves race02/Orfa
    // unresolved — see game/species.cpp). Roster: docs/re/species.md;
    // effect mapping: docs/re/abilities.md.
    Campaign(const CampaignConfig& cfg, Galaxy galaxy, const ResearchTree* tree,
             const std::vector<PlanetItem>& items, const std::vector<Gizmo>& gizmos,
             std::vector<DipFile> aiDip, std::vector<SpeciesAbility> abilities,
             std::string* errOut);

    // Advance one full turn (income -> growth -> build -> research ->
    // expansion -> diplomacy -> victory). Idempotent per call; returns the
    // victory that ENDED the game (Victory::None while running). Once a
    // victory has occurred, further calls are no-ops returning it.
    Victory advance();

    int turn() const { return turn_; }
    // t400: the player's species selection (specnum 0..20, -1 = human).
    // The Species-row flag law reads it (ui/hudlayout.h); no new state.
    int playerSpecies() const { return cfg_.playerSpecies; }
    // tSYS2-BG2 (D44 item 7): the scenario seed, exposed read-only for the
    // system-view BACKGROUND RING (ui/sysview.cpp systemNebulae). The vendor's
    // nebula placement table (ds:0x4348d, 9 records) is per-scenario runtime
    // data whose GENERATOR is unpinned (docs/re/_wip_tSYS2BG2.md F3 residue:
    // two observed tables agree on the SHAPE law but two samples cannot pin an
    // RNG), so the port draws its own ring from THIS seed under the measured
    // shape law. Same display-only posture as playerSpecies()/terrainTables():
    // no engine state, no rng consumption from any gameplay stream.
    unsigned scenarioSeed() const { return unsigned(cfg_.seed); }
    // t418: the loaded terrain source tables (grid B/C law, docs/re/_wip_t418
    // .md F1). Display-only surface for the planet-view tile grid —
    // same posture as playerSpecies()/fleet() (no engine state exposed).
    const TerrainTables& terrainTables() const { return cfg_.terrain; }
    bool over() const { return victory_ != Victory::None; }
    Victory victory() const { return victory_; }
    // t365: unique_ptr member (fleetSim_) — out-of-line dtor so the
    // incomplete CampaignFleetBridge type is only destroyed in campaign.cpp;
    // the move ctor is DEFAULTED out-of-line (a user-declared dtor deletes
    // the implicit one, and the test harness returns campaigns by value —
    // makeCampaign; copy stays deleted, which is correct for campaign state).
    ~Campaign();
    Campaign(Campaign&&);
    // tNG-B B4: the LIVE byte[0x13bc4] value this campaign's dip-on-attack
    // charge consumes (cfg_.govByte). Read-only; the witness asserts it
    // equals the Begin handoff gov (proves the plumb, not the intent).
    int govByte() const { return cfg_.govByte; }
    int starsOwned(int owner) const;
    // t409 SPECIES MENU read-only surface (ui/speciesmenu.h law): owner
    // count incl. the player, the player's first-contact knowledge row
    // (contacted_ IS the receive-leg ledger, visibilityPhase), and the
    // dip-header display name for owner 1..N. Display-only, zero rng —
    // same posture as fleet()/gizmoAt() (t407/t408).
    int ownerCount() const { return Nowner_; }
    // tSYSSCR-21 ROSTER LAW accessor (docs/re/income-law.md S-TSYSSCR21):
    // owner -> specnum for THIS campaign, built by speciesRosterDraw (the
    // vendor rejection law, fn 0x22ce4 tail 0x22f6c) in the ctor from
    // cfg.seed ^ kRosterStreamSalt. Index 0 = playerSpecies. The UI rail
    // (ui/speciesmenu.cpp speciesSpecnumOfOwner) and main.cpp's dip-file
    // order MUST read this map — aiDip_[i]/abilities[i] are OWNER-ORDERED
    // (owner i+1), so the caller loads them in roster order.
    int speciesOfOwner(int owner) const {
        return owner >= 0 && owner < int(specOf_.size()) ? specOf_[size_t(owner)]
                                                         : -1;
    }
    const std::vector<int>& speciesRoster() const { return specOf_; }
    // t631-POPUPTEXT: the event-popup SPEAKER — the player's RACE NAME from
    // the 20-byte-stride name table at DAT 0x74590 (== kRaceNames above).
    // Vendor chain MEASURED in all four "%s Scien*ist Report" topic handlers
    // (docs/re/_wip_t631POPUPTEXT.md F1/F2): topic 0 0x2ac27..0x2ac4f,
    // topic 22 0x2ac82..0x2acae, topic 21 0x2b2c2..0x2b2e9, topic 25
    // 0x2b323..0x2b34a — byte[0x7458e] (player dip row) -> 247*r ->
    // byte[0x12e17 + 2*247r] (the row's SPECNUM, writer 0x3e6bc /
    // income-law S-TSYSSCR20/21) -> 20*n + 0x74590 -> pushed as the FIRST
    // %s. specOf_[0] IS that specnum (tSYSSCR-21 "Index 0 = playerSpecies").
    // NO human special-case exists in any handler (the vendor always has a
    // specnum: 81/81 corpus combos resolve, tROSTERREADOUT F1(c)); the
    // port-only playerSpecies==-1 case has NO vendor reading, so it keeps the
    // port's documented "player" token rather than inventing "Humanity".
    const char* playerRaceName() const {
        const int s = specOf_.empty() ? cfg_.playerSpecies : specOf_[0];
        return (s >= 0 && s < 21) ? kRaceNames[s] : "player";
    }
    bool playerKnows(int owner) const {
        return owner > 0 && owner < Nowner_ &&
               contacted_[kPlayer * Nowner_ + owner] != 0;
    }
    std::string ownerName(int owner) const {
        return (owner > 0 && owner - 1 < int(aiDip_.size()))
                   ? aiDip_[size_t(owner - 1)].displayName : std::string();
    }
    int starOwner(int starId) const { return owner_[starId]; }
    // t399: the owner's home star id (pickHomeStars result, fixed for the
    // campaign), or -1. Consumer: the cosmos map marks it visually distinct
    // (D11 "not possible to find the player's home star").
    int homeStarFor(int owner) const {
        return owner >= 0 && owner < static_cast<int>(homeStar_.size())
                   ? homeStar_[owner] : -1;
    }
    // tSYSSCR-16 HOME-ORBIT LAW (0x239af, docs/re/income-law.md S-TSYSSCR16):
    // the vendor draws k = rng % nplanets for the HOME star only (draw gated
    // on the home-owner match at 0x239ad) and the k-th planet record of that
    // star is the home world (consumer 0x23aaa..0x23af1: the k-th record gets
    // the spec home size/row tables 0x88f90/0x88fe4). The home world is
    // therefore named "X <roman(k+1)>", NOT always "X I". Returns the drawn
    // 0-based orbit index for the owner (0 when no draw happened).
    int homeOrbitFor(int owner) const {
        return owner >= 0 && owner < static_cast<int>(homeOrbit_.size())
                   ? homeOrbit_[owner] : 0;
    }
    // The index of the star's colonised planet RECORD for display: the drawn
    // home orbit on an owner's home star (law 0x239af, tSYSSCR-16), else the
    // COLONISATION ARGMAX orbit (tSYSSCR-18, docs/re/income-law.md
    // S-TSYSSCR17/18): FUN_004105c picks the target planet at LAUNCH by
    // argmax of the terrain score FUN_0039b28 with a lowest-index tie-break
    // (0x4110d `jbe` keeps the first best). Score law (0x39b28 verbatim,
    // tSYSSCR-18 correction F4): per slot byte0 (rock bit INCLUDED, raw read
    // `mov cl,[edx]`/`cmp ecx,2`): >=2 -> +2; ==1 -> +1 UNCONDITIONALLY
    // (0x39b3a test cl,cl falls through); ==0 (barren) -> +1 ONLY when the
    // coloniser's ability byte row+0x19d == 2 == SA_BuildOnBlack (the trait
    // leg is BARREN-ONLY; base 0x12e16 fixed in tSYSSCR-18 F6 — the leg is
    // LIVE for BuildOnBlack races, 838/838 end-state matches, and DEAD for
    // every other observed race). End-state validation 4145/4182 = 99.1%,
    // AI races 100% (0 strict misses), multi-planet greedy set match 67.4%
    // (work/tSYSSCR18_argmax_law2_traitfix.out). The vendor's 30/15 score
    // THRESHOLD (0x41118 / shr 0x411df / accept 0x411ec) decides WHETHER to
    // colonise, not WHERE — it is deliberately NOT ported here (display
    // shows where the colony is; the port's expansion phase decides whether).
    // Per-orbit terrain is drawn per PLANET RECORD (vendor 0x23a86 size%5 /
    // 0x23a97 row%11 run per record inside the star sub-loop, verified in
    // the banked disasm: sub-loop index esp+0x114 vs ebx=nplanets; the home
    // record's size/row are OVERRIDDEN from tables 0x88f90/0x88fe4 at
    // 0x23ab4..0x23af1 without consuming draws) on an ISOLATED stream
    // colonLcg_ (t295 precedent: the DRAW LAW is ported, the stream
    // POSITION is a named non-port — worldLcg_/rng_ positions are untouched,
    // gate 3l byte identity preserved). NAMED NON-PORT: the port models ONE
    // PlanetState per star, so the argmax runs over the star's planet RECORDS
    // (name/terrain shape) rather than the vendor's live planet list.
    int colonisedOrbit(int star) const {
        if (star < 0 || star >= static_cast<int>(galaxy_.stars.size()))
            return 0;
        for (size_t o = 0; o < homeStar_.size(); ++o)
            if (homeStar_[o] == star)
                return homeOrbit_[o] < static_cast<int>(
                           galaxy_.stars[size_t(star)].planets.size())
                       ? homeOrbit_[o] : 0;
        // NAMED NON-PORT (launch-time latch): the vendor fixes the target
        // record at LAUNCH (0x40228 stores the argmax into transport+0x5e),
        // so conquest does NOT re-pick; the port latches the argmax on the
        // star's FIRST owned observation (the first coloniser's ability
        // selects; later owners keep the record, as the vendor's planet
        // record keeps its owner byte). Unowned stars have no pick yet.
        const int own = owner_[size_t(star)];
        if (own < 0) return 0;
        if (colonOrbitSet_.size() > static_cast<size_t>(star) &&
            colonOrbitSet_[size_t(star)])
            return colonOrbit_[size_t(star)];
        const int np = static_cast<int>(
            galaxy_.stars[size_t(star)].planets.size());
        if (np <= 0) return 0;
        const bool trait =
            own < static_cast<int>(ability_.size()) &&
            ability_[size_t(own)] == SpeciesAbility::BuildOnBlack;
        const int idx = colonArgmaxOrbit(colonTerrainFor(star), trait);
        const int clamped = idx < np ? idx : 0;
        if (colonOrbitSet_.size() > static_cast<size_t>(star)) {
            colonOrbitSet_[size_t(star)] = 1;
            colonOrbit_[size_t(star)] = clamped;
        }
        return clamped;
    }
    // tSYSSCR-18 law surface (pin-visible): per-orbit terrain cell-class
    // COUNTS for a non-home star's planet records (raw class bytes, rock bit
    // included: rich = #{cls >= 2}, temperate = #{cls == 1}, barren =
    // #{cls == 0}). Empty for home stars (their record is the drawn k, law
    // 0x239af — not an argmax).
    struct OrbitTerrain {
        int rich = 0, temperate = 0, barren = 0;
    };
    std::vector<OrbitTerrain> colonTerrainFor(int star) const {
        return star >= 0 && star < static_cast<int>(colonTerrain_.size())
                   ? colonTerrain_[size_t(star)] : std::vector<OrbitTerrain>();
    }
    // tSYS2-PLANET-ART (D44 system item 1; docs/re/_wip_tSYS2PLANETART.md
    // F4/F7/F9/F12/F13): the planets.shp RECORD the vendor draws for one orbit
    // of a star = 5*[planet+0x16] + [planet+0x14], bounds-checked < 55 at
    // 0x1d4db (the library's record count; Watcom assert text 0x706/0x5be on
    // violation) and drawn from the ONE slot the batfx.txt name table gives
    // entry 0 = "data\planets.shp" (loader 0x1ad37..0x1aef6, slot table
    // WORD[wnd+0x19c6+2*fileIndex], bounds [wnd+0x1a8e] = the 81-entry count).
    // The two words are the world-gen terrain row (rng%11, 0x23a97) and size
    // index (rng%5, 0x23a86) drawn PER PLANET RECORD inside the star sub-loop
    // (0x23a2a..0x23a97) — the SAME draw income-law.md S10 cites for
    // PlanetState — so EVERY orbit of a star gets its OWN terrain/size pair and
    // therefore its own sprite. The HOME record's pair is OVERRIDDEN from the
    // spec home tables WITHOUT consuming draws (0x23ab4..0x23af1, tPL-D1), which
    // is the PlanetState pair the world-gen loop already stores.
    // Returns -1 (= the vendor's 0xffff no-art slot, renderer gate 0x1a5a3
    // skips the blit) for out-of-range star/orbit or an out-of-domain pair.
    // DISPLAY-ONLY: seeded on its own isolated LCG (orbitArtLcg_), consumes no
    // campaign rng_/worldLcg_/colonLcg_ draw, so gate 3l's byte-identical
    // trajectory law is untouched (t295/tSYSSCR-18 precedent: draw LAW ported,
    // stream POSITION a named non-port).
    int orbitArtRecord(int star, int orbit) const {
        if (star < 0 || star >= int(orbitArt_.size())) return -1;
        const auto& v = orbitArt_[size_t(star)];
        if (orbit < 0 || orbit >= int(v.size())) return -1;
        const int rec = v[size_t(orbit)];
        // Selector law (ui/statuslist.h statusPlanetSelector == the field
        // producer 0x1d4cf/0x1d4d4 form): 5*type + size over the 55-record
        // planets.shp, type 0..10 x size 0..4; out of domain -> no art.
        // Inlined because the game layer cannot include the ui layer.
        const int row = rec >> 8, sz = rec & 0xff;
        if (row < 0 || row > 10 || sz < 0 || sz > 4) return -1;
        return row * 5 + sz;
    }
    // FUN_00039b28 score, verbatim (0x39b3a..0x39b69): per slot byte0 RAW
    // (rock bit included): >=2 -> +2 (0x39b5f cmp/jl + 0x39b64 add 2); ==1 ->
    // +1 unconditional (0x39b3a test cl,cl falls through to 0x39b3e inc eax);
    // ==0 -> +1 iff traitLive (0x39b41 test ebp,ebp / 0x39b45 inc eax), where
    // traitLive == (race row+0x19d == 2 == SA_BuildOnBlack) per 0x410ca..
    // 0x410dd setne/dec -> ebp != 0. Static for pinning (law-table pin
    // test_colonorbit_tsysscr18 P1).
    static int colonTerrainScore(const std::vector<int>& classes,
                                 bool traitLive) {
        int score = 0;
        for (int c : classes) {
            if (c >= 2) score += 2;
            else if (c == 1) ++score;
            else if (traitLive) ++score;
        }
        return score;
    }
    static int colonTerrainScore(const OrbitTerrain& t, bool traitLive) {
        return 2 * t.rich + t.temperate + (traitLive ? t.barren : 0);
    }
    // FUN_0004105c argmax (0x410e3..0x41116): first STRICTLY-better candidate
    // wins; `jbe` at 0x4110d skips equals, so ties keep the LOWEST orbit index.
    static int colonArgmaxOrbit(const std::vector<OrbitTerrain>& t,
                                bool traitLive) {
        int best = -1, bi = 0;
        for (size_t i = 0; i < t.size(); ++i) {
            const int s = colonTerrainScore(t[i], traitLive);
            if (best < 0 || s > best) { best = s; bi = static_cast<int>(i); }
        }
        return best < 0 ? 0 : bi;
    }
    // t204 pin surface (established harness idiom — planetAt const_cast,
    // freeTechGrantFor PUBLIC): force a star's owner for wiring an attack
    // scenario. Does NOT seed pop/CB (the engagement math only needs owner).
    void setStarOwnerForTest(int starId, int owner) { owner_[starId] = owner; }
    // t284 pin surfaces for the CONTROLLED-SYSTEMS producer (same pattern as
    // setWarForTest): grant the viewer's SELECT-mask bit on one star (the
    // starSelVis_/+0x17 gate), install an explicit transit list (the contest
    // gate reads from==lane.a&&target==lane.b or the reverse), and run the
    // producer on demand.
    void setStarSelVisForTest(int star, int viewer) {
        starSelVis_[star] |= static_cast<char>(viewerMaskFor(viewer));
    }
    void setFleetForTest(std::vector<ShipInTransit> f) { fleet_ = std::move(f); }
    // tSYSSCR-12 WITNESS HOOK (--dbg-seen-tech): mark one row KNOWN+SEEN
    // for the owner exactly like the vendor completion pair 0x46c4d+0x46c5d
    // (BOTH bytes), so the research tree renders the frame-3 NEW badge on
    // demand. Witness-only instrumentation (the --dbg-fleet-home precedent),
    // NOT a game-law change.
    void dbgSetSeenTech(int owner, int row) {
        if (owner < 0 || owner >= int(seenTech.size())) return;
        if (row < 0 || row >= int(seenTech[owner].size())) return;
        ownedTech[owner][row] = true;
        seenTech[owner][row] = true;
    }
    // tD34 (D33-L1): the invasion-module stockpile (cidx-0x49 aggregate; the
    // port has no per-ship inventory, gap row 16). Law docs/re/_wip_tD34.md.
    int invasionModules(int owner) const { return invModules_[owner]; }
    void setInvasionModulesForTest(int owner, int n) { invModules_[owner] = n; }
    // tD34: grant a planitem row to a star's planet (queue-completion stand-in
    // for producer pins; the item vector is not otherwise public).
    void addItemForTest(int star, int item) { planets_[star].items.push_back(item); }
    // tPLN2-1 PIN SURFACE (abandon law pins): place an ACTIVE item on an
    // explicit cell (items/itemCells stay parallel — the vendor slot model)
    // and set the pop counter (+0x42 analog) so the MPOP refusal gate
    // mpop > cap - pop is reachable in a test.
    void addItemAtCellForTest(int star, int item, int cell) {
        planets_[star].items.push_back(item);
        planets_[star].itemCells.push_back(cell);
    }
    void setPopForTest(int star, int pop) { planets_[star].pop = pop; }
    void recomputeScoreStarsForTest() { recomputeScoreStars(); }
    // t291 PIN SURFACE: the end-ctrl comparator arm of checkVictory, callable
    // directly after staging scoreStars_/owner_ (the vendor evaluator is a pure
    // read of DAT_482fb + DAT_16143 at the end-turn pass; a direct call is the
    // same read without waiting ~1300 turns of dynamics).
    Victory checkVictoryForTest() const { return checkVictory(); }
    // t291 PIN SURFACE: stage V (the DAT_482fb analog) to an EXACT value so the
    // comparator boundary floor(2T/3) / floor(2T/3)+1 is testable without
    // engineering a flood of that precise size (thin setter, same pattern as
    // setIndustryForTest).
    void setScoreStarsForTest(int v) { scoreStars_ = v; }
    // t204 pin surface: scenario peace/war toggle (pins "peace never clears
    // the attacked mark" — permanence is the measured property, so the pin
    // must be able to make peace). Thin wrapper over the private setWar.
    void setWarForTest(int a, int b, bool on) { setWar(a, b, on); }
    // t280: override one owner's SA_ after construction (CauseWar boundary
    // pin needs a deterministic AI-side ability without racing the roster
    // draw; same pattern as setWarForTest/setAttitudeForTest).
    void setAbilityForTest(int owner, SpeciesAbility a) { ability_[owner] = a; }
    // t208 pin surface: scenario industry stockpile set (mirror of ind_,
    // §3 stockpile semantics). Exists so an e2e pin can clear the
    // SuperMarines invasion gate (ind_[a] >= ship cost, campaign.cpp:1895)
    // DETERMINISTICALLY instead of depending on the turn-1 income accrual.
    // Header-inline scenario hook, NO production call site: zero semantic
    // delta (t206 no-re-run rule).
    void setIndustryForTest(int owner, double v) { ind_[owner] = v; }
    // tRS-V2w INSTRUMENT: print "dbg-res t<turn> owner <o> bucket <b> add
    // <a> prog <p> cost <c>" once per owner per researchPhase. Flag-driven
    // (--dbg-res), zero semantic delta when off.
    void setDbgRes(bool on) { dbgRes_ = on; }
    int driveHopsFor(int owner) const;  // docs/re/ships.md §3 (launch range)
    // t631-SHIPORDER: shortest LANE-PATH hop count between two stars over
    // the lane graph (the port analog of the vendor lane-distance grid
    // DAT_00045beb — S11 measured it as the planet-to-planet LANE DISTANCE
    // grid, so a BFS hop IS the strict-gradient hop 0x41b03 selects).
    // SA_BlockStarLanes stars stay impassable for non-owners (the same
    // filter the aggregate launch BFS applies). -1 = no lane path (the
    // issuer's failed gradient scan hits the vendor assert FUN_0002a428;
    // the port REFUSES the order instead — labelled divergence).
    int laneHops(int from, int to, int owner) const;
    // The NEXT hop on a shortest lane path (the issuer's one-hop payload,
    // FUN_00041260 0x41adf..0x41b60: the neighbour whose grid distance is
    // D0-1). -1 when already there or unreachable.
    int laneHopFrom(int from, int to, int owner) const;
    int techsOwned(int owner) const;
    double resources(int owner) const;

    // t365 PIN SURFACES (engine flip): the per-ship engine the combat phase
    // drives, and its engagement census (seed-comparison evidence, ruling
    // D2 "removed after seeds agree" — test_campaign_fleet_t365).
    const class CampaignFleetBridge* fleetSim() const;
    // t407: read-only ship census for the FLEET LIST screen (ui/fleetlist.h
    // membership law). The transit vector IS the port's entire ship state
    // (t256c boundary) — the list shows what exists, honestly zero when the
    // model holds nothing. No mutation, no derived state.
    const std::vector<ShipInTransit>& fleet() const { return fleet_; }
    // tSHIP-ORBIT (D43 SHIPS-MODEL, docs/re/_wip_tSHIPORBIT.md W1/W2): the
    // ORBITING ship records (vendor kind-3, +0x59 = parent planet). These
    // are LIVE SHIP RECORDS — the vendor fleet list census counts every
    // owned record including orbiters (ships.md item 3, 14 named owner-0
    // records == the FLEET header count), and the fleet-list LOCATION law
    // fn 0x50d12 kind-1 leg emits #143 "Orbiting %s" for them — but they
    // are NEVER in fleet() (the kind-4/5 analog vector), so the system
    // screen's clip-builder filter 0x1d6bb ("only kind 4 gets a clip")
    // holds by construction.
    const std::vector<ShipInTransit>& orbiters() const { return orbiters_; }
    // LEAVE-ORBIT (0x220a8 0x22112..0x22130, cited W1.3): kind 3 -> 4 and
    // the parent pointer re-points PLANET -> STAR. Port: moves the record
    // out of orbiters_ into fleet_ with orbitStar cleared; the record's
    // star (its `from`) becomes its system, exactly like the vendor's
    // [parent+0xa]>>16 star derivation. Returns false if index invalid.
    bool shipLeaveOrbit(size_t idx);
    // t631-SHIPORDER HUMAN ORDER PATH (user defect General-4: "Planets are
    // colonized only by visiting an empty planet with a ship that is
    // equipped with a colonizer module"). THE VENDOR LAW: the human's ships
    // move ONLY on issued orders (FUN_00040178 0x401ae..0x401c8 forces the
    // local player's idle ships to HOLD — the auto chooser 0x402c4 is
    // AI/autoplay-only, autoplay flag ds:0x10ba4 == 0 in 317/317 saves),
    // the issuer resolves the target through the lane-distance gradient and
    // issues ONE HOP per pass, re-issued until arrival (FUN_00041260 case 1
    // 0x41adf..0x41b60, cancel-at-destination 0x41a0b..0x41a4a; docs/re/
    // ships.md S11), and the CLAIM is a transport-arrival branch: pop:=2 +
    // owner store 0x41d5e/0x41d64 + CB picker 0x41d7b (_wip_tSYSSCR17) —
    // gated on the ship being a TRANSPORT carrying the Colonizer gizmo
    // (cidx 0x47 == gizmos.txt row 71 "Colonizer", shipsim.h
    // kCidxColonizer 0x49b9b recalc leg). NO RANGE REJECT (S11 SCALE
    // STATUS: drive Level never appears in an issue/completion distance
    // compare). The UI ROAD to this call is the vendor's UNRECOVERED piece
    // (S49 t323 / S51 t332: the BatModeWnd arming road is unreachable by
    // capture; help fleetwin's row click is camera-only) — the port's
    // affordance (fleet-row select + map star click) is a labelled PORT
    // CHOICE; every semantic behind it is cited law.
    // row is a fleetRows() KEY pair {fleetIdx, orbiterIdx} (t407 row space;
    // exactly one leg non-negative): an orbiter FIRST leaves orbit through
    // the cited leave-orbit law (0x22127 kind 3->4), then joins the transit
    // vector with orderTarget = the final star (the vendor stores the hop;
    // the port re-derives it per turn — same observable cadence, one lane
    // per turn). Refusals (-1): bad row, foreign owner (only the LOCAL
    // player issues — vendor HOLD law), out-of-range target, target ==
    // current star, no lane-graph path. Returns the ship's NEW fleet index
    // on success.
    int issueShipOrder(int owner, int fleetIdx, int orbiterIdx, int targetStar);
    // tP10-SHIPCMD-L4 POINT-ORDER ISSUE (docs/re/_wip_tP10SHIPL4.md F5b/F7).
    // THE VENDOR COMMIT CONSUMER IS MEASURED END-TO-END: msg 0x326 action 5
    // (posted by the second empty-space click, msg-4 arm 0x1b11d) lands at
    // 0x1638f: [ship+0x5d]:=7, [ship+0x5e]:=0, and the pending point triple
    // stored at [ship+0x6a/0x6e/0x72] via the 0x15d8f common tail, then the
    // ship-update kick 0x49f28. The TRIGGER chain (D46) is measured (F7), so
    // the mutation is licensed. Refusals (-1): no such record; foreign owner
    // (the state-7 turn arm 0x41c56 gates [ship+0x54]>>16 == player); the
    // kind gate 0x41c78 ([ship+0x58]==4, in-system field ship) maps to
    // sysShipFieldAdmit's analog — orbiters and lane-transit ships cannot
    // hold a point order. Coordinates are the record frame (posX/posY/posZ,
    // posY = the height axis, tQ11SHIPARMPORT W0).
    int issueShipPointOrder(int owner, int fleetIdx, float x, float y,
                            float z) {
        if (fleetIdx < 0 || fleetIdx >= int(fleet_.size())) return -1;
        auto& sh = fleet_[size_t(fleetIdx)];
        if (sh.owner != owner) return -1;
        if (sh.orbitStar >= 0 || sh.orderTarget >= 0) return -1;
        sh.pointOrder = true;
        // THE INTERLOCK (vendor state-7 arm 0x41ca1: a pending target
        // request [ship+0x62]!=0 CLEARS the point order [ship+0x5d]:=0):
        // issuing a LANE order (the target-request analog) while a point
        // order stands drops the point order — the march leg honours the
        // lane order, and the point order is cleared there.
        sh.orderX = x;
        sh.orderY = y;
        sh.orderZ = z;
        return fleetIdx;
    }
    // tP10-REPEAT-PORT THE REPEAT-BUTTON LAST-COMMIT MEMORY (D48 pane
    // controls; docs/re/_wip_tP10PANECTRLS.md F4/F13b/F15/F16/F17). THE
    // VENDOR STATE is the BatControlWnd slots written by the msg-0x326
    // commit tail (0x15e08 [win+0xbf]=ship rec, 0x15e0e [win+0xc4]=target,
    // 0x15e1b [win+0xc3]=action byte — full-image census: those are the
    // ONLY writers, and [win+0xbf] is the liveness gate the Repeat arm
    // tests at 0x15aa2). The REPEAT arm 0x15a8f re-posts msg 0x326 with the
    // stored triple (0x15aed/0x15afa/0x15b00) — REPEAT REPLAYS THE LAST
    // COMMITTED ORDER, it never issues a new one (help.txt batrep: "If you
    // have just ordered a ship to move to a location, pressing this button
    // will cause it to continue its movement"). THE PORT HOLDS THE MEMO AS
    // UI STATE (window state, transient like pointOrder); repeatLastOrder
    // below is the replay commit arm 0x1632f..0x163df.
    struct RepeatMemo {
        int ship = -1;   // [win+0xbf] analog: fleet index, -1 = empty (the
                         // 0x15aa2 gate; the vendor keeps a raw pointer and
                         // a dead ship is its OWN dangling-pointer hazard —
                         // the port re-validates instead, a labelled
                         // divergence that cannot crash)
        int stamp = -1;  // record-identity guard: the vendor's pointer is
                         // the ship's IDENTITY (fixed-stride record table,
                         // stride 0x1ee); the port's fleet_ vector compacts
                         // on erase, so a stale index can silently name a
                         // DIFFERENT ship. birthTurn is the port's identity
                         // token — replay demands index AND stamp agree
                         // (labelled divergence: stricter than the vendor's
                         // dangling-pointer behaviour, never looser).
        int action = 0;  // [win+0xc3]: 5 point / 4 lane / 2 planet / 3 stop
                         // (the 0x1b96a..0x1b984 clip-kind action map)
        int lane = -1;   // action-4 payload: the lane record index
        int star = -1;   // action-2 payload: target planet's star
        int planet = -1; // action-2 payload: the planet index
        // action-5 payload: the point triple. THE VENDOR STORES A POINTER
        // ([win+0xc4] -> the committer's block, re-read at replay 0x16397);
        // the port stores the VALUE at commit time — faithful because the
        // commit clears the map mode (0x1b138) and the hover arm only
        // updates the block in modes 2/3 (0x1b29f), so the vendor's block
        // is frozen at commit too.
        float px = 0.f, py = 0.f, pz = 0.f;
    };
    // THE REPLAY COMMIT ARM (0x15a8f predicates -> 0x1632f commit).
    // PREDICATES (arm 0x15a95..0x15ac9, F15 item 5): memo non-null
    // (0x15aa2); the stored ship is STILL kind 4 (0x15ab0
    // [[win+0xbf]+0x58]==4 — the port's kind-4 analog is orbitStar<0 &&
    // orderTarget<0, sysview.h sysShipFieldAdmit); and 0x15ac6
    // [[win+0xbf]+0x59] == [DS 0x43504] — the ship's PARENT STAR equals the
    // VIEWED SYSTEM's star record (ships.md S297-A: ds:0x43504 IS the
    // current-system star pointer while in a system view; NOT the actor —
    // the earlier "owner==actor" paraphrase is corrected in F15). The arm
    // has NO owner check and the port adds NONE (the memo is only ever
    // written by the local player's own commits). Predicate 1 (mode!=4,
    // 0x15a95) is VACUOUS in the port: the mode-4 transient of fn 0x17224
    // is presentation and unported. The commit-queue cursor gate 0x16302
    // (hi([win+0xd2])==0, the Pass/Auto pump cursor) is likewise vacuous —
    // the port has no pump (OQ-PANECTRL).
    // EFFECT (0x1632f, every replay first clears the order byte at 0x1636a,
    // then dispatches on the stored action, F16):
    //   5 -> 0x16397: [ship+0x5d]:=7 + the stored triple = the point order
    //      (issueShipPointOrder re-issues it; the vendor re-reads its point
    //      block, the port re-uses the stored triple);
    //   4 -> 0x15d59: [ship+0x5d]:=1 + [ship+0x5e]:= THE LANE END AWAY FROM
    //      THE VIEWED STAR (0x15d6f..0x15d8c: [lane+0]==current ? [lane+4] :
    //      [lane+0]) — the one-hop lane march (issueShipOrder to the far
    //      star; the issuer re-issues per turn, S11 one-hop law);
    //   2 -> 0x15d36: [ship+0x5d]:=3 engage-target order; the kick routes
    //      the ENGAGE order through the MOVEMENT bookkeeping 0x49f54
    //      (armed byte [ship+0x62]=0 on this path — 0x16385 stores dh=0 —
    //      and the [ship+0x67]==1 leg 0x49fb4 reads the TARGET record's
    //      field triple at +0x00/+0x04/+0x08 = the planet x/y/z,
    //      tQ11PLANETPOS): REPLAYING A PLANET ATTACK MOVES THE SHIP TO THE
    //      PLANET, it never re-fires the weapon. The port's analog is a
    //      point order at the planet's field triple (Planet::fx/fz);
    //   3 -> falls through BOTH legs with [ship+0x5d] left at the 0x1636a
    //      zero = STOP (replaying a SHIP-target attack stops the march).
    // ACTIONS 2/3/4 ARE SYNTHETIC IN THE PORT: the memo write path (F17) is
    // the 0x15d8f tail reached ONLY on the dh==0 path of the commit arm,
    // and the port's only dh==0 commit is the point order (a weapon commit
    // carries the rail system-row selected -> dh!=0 -> the 0x15e23 skip,
    // and the 0x322 target-click arm wipes the memo at its head 0x15bb2
    // BEFORE validating). The legs are implemented and pinned because they
    // are MEASURED vendor code, but the vendor's own write path can park
    // only action 5 in the memo (help.txt corroborates: Repeat continues
    // MOVEMENT).
    // RETURNS 0 = replayed (order issued or stop applied), -1 = predicate
    // reject (NOTHING mutated — the arm rejects before the 0x1636a clear).
    // Divergence, labelled: the vendor's commit is unconditional and the
    // per-turn issuer 0x41260 resolves the march (asserting on no-path);
    // the port's issueShipOrder REFUSES an unreachable target (existing
    // labelled divergence), leaving the 0x1636a clear applied (ship stops).
    // The vendor's refill gate 0x15dfb `test [ship+0x84],8` (the kick's
    // bookkeeping-refusal flag, producer UNDECODED inside 0x49f54 — named
    // seam) has no port field: the port refills the memo on every
    // successful replay/commit (the replay re-stores the same values, so
    // the memo is idempotent either way).
    int repeatLastOrder(int owner, RepeatMemo& memo, int viewedStar) {
        if (memo.ship < 0 || memo.ship >= int(fleet_.size())) return -1;
        ShipInTransit& sh = fleet_[size_t(memo.ship)];
        // Record identity (the vendor's pointer-identity analog, above).
        if (sh.birthTurn != memo.stamp) return -1;
        // 0x15ab0 kind-4 analog + 0x15ac6 parent-star == viewed system.
        if (sh.orbitStar >= 0 || sh.orderTarget >= 0) return -1;
        if (sh.target != viewedStar) return -1;
        // 0x1636a: EVERY replay clears the order byte first.
        sh.orderTarget = -1;
        sh.pointOrder = false;
        switch (memo.action) {
            case 5:  // 0x16397 point-order leg
                sh.pointOrder = true;
                sh.orderX = memo.px;
                sh.orderY = memo.py;
                sh.orderZ = memo.pz;
                break;
            case 4: {  // 0x15d59 lane-march leg (far end from the viewed
                       // star, 0x15d6f..0x15d8c)
                if (memo.lane < 0 ||
                    memo.lane >= int(galaxy_.lanes.size()))
                    break;  // no lane record: the 0x1636a clear stands
                const Lane& ln = galaxy_.lanes[size_t(memo.lane)];
                const int far = (ln.a == viewedStar) ? ln.b : ln.a;
                // The vendor writes [ship+0x5e] unconditionally and lets
                // the per-turn issuer resolve; the port refuses a no-path
                // target here (labelled above) and leaves the stop.
                if (far != sh.target && laneHops(sh.target, far, sh.owner) >= 0)
                    sh.orderTarget = far;
                break;
            }
            case 2: {  // 0x15d36 engage leg == MOVE TO THE PLANET (0x49f54
                       // dh==1 leg reads the target's +0x14 field triple)
                if (memo.star < 0 ||
                    memo.star >= int(galaxy_.stars.size()))
                    break;
                const auto& pl =
                    galaxy_.stars[size_t(memo.star)].planets;
                if (memo.planet < 0 || memo.planet >= int(pl.size()))
                    break;
                sh.pointOrder = true;
                sh.orderX = pl[size_t(memo.planet)].fx;
                sh.orderY = 0.f;  // the planet field plane (tQ11PLANETPOS)
                sh.orderZ = pl[size_t(memo.planet)].fz;
                break;
            }
            case 3:  // 0x1637e fall-through: [ship+0x5d] stays 0 = STOP.
            default:
                break;
        }
        // The 0x15e08 self-refill re-stores the SAME values (idempotent);
        // the memo therefore stands unchanged here.
        (void)owner;  // the vendor arm has NO owner gate (F15 item 5); the
                      // parameter documents the acting race for the caller.
        return 0;
    }
    // tP10-SHIPCMD-L6 WEAPON-REQUEST VALIDATOR (D48 L6; docs/re/
    // _wip_tP10SHIPL6.md F2/F3/F7/F10). THE VENDOR CHAIN: rail system-row
    // click 0x16076 stores the selected system + msg 0x51 0x16147 -> map
    // TARGET MODE 1 (0x1b7dd); the map click in mode 1 (dispatcher 0x1b91c
    // mode-1 arm 0x1b953) maps the clicked clip KIND to a sub-action
    // (SHIP->0, PLANET->1, LANE->2 — 0x1b96a..0x1b984) and posts msg 0x322;
    // consumer 0x15baa writes the REQUEST BLOCK (0x15c63) and kicks 0x49f28
    // -> 0x4a360, whose return is the ACCEPT word. THIS FUNCTION IS THE
    // 0x4a360 SUB-ACTION-0 VALIDATOR (0x4b8e4) for SHIP targets, mapped onto
    // ShipInTransit:
    //   0x4b982 BOTH RECORDS KIND-4 (in-system): the port's kind-4 analog is
    //         sysShipFieldAdmit's kind test (orbitStar < 0 && orderTarget < 0,
    //         sysview.h) — an orbiter or lane-transit ship REFUSES;
    //   0x4b997 SAME STAR: [ship+0x59] == [target+0x59] — the port's +0x59
    //         analog is the current star (fleetRowDatumStar == .target);
    //   0x4bae2 SELF EXCLUDED (the engage-flag block the accept value folds);
    //   0x4b9a3/0x4baae RANGE: design[+0x3a] == 0 -> UNLIMITED (the je
    //   0x4bad4 skips the distance maths with the in-range sentinel set —
    //   shipsim.cpp gunEngageFlag C9); else the 0x9e-triple distance must be
    //   <= range<<5 (the same 32x scale gunEngageFlag cites at 0x4baae).
    // NAMED SEAMS (refusing them would invent law; admitting them is stated):
    //   (a) the CHARGE gate 0x4a37f ([rowrec+1] charges word != 0) has no
    //       port field — ShipInTransit::designSlots carries the gizmo id only
    //       (per-slot use words are OQ-019); the gate passes;
    //   (b) the AFFORD gate 0x4b94b (design[+0x36] power <= [ship+0x88]
    //       power, F10 correction: +0x36 is the POWER COST, not a range cap)
    //       — ShipInTransit carries no power word (OQ-019); the gate passes;
    //   (c) PLANET (0x4c794) and LANE (0x4ca50) validators are PORTED as
    //       requestAttackPlanet/requestAttackLane below (bodies measured in
    //       docs/re/_wip_tP10SHIPL6TARGETS.md F10/F11/F16);
    //   (d) nothing SPENDS the request yet: the charge-spending caller
    //       0x16de8 (edx=1, F8) has no traced msg-id caller chain, and the
    //       port's per-turn fire pass is the aggregate bridge, not this wire.
    // Returns true == the vendor's ACCEPT (-1 at 0x15cd0: the map leaves
    // target mode and posts the 0x326 commit, which with a system row
    // selected writes NO movement order — 0x15e23/F10, the headline law).
    // tGIZMO-TARGETMODE QUERY FORM (docs/re/_wip_tGIZMOTARGET.md F2): the
    // vendor's HOVER leg 0x1b2d9..0x1b336 posts the SAME msg 0x322 the click
    // leg posts and keeps ONLY the accept bit — it discards the return value
    // except to pick the leader-line colour (0xf3 white / 0x6b dark), so the
    // validator runs on EVERY HOVER with no commit. The predicate therefore
    // has to be callable without mutating: each request* validator is split
    // into this const test + the commit tail. NO SECOND PREDICATE EXISTS —
    // the hover line and the click share one body, so they cannot diverge.
    bool attackShipPredicate(int owner, int fleetIdx, int gizmoIdx,
                             int targetFleetIdx) const {
        if (fleetIdx < 0 || fleetIdx >= int(fleet_.size())) return false;
        const auto& sh = fleet_[size_t(fleetIdx)];
        if (sh.owner != owner) return false;  // the rail only ever selects MY
                                              // ship (0x1b9f6 owner gate)
        if (targetFleetIdx < 0 || targetFleetIdx >= int(fleet_.size()))
            return false;
        const auto& tg = fleet_[size_t(targetFleetIdx)];
        if (targetFleetIdx == fleetIdx) return false;  // 0x4bae2
        // 0x4b982 both kind-4; 0x4b997 same star (the port's +0x59 analog).
        if (sh.orbitStar >= 0 || sh.orderTarget >= 0) return false;
        if (tg.orbitStar >= 0 || tg.orderTarget >= 0) return false;
        if (sh.target != tg.target) return false;
        const Gizmo* gz = gizmoAt(gizmoIdx);
        if (!gz) return false;  // no such row record
        // 0x4bae6..0x4baf3 (engage-flag AND-term, shipsim.cpp gunEngageFlag
        // cites the same leg): design[+0x33] bit 0 GZ_TARGETSHIP — all 10
        // cat-0 weapon rows carry it (gizmos.txt census, gizmos.md §1); a
        // gizmo without the flag is REFUSED as a ship target.
        if ((gz->flags & 1) == 0) return false;
        // 0x4b9a3 range-type + 0x4baae distance (range 0 = UNLIMITED, C9).
        if (gz->range != 0) {
            const double dx = double(tg.posX) - sh.posX;
            const double dy = double(tg.posY) - sh.posY;
            const double dz = double(tg.posZ) - sh.posZ;
            if (std::sqrt(dx * dx + dy * dy + dz * dz) >
                double(gz->range) * 32.0)
                return false;
        }
        return true;
    }
    bool requestAttack(int owner, int fleetIdx, int gizmoIdx,
                       int targetFleetIdx) {
        if (!attackShipPredicate(owner, fleetIdx, gizmoIdx, targetFleetIdx))
            return false;
        auto& sh = fleet_[size_t(fleetIdx)];
        // ACCEPT. The vendor ORDER is write-then-test (0x15c63 stores the
        // block, THEN 0x15cc5 kicks the validator): a refused request leaves
        // a stale block on the record, harmless because nothing consumes it
        // until the fire pass (seam (d)) and the next click rewrites it. The
        // port tests first — the UI-visible accept/refuse is identical.
        // Request-block store (armed=1, row record, target object,
        // sub-action 0 = SHIP target).
        sh.attackGizmo = gizmoIdx;
        sh.attackTarget = targetFleetIdx;
        sh.attackSub = 0;
        // F11 (0x1636a, runs on EVERY ship-kind 0x326 commit BEFORE the
        // dh test): [ship+0x5d] := 0 — an ACCEPTED weapon commit CANCELS the
        // ship's pending movement order (lane march AND point order; the
        // port's state-byte analogs). Firing does not move the ship, but it
        // does stop its march.
        sh.orderTarget = -1;
        sh.pointOrder = false;
        return true;
    }
    // tP10-SHIPL6-TARGETS PLANET-TARGET VALIDATOR (vendor fn 0x4c794, the
    // msg-0x322 sub-action-1 arm; docs/re/_wip_tP10SHIPL6TARGETS.md F10/
    // F13/F16). THE VENDOR CHAIN: rail row click -> map mode 1 -> click the
    // PLANET clip posts msg 0x322 action 2 (0x1b978) -> consumer 0x15baa
    // writes the request block -> kick 0x49f28 -> 0x4a360 dispatch [ship
    // +0x67]==1 -> 0x4c794. THE PREDICATE CHAIN (every link cited in the
    // wip doc):
    //   0x4c7cf AFFORD: design[+0x36] (POWER COST) <= [ship+0x88] (power
    //     pool) — ShipInTransit carries NO power word (same named seam as
    //     requestAttack (b)): the gate PASSES.
    //   0x4c831 RANGE: design[+0x3a]==0 -> UNLIMITED (accumulator keeps its
    //     -1 init); else MAX-RANGE dist <= range<<5, EQUAL PASSES (F16
    //     executed x87 proof: `fld dist; fcomp budget; jbe pass`). The
    //     [ship+0x9c] bit-0x4 budget DOUBLER (0x4c8e6, DS 0x2762 = f32 2.0)
    //     has NO port field (no status word on ShipInTransit — named seam,
    //     the doubler never applies).
    //   0x4c928 FLAG GATE: design[+0x33] & 0xc (TARGETORBIT|TARGETSURFACE;
    //     +0x33 IS the gizmos.txt target-flag mask — live-table census 76/76
    //     match, wip doc F14).
    // The vendor has NO same-star gate here (0x4b997 is ship-validator only)
    // and no kind check on the shooter (the rail only lists ships); the port
    // adds NONE. NAMED SEAM: planet field positions are system-LOCAL
    // (Planet::fx/fz), so the caller must pass a planet in the shooter's
    // viewed system — the UI arm (the only caller) always does.
    // ACCEPT writes the request block (sub-action 1, the 0x15c63 analog) and
    // CLEARS the pending move order (0x1636a runs on every accepted 0x326
    // commit, F11). The POWER SPEND is the edx==1 order-issue edge (0x4c958,
    // FIRE LAW F8) — seam (d), not this wire.
    // tGIZMO-TARGETMODE QUERY FORM (see attackShipPredicate): the predicate
    // half split out so the hover leader line can ask the SAME question the
    // click asks (docs/re/_wip_tGIZMOTARGET.md F2), without committing.
    bool attackPlanetPredicate(int owner, int fleetIdx, int gizmoIdx,
                               int starIdx, int planetIdx) const {
        if (fleetIdx < 0 || fleetIdx >= int(fleet_.size())) return false;
        const auto& sh = fleet_[size_t(fleetIdx)];
        if (sh.owner != owner) return false;  // rail selects MY ship only
        if (starIdx < 0 || starIdx >= int(galaxy_.stars.size())) return false;
        const auto& pl = galaxy_.stars[size_t(starIdx)].planets;
        if (planetIdx < 0 || planetIdx >= int(pl.size())) return false;
        const Gizmo* gz = gizmoAt(gizmoIdx);
        if (!gz) return false;
        if ((gz->flags & 0xc) == 0) return false;  // 0x4c928 orbit/surface
        if (gz->range != 0) {                      // 0x4c831 unlimited leg
            // 0x4c802 copies the PLANET record's field triple; Planet::fx/fz
            // are the port's stand-in for rec+0x00/+0x08 with y==0
            // (tQ11PLANETPOS W1/W2), the same frame the ship triple lives in.
            const double dx = pl[size_t(planetIdx)].fx - sh.posX;
            const double dy = 0.0 - sh.posY;
            const double dz = pl[size_t(planetIdx)].fz - sh.posZ;
            if (std::sqrt(dx * dx + dy * dy + dz * dz) >
                double(gz->range) * 32.0)          // 0x4c8f4 max-range, F16
                return false;
        }
        return true;
    }
    bool requestAttackPlanet(int owner, int fleetIdx, int gizmoIdx,
                             int starIdx, int planetIdx) {
        if (!attackPlanetPredicate(owner, fleetIdx, gizmoIdx, starIdx,
                                   planetIdx))
            return false;
        auto& sh = fleet_[size_t(fleetIdx)];
        sh.attackGizmo = gizmoIdx;                 // 0x15c63 request block
        sh.attackTarget = planetIdx;
        sh.attackTargetStar = starIdx;
        sh.attackSub = 1;                          // 0x15bd0 action 2 -> 1
        sh.orderTarget = -1;                       // 0x1636a on the commit
        sh.pointOrder = false;
        return true;
    }
    // tP10-SHIPL6-TARGETS LANE-TARGET VALIDATOR (vendor fn 0x4ca50, the
    // msg-0x322 sub-action-2 arm; wip doc F11/F13/F16/F17). THE PREDICATE
    // CHAIN: 0x4ca89 afford (same seam as above, PASSES); 0x4cb76 RANGE:
    // design[+0x3a]==0 -> UNLIMITED, else MAX-RANGE dist <= range<<5, EQUAL
    // PASSES (F16 executed x87 proof on 0x4cb88 `fild budget; fcomp dist;
    // jae pass` — t377 C1's "too-close rejected" reading is REFUTED by the
    // M1 magnetron witness re-adjudicated in F17: dist 257.2 <= budget 1600
    // COMMITTED; too-close semantics would have refused a witnessed use);
    // 0x4cbad FLAG GATE design[+0x33] & 2 (TARGETLANE). NO [ship+0x9c]&4
    // doubler on this leg (measured absent). NO same-star gate.
    // THE AIM POINT (0x4cab8/0x4cad1, F17 measured 58/58 lanes): the lane's
    // MOUTH stub [lane+0x14] == unit(starA - starB) * (25/22*d + 2000) in
    // FIELD units (star-table units x160 = field units: kFieldWorldPerCell),
    // [lane+8] == -[lane+14]; the validator aims at [lane+8] iff the ship's
    // parent star is the lane's A end, else [lane+14] — operationally the
    // mouth TOWARD THE FAR END from wherever the shooter stands
    // (tP10-SHIPORDER-F F2b's exit-stub formula, re-verified 58/58).
    // ACCEPT writes the request block (sub-action 2) + clears the move
    // order; the charge/spend and the per-gizmo effect tree ride the SAME
    // accept edge (tP10-SHIPL6-FIRE F12/F13: the spend call 0x16de8 IS the
    // order-commit, there is no per-turn re-fire — the effect tail
    // 0x4cbe9..0x4cd7c runs right after the accept-AND + power spend, so
    // THIS wire is the vendor's edx==1 edge; the POWER SPEND 0x4cbe3 itself
    // stays the named ShipInTransit-no-power-word seam).
    // tGIZMO-TARGETMODE QUERY FORM (see attackShipPredicate): everything up
    // to the request-block store, const. THE COMMIT TAIL (the marker legs
    // 0x4cbe9..0x4cc1f) stays on the mutating side ONLY — hovering must not
    // close a lane (docs/re/_wip_tGIZMOTARGET.md F2: the hover leg reads the
    // verdict, it never commits).
    bool attackLanePredicate(int owner, int fleetIdx, int gizmoIdx,
                             int laneIdx) const {
        if (fleetIdx < 0 || fleetIdx >= int(fleet_.size())) return false;
        const auto& sh = fleet_[size_t(fleetIdx)];
        if (sh.owner != owner) return false;
        if (laneIdx < 0 || laneIdx >= int(galaxy_.lanes.size())) return false;
        const Gizmo* gz = gizmoAt(gizmoIdx);
        if (!gz) return false;
        if ((gz->flags & 2) == 0) return false;    // 0x4cbad TARGETLANE
        if (gz->range != 0) {                      // 0x4cb76 unlimited leg
            const auto& ln = galaxy_.lanes[size_t(laneIdx)];
            if (ln.a >= int(galaxy_.stars.size()) ||
                ln.b >= int(galaxy_.stars.size()))
                return false;
            const auto& sa = galaxy_.stars[size_t(ln.a)];
            const auto& sb = galaxy_.stars[size_t(ln.b)];
            // STAR-TABLE UNITS directly, NO x160: the F17 census measured
            // [lane+0x14] == unit(starA-starB)*(25/22*d+2000) with d the RAW
            // star-table distance (residual < 1.0 on 58/58 lanes), the same
            // units seedShipFieldPos (campaign.cpp:875) uses for the mouth
            // vector and the ship triples live in. Star (x,y) plane + z
            // height maps to the ship triple's (X, Z-plane, Y-height) axis
            // order (tP10-SHIPORDER-F frame note).
            const double vx = double(sa.x) - sb.x;  // A-B, plane x
            const double vy = double(sa.y) - sb.y;  // A-B, plane y (ship Z)
            const double vz = double(sa.z) - sb.z;  // A-B, height (ship Y)
            const double d = std::sqrt(vx * vx + vy * vy + vz * vz);
            if (d < 1e-9) return false;            // degenerate lane
            const double k = 25.0 / 22.0 * d + 2000.0;        // F2b/F17
            // 0x4cad1: at the A end aim [lane+8] = unit(B-A)*k (toward B);
            // else aim [lane+14] = unit(A-B)*k (toward A).
            const bool atA = sh.target == ln.a;
            const double sgn = atA ? -1.0 : 1.0;
            const double ax = sgn * vx / d * k, ay = sgn * vy / d * k,
                         az = sgn * vz / d * k;   // vendor axes
            const double dx = ax - sh.posX, dy = az - sh.posY,
                         dz = ay - sh.posZ;       // ship axes (Y = height)
            if (std::sqrt(dx * dx + dy * dy + dz * dz) >
                double(gz->range) * 32.0)         // 0x4cb88 max-range, F16
                return false;
        }
        return true;
    }
    bool requestAttackLane(int owner, int fleetIdx, int gizmoIdx,
                           int laneIdx) {
        if (!attackLanePredicate(owner, fleetIdx, gizmoIdx, laneIdx))
            return false;
        auto& sh = fleet_[size_t(fleetIdx)];
        sh.attackGizmo = gizmoIdx;                 // 0x15c63 request block
        sh.attackTarget = laneIdx;
        sh.attackTargetStar = -1;                  // lanes are galaxy-wide
        sh.attackSub = 2;                          // 0x15c00 action 4 -> 2
        sh.orderTarget = -1;                       // 0x1636a on the commit
        sh.pointOrder = false;
        // tP10-LANEBLOCK-PORT COMMIT TAIL 0x4cbe9..0x4cd7c (docs/re/
        // _wip_tP10LANEBLOCKPORT.md F2/F5): the marker legs run ONLY on the
        // accepted commit (accept-AND 0x4cbd4 AND the edx==1 spend 0x4cbcb —
        // tP10-SHIPL6-FIRE F12/F13 measured the spend edge to BE the order
        // commit, so this merged validate+commit IS that edge; the POWER
        // SPEND 0x4cbe3 stays the named ShipInTransit-no-power-word seam).
        // gizmoIdx IS the vendor cidx: live design index == gizmos.txt row
        // index measured 76/76 (_wip_tP10LANEBLOCKPORT F4).
        //   CLEAR 0x4cbe9/0x4cbf3 -> 0x4cbfd: cat-0 weapon with level > 1
        //   clears the lane's blocked marker (the +0x52 accumulator == the
        //   file Level column on every cat-0 row, probe F1 — the level field
        //   SimDesign::level/Gizmo::level is the same word on that
        //   population).
        //   SET 0x4cd79/0x4cd7c -> 0x4cc0e: cidx 0x20 (gizmos.txt row 32
        //   "Lane Blocker", tuple (5,3,40,0) value-unique, F4) sets it.
        //   PARENT-OR 0x4cc1f (cidx 0x3e row 62 "Lane Endoscope"): FAR-end
        //   star record +0x17 |= 1 << [ship+0x56] (owner) — the port's +0x17
        //   analog is starSelVis_ (starSelectableBy reads exactly that bit,
        //   ships.md S23); the end-select is the SAME rule as the 0x4cad1 aim
        //   choice above (the end the ship is NOT at).
        //   cidx 0x33 (Lane Destabilizer 0x4cc40) and 0x3c (magnetron
        //   0x4ccfe) are NAMED UNPORTED legs (_wip_tP10LANEBLOCKPORT F6).
        const Gizmo* gz = gizmoAt(gizmoIdx);  // predicate already proved != null
        if (gz->cat == GizmoCat::Weapon && gz->level > 1)
            laneClosed_[size_t(laneIdx)] = 0;      // 0x4cbfd and 0xfd
        else if (gizmoIdx == int(kCidxLaneBlocker))
            laneClosed_[size_t(laneIdx)] = 1;      // 0x4cc0e or 2
        else if (gizmoIdx == int(kCidxLaneEndoscope)) {
            const auto& ln = galaxy_.lanes[size_t(laneIdx)];
            const bool atA = sh.target == ln.a;    // same rule as the aim leg
            const int far = atA ? ln.b : ln.a;
            if (far >= 0 && far < int(starSelVis_.size()))
                starSelVis_[size_t(far)] |=
                    static_cast<char>(viewerMaskFor(owner));
        }
        return true;
    }
    // Resolve a fleetRows() key pair to the live record.
    const ShipInTransit* fleetRowAt(int fleetIdx, int orbiterIdx) const {
        if (fleetIdx >= 0)
            return fleetIdx < int(fleet_.size()) ? &fleet_[size_t(fleetIdx)]
                                                 : nullptr;
        if (orbiterIdx >= 0)
            return orbiterIdx < int(orbiters_.size())
                       ? &orbiters_[size_t(orbiterIdx)]
                       : nullptr;
        return nullptr;
    }
    // True iff the record at a fleetRows() key carries gizmo id `gizmoId` in
    // a design slot (the Colonizer test for the colonise-arrival gate).
    bool shipHasGizmoAt(int fleetIdx, int orbiterIdx, int gizmoId) const {
        const ShipInTransit* s = fleetRowAt(fleetIdx, orbiterIdx);
        if (!s) return false;
        for (uint8_t slot : s->designSlots)
            if (int(slot) == gizmoId) return true;
        return false;
    }
    // The TRANSPORT predicate for the colonise-arrival claim: a CARRIED
    // Colonizer gizmo (cidx 0x47 == gizmos.txt row 71 "Colonizer"; recalc
    // 0x49b9b sets targetSlot +0x28 := -1 exactly for colonizer-carriers —
    // shipsim.h kCidxColonizer — and the colonise-target chooser FUN_0x4105c
    // is fed that carrier at 0x40228, _wip_tSYSSCR17). User law General-4:
    // "colonized only by visiting an empty planet with a ship that is
    // equipped with a colonizer module".
    static bool shipCarriesColonizer(const ShipInTransit& s) {
        for (uint8_t slot : s.designSlots)
            if (int(slot) == 0x47 /* kCidxColonizer */) return true;
        return false;
    }
    // t631-COLONIZE-EXEC: the INVASION-MODULE transport predicate, the exact
    // twin of shipCarriesColonizer for gizmo cidx 0x49 (shipsim.h
    // kCidxInvasionModule). Vendor site: the ship-popup builder 0x3d45d
    // `mov $0x49,%edx; call 0x49768` — 0x49768(ship, cidx) is THE gizmo-slot
    // transport predicate used by both popup legs (returns the slot, -1 =
    // absent). docs/re/_wip_t631COLONIZE.md "SHIP-POPUP BUILDER FULLY
    // DECODED". Loaded index MEASURED: gizmos.txt row 73 "Invasion Module"
    // == 0x49 (pinned by create_colony_t631 P0, abort-on-drift).
    static bool shipCarriesInvasionModule(const ShipInTransit& s) {
        for (uint8_t slot : s.designSlots)
            if (int(slot) == int(kCidxInvasionModule)) return true;
        return false;
    }
    // t631-COLONIZE-EXEC — THE HUMAN COLONIZE COMMIT (D46).
    // TRIGGER CHAIN (docs/re/_wip_t631COLONIZE.md "THE COMMIT LEG FULLY
    // DECODED", all objdump-verified): TRIGGER Create Colony button 52
    // (builder push 0x3d44b, dispatch 0x3d828) -> parent msg 0x32 param 0xc
    // -> ARM 0x3b5cb sets window +0xab := 5 keeping the popup's ship cell in
    // +0xab's twin -> TRIGGER cell click (planet handler 0x3aa0a msg 4) ->
    // commit leg 0x3aff0. THIS FUNCTION IS THE COMMIT LEG ONLY; arrival is
    // NOT a trigger (the 0x41cf9 arrival trio is the AI/aggregate chooser
    // path — EVIDENCE-ROLE LAW D46: a RESOLVER never licenses a TRIGGER).
    // PREDICATES, in vendor order:
    //   0x3b00e  the ship is the popup's saved cell (port: the caller's
    //            fleetRows() key resolved through fleetRowAt);
    //   0x3b01a  colonizer aboard — 0x49768(ship, 0x47) != -1;
    //   0x3b052  planet owner == 0xff UNOWNED (owned -> error string 0x1ea2;
    //            the button predicate 0x3d444 already hid the button);
    //   cell legality is the item-5 checker 0x3830c legs (rule A grants 5,
    //   rule D 0x38519 vetoes ROCK, adjacency skipped for item 5 at 0x385f6)
    //   plus the activator's occupied-cell refuse.
    // RESOLVERS, in vendor order:
    //   0x3b02c  CONSUME ONE colonizer gizmo via the remove fn 0x496e4 (the
    //            same one ported as removeDesignGizmo) — SPENT before
    //            anything else happens;
    //   0x3b09c  planet owner := ship owner (reads [ship+0x56]);
    //   0x3b0a3  star visibility bits |= 1<<owner (the claim-visibility pair
    //            t192/t284 extends to both star mask bytes);
    //   0x3b0a6  pop := 2 (income-law.md S6e);
    //   0x3b0c3  Colony Base at THE CELL THE PLAYER CLICKED (activator
    //            0x38840 mode 0 with window +0xae; NO RNG — the picker
    //            0x38818 belongs to the AI arrival path only);
    //   0x3b0d6  the Colony Report notice (help.txt:3032) — the port's
    //            "colonised" event line.
    // `cell` is the clicked planet cell (surface index; the vendor's +0xae).
    // false = refused, NOTHING mutated (the vendor's refusals are silent).
    bool createColony(int owner, int fleetIdx, int orbiterIdx, int cell);
    // tSHIPYARD-2 (D44 ship builder, docs/re/_wip_tSHIPYARD2.md F6): the
    // vendor's HULL button mutates the DESIGN RECORD's hull class
    // (byte 3 of [design+0xa7], the same field hullClass mirrors) via the
    // redesign path 0x497a8, which re-inits the record at the new class and
    // re-copies the hull NAME. The port has no gizmo inventory (OQ-019), so
    // the redesign's capacity refuse cannot fire and the record-side effect
    // that IS modelled is the paint-side class the system view draws
    // (sysview.h sysShipArtRec). Narrow setter: index into orbiters(), new
    // class already vetted by ui::hullCycleNext. false = bad index.
    bool setOrbiterHullClass(size_t idx, int hullClass) {
        if (idx >= orbiters_.size()) return false;
        // tSHIPYARD-3 F10: the vendor's HULL button does NOT simply rewrite
        // the class byte — it runs REDESIGN 0x497a8, which REFUSES (returns
        // 0) when the new hull's cap is below the design's filled count
        // (0x497da `cmp edx,ebx / jl refuse`), and on success SWEEPS the
        // occupied slots down to indices 0..filled-1 in order (0x497ec..
        // 0x4981f: remove(esi)+place(edi,gizmo) per occupied old slot, the
        // remove-then-place pair keeping [rec+0x15e] invariant). Port: same
        // refuse test against the cap law {5,10,15,25} (ships.md S18), same
        // compaction. hullCycleNext already applies the cap test, so this is
        // the belt-and-braces record-side law.
        auto& o = orbiters_[idx];
        static const int kCap[4] = {5, 10, 15, 25};  // 0x6842 u16 stride 2
        if (hullClass < 0 || hullClass >= 4) return false;
        if (kCap[hullClass] < o.designFilled) return false;  // 0x497da refuse
        // 0x497ec sweep: compact occupied slots to low indices, in order.
        int w = 0;
        for (int r = 0; r < 25; ++r)
            if (o.designSlots[size_t(r)] != 0xff)
                o.designSlots[size_t(w++)] = o.designSlots[size_t(r)];
        for (; w < 25; ++w) o.designSlots[size_t(w)] = 0xff;
        o.hullClass = hullClass;
        // 0x49838..0x49867 (tSHIPYARD-3 F10): after a SUCCESSFUL redesign the
        // vendor re-copies the hull-class name into the design NAME field
        // [rec+0x34] UNCONDITIONALLY — it bypasses the player-name gate that
        // build/init 0x49534 honours (byte3[rec+0x31] && owner == DAT_0007458e,
        // ships.md S18). So HULLING UP RENAMES THE DESIGN even over a
        // player-chosen name. Measured: 40608 live rows carry the class name
        // verbatim in [rec+0x34] and the names are exactly
        // kHullClassNames (scripts/tSHIPYARD5_hullname.py, 4141/4141 saves).
        o.designName = kHullClassNames[hullClass];
        return true;
    }
    // tSHIPYARD-3 PLACE (0x49698 verbatim, docs/re/_wip_tSHIPYARD3.md F2):
    //   refuse iff ordinal > cap (0x4969b jg — idx==cap is ADMITTED, the
    //   ships.md phantom-slot off-by-one); refuse iff the SAME gizmo id is
    //   already in that slot (0x496b4; duplicates ACROSS slots are LEGAL —
    //   live rows carry 1d 1d / 47 47 / 49 49, ships.md S18); filled++ ONLY
    //   when the slot was empty 0xff (0x496b8). Slot byte = gizmo id.
    bool placeDesignGizmo(size_t idx, int cell, int gizmoId) {
        if (idx >= orbiters_.size()) return false;
        static const int kCap[4] = {5, 10, 15, 25};
        auto& o = orbiters_[idx];
        if (cell < 0 || cell > kCap[o.hullClass]) return false;  // 0x4969b
        if (cell >= 25) return false;  // the port's slot array bound
        auto& slot = o.designSlots[size_t(cell)];
        if (int(slot) == gizmoId) return false;  // 0x496b4 same-id refuse
        if (slot == 0xff) ++o.designFilled;      // 0x496b8
        slot = uint8_t(gizmoId & 0xff);
        return true;
    }
    // tSHIPYARD-3 REMOVE (0x496e4 verbatim): clear the slot to 0xff and
    // decrement filled IFF it was non-empty; refuse (false) on an empty slot.
    bool removeDesignGizmo(size_t idx, int cell) {
        if (idx >= orbiters_.size()) return false;
        if (cell < 0 || cell >= 25) return false;
        auto& slot = orbiters_[idx].designSlots[size_t(cell)];
        if (slot == 0xff) return false;  // 0x496f5
        --orbiters_[idx].designFilled;   // 0x496f7
        slot = 0xff;                     // 0x496fd
        return true;
    }
    void setOrbitersForTest(std::vector<ShipInTransit> v) {
        orbiters_ = std::move(v);
    }
    // --- read-only inspection (tests + UI; docs/re/abilities.md §5) ---
    // tEVENTS: the by-NAME lookup is a pure read of the item table
    // (verified rows, not index); promoted from the private law block
    // so test fixtures can stage pending builds without index drift.
    int itemByName(const std::string& name) const { return itemId(name); }
    SpeciesAbility abilityOf(int owner) const { return ability_[owner]; }
    int chargeFor(int owner) const { return charge_[owner]; }
    bool atWar(int a, int b) const { return war_[a * Nowner_ + b] != 0; }
    bool laneBlockedStar(int star) const { return laneBlock_[star] != 0; }
    // tP10-LANEBLOCK-PORT: the [lane+0x23] bit1 blocked marker (docs/re/
    // _wip_tP10LANEBLOCKPORT.md). Written by the lane-attack commit tail
    // (requestAttackLane: SET cidx 0x20 0x4cc0e / CLEAR cat-0 level>1
    // 0x4cbfd); CONSUMED by laneHopFrom (the 0x49a21 arrival-deny analog at
    // hop granularity — the port marches one hop/turn so admission and hop
    // entry coincide). Sticky until a level>1 sweep: the byte census (F3)
    // found NO other writer. Distinct from laneBlock_ (SA_BlockStarLanes,
    // per-STAR, per-turn ability).
    bool laneMarkerClosed(int lane) const {
        return lane >= 0 && lane < int(laneClosed_.size()) &&
               laneClosed_[size_t(lane)] != 0;
    }
    // The galaxy lane index joining stars a/b (the vendor lane RECORD
    // pointer analog), -1 when no lane joins them.
    int laneBetween(int a, int b) const {
        for (size_t i = 0; i < galaxy_.lanes.size(); ++i) {
            const Lane& l = galaxy_.lanes[i];
            if ((l.a == a && l.b == b) || (l.a == b && l.b == a))
                return int(i);
        }
        return -1;
    }
    bool invincibleStar(int star) const { return invincible_[star] != 0; }
    bool sapActiveFor(int owner) const { return sapActive_[owner] != 0; }
    // Full planet state for law pin-tests (cellClasses/capBase, T36).
    const PlanetState& planetAt(int star) const { return planets_[star]; }
    // Completed queue items on a star (active-slot analogue; tests pin the
    // BUILD-QUEUE law income-law.md S8/S9).
    int builtItemCount(int star) const {
        return static_cast<int>(planets_[star].items.size());
    }
    int pendingItemFor(int star) const { return planets_[star].pendingItem; }
    // tPLACE-1: the ordered cell (+0x52 analog, -1 == 0xffff).
    int pendingCellFor(int star) const { return planets_[star].pendingCell; }
    // t631-SHIPINPROG (a): the queue's hull class (the vendor's mid-build
    // kind-1 record's [rec+0xaa], which the design window binds directly —
    // see PlanetState::pendingHullClass). -1 when nothing is queued.
    int pendingHullClassFor(int star) const {
        if (star < 0 || star >= int(planets_.size())) return -1;
        const PlanetState& ps = planets_[size_t(star)];
        // t631-SHIPINPROG-A2: only a queued SHIP has a design subject — the
        // window binds what 0x40de0 made (a kind-1 SHIP record), and a
        // queued Farm has no [rec+0xaa] at all. (S9 shipped this gate as
        // "anything queued"; the A2 grid work makes the distinction real
        // because the getter is now the design window's SUBJECT gate, not
        // just the HULL button's.)
        if (ps.pendingItem < 0 || ps.pendingItem != itemId("Ship")) return -1;
        return ps.pendingHullClass;
    }
    // The HULL button's target when the star has NO orbiter to edit: writes
    // the queue's class. Only a queued SHIP may carry one (the vendor's
    // design window binds a SHIP record; a queued Farm has no [rec+0xaa]).
    // `hullClass` is already vetted by ui::hullCycleNext's gates; the cap
    // refuse 0x497da cannot fire mid-build (no gizmos are aboard a record
    // that does not exist yet), so filled == 0 here.
    bool setPendingHullClass(int star, int hullClass) {
        if (star < 0 || star >= int(planets_.size())) return false;
        PlanetState& ps = planets_[size_t(star)];
        if (ps.pendingItem < 0) return false;
        if (hullClass < 0 || hullClass >= 4) return false;  // 0x49540 assert
        // t631-SHIPINPROG-A2: the vendor's HULL writer runs the SAME redesign
        // 0x497a8 on a kind-1 (mid-build) record as on a finished one — the
        // capacity refuse 0x497da (`cmp edx,[rec+0x15e] / jl`) and the slot
        // sweep 0x497ec..0x4981f both fire on it, because the design window
        // (0x4da32 binding) lets the player fill the grid while the ship is
        // still building. S9 shipped this setter with filled hard-wired to 0
        // ("no gizmos are aboard a record that does not exist"); that premise
        // died with the pending slot array below — the record DOES exist to
        // the window. Same refuse + same compaction as setOrbiterHullClass.
        static const int kCap[4] = {5, 10, 15, 25};  // 0x6842 u16 stride 2
        if (kCap[hullClass] < ps.pendingDesignFilled) return false;  // 0x497da
        // 0x497ec sweep: compact occupied slots to low indices, in order.
        int w = 0;
        for (int r = 0; r < 25; ++r)
            if (ps.pendingDesignSlots[size_t(r)] != 0xff)
                ps.pendingDesignSlots[size_t(w++)] =
                    ps.pendingDesignSlots[size_t(r)];
        for (; w < 25; ++w) ps.pendingDesignSlots[size_t(w)] = 0xff;
        ps.pendingHullClass = hullClass;
        // tP10-SHIPNAME: redesign 0x49838..0x49867 re-copies the hull-class
        // name into [rec+0x34] UNCONDITIONALLY, bypassing the player-name
        // gate 0x49577 (ships.md S18, measured 4141/4141). So hulling up over
        // a typed name CLEARS it — the pending design reverts to the class
        // name display.
        ps.pendingDesignNamed = false;
        ps.pendingDesignName.clear();
        return true;
    }
    // t631-SHIPINPROG-A2 THE MID-BUILD DESIGN SUBJECT (the vendor's ONE
    // record at [win+0xab], 0x4da32). The design window's place/remove/
    // paint/cost arms all read the record the window is bound to; the port's
    // record is the star's orbiter ONCE THE SHIP EXISTS and the queue pair
    // while it is building. Non-null only while a SHIP is queued — the
    // vendor binds what 0x40de0 made (a SHIP record); a queued Farm has no
    // [win+0xab] and no slot array at all. Null = no design subject (the
    // arms no-op, as the vendor's arms no-op on a null [win+0xab]).
    const std::array<uint8_t, 25>* pendingDesignSlotsAt(int star) const {
        if (star < 0 || star >= int(planets_.size())) return nullptr;
        const PlanetState& ps = planets_[size_t(star)];
        if (ps.pendingItem < 0 || ps.pendingItem != itemId("Ship"))
            return nullptr;
        return &ps.pendingDesignSlots;
    }
    int pendingDesignFilledFor(int star) const {
        if (star < 0 || star >= int(planets_.size())) return 0;
        if (!pendingDesignSlotsAt(star)) return 0;
        return planets_[size_t(star)].pendingDesignFilled;
    }
    // tP10-SHIPNAME THE NAME THE DIALOG WRITES (vendor: dialog 0x55748 binds
    // the buffer IN PLACE at [design+0x34] via 0x33c34, so typing commits with
    // no separate save step — 0x3c999 hands the record's own field to the
    // dialog). The port's mid-build record is the queue pair, so the commit
    // lands here; the completion hand-off below moves it onto the born ship.
    // Refuses when the queue is not a ship (no record to bind — the vendor's
    // 0x3c9b6 predicate). Empty name allowed: the vendor's dialog has no
    // non-empty gate (0x55748 runs no strlen check on the buffer before OK;
    // 0x33c34's `repne scasb` only PREFILLS), so an empty name is the player's
    // own doing and displays empty.
    bool setPendingDesignName(int star, const std::string& name) {
        if (!pendingDesignSlotsAt(star)) return false;
        PlanetState& ps = planets_[size_t(star)];
        ps.pendingDesignName = name;
        ps.pendingDesignNamed = true;
        return true;
    }
    // The orbiter-side commit: the vendor dialog edits [rec+0x34] IN PLACE
    // (0x33c34 binds the caller's buffer), so a commit on a finished ship is
    // just the field write. No named-flag is needed on this side: the ONLY
    // path that would clobber the name is the hull-change redesign
    // (0x49838..0x49867), which the vendor measures as an UNCONDITIONAL
    // class-name re-copy (tSHIPYARD-3 F10) — setOrbiterHullClass already
    // reproduces that.
    bool setOrbiterDesignName(size_t idx, const std::string& name) {
        if (idx >= orbiters_.size()) return false;
        orbiters_[idx].designName = name;
        return true;
    }
    // PLACE 0x49698 verbatim on the queue pair (laws identical to
    // placeDesignGizmo: ordinal > cap refused / == cap ADMITTED 0x4969b;
    // same-id-in-slot refused 0x496b4, duplicates ACROSS slots legal;
    // filled++ iff the slot was 0xff 0x496b8). Refuses when the queue is not
    // a ship (no record to bind).
    bool placePendingGizmo(int star, int cell, int gizmoId) {
        if (!pendingDesignSlotsAt(star)) return false;
        PlanetState& ps = planets_[size_t(star)];
        static const int kCap[4] = {5, 10, 15, 25};
        const int hc = ps.pendingHullClass;
        if (hc < 0 || hc >= 4) return false;
        if (cell < 0 || cell > kCap[hc]) return false;  // 0x4969b
        if (cell >= 25) return false;  // the port's slot array bound
        auto& slot = ps.pendingDesignSlots[size_t(cell)];
        if (int(slot) == gizmoId) return false;  // 0x496b4
        if (slot == 0xff) ++ps.pendingDesignFilled;  // 0x496b8
        slot = uint8_t(gizmoId & 0xff);
        return true;
    }
    // REMOVE 0x496e4 verbatim on the queue pair: clear to 0xff and decrement
    // filled IFF non-empty; refuse on an empty slot (0x496f5).
    bool removePendingGizmo(int star, int cell) {
        if (!pendingDesignSlotsAt(star)) return false;
        PlanetState& ps = planets_[size_t(star)];
        if (cell < 0 || cell >= 25) return false;
        auto& slot = ps.pendingDesignSlots[size_t(cell)];
        if (slot == 0xff) return false;  // 0x496f5
        --ps.pendingDesignFilled;       // 0x496f7
        slot = 0xff;                    // 0x496fd
        return true;
    }
    int buildAccFor(int star) const { return planets_[star].buildAcc; }
    // t402: read-only planitem-table row for the PLANETS LIST display law
    // (ui/statuslist.h: item name + COST feed "Building %s%s"). Null out of
    // domain; never mutates.
    const PlanetItem* planetItem(int idx) const {
        return (idx >= 0 && items_ && idx < int(items_->size()))
                   ? &(*items_)[idx] : nullptr;
    }
    int planItemCount() const {
        return items_ ? static_cast<int>(items_->size()) : 0;
    }
    // t408: read-only gizmo-table accessors for the RESEARCH ALLOWS join
    // (ui/researchview.h allowsList; Gizmo.resReq IS the restree tech field,
    // economy.h). Null out of domain; never mutates. Same posture as
    // planetItem() above.
    const Gizmo* gizmoAt(int idx) const {
        return (gizmos_ && idx >= 0 && idx < int(gizmos_->size()))
                   ? &(*gizmos_)[idx] : nullptr;
    }
    int gizmoCount() const {
        return gizmos_ ? static_cast<int>(gizmos_->size()) : 0;
    }
    // t406: the player's owned-tech vector for the PROJECT LIST membership
    // law (ui/planetview.h; requiresAvailable gate, income-law.md S4).
    const std::vector<bool>& playerTechs() const { return ownedTech[kPlayer]; }
    // t406 PROJECT SET (ui/planetview.h PROJECT-SET LAW) + tPLACE-1 CELL LAW.
    // Gates (fn 0x38840 0x388e2/0x388ec/0x388f7 verbatim): arm iff (a) the
    // queue is empty, (b) item < 39, (c) free pop >= item UPOP. The ACC word
    // is NOT touched (resets live at completion 0x39290 / worldgen 0x37f8d).
    // tPLACE-1: `cell` is the clicked square (widget +0xae analog) and is
    // STORED at order time into pendingCell (+0x52) for every item WITHOUT
    // table flag bit 0x2 — 0x38af5 clears +0x52 then 0x38b12 stores the cell
    // (docs/re/_wip_t406.md P2/P5). Completion then activates THAT cell
    // (0x3917a `or BYTE [slot+2],0x1` reads +0x52); the picker is the
    // fallback ONLY when +0x52 == 0xffff (cell-less items, governor/gift
    // arms, and the AI selector path). Returns false (silent reject, vendor
    // shape) on any gate failure. Player-only: the vendor legs are reachable
    // only through the planet-window UI messages (t342 S2.7) and the selector
    // never runs here for kPlayer (t341 gate).
    bool orderProject(int star, int item, int cell = -1);
    // tPLN2-1 ABANDON (D43 planet item 1; fn 0x38840 MODE 1 leg
    // 0x389be..0x38a37 + popup msg-0x35 handler 0x3d84c, citations
    // docs/re/_wip_tPLN2-1.md P4/P5/P7). LAW, byte-exact:
    //   1. EMPTY CELL (cell byte 0xff) -> silent no-op (0x389c1 je 0x38b92:
    //      recalc + return 0; NO refusal UI).
    //   2. SHIP CELL (item byte 0x17) -> the ship at the cell is SCUTTLED
    //      first (0x3d867 0x396cc(world,cell) -> ship rec -> 0x49d2c the ship
    //      DEATH handler, docs/re/combat.md:98/230), THEN the general leg
    //      runs on the cell (SEAM A1: 0x49d2c internals unread; port analog =
    //      erase the orbiting record at this star, shipLeaveOrbit's erase).
    //   3. REFUSAL (0x389e1..0x389ff, SILENT): signext(MPOP[item]) >
    //      WORD[rec+0x4a](cap) - WORD[rec+0x42](pop) AND the cell is ACTIVE
    //      (WORD slot+2 bit0) -> return false, NOTHING changes. MPOP is item
    //      row BYTE +3 (0x389d6 loads row dword +0, sar 24; the BUILD leg
    //      0x38916 loads +4 = UPOP — P7 correction). Semantics: abandoning
    //      would drop the cap below the pop.
    //   4. DESTROY: slot byte := 0xff, word := 0 (port: erase from items +
    //      itemCells); if the BUILD-QUEUE cell +0x52 == this cell then
    //      +0x52 := 0xffff AND +0x54 := 0xff (0x38a13..0x38a1f: the queued
    //      project is cancelled too); recalc (0x38ba4; port: the stored
    //      getters recompute on read). Returns true.
    // The port's items vector holds ACTIVE slots only (storedCapFor comment),
    // so the vendor's "cell occupied but inactive" state has no port analog:
    // an occupied cell is always active, the refusal gate is the MPOP test.
    bool abandonCell(int star, int cell);
    // tPLN2-6 AUTOMATE (D43 planet item 6; fn 0x38840 MODE 2 leg
    // 0x38a38..0x38a99 + tail 0x38a9f..0x38b89 + completion 0x391fe..0x3920d;
    // popup msg-0x3a handler 0x3da8e; citations docs/re/_wip_tPLN26.md
    // A2/A3/A6/A8/A11/A12). LAW, byte-exact:
    //   1. GATE = the SAME build checker the Build button uses: checker
    //      0x3830c(world, cell, 35) must pass (0x38a65 je-refuse). For item
    //      35 that is: REQUIRES tech (restree row 51), pop headroom
    //      pop - used >= UPOP(35) = 1, NOT a ruins cell (rule D 0x38519),
    //      RULE F 0x38576: cell ACTIVE (word+2 bit0 — an item sits there),
    //      cell item != Ship (0x385a0), NOT already automated (bit1,
    //      0x385a6); adjacency rule G is a NO-OP for item 35 (0x385ff skip).
    //      Exposed as au::automateEligible (ui/planetview.h).
    //   2. NO EMPTY-QUEUE REQUIREMENT (contrast mode 0's 0x388e2): the tail
    //      DISPLACES the current queue (0x38a9f: a queued ship is scuttled,
    //      an inactive old queue cell's item byte erased — the port keeps
    //      pending items OFF cells until completion, so the displacement is
    //      a plain queue replace, seam S2).
    //   3. THE CELL'S ITEM BYTE IS NOT TOUCHED (0x38b16 `cmp item,0x23; je
    //      skip`): the structure STAYS on the cell while it is automated.
    //      Queue := (cell, item 35) (0x38b0e/0x38b26); no progress seed
    //      (item 35 FLAG bit4 clear, 0x38b29 skip).
    //   4. COST = THE CELL'S STRUCTURE COST, not 3x: the cost getter 0x394d8
    //      prices from the CELL'S item byte (0x394f1) and triples only when
    //      THAT byte == 35 (0x39545) — the x3 belongs to the mode-0 item-35
    //      BUILD (which writes byte1 := 35 at order time, 0x38948), not this
    //      order (A12). pendingCostFor carries the cell operand.
    //   5. COMPLETION (0x391fe): set cell state bit 1 (0x3920d, the ONLY
    //      bit-1 writer image-wide => NO un-automate path; 0x38a8c refuses a
    //      second Automate), add NO item, pick NO cell, then the standard
    //      queue reset 0x39290. The flag earns NOTHING in the recalc (A14:
    //      zero bit-1 reads in 0x38ba4..0x38f70) — it is the popup's
    //      "Automated " prefix and the refusal gate, exactly.
    // Returns false (SILENT refusal, vendor shape: the popup still closes,
    // 0x3da8e dismisses unconditionally) on any gate failure.
    bool automateCell(int star, int cell);
    // The cell's ACTIVE item index, or -1 (vendor slot byte1: the port's
    // items/itemCells vectors hold ACTIVE slots only). 0x394f1's operand.
    int cellItemAt(int star, int cell) const;
    // tORBIT-CELL-B BYTE1 OCCUPANCY VIEW (vendor slot byte1, written at
    // ORDER time by 0x38840 cmd-2 leg 0x38b1b; docs/re/_wip_tORBITCELL.md
    // F6b). = cellItemAt (ACTIVE set, word2 bit0) UNION the pending pair
    // (pendingItem, pendingCell) when pendingItem != 35 (Automation keeps
    // the structure's byte1, 0x38b16). This is what the vendor's PAINT arm
    // 0x3c8f6, the picker's empty-test 0x387a6, the abandon test 0x389c1 and
    // the popup name branch 0x3df4c all read.
    int cellItemOccupied(int star, int cell) const;
    // The cell's AUTOMATED flag (cell state word bit1, 0x3920d writer).
    bool cellIsAutomated(int star, int cell) const;
    // Public +0x4a analog for tests/UI (income-law.md S10 seed law).
    int popCapAt(int star) const { return storedCapFor(star); }
    // tPLN2-6 COST OPERAND LAW (fn 0x394d8, docs/re/_wip_tPLN26.md A8/A12):
    // the vendor prices the PENDING queue from THE CELL'S ITEM BYTE
    // (0x394f1 bl = BYTE[world+0x10 + 4*WORD[+0x52] + 1]) and triples ONLY
    // when THAT byte == 35 (0x39545 cmp bl,0x23 / 0x39550 imul 3). A popup
    // Automate order leaves the cell's item byte = the STRUCTURE (0x38b16
    // je-skip for item 35), so automating a Factory (COST 30) costs 30, NOT
    // 3; the x3 belongs to the mode-0 item-35 build (0x38948 writes
    // byte1 := 35 at order time — the AI selector's direct placement). A
    // cell-less queue (pendingCell < 0, +0x52 == 0xffff) returns the
    // pending-item cost via the tSYSSCR-14 buildCostWord law (the vendor
    // would return 65535 and never complete — seam S4 in
    // _wip_tPLN26.md A13; the port's picker-fallback completion stands).
    int pendingCostFor(int star) const;
    // Per-planet channel words +0x44/+0x46/+0x48 incl. the t45 governor
    // branch (the original's recalc produces exactly these three words;
    // the city screen reads them). Public for law-pin tests, precedent
    // drawCbCell.
    struct ChannelWords { int ind, res, pros; };
    ChannelWords channelWordsFor(int star) const {
        return {storedIndFor(star), storedResFor(star), storedProsFor(star)};
    }
    // Selected-ability/governor byte (+0x54 analogue, income-law.md S14
    // t45): -1 (0xFF) unless the activator mode-3 SELECT put a special
    // item id (33/34/35) there. Corpus default: never set (0/2810).
    int governorFor(int star) const { return planets_[star].governor; }
    // RAW doubled IND accumulator (pre-compression) = the value the
    // recalc governor branch shifts >>2 (FUN_00038ba4 @0x38df6 loads
    // [ESP+0x28] AFTER the Hyperpower doubler block @0x38d3f..0x38d76).
    int rawIndAccFor(int star) const {
        const ChannelAcc a = channelAccFor(star);
        return a.ind + (a.dblI ? a.ind >> 1 : 0);
    }
    // tADJ-AI-BUILD pin surface: stored-channel readback for the arms'
    // (IND+RES)/threat fire test (0x3fa3e..0x3fa4f).
    int storedIndForTest(int star) const { return storedIndFor(star); }
    int storedResForTest(int star) const { return storedResFor(star); }
    // +0x4c USED-POP analog. LAW UPGRADED t202b (docs/re/_wip_t202.md S11,
    // scripts/r202d_usedpop_models.py RC=0 over 2900 corpus planet records):
    // +0x4c = SUM OF ITEM UPOP over ALL SLOTTED items, skipping item 23
    // (Ship), item-table flags&0x40 (20 Outpost, 21 Transport Tubes) and
    // slot-flags bit1 — model M4 exact on 2760/2900 (95.2%); the 140-row
    // residual is the M3 shape (active UPOP + 1) i.e. the Automation bonus
    // below. The t199/t45 reading "pending-item UPOP only" is SUPERSEDED:
    // the pending term measures 0 on 2900/2900 records (the autosave ring
    // never catches pending != 0xFFFF -> INERT in the corpus), while mature
    // planets read 51/61 where the inactive-only sum predicts 0/1.
    // The governor AUTOMATION bonus is kept: branch @0x38e16 of
    // FUN_00038ba4 adds dword [0x743b9]>>0x18 = row-35 UPOP (item-table base
    // 0x73e40 + 35*0x28 = 0x743b8, dword +1..+4, SAR >>0x18 lands on UPOP;
    // runtime-measured 1 in 32/32 saves). Governor is -1 corpus-wide
    // (scripts/r1_governor_census.py), so the bonus stays inert on measured
    // state; pinned by campaign_governor_law_t45.
    // The rewrite stores ACTIVE items only, so the slot-flags&2 skip is a
    // no-op by construction (same mapping as shieldThreatFor, t201).
    int usedPopFor(int star) const {
        const PlanetState& ps = planets_[star];
        int u = 0;
        for (int it : ps.items) {
            if (it == 23) continue;                      // Ship excluded
            if ((*items_)[it].flags & 0x40) continue;    // Outpost / Tubes
            u += (*items_)[it].upop;
        }
        if (ps.governor == 35) u += (*items_)[35].upop;  // Automation UPOP
        // tPLN2-6 (+0x4c block leg 0x38e16): the used-pop word gets
        // +UPOP(35) EVERY recalc WHILE THE QUEUE BYTE +0x54 HOLDS 35
        // (`cmp BYTE[+0x54],0x23` — the corpus "governor 35" rows ARE parked
        // +0x54==35 queues, income-law S14/S-T342: acc 45->60->75 Mukwonago
        // I). The port's governor field models the corpus-parked rows; a
        // LIVE automation order is pendingItem==35 — same vendor byte, same
        // charge, gone at the 0x39296 queue reset. (governor==35 AND
        // pending==35 is unreachable: governor is corpus-ingest-only.)
        // CHECKER ADD-BACK 0x383dd: callers testing pop headroom against a
        // NEW order add UPOP(pending) back (ui popup lambda,
        // projectOptionsFor, automateCell).
        if (ps.pendingItem == kAutomationItem)
            u += (*items_)[kAutomationItem].upop;
        return u;
    }
    // ------------------------------------------------------------------
    // t202b DEMOLISH CHANNEL pickers — the two victim scans inside the AI
    // build evaluator FUN_0003f130 (docs/re/_wip_t202.md S1/S3/S5/S13;
    // verbatim disasm work/ai_selector_disasm.txt 0x3f178..0x3f209 and
    // 0x3f354..0x3f418). `items`/`mpop`/`upop`/`reqCol` are parallel
    // arrays in SLOT order (the original walks the slot pointer +4i); the
    // return value is the SLOT index to demolish, or -1 for "no candidate".
    // OVER-CAP VICTIM 0x3f1bb..0x3f1c7: skip item 5 (Colony Base, 0x3f1a8),
    // skip any item with MPOP != 0, keep the STRICT largest UPOP (best init
    // 0 @0x3f17c -> UPOP == 0 never wins), ties keep the FIRST cell.
    // t28's "largest MPOP" summary had the byte identity inverted: byte+3 is
    // MPOP and is the SKIP test; byte+4 = [ebx+1] sar 0x18 is UPOP and is the
    // scored operand.
    static int overCapDemolishPick(const std::vector<int>& items,
                                   const std::vector<int>& mpop,
                                   const std::vector<int>& upop) {
        int best = -1, bestU = 0;  // 0x3f17c xor ebp,ebp
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] < 0 || items[i] == 5) continue;  // empty / Colony Base
            if (mpop[i] != 0) continue;                   // 0x3f1bb
            if (upop[i] > bestU) { bestU = upop[i]; best = static_cast<int>(i); }
        }
        return best;
    }
    // MIN-REQUIRES SWEEP VICTIM 0x3f354..0x3f3d5: NO item-5 skip (a Colony
    // Base CAN be swept); skip items whose MPOP >= margin, where margin =
    // cap - pop, the FREE-cell figure ([esp+0xcc]); keep the STRICT smallest
    // REQUIRES, ties keep the FIRST cell. The 0x1869f init sentinel never
    // prunes (any u8 REQUIRES < 99999), so a 0xFF-requires item PARTICIPATES
    // and wins whenever it is the first minimal candidate — t28's "sentinel
    // never binds" stands with this corrected reason.
    static int minRequiresDemolishPick(const std::vector<int>& items,
                                       const std::vector<int>& mpop,
                                       const std::vector<int>& reqCol,
                                       int margin) {
        int best = -1, bestR = 99999;  // 0x3f354 mov ecx,0x1869f
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] < 0) continue;
            if (mpop[i] >= margin) continue;
            if (reqCol[i] < bestR) { bestR = reqCol[i]; best = static_cast<int>(i); }
        }
        return best;
    }
    // POPULATION BAND LAW (t199, docs/re/planets-ui.md S4 [verified
    // 0x3ce39..0x3cef8]): the PLPOP grid paints one shape per slot
    // i = 0..cap-1 (ten per row, +0x0a column step) with
    //   SEL(i) = 1 + [i >= used] + [i >= pop]
    // so with the corpus law used <= pop <= cap (2900/2900 planet records,
    // r1_t198 census) the three bands are exactly the player's testimony:
    // SEL 1 = working pop ("busy"), SEL 2 = pop not working ("free"),
    // SEL 3 = empty slot. out has cap entries (values 1..3; above the corpus
    // law the formula still matches the vendor: both increments fire, giving
    // 3). Pure function of the three words so the law is pinned without the
    // table tables; pop is the +0x42 double truncated to int exactly as the
    // original's u16 word holds an integer count.
    static void popBands(int used, int pop, int cap, std::vector<int>& out) {
        out.assign(cap < 0 ? 0 : cap, 0);
        for (int i = 0; i < static_cast<int>(out.size()); ++i)
            out[i] = 1 + (i >= used ? 1 : 0) + (i >= pop ? 1 : 0);
    }
    std::vector<int> popBandsFor(int star) const {
        std::vector<int> v;
        popBands(usedPopFor(star), static_cast<int>(planets_[star].pop),
                 storedCapFor(star), v);
        return v;
    }
    // ------------------------------------------------------------------
    // t201 EMERGENCY CHAIN — FUN_0003fc4c (docs/re/ai-dossier.md S10,
    // evidence work/t201_fc4c.txt + docs/re/_wip_t201.md S1d/S1f).
    // Pure law for the pin; gates carry per-item legal/absent facts.
    // Returns the FORCED item id, or -1 (original "none forced" -> the
    // selector's normal pick continues; 0x3f4da cmp eax,-1; je end).
    struct EmergencyGate {
        bool digArmed = false;                            // +0x66 bit1
        bool digLegal = false, digAbsent = false;         // item 38
        bool shipyard = false;                            // item 22 PRESENT
        bool shieldLegal = false, shieldPresent = false;  // item 18
        bool megaLegal = false;                           // item 19: NO
                                                          // absence check
        bool cloakLegal = false, cloakAbsent = false;     // item 11
        // Chain-E fallback template MEASURED (live pool bytes at the
        // relocated 0x67b8 immediate): items {12,13,14,15,37}.
        bool templateLegal[5] = {false, false, false, false, false};
        bool templateAbsent[5] = {true, true, true, true, true};
    };
    static int emergencyChainPick(int ind, int pros, int freeCells,
                                  int shields, int owner, unsigned deltaDays,
                                  unsigned period, const EmergencyGate& g,
                                  int rngPct);
    static unsigned emergencyPeriodFor(int hop) {  // 0x3fd73..0x3fd92
        return hop == 0 ? 200u : hop == 1 ? 225u : hop < 4 ? 300u : 400u;
    }
    // Derived threat counters (recalc FUN_00038ba4 law, verified
    // 2880/2900 + 2900/2900 this session): ACTIVE slots whose item file
    // FLAGS word has bit 0x8 (shields 18/19/26/27) / bit 0x4 (orbital
    // defences 17/28/29/30).
    int shieldThreatFor(int star) const;   // +0x59 analog
    int orbitalThreatFor(int star) const;  // +0x58 analog
    // tADJ-AI-BUILD: FUN_0003f758 ORBITAL ARMS (docs/re/_wip_tADJAI.md).
    // Lane-distance threshold adjust (0x3f9cf..0x3fa28): the vendor reads
    // BYTE[ds:0x45beb + home*100 + star]; W1 MEASURED that grid == BFS
    // hop-distance over the lane pool 5000/5000 cells (two banked saves,
    // scripts/tADJAI_lanetable.py), so the port computes BFS. adj =
    // hops<3 ? 2*(3-hops) : 0 (hops 0 -> 6, 1 -> 4, 2 -> 2, >=3/unreachable
    // -> 0); BOTH arms subtract the same adj (0x3fa5e / 0x3fb66).
    static int orbitalLaneAdjustForHops(int hops) {
        return hops >= 0 && hops < 3 ? 2 * (3 - hops) : 0;
    }
    // BFS hops owner-home -> star over Galaxy::lanes (ds:0x45beb analog);
    // -1 == unreachable (adj 0). PUBLIC for pins.
    int laneHopsFromHome(int owner, int star) const;
    // The arms proper (0x3f88e..0x3fc40): returns the item id the vendor
    // would QUEUE via 0x38818, or -1 (selector continues). Consumes rng_
    // ONLY on the all-kept-already-queued leg (0x3fb03/0x3fc10). PUBLIC
    // for pins (t204 harness idiom).
    int aiOrbitalBuildPick(int owner, int star);
    int fleetDamageFor(int owner) const { return fleetDamage_[owner]; }
    bool invadesAlwaysSucceeds(int owner) const {
        return ability_[owner] == SpeciesAbility::SuperMarines;
    }
    int attackScoreFor(int owner) const { return attackScore(owner); }
    int defenseScoreFor(int owner, int star) const { return defenseScore(owner, star); }
    // t365: owned-pop operand helper (aggregate oracle input).
    double ownedPopFor(int owner) const;
    // t89 (OQ-010): aggregate shield-charge analogue, shield absorb of
    // hit-path 0x4b740 (docs/re/combat.md S2d/S2h).
    int shieldChargesFor(int owner) const;
    // Set every research row for one owner (law-pinning + scenario hook).
    void setAllTechs(int owner, bool owned);
    // tADJ-AI-BUILD pin surface (same harness idiom as setAllTechs): own
    // EXACTLY one research row (clear all, set `row`) so the arms'
    // owned-bit filter (0x3faa1, tSYSSCR-11 byte-A) keeps a known subset.
    void setTechRowOnlyForTest(int owner, int row) {
        if (owner < 0 || owner >= int(ownedTech.size())) return;
        for (size_t i = 0; i < ownedTech[owner].size(); ++i)
            ownedTech[owner][i] = (static_cast<int>(i) == row);
    }
    // t203 pin surface: total table rows, queued-target readback, single-row
    // owned readback (mirror of ownedTech / queuedTech; docs/re/_wip_t203.md).
    int techCountTotal() const { return static_cast<int>(tree_->all().size()); }
    // t408: read-only tree pointer for the RESEARCH VIEW module
    // (ui/researchview.h partition/layout laws). Never mutates.
    const ResearchTree* researchTree() const { return tree_; }
    bool isTechQueuedFor(int owner, int row) const { return queuedTech[owner] == row; }
    // tPL-B2: the CURRENT topic row (queuedTech analog of WORD[0x76492+2r];
    // -1 == 0xffff "no current research"). Read-only.
    int queuedTechFor(int owner) const {
        return owner >= 0 && owner < int(queuedTech.size()) ? queuedTech[owner]
                                                            : -1;
    }
    bool techRowOwnedFor(int owner, int row) const { return ownedTech[owner][row]; }
    // tSYSSCR-12 S6 (research.md S18): the SEEN byte (rec+0x4b) readback —
    // the research-tree NEW-badge input (ring frame 3 keys on THIS byte,
    // sole reader 0x4843d -> esi=3 at 0x48452, NOT the owned byte).
    bool techRowSeenFor(int owner, int row) const {
        return owner >= 0 && owner < int(seenTech.size()) &&
               row >= 0 && row < int(seenTech[owner].size()) &&
               seenTech[owner][row];
    }
    // The msg-2 CLEAR-ALL arm (0x47721..0x4776a): and~(1<<race) over every
    // count-word row for the LOCAL race only. AI rows are never cleared
    // (measured B==A exactly for AI races — window never opened for them).
    void clearSeenTechFor(int owner) {
        if (owner < 0 || owner >= int(seenTech.size())) return;
        for (size_t i = 0; i < seenTech[owner].size(); ++i)
            seenTech[owner][i] = false;
    }
    void setQueuedTechFor(int owner, int row) { queuedTech[owner] = row; }
    // tRESEARCH-EVENT SELF-MANAGED TOGGLE (D38 item 5; vendor DAT_0x764ae):
    // the AI research picker FUN_00040018 runs for the PLAYER row only when
    // the toggle is OFF (-1); the shipped scenario MEASURES 0 = SELF-MANAGED
    // (bank-t1086-preplay/50.sav, pointer law; cadence control read exact),
    // so the human queue stays IDLE (target word 0xffff) until the research
    // window picker writes it (0x47e34). Gate law 0x3eaef..0x3eb1d
    // (fn 0x3ea54); docs/re/_wip_tRESEVENT.md F1/F4. Default false == the
    // measured vendor default. UI button seam: the vendor toggle lives on
    // the research screen (0x479a5 not + SOUNDCHANNEL 0x7deda, label static
    // slot 0x81 "(Self Managed)" when 0) — port UI button NOT wired (named
    // seam); the flag is exposed for tests/auto-play.
    bool autoResearch() const { return autoResearch_; }
    void setAutoResearch(bool on) { autoResearch_ = on; }
    // t408 RESEARCH VIEW read surface (ui/researchview.h): the current topic's
    // accumulated progress, and the rate the LAST researchPhase actually
    // contributed (techRate_ records the stockpile applied before res[o] was
    // zeroed, campaign.cpp researchPhase). Pure reads; zero rng consumption
    // (seed regression must not move).
    double techProgressFor(int owner) const { return techProgress[owner]; }
    double techRateFor(int owner) const { return techRate_[owner]; }
    // tP9-RSHOVERETA DISPLAY-RATE LAW (FUN_00046de0 0x46de0..0x46e83, live
    // save 49.sav decode, docs/re/_wip_tP9RSHOVERETA.md F7): the vendor
    // computes the research ETA denominator LIVE AT PAINT TIME from the planet
    // table — sum word[planet+0x46] (the stored RES channel) over every planet
    // whose owner byte (+0x57) matches the race, then
    // TRUNC((sum + 1) ^ 0.85), 0 when the sum is 0. It is NOT the last turn's
    // bucket (the t408 techRate_ reading divides by the pre-^0.85 stockpile and
    // is 0 before the first researchPhase, which is what made the pane print
    // "(0 days)"). Same shape as researchProgressAdd: the rate shown IS the
    // per-turn add (0x46de0 has NO freeloader leg; the gov==2 +1 lives only in
    // the bucket builder 0x46aec 0x46b5b..0x46b77, dead in the shipped
    // scenario). Zero rng consumption (seed regression must not move).
    int researchRateForDisplay(int owner) const {
        int sum = 0;
        const int n = static_cast<int>(galaxy_.stars.size());
        for (int s = 0; s < n; ++s) {
            if (owner_[s] != owner) continue;  // 0x46e2f byte[rec+0x57] match
            sum += storedResFor(s);            // word[rec+0x46] analog
        }
        return researchRateFromResSum(sum);
    }
    // TWO-LAYER CLAMPED ABSORB SPLIT [verified 0x4b7c4..0x4b7d1 + apply
    // 0x4b87a..0x4b890, S2h-audited]: the shield layer absorbs
    // min(volley, charges) and ONLY the remainder spills to the hull layer.
    // Exposed as a pure function so the law is pinned by test.
    static void absorbSplit(int volley, int charges, int& absorb, int& spill) {
        absorb = std::min(volley, charges);
        spill = volley - absorb;
    }
    // (t256's static hatredClamp — the SA_Hatred/SA_CauseWar ceiling mirror —
    // is RETIRED t280: the raw re-read of 0x440b5 (see abilityPhase case
    // CauseWar + _wip_t280 S2) shows the vendor clamps att[k->x] (enemy k
    // toward third party x) at x's OWN DECLARE_WAR, not att[x->self] at r's;
    // every cell of the corrected law is AI->AI = state the rewrite does not
    // carry, so there is nothing pure-form to pin. campaign.cpp case CauseWar
    // is announce-only.)
    // t93 (OQ-016): AI RESEARCH PICK tier decision — pure form of the
    // sentinel + preferred tiers of FUN_00040018 (0x400b3..0x40134, body
    // 0x40018..0x40175, disassembly re-verified t93; docs/re/aicode.md
    // §3c/§3d). 'cand' = row-order, legality-filtered, cap-32 candidates
    // (0x4002e..0x40083); 'sentinelHit' = the race's rng%100 < 45 roll
    // succeeded (flag DAT_00074902, live-measured 0x0f = every shipped
    // scenario AI, t92; the rewrite applies it to all AI owners as the
    // shipped-scenario mirror). Preferred membership on the live 66-row
    // table is {1,47} (§3c membership math: no other raw entry can equal
    // a row index). Returns the preferred row (first candidate that is a
    // member wins, 0x40129..0x4012d), or -1 = no preferred hit — sentinel
    // skip (chosen=-2 exits the scan at guard 0x400fb) OR plain miss — in
    // which case the caller runs the uniform fallback 0x4013f. Pinned by
    // TEST(campaign_research_picker_law_oq016).
    static int aiResearchPreferred(const std::vector<int>& cand, bool sentinelHit) {
        if (sentinelHit) return -1;
        for (int t : cand)
            if (t == 1 || t == 47) return t;
        return -1;
    }
    const std::vector<CampaignEvent>& events() const { return events_; }
    // tP9-EVQREPLAY (docs/re/_wip_tP9EVQREPLAY.md F1-F6): the EVENT-NOTICE
    // RING stand-in. The vendor's notice ring lives on the GAME OBJECT
    // 0x7a35c (cursors +0x475a write / +0x475c read, records at +0x475e
    // stride 10) and is cleared ONLY by consumption (0x55d8a/0x55d93 when the
    // read cursor catches the write cursor) — an exhaustive aligned-disp
    // census finds NO eject/title/mode clear site, so the ring SURVIVES the
    // title eject. The port's stand-in therefore lives HERE (campaign
    // lifetime), not in the runCampaignUi frame loop: noticeQueue_ is the
    // pending ring, noticeSeen_ the write-cursor-equivalent watermark into
    // events(). A loaded campaign starts with an EMPTY ring and the
    // watermark past all history (measured: cursors 0/0 + all-0xffff history
    // canary in 100/100 banked vendor saves, F5), set in
    // readCampaignStateInto. Mutable refs are the UI pump's drain/pop
    // surface (ui.cpp drainNoticeRing + the display pop).
    std::vector<CampaignEvent>& noticeQueue() { return noticeQueue_; }
    size_t& noticeSeen() { return noticeSeen_; }
    const Galaxy& galaxy() const { return galaxy_; }
    // --- OQ-026 PER-EMPIRE VISIBILITY LAYER (docs/re/ships.md S23 L5/L6/L9) ---
    // The original stores a per-empire bitmask on every lane record
    // (lane rec+0x20, bit e = 1<<empire-index, S23 L5 t191) and a twin pair
    // on every star (obj +0x16 lane-follow / +0x17 select, S23 L9 t194).
    // The UI CONSUMER is the cosmos list builder FUN_00028fc0: lane i gets a
    // display entry IFF rec+0x20 & viewer_mask != 0 (no entry => never drawn
    // by painter FUN_000284bc, never clickable); stars are ALWAYS listed,
    // but star-click FUN_00028e70 gates select on star+0x17 & mask and
    // lane-follow on star+0x16 & mask. Grants are OR-only (no lane-pool-scoped
    // clear exists => reveal is sticky, S23 L5).
    static int viewerMaskFor(int viewer) {
        // FUN_00021a84 law verbatim (S23 L9): mask = idx==0xff ? 0xff :
        // 1<<(idx&0x1f). 255 = spectator/reveal-everything viewer.
        return viewer == 0xff ? 0xff : (1 << (viewer & 0x1f));
    }
    // Filter law 0x2914e analog: would the cosmos builder admit lane `lane`
    // for this viewer?
    bool laneVisibleTo(int lane, int viewer) const;
    // Star-click FUN_00028e70 analogs (star +0x17 / +0x16 & viewer mask).
    bool starSelectableBy(int star, int viewer) const;
    bool starLaneFollowableBy(int star, int viewer) const;
    // Mid-game witness analog (t193 measured 49/58 admitted for the player).
    int visibleLaneCountFor(int viewer) const;
    // Display-list builders: lanes filtered by the mask (pool order, the
    // builder's iteration order); stars UNCONDITIONALLY (S23 L9 honest
    // negative — the builder kind-0 adds stars with no mask test).
    std::vector<int> cosmosLanesFor(int viewer) const;
    std::vector<int> cosmosStarsFor(int viewer) const;
    // FUN_00046354 shape (S23 L6 t192): mutual lane-vision share between
    // empires a and b. N = vis-rng % (allied ? 6 : 3) + 1 grants PER CALL
    // (ALLIANCE doubles the budget). Receive leg: a receives every lane b
    // sees and a doesn't, up to N; bidirectional adds the mirrored lend leg.
    // Fires BIDIRECTIONAL at alliance formation (cited site 0x45778) and
    // RECEIVE-ONLY in the per-race contact loop (cited shape 0x55f6e).
    // Returns the number of lane grants made (event text).
    int shareLaneVision(int a, int b, bool bidirectional, bool allied);
    // Star twin FUN_00046524 (S23 L6: "same shape", modulus 4 if state==3
    // else 2). Each mask byte (+0x16/+0x17 -> starLaneVis_/starSelVis_) is
    // shared INDEPENDENTLY [inferred: t193 census shows the two bytes with
    // different distributions]; OR-only. Pairing this twin to both share
    // sites is [unverified] (the twin's callers are not in the banked set).
    void shareStarVision(int a, int b, bool bidirectional, bool allied);
    int playerScorePct() const;  // TRUNC(100*scoreStars()/T), score.md S2 law
    // t284 CONTROLLED-SYSTEMS LAW (the DAT_000482fb analog; producer witnessed
    // t283, predicate decoded + corpus-replayed t284 — docs/re/_wip_t284.md):
    // the vendor's "STARS CONTROLLED %d" is NOT owned-star count. It is a
    // per-end-turn-pass FLOOD from the player's home star over the lane graph:
    //   V = 0; if home star still carries player presence: V = 1 and flood.
    // A lane admits its far star iff (a) far star visible to the player
    // (star +0x17 analog -> starSelVis_), (b) far star's presence mask holds no
    // race that is neither the player nor allied (star +0x14|+0x15 analog ->
    // owner_ proxy, measured 48/50 exact vs the planet-record owner set), and
    // (c) NO non-allied ship holds an order INTO the lane (ship +0x59 == lane
    // pointer, measured: kind-5 lane orders carry lane-pool pointers). A
    // failing lane PRUNES its whole subtree. Cadence: 0 at load, recomputed
    // ONLY in the end-of-turn pass (FUN_00024f24 tail; fires +3.1-3.3 s after
    // NEXTTURN, quiet 90 s zero). Corpus replay: 295/409 EXACT, all 114
    // misses are pre-first-end-turn slots (stored 0), lane-mark footprint
    // 409/409 (scripts/r284_vreplay.py).
    int scoreStars() const { return scoreStars_; }
    // t204 DIPLOMACY-ON-ATTACK readbacks (gap map row 13; law in
    // diplomacy.h::applyAttackDipCost), t205-corrected INDEX IDENTITY:
    // [0x48304] is a BYTE ARRAY indexed by STAR INDEX, not one global byte —
    // 0x43afa writes byte[0x48304 + (dword[edi+2]>>16)] and t205 measured
    // dword[0x13bc5+0x60k+2]>>16 == k for every row k<50 (self-handle law;
    // the EDX arg is a STAR record, cf. 0x4b806/0x4b82c building it from the
    // ship's +0x59 star pointer). Byte value = mask of VICTIM races fired at
    // at that star while NOT at war (the -1 return path). PERMANENT for the
    // attack channel (no clear site for bits 1<<r exists; bit 0 is a SEPARATE
    // channel — a call-scoped contact-notice latch whose only clear is the
    // 0x24dd0 all-stars sweep, t206). CONSUMER LAW (t206, diplomacy.md S18):
    // victim bits feed ONLY unit-order/display (status |=0x20 at 0x41659,
    // eligibility scan result at 0x42be8) — no diplo-value or AI feed — so
    // this mirror staying unconsumed in the rewrite is FAITHFUL.
    // attackedMarks() OR-reduces the array (the t204 pin surface);
    // attackedAt(star) reads one cell.
    unsigned char attackedMarks() const {
        unsigned char m = 0;
        for (size_t i = 0; i < attacked_.size(); ++i) m |= attacked_[i];
        return m;
    }
    unsigned char attackedAt(int star) const {
        return star >= 0 && star < static_cast<int>(attacked_.size()) ? attacked_[star] : 0;
    }
    const DipPolicyState& dipStateAt(int ai) const { return dipState_[ai]; }
    // t256 pin surface (species_cause_war_hatred_ceiling_t256): set one AI's
    // attitude baseline so the SA_Hatred ceiling law is testable without
    // waiting for the oscillation model to move it.
    void setAttitudeForTest(int ai, int v) { dipState_[ai].attitude = v; }
    std::string traceLine() const;  // one-line status for playthrough logs
    // Pick a Colony-Base cell the way the original's picker does: ONE
    // worldNext() draw over the planet's NON-ROCK surface cells, barren
    // class 0 INCLUDED (picker FUN_0003875c uniform-among-legal-empty;
    // legality of class 0 for item 5 per FUN_0003830c rule order —
    // income-law.md T42, census scripts/r1_cell_choice_census.py).
    // Returns -1 only if the planet has no non-rock cell (original: the
    // picker yields 0xffff and placement silently no-ops). PUBLIC for the
    // t42 uniformity pin; consumes one worldLcg_ draw per call.
    int drawCbCell(const PlanetState& ps);
    // Rule-G neighbour test (income-law.md S13, CLOSED t43): true iff one of
    // the FOUR graph neighbours of `cell` — (row-1,x),(row+1,x),(row,x-1),
    // (row,x+1) in continuous-x coords over the runtime row-width/row-start
    // tables (verified byte-for-byte from guest RAM, kRows-anchored) — is
    // marked active. Mirrors checker FUN_0003830c @0x385b7..0x386fe
    // (FUN_0003965c row lookup + four FUN_000395c4 probes; any active word2
    // bit0 -> legal). PUBLIC for the t43 pin. sizeClass: 0..4 from
    // sizeClassFor(); unknown geometry -> false.
    static bool cellActiveNeighbour(const std::vector<char>& active,
                                    int sizeClass, int surfaceCells, int cell);
    // SurfaceCells -> runtime planet-type index (verified 1:1 across 484
    // saves: 7->0, 11->1, 23->2, 45->3, 73->4; else -1).
    static int sizeClassFor(int surfaceCells);
    // t43 built-item cell draw (income-law.md S13): ONE worldNext() over
    // EMPTY non-rock surface cells with an ACTIVE neighbour; -1 if none.
    // t203: when ps.pendingItem == 38 (Xeno dig) the set is EMPTY ROCK cells
    // instead (checker rule D 0x38533 ==-law). PUBLIC for the t43 pin;
    // mutates worldLcg_.
    int drawItemCell(const PlanetState& ps);
    // t203 FREE-TECH GRANT (FUN_00046e84 verbatim, docs/re/_wip_t203.md S1/
    // S4): uniform rng over rows not owned and != the owner's queued TARGET,
    // NO prereq gate; marks owned, never touches the target. -1 + no draw
    // when zero candidates. Mutates campaign rng_. PUBLIC for the t203 pin.
    int freeTechGrantFor(int owner, int digStar = -1);
    // tRES2-1 FUN_0x46cac: once-ever event21 (FIRST-SHIP-READY, ring topic
    // 0x15) once the owner holds restree rows 0..3 (FUN_0x46cf0's four
    // ownership dwords). Latched by firstShipNoticeDone_.
    void maybePostFirstShipNotice(int owner);
    // tRES23 THE HUMAN ABILITY FIRE (docs/re/ability-fire-tres23.md F2/F5/F7): the
    // ABILITYWIN confirm leg 0x37cad (`edx=1, call 0x43b50`) is the ONLY
    // human route to an ability body — the turn loop skips the player row
    // (0x3eb2c autoplay gate, toggle measured 0 in 317/317 saves). Gate is
    // the body's own 0x43b7c `cad > counter -> return 0 touching NOTHING`;
    // a ready fire runs the effect switch and CONSUMES THE CHARGE EVEN IF
    // THE BODY NO-OPPED (0x441c9 pre-store 0 -> exit 0x4400a stores it;
    // FreeResearch with an empty queue takes je 0x4400a, still resets).
    // Returns ready-ness (== the vendor's eax; the vendor's confirm leg
    // IGNORES it and swaps the panel to abresNN either way — ui.cpp does).
    bool fireAbilityFor(int owner);
    // FUN_0x46cf0's four ownership dwords [rec+0x47/+0x92/+0xdd/+0x128] at
    // restree stride 0x4b = ROWS 0,1,2,3 (Orbital Structures, Interplanetary
    // Exploration, Tonklin Diary, Spacetime Surfing).
    static constexpr int kFirstShipRows[4] = {0, 1, 2, 3};

private:
    // tRES23: the FUN_0x43b50 EFFECT BODY (edx==1 leg, jump table file
    // 0x43b10, cases 0x43baf..0x4418e). NO cadence gate inside — the caller
    // owns 0x43b7c (abilityPhase for the AI turn-loop fire 0x3eb3c,
    // fireAbilityFor for the human dialog fire 0x37cad).
    void abilityBodyFor(int owner);
    void pickHomeStars();
    // tSYSSCR-16: draws homeOrbit_ (one homeNext() % nplanets per owner, law
    // 0x239af); called at the end of pickHomeStars().
    void pickHomeOrbits();
    void incomeAndGrow();
    void buildPhase();
    void researchPhase();
    void expansionPhase();
    // t631-SHIPORDER: one march step per turn for every ORDERED ship
    // (orderTarget >= 0): one lane hop toward the focus per turn boundary
    // (the vendor's re-issue-per-pass law, ships.md S11 one-hop + S16 T4
    // "one sub-turn per day until the ship arrives"). Runs BEFORE
    // firstContactPhase so an arrival notifies the same turn.
    void shipOrderMarchPhase();
    void combatPhase();
    void abilityPhase();
    // t284 CONTROLLED-SYSTEMS producer (see scoreStars() above): the
    // FUN_00024f24 tail — clear lane marks, seed from home presence, flood.
    void recomputeScoreStars();
    void floodControlled(int star, std::vector<char>& laneDone,
                         unsigned allowedMask, int& count) const;
    // OQ-026: per-turn receive-leg sweep (cited shape 0x55f6e EBX=-1 inside
    // the per-race event loop, party-1 = current player row [0x7458e]; ships
    // .md S23 L6). One-shot per empire pair: fires the first turn a starlane
    // joins a star the player holds to a star that empire holds
    // [documented default site — the rewrite has no per-race event loop].
    void visibilityPhase();
    // tAI-DIPFIX-R2 (§23.5 leg 4, §20.3): seed dipState_[ai].attitude :=
    // START_ATTITUDE at the 0->1 contact transition. Called at ALL THREE
    // contact writers (firstContactPhase leg A 0x45f13 site, leg B 0x461a8
    // site, visibilityPhase receive leg) — the tFIRSTCONTACT P6 pin proved
    // arrival-based contact sets contacted_ OUTSIDE visibilityPhase, so
    // seeding only there leaves cells evaluated at att 0 < DW = instant war.
    void seedContactAttitude(int ai);
    // tFIRSTCONTACT (D34): the vendor's arrival-notification EMITTER. Cited law
    // docs/re/_wip_tFIRSTCONTACT.md S8 (dispatch 0x4a8c2..0x4a937 fires ONLY at
    // the lane-progress==endpoint point; bodies 0x45e48 my-ship / 0x46144
    // alien-in-my-sight; notice selection 0x46098..0x460fb; star latch
    // [star]+0x48304 bit 0, only cleared by the scenario sweep 0x24e39).
    // Runs right after expansionPhase, where a claim names who moved.
    void firstContactPhase();
    void diplomacyPhase();
    int attackScore(int owner) const;
    int defenseScore(int owner, int star) const;
    void setWar(int a, int b, bool on);
    Victory checkVictory() const;
    int itemId(const std::string& name) const;  // by NAME (verified rows), not index
    // Species-ability hooks (docs/re/abilities.md §2-§3).
    bool lanePassable(int owner, int target) const;  // SA_BlockStarLanes
    int popCapFor(int star) const;                 // +0x4a seed law (S10)
    // Stored-channel helpers (income-law.md S6 recalc): compressed IND /
    // raw RES of one star, Hyperpower(12)/Internet(14) first-occurrence
    // doubling per S6. needClassFor: FUN_0003fec4 need-class law (S9 t28).
    int storedIndFor(int star) const;
    int storedResFor(int star) const;
    int storedProsFor(int star) const;
    // World-generation LCG continuation (banked FUN_0007824f law; state
    // seeded := cfg.seed at construction [injected-state inferred]). ONE
    // stream serves the terrain draw, the t40 home-CB placement, AND the
    // t41 colonised-planet CB grant — it NEVER touches campaign rng_
    // (REFUTED-ROUTES RNG discipline: the campaign stream must stay put so
    // combat/expansion timelines remain reproducible).
    int worldNext();
    int homeNext();  // t295 home-draw stream (same FUN_0x7824f form, homeLcg_)
    // Seed a freshly-claimed planet: pop := 2 [verified S6e] + exactly one
    // Colony Base via drawCbCell (t41 law, scripts/r1_colony_items.py:
    // 2720/2720 owned records corpus-wide carry an ACTIVE Colony Base; the
    // 2 same-world in-run colonisation observations both show CB-only,
    // pop 2, cap == seed+2 exact). Original paths producing that state
    // (t42 raw disasm): EVENT handler FUN_0003aa0a @0x3b0bd..0x3b0d1 =
    // activator FUN_00038840 mode 0 with the CARGO slot record (+0xae),
    // legality gated at @0x3afed; and FUN_00041d64..0x41d7b = POP:=2 +
    // PICKER FUN_00038818 (uniform among legal empties). The cargo-slot
    // chooser upstream of +0xae is not yet recovered [open]; the rewrite
    // uses the picker draw for arrivals (observed arrival ranks 4 and 40
    // are consistent with it; income-law.md T42).
    void seedColonyBaseColony(int star);
    // Shared raw-channel accumulator triple {IND, PROS, RES} under the
    // battery law (income-law.md T35 gating + T36b placement): k-th surface
    // item sits on surface cell k (first-empty-slot verified 17980/18620
    // contiguous; items on barren at terrain rate 263/892 vs 31.6%),
    // class-cell +1 bonus only when the item's own channel field != 0.
    // Orbital items read ring classes (always 1 -> never bonus-eligible).
    struct ChannelAcc {
        int ind = 0, pros = 0, res = 0;
        bool dblI = false, dblP = false, dblR = false;
    };
    ChannelAcc channelAccFor(int star) const;
    // +0x4a analog (income-law.md S10): clamp(0..100, capBase + MPOP sum,
    // items flags&4 and Colony Base excluded).
    int storedCapFor(int star) const;
    int needClassFor(int star) const;

    CampaignConfig cfg_;
    Galaxy galaxy_;
    const ResearchTree* tree_;
    const std::vector<PlanetItem>* items_;
    const std::vector<Gizmo>* gizmos_ = nullptr;  // combat strength inputs (OQ-010)
    std::vector<DipFile> aiDip_;  // aiDip_[i] drives owner i+1
    std::mt19937 rng_;
    // World-generation LCG state (banked FUN_0007824f law, see worldNext()).
    uint32_t worldLcg_ = 0;
    // t295 home-draw stream (same FUN_0x7824f form, isolated state; see
    // pickHomeStars). Seeded from cfg.seed at construction.
    uint32_t homeLcg_ = 0;
    // tSYSSCR-18: isolated per-ORBIT terrain draw stream (same FUN_0x7824f
    // form; seeded cfg.seed ^ 0xc012u). The vendor draws size%5/row%11 PER
    // PLANET RECORD (0x23a86/0x23a97 inside the star sub-loop); the port's
    // worldLcg_ keeps the t29b one-planet-per-star shape (gate 3l byte
    // identity), so the per-record draws run on THIS stream — draw LAW
    // ported, stream position named non-port (t295 precedent).
    uint32_t colonLcg_ = 0;
    int colonNext();
    // tSYSSCR-21 ROSTER LAW result: owner -> specnum, built in the ctor by
    // speciesRosterDraw (a PURE fn on its own isolated LCG state seeded
    // cfg.seed ^ kRosterStreamSalt — no member stream, worldLcg_/rng_
    // untouched; see the declaration's law block).
    std::vector<int> specOf_;

    std::vector<int> owner_;                   // per star
    std::vector<PlanetState> planets_;         // per star (only owned stars use it)
    std::vector<std::vector<bool>> ownedTech;  // per owner, indexed by Tech id
    // tSYSSCR-12 S6: the rec+0x4b SEEN byte analog (research.md S18 F2/F3).
    // Set WITH ownedTech at the THREE completion/grant writers (0x46c4d+
    // 0x46c5d, 0x46f55+0x46f64, and the FreeResearch completion tail),
    // NEVER by StealResearch (0x43f3c writes rec+0x4a only — census: the
    // steal-gate holders are the only B<A exceptions). Cleared for the
    // LOCAL race only on the research-window HIDE message (msg 2 arm
    // 0x47721..0x4776a; _wip_tSYSSCR12 F1b) — the UI loop fires that edge.
    std::vector<std::vector<bool>> seenTech;
    std::vector<double> res;                   // research stockpile per owner
    std::vector<double> ind_;                  // per-turn industry budget (buildPhase)
    std::vector<int> queuedTech;               // per owner, Tech id or -1
    std::vector<double> techProgress;          // per owner
    // t408: the stockpile the LAST researchPhase contributed per owner (the
    // ETA denominator; written next to techProgress, never read by the sim).
    std::vector<double> techRate_;
    bool dbgRes_ = false;  // tRS-V2w instrument flag (setDbgRes)
    // tRESEARCH-EVENT (D38 item 5): the DAT_0x764ae analog (0 = SELF-MANAGED
    // = false here; the picker runs for the player row only when true).
    // MEASURED default 0 in the shipped scenario (bank-t1086-preplay/50.sav).
    bool autoResearch_ = false;
    std::vector<ShipInTransit> fleet_;
    // tSHIP-ORBIT: kind-3 analog records (orbiting a planet; the vendor's
    // +0x59 parent pointer maps to orbitStar). fleet_ holds ONLY kind-4/5
    // analogs so the system-list filter 0x1d6bb holds by construction.
    std::vector<ShipInTransit> orbiters_;
    // t365 ENGINE FLIP: the per-ship engine (combatPhase owns its boundary
    // steps; docs/re/campaign_fleet_bridge doc header). Lazily constructed;
    // destructor out-of-line (incomplete type in this header).
    std::unique_ptr<CampaignFleetBridge> fleetSim_;
    std::vector<DipPolicyState> dipState_;     // per AI owner
    // War table (symmetric bits, owner x owner) + capture fortify counter
    // per star. Model + constants: docs/re/turnloop.md §5 [inferred].
    std::vector<int> homeStar_;                   // per owner, fixed pickHomeStars id
    // tSYSSCR-16: per-owner home ORBIT index (0-based) drawn by
    // pickHomeOrbits() right after homeStar_ is fixed (law 0x239af).
    std::vector<int> homeOrbit_;
    // tSYSSCR-18: per-star colonisation argmax orbit (0 for home stars, where
    // the drawn homeOrbit_ owns the record) + the per-orbit terrain counts
    // the argmax consumed. Seeded once at construction (seedColonisationOrbits).
    mutable std::vector<int> colonOrbit_;
    mutable std::vector<char> colonOrbitSet_;
    std::vector<std::vector<OrbitTerrain>> colonTerrain_;
    void seedColonisationOrbits();
    // tSYS2-PLANET-ART: per-orbit ART SELECTOR pair (row<<8 | size) for EVERY
    // star (home stars included — the vendor draws art for every planet
    // record, 0x1d4cf runs for all of them). Drawn per record on the isolated
    // orbitArtLcg_ stream (rng%5 size @0x23a86 THEN rng%11 row @0x23a97, the
    // order the sub-loop 0x23a2a..0x23a97 shows); the HOME orbit's entry is
    // OVERWRITTEN with the PlanetState pair WITHOUT consuming draws (0x23ab4..
    // 0x23af1 override, tPL-D1). orbitArtRecord decodes + domain-checks.
    std::vector<std::vector<int>> orbitArt_;
    uint32_t orbitArtLcg_ = 0;
    int orbitArtNext();
    void seedOrbitArt();
    // tQ11-SHIPARM-PORT ARRIVAL PLACEMENT (docs/re/_wip_tQ11SHIPARMPORT.md
    // W2/W5): the vendor's placement tail FUN_00021f58 0x21f77..0x2202f
    // (runtime-decoded, the tNOTATION-1 decode in _wip_tQ11SHIPARMPORT_jittersign)
    // seeds the record's +0x9e triple on the state->4 arrival leg:
    //   X := q(endpoint.x + LCG()%200)   (0x21feb call 0x7824f, 0x21ff7
    //                                     `sar edx,0x1f` + `idiv ebx=0xc8` ->
    //                                     NON-NEGATIVE remainder, W2)
    //   Y := q(endpoint.y - 200.0)       (0x21fe1 fadd [0x242aee] = -200.0
    //                                     EXACT applied to the endpoint's y
    //                                     FIRST (0x21fdd fld [esp+4] is the
    //                                     endpoint y copied in at 0x21f9f),
    //                                     then the draws add on X and Z)
    //   Z := q(endpoint.z + LCG()%200)   (same idiv leg, second draw)
    //   then 0x2202a call 0x49aa8 (the S68 quantizer, q = ties-away-from-zero
    //     snap to 32) and 0x2202f BYTE[+0x58] := 4.
    // THE ENDPOINT TRIPLE'S FRAME IS NOW MEASURED (tP10-SHIPORDER-F F2b/F3,
    // docs/re/_wip_tP10SHIPORDERF.md — this REPLACES the W4(a) "UNMEASURED,
    // seed at the star origin" placeholder): the lane record's cached pair
    // lane+0x08/+0x14 is the SYSTEM-VIEW STUB VECTOR pair +-T in the field
    // frame (|T| = 25/22*|starB-starA| + 2000 re-verified 0.1-unit exact on
    // bank-t261-t1255 lanes; parallel to the star delta within 0.5 units;
    // 20/20 endpoint keying), and the exit-end selector is the ship's
    // state-5 y flag (caller 0x43ecc `test [ship+0xa2],0x7fffffff`: y!=0 ->
    // [lane+0x00] end -> seed triple [lane+0x08]; y==0 -> the other end).
    // The endpoint the ship exits AT is the one whose stub points AWAY from
    // it, i.e. the seed anchor = unit(src - dst) * (25/22*d + 2000) — the
    // destination star's lane MOUTH pointing back toward the star it came
    // from (F4). Port axes: (x,y) strategic plane, z = height
    // (tP10LANEFRAME F1: the system-view height axis is the vendor's y = the
    // port's z); the seed's -200 y-offset applies to the HEIGHT axis (the
    // port's z), matching the stub's height component.
    // Isolated stream shipPosLcg_ (same FUN_0007824f form, seeded
    // cfg.seed ^ 0x9e51u — salt named non-port, colonLcg_ precedent): the
    // draw SHAPE (%200 twice through the LCG, z-draw first per the
    // 0x21feb-before-0x2200c instruction order) is the ported law; the
    // stream position is not a vendor claim.
    // Degenerate (no lane / same star): the vendor's caller 0x43ed4 tests
    // the y flag against the lane it holds; a port ship with no lane hop has
    // no mouth, and seeds at the ORIGIN + jitter (the old default, kept as
    // the degenerate branch — named, not claimed as vendor law).
    uint32_t shipPosLcg_ = 0;
    int shipPosNext();
    // tP10-SHIPORDER-G: the orbit-slot azimuth stream (seedOrbitSlotPos is
    // the SOLE consumer). ISOLATED from shipPosLcg_ so the arrival-seed
    // stream position and its pins are untouched; same FUN_0007824f form;
    // salt is a named non-port (colonLcg_ precedent).
    uint32_t orbitPosLcg_ = 0;

  public:
    // Test-visible (setFleetForTest precedent): the arrival placement seed,
    // lane-mouth form (src/dst star indices; -1/-1 = the degenerate origin
    // branch). tP10-SHIPORDER-F.
    void seedShipFieldPos(ShipInTransit& sh, int srcStar = -1,
                          int dstStar = -1);

    // tP10-SHIPORDER-G (docs/re/_wip_tP10SHIPORDERG.md F1-F5): the ORBIT-SLOT
    // seed. The census (420/420 + 309/309 kind-3 rows across the banked-save
    // corpus) measures every ORBITING ship's record triple at y == 0 EXACT,
    // x/z 32-aligned, at a RADIUS FROM THE STAR equal to its parent planet's
    // field radius (|r_ship - r_planet| <= 10.5 units = the 32-grid
    // quantisation residual), at a per-SHIP azimuth (F5: deltas vs the
    // planet's own azimuth span the full circle, not a fixed offset). The
    // triple is STABLE across turns (0/128 keys drift). Leave-orbit 0x22127
    // writes kind + parent ONLY, so the triple a just-launched ship shows IS
    // this orbit-slot stamp — the playtest-10 item-5 complaint was the
    // MISSING ENTRY SEED. The stamping write site is TRIGGER: UNKNOWN (full
    // disp32 scan of the code span finds no float store to +0x9e/+0xa2/+0xa6
    // on the build-completion or leave-orbit paths); the ported LAW is the
    // invariant, and the azimuth draw is the port's own isolated stream
    // (named non-port, colonLcg_ precedent). Radius/azimuth source: the
    // parent planet's Planet::fx/fz (tQ11-PLANETPOS measured table).
    void seedOrbitSlotPos(ShipInTransit& sh, int star, int planetIndex);

  private:
    std::vector<char> war_;
    // t204: attacked-mark array analog of [0x48304] — t205 CORRECTED the
    // index identity: one byte PER STAR (0x43afa writes
    // byte[0x48304 + (dword[edi+2]>>16)], dword[star_record+2]>>16 == the
    // row's OWN star index, measured k<50 20/20 saves), value = mask of
    // victim races fired at at that star while NOT at war. PERMANENT for the
    // attack channel (no clear site for 1<<r bits; bit 0 has an unrelated
    // set/clear pair 0x24e39/0x24e84). docs/re/_wip_t205.md S2/S4.
    std::vector<unsigned char> attacked_;
    std::vector<int> fortify_;
    // tD34 (D33-L1 CAPTURE LAW, docs/re/_wip_tD34.md S2): per-owner
    // invasion-module stockpile — the aggregate analogue of the cidx-0x49
    // slots the vendor resolver counts on the CARRIER record
    // (FUN_0003a174 0x3a2a2..0x3a2c5). Zero at scenario init: an empire can
    // only take a star once it has researched the Invasion Module row
    // (gizmos.txt resReq 8) AND built ships (producer gate below).
    std::vector<int> invModules_;
    // Species abilities (docs/re/abilities.md): ability_[o] = owner o's SA_
    // (Unknown = none); charge_[o] is the MEASURED count-up counter (original
    // row+0x19e, aicode.md §6.4): +1 per abilityPhase, fires the body iff it
    // equals abilityChargeTurns() exactly, resets to 0 on fire. Transient
    // per-activation flags:
    // doublePower_[o] (attack x2 this combat), invincible_[s] (star shield),
    // laneBlock_[s] (star whose lanes are blocked this combat).
    std::vector<SpeciesAbility> ability_;
    std::vector<int> charge_;
    std::vector<char> doublePower_, sapActive_, invincible_, laneBlock_;
    // tP10-LANEBLOCK-PORT: the [lane+0x23] BIT 1 analog, one byte per galaxy
    // lane (the vendor lane-record byte's blocked bit; bit 0 connector is
    // Lane::connector in mapgen). WRITERS (all three, byte-census-complete
    // docs/re/_wip_tP10LANEBLOCKPORT.md F3): SET 0x4cc0e (Lane Blocker cidx
    // 0x20 commit), CLEAR 0x4cbfd (cat-0 weapon level>1 commit), map-gen
    // bit-0 (lane build, not this vector). CONSUMER: the hop gate
    // laneHopFrom (the vendor's arrival-admission deny 0x49a21 `test
    // [lane+0x23],2; jne -> DENIED`, ported at hop granularity — the port
    // marches one hop/turn so admission and entry coincide); the 0x41b42
    // arm-instead-of-hop issuer leg is NAMED UNPORTED (F6). Sticky until a
    // level>1 sweep (no per-turn clear exists: the census found no other
    // writer). Shipsim mirror: SimLane::closed (same vendor byte, deny
    // pinned test_shipsim_t363).
    std::vector<char> laneClosed_;
    std::vector<int> fleetDamage_;  // per owner: accumulated hull damage (SA_DoubleHull / SA_HealShips / SA_SapAlienPower)
    // OQ-026 visibility state (docs/re/ships.md S23). Masks are OR-only
    // (sticky law, S23 L5): laneVis_ per galaxy lane (rec+0x20 analog),
    // starLaneVis_ / starSelVis_ per star (obj +0x16 / +0x17 analogs — two
    // separate vectors because t193's mid-game census censuses the twin
    // bytes with DIFFERENT distributions {1:160,6:180,...} vs {1:260,6:240,...},
    // so they are not one value). Seeded at construction: an empire sees
    // every lane incident to a star it owns and both bits of its own stars
    // (t192 new-game witness "race r's list == EXACTLY {mask==1<<r}" + t193
    // re-read "the per-race list is the race's OWN claimed lanes"; the init
    // PATH that writes the first 1<<r bits is not among the cited writers ->
    // [documented default]). SA_KnowStarLanes ORs its bit into every lane
    // (help.txt L2295 through the only consumer surface t194 proved exists);
    // SA_KnowHomeWorlds ORs its bit into both bytes of every ALIEN HOME star
    // (L1783 "see all alien home stars"). Separate draw stream visLcg_ — the
    // campaign rng_ must stay untouched (REFUTED-ROUTES RNG discipline) and
    // the terrain worldLcg_ is reserved for world-gen laws.
    std::vector<int> laneVis_;
    std::vector<char> starLaneVis_, starSelVis_;
    uint32_t visLcg_ = 0;
    int visNext();  // same FUN_0007824f form as worldNext(), own stream
    void seedVisibility();
    bool contactSeen(int a, int b) const;  // colony-star adjacency (share trigger)
    std::vector<char> contacted_;          // owner x owner: receive-leg fired
    // tFIRSTCONTACT: the port's per-STAR notice latch, the [star]+0x48304 bit-0
    // analog (gate 0x45e9b / set 0x4611c/0x4623e; only the scenario sweep
    // 0x24e39 clears it — see firstContactPhase).
    std::vector<char> noticeStar_;
    // tEVENTS-1: one-shot gate for the event25 LAB tutorial line (vendor
    // 0x390c7 u16[0x76492+2*player]==0xffff "no lab yet" slot, cleared on
    // first fire).
    char labNoticeSeen_ = 0;
    // tRES2-1: mirror of the vendor's once-ever latch dword at state+0x1d6e
    // (test 0x46cb2, set 0xffffffff at 0x46cdf) for the event21 first-ship
    // notice. Vendor latches GLOBALLY (one dword, not per-race) and the post
    // is player-gated, so one flag is faithful.
    char firstShipNoticeDone_ = 0;
    int Nowner_ = 0;
    int turn_ = 0;
    // t284: DAT_000482fb analog ("STARS CONTROLLED"). 0 at construction/load
    // (the value is DERIVED state, never restored — t283 watchpoint + S10 #2),
    // recomputed by recomputeScoreStars() at the END of every advance().
    int scoreStars_ = 0;
    Victory victory_ = Victory::None;
    std::vector<CampaignEvent> events_;
    // tP9-EVQREPLAY: the vendor notice ring's port stand-in (see the
    // noticeQueue() accessor). Campaign lifetime, NOT UI-loop lifetime:
    // the eject-to-title leg must keep undisplayed notices queued (vendor
    // ring survives eject, docs/re/_wip_tP9EVQREPLAY.md F2) while a LOAD
    // starts from an EMPTY ring (F5: 100/100 banked saves carry cursors
    // 0/0). NEVER serialised — the vendor's own saves carry no pending
    // notices, and the watermark is derived at load from events_.size().
    std::vector<CampaignEvent> noticeQueue_;
    size_t noticeSeen_ = 0;
};

}  // namespace ascend::game
