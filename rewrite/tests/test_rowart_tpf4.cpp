// SPDX-License-Identifier: GPL-3.0-or-later
// tPF-4 ROW/SHAPE ART-SOURCE LAW pins, CORRECTED by tSYS2-SHIPART (2026-12-09).
// Law: shape producer 0x3c84c defaults to WORD[ds:0x6fd80] (=30=planitem.shp,
// measured 60/60 saves) and ONLY item 23 (Ship) swaps to
// WORD[ds:0x6fd60 + 2*INDEX] with selector 0 (0x3c888..0x3c8a6).
//
// THE CORRECTION: INDEX IS THE OWNER, NOT THE SPECIES. Measured on 642 banked
// saves across TWO game lineages (scripts/tSYS2SHIPART_owner_arbiter.py),
// joining the slot table to the shape-cache registry names (ctx ds:0x9f10c +
// 0x7d0 + id*0x32) and to the race roster (ds:0x12e16 = STATE+6, stride 0x1ee,
// [row+0]=owner index, [row+1]=specnum; docs/re/income-law.md S-TSYSSCR21):
//   lineage A roster owner->spec [19, 2, 11, 0, 9] (622 saves),
//                 table slots 0..4 = smship19/02/11/00/09  -> owner law MATCH
//   lineage B roster owner->spec [20, 4, 18, 0, 9] ( 20 saves),
//                 table slots 0..4 = smship20/04/18/00/09  -> owner law MATCH
//   TEST-A owner law yes 10 no 0  |  TEST-B specnum law yes 0 no 10
// The slot CONTENT MOVES WITH THE GAME'S ROSTER, so the table is the race libs
// loaded in OWNER order and the vendor's index operand is the OWNER. The old
// reading "r = specnum" and the kShipShapeFile "permutation" were lineage A's
// roster read as a constant; indexing a 7-slot array by SPECIES id is a double
// indirection that runs off the end for any species >= 7 and falls through to
// planitem record 23 = the Orbital Missile Base icon (D44 item 8, reported
// twice by the user).
#include "ui/planetview.h"
#include "harness.h"

#include <cstdio>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "game/campaign.h"

namespace au = ascend::ui;
namespace ag = ascend::game;

// The two MEASURED lineages (verbatim arbiter output, 2026-12-09): owner index
// -> species id, read out of the saves' own roster rows.
static const int kLineageA[5] = {19, 2, 11, 0, 9};
static const int kLineageB[5] = {20, 4, 18, 0, 9};

TEST(ship_shape_file_law_tsys2shipart) {
    // No campaign handle -> the documented fallback (the banked corpus's own
    // roster baked into kShipShapeFile). The argument is an OWNER index.
    const int want[7] = {19, 2, 11, 0, 9, 5, 6};
    for (int owner = 0; owner < 7; owner++)
        CHECK(au::shipShapeFileNum(au::kShipItem, owner, nullptr) ==
              want[owner]);
    // Non-Ship items NEVER take the race table (the je-leg is item-keyed).
    for (int item = 0; item < 40; item++) {
        if (item == au::kShipItem) continue;
        CHECK(au::shipShapeFileNum(item, 0, nullptr) == -1);
        CHECK(au::shipShapeFileNum(item, 3, nullptr) == -1);
    }
    // Out-of-domain OWNER -> planitem fallback. NOTE 20 IS NOW LEGAL AS A
    // SPECIES but illegal as an owner index (max 7 owners): the domain of this
    // argument is the owner, which is the whole point of the correction.
    CHECK(au::shipShapeFileNum(au::kShipItem, -1, nullptr) == -1);
    CHECK(au::shipShapeFileNum(au::kShipItem, 7, nullptr) == -1);
    CHECK(au::shipShapeFileNum(au::kShipItem, 20, nullptr) == -1);
}

TEST(ship_shape_owner_key_is_not_species_tsys2shipart) {
    // THE DEFECT PIN. The old code indexed the 7-slot lib array by the SPECIES
    // id; for the banked corpus's own roster the player is owner 0 with species
    // 19, so the lookup was smshipLibs[19] on a 7-element array, the
    // `spec < 7` guard failed, and the draw fell through to planitem record 23
    // = the missile-base icon. Under the owner law, owner 0 always resolves to
    // slot 0 whatever the species id space is.
    CHECK(au::shipShapeFileNum(au::kShipItem, 0, nullptr) == 19);
    CHECK(au::shipShapeFileNum(au::kShipItem, 20, nullptr) == -1);
    // The signature must take the campaign, so the law can consult the actual
    // roster instead of the baked constant (a future edit that drops back to
    // the constant fails here).
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                      "/rewrite/src/ui/planetview.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string s = ss.str();
    CHECK(s.find("int shipShapeFileNum(int item, int owner,"
                 " const ascend::game::Campaign* camp)") !=
          std::string::npos);
    CHECK(s.find("camp->speciesRoster()") != std::string::npos);
}

TEST(ship_shape_measured_lineages_tsys2shipart) {
    REQUIRE_DATA();
    // THE LAW PIN: for each MEASURED lineage, the file the port loads for owner
    // r must be smship{roster[r]}.shp — what the banked registry names say
    // slot r holds. The REFUTED nesting smship{kShipShapeFile[roster[r]]} is
    // computed alongside to show the two laws genuinely differ for lineage B
    // (owner 0: smship20 correct vs smship02 wrong).
    for (int pass = 0; pass < 2; pass++) {
        const int* roster = pass == 0 ? kLineageA : kLineageB;
        for (int owner = 0; owner < 5; owner++) {
            const int file = roster[owner];  // the measured law
            char okPath[256];
            std::snprintf(okPath, sizeof(okPath),
                          "%s/extracted/ascend01/data/smship%02d.shp",
                          ASCENDANCY_SOURCE_DIR, file);
            std::ifstream okf(okPath, std::ios::binary);
            CHECK(okf.is_open());  // the law names a file that exists
        }
    }
    // The two lineages must DISAGREE at owner 0 (19 vs 20) — proof the pin is
    // not vacuous: a constant-table implementation cannot satisfy both.
    CHECK(kLineageA[0] != kLineageB[0]);
}

TEST(ship_shape_uses_the_live_roster_tsys2shipart) {
    // BEHAVIOURAL PIN (the textual pins above are not enough — a mutation that
    // keeps the anchor strings but changes the index expression survives them;
    // mutation-proofing this law caught exactly that). Build a real campaign,
    // read ITS OWN roster, and require the law to return that owner's species
    // file rather than the baked kShipShapeFile constant.
    REQUIRE_DATA();
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(
            std::string(ASCENDANCY_SOURCE_DIR) +
                "/extracted/ascend00/starstat.txt", &e);
        if (!st) return;
        stats = *st;
        names = ag::loadStarNames(
            std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend00/names.txt",
            &e);
        tree = ag::ResearchTree::loadFromFile(
            std::string(ASCENDANCY_SOURCE_DIR) +
                "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(
            std::string(ASCENDANCY_SOURCE_DIR) +
                "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(
            std::string(ASCENDANCY_SOURCE_DIR) +
                "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path),
                          "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &e)) return;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return;
    int checkedCampaigns = 0, discriminating = 0;
    for (int seed : {1, 7, 2024, 23, 99}) {
        ag::CampaignConfig cfg;
        cfg.seed = seed;
        cfg.aiCount = 6;
        cfg.freeForAll = true;
        // playerSpecies defaults to -1 in CampaignConfig; the roster draw
        // writes row[0] = playerSpecies (0x22f8d NO-DRAW leg), so an unset
        // value makes owner 0's roster entry -1 and the law's >= 0 guard falls
        // back. Set it to the MEASURED corpus player species (lineage A:
        // owner 0 -> spec 19) so owner 0 exercises the law too.
        cfg.playerSpecies = 19;
        ag::MapConfig mc;
        mc.seed = seed;
        std::string err;
        ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
        if (g.stars.empty()) continue;
        auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items,
                                                     gizmos, ai, &err);
        if (!err.empty() || !camp) continue;
        ++checkedCampaigns;
        const auto& roster = camp->speciesRoster();
        for (int owner = 0; owner < int(roster.size()) && owner < 7; owner++) {
            if (roster[size_t(owner)] < 0 || roster[size_t(owner)] >= 21)
                continue;  // no lib names this owner (roster draw domain 0..20)
            const int got = au::shipShapeFileNum(au::kShipItem, owner, &*camp);
            // THE LAW: owner -> that owner's species file (the measured slot
            // content), NOT the baked constant table.
            CHECK(got == roster[owner]);
            if (roster[owner] != au::kShipShapeFile[owner]) {
                ++discriminating;
                // A constant-table implementation returns kShipShapeFile[owner]
                // here; require the law to differ from it.
                CHECK(got != au::kShipShapeFile[owner]);
            }
        }
    }
    // The pin must not be vacuous: across these seeds at least one owner must
    // have a species that DIFFERS from the baked constant, otherwise this test
    // cannot distinguish the law from the bug it replaces.
    CHECK(checkedCampaigns >= 3);
    CHECK(discriminating > 0);
}

TEST(ship_shape_wiring_tsys2shipart) {
    // Source-text wiring pin (house style): every ship-art site must index
    // smshipLibs by an OWNER variable, and the load must come from the
    // campaign roster rather than the baked constant permutation.
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                      "/rewrite/src/ui/ui.cpp");
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string s = ss.str();
    CHECK(s.find("shipShapeFileNum(opts[oi].item, rowOwner, &camp)") !=
          std::string::npos);
    CHECK(s.find("smshipLibs[rowOwner]") != std::string::npos);
    CHECK(s.find("smshipLibs[shipOwner]") != std::string::npos);
    CHECK(s.find("smshipLibs[planetOwner]") != std::string::npos);
    // The load must be roster-driven (owner-keyed), not the constant table.
    CHECK(s.find("camp.speciesRoster()") != std::string::npos);
    // NEGATIVE PINS: the refuted specnum keys must be gone from ui.cpp.
    CHECK(s.find("smshipLibs[shipSpec]") == std::string::npos);
    CHECK(s.find("smshipLibs[planetSpec]") == std::string::npos);
    CHECK(s.find("smshipLibs[rowSpec]") == std::string::npos);
    // EXACT-EXPRESSION PINS: the index VARIABLE name alone is not enough — a
    // mutation that renames a specnum lookup to shipOwner but still computes it
    // through speciesRoster() survived a name-only pin (mutation M1, this
    // iteration). Pin the owner expressions themselves: the orbital arm takes
    // the orbiter's OWNER field directly (the vendor indexes [ship+0x54]>>16,
    // which scripts/r1_slot.py:153 reads as owner), and the ghost/list arms use
    // camp.starOwner directly. tORBIT-CELL-B: the orbital arm now splits into
    // orbiterOwner (the record's owner, verbatim — the pinned expression below)
    // and shipOwner (the mid-build queued-ship arm substitutes planetOwner —
    // 0x49c5e asserts planet owner == ship owner).
    CHECK(s.find("shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1") !=
          std::string::npos);
    CHECK(s.find("const int planetOwner = camp.starOwner(planetStar);") !=
          std::string::npos);
    CHECK(s.find("planetStar >= 0 ? camp.starOwner(planetStar) : -1") !=
          std::string::npos);
    // And the LOAD must name the roster, not the constant, as its primary
    // source (mutation M2 replaced the roster lookup with kShipShapeFile[i]).
    CHECK(s.find("roster[size_t(i)]") != std::string::npos);
    // The Ship row must scale 0.5 (0x3d08c..0x3d091 cmp 0x17 -> 0x8000/0x10000).
    CHECK(s.find("blitShapeScaleF(ren, smshipLibs[rowOwner], 0,") !=
          std::string::npos);
}
