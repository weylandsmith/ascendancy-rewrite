// SPDX-License-Identifier: GPL-3.0-or-later
// t631-PLANETNAME — the "Advanced Chemistry shows Fertilization Plant" pin.
//
// USER REPORT (scratchpad/t631-build-notes.txt, Planet Screen note 7, playtest
// 2026-12-13): "After I researched Advanced Chemistry, the available structures
// list when selecting a project incorrectly displays 'Fertilization Plant',
// where it should be 'Artificial Hydroponifer'."
//
// WHAT THE MEASUREMENTS SAY (this iteration — the reported substitution does
// NOT reproduce on the current tree, and the reason it cannot is byte-cited):
//
//  1. The vendor's LIVE item table (save-bank-20261213/41.sav, Memory member
//     base 0x2b5ec8 == guest-phys 0x242000+0x73e40, stride 0x28 — the OQ-014
//     record map) holds item 7 = "Artificial Hydroponifer" REQUIRES 10 and
//     item 13 = "Fertilization Plant" REQUIRES 52. The port's loadPlanItems
//     parse reproduces the live table byte-for-byte for all 39 rows (probe
//     rewrite/tests/probe_t631planname.cpp: name + REQUIRES byte identical at
//     every index; record 39 is the 0xffffffff terminator).
//
//  2. The vendor's LIVE restree (same save, count word 66 at guest-phys
//     0x242000+0x74744, row names at +0x74746 stride 75) has row 10 =
//     "Advanced Chemistry" and row 52 = "Ecosphere Phase Control". So the
//     REQUIRES byte of the item the user names as WRONG (13) gates on Ecosphere
//     Phase Control, NOT on Advanced Chemistry. Researching Advanced Chemistry
//     can only ever unlock item 7 — the CORRECT item — in both the vendor and
//     the port.
//
//  3. The vendor's list-fill REQUIRES leg (checker 0x3830c at 0x3835d..0x383ad,
//     re-read this iteration off work/ascend_restored.bin) is
//         req = byte[0x73e45 + item*0x28]
//         if req != 0xff:  accept only if WORD[0x74744] > req
//                          AND (dword[0x7478b + req*0x4b] >> 0x18) & (1<<race)
//     i.e. req indexes the RESEARCH table (stride 0x4b), the item index indexes
//     the ITEM table (stride 0x28). The port's requiresAvailable()
//     (economy.h:49) is the same predicate: req==255 pass, else req<techCount
//     && owned[req]. No index confusion is possible in either.
//
//  4. The port's list membership projectOptionsFor() (ui/planetview.cpp, the
//     0x3b6f3 fill loop) with row 10 granted yields item 7 and NOT item 13 —
//     pinned below.
//
// CONCLUSION (honest negative, row kept OPEN): there is no code path in the
// current tree that can name item 13 in the Advanced Chemistry slot. The
// report predates no code change to the two files that could produce it
// (loadPlanItems unchanged since 5dc80186; the projectOptionsFor name source
// unchanged since d521e38e), so it is either a stale build the user was
// playing or a misread of a list that legitimately showed Hydroponifer plus
// other newly-unlocked rows. What this iteration KILLS is the "name-index
// offset" hypothesis class: the name<->index map is byte-identical to the
// vendor's live table, so any future recurrence must be a gate/state bug, not
// a table bug. This pin is the regression fence for exactly that.
#include "ui/planetview.h"

#include <cstdio>
#include <memory>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

inline const std::string& kRepoDir() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign() {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepoDir() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepoDir() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepoDir() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepoDir() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepoDir() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepoDir().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty() && !tree.all().empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int firstPlayerStar(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return s.id;
    return -1;
}

// The list membership for the player's home planet with free population pinned
// high so LEG-B (the free-pop leg 0x383b3) never filters a row — membership is
// then governed ONLY by LEG-A REQUIRES, which is what the report is about.
std::vector<au::ProjectOption> listWith(ag::Campaign& c, int star) {
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.pendingItem = -1;
    ps.items.clear();
    ps.itemCells.clear();
    ps.pop = 60;
    return au::projectOptionsFor(c, star, -1);
}

bool has(const std::vector<au::ProjectOption>& v, int item) {
    for (const auto& o : v)
        if (o.item == item) return true;
    return false;
}

// P1 — the table itself: item 7 is Artificial Hydroponifer (REQUIRES restree
// row 10 = Advanced Chemistry) and item 13 is Fertilization Plant (REQUIRES
// row 52 = Ecosphere Phase Control), byte-for-byte the vendor live table.
TEST(item_table_names_and_requires_match_the_vendor_live_table_t631planetname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const auto* i7 = c.planetItem(7);
    const auto* i13 = c.planetItem(13);
    CHECK(i7 != nullptr);
    CHECK(i13 != nullptr);
    if (!i7 || !i13) return;
    CHECK(i7->name == "Artificial Hydroponifer");
    CHECK(i13->name == "Fertilization Plant");
    // REQUIRES byte indexes the RESEARCH table (checker 0x3835d reads
    // byte[0x73e45+item*0x28], then indexes 0x7478b+req*0x4b).
    CHECK(i7->reqByte == 10);
    CHECK(i13->reqByte == 52);
    // The two restree rows the report conflates.
    const auto& tree = *c.researchTree();
    CHECK(tree.all()[10].name == "Advanced Chemistry");
    CHECK(tree.all()[52].name == "Ecosphere Phase Control");
}

// P2 — the reported substitution does NOT happen: granting Advanced Chemistry
// (restree row 10) ADDS item 7 "Artificial Hydroponifer" to the project list
// and does NOT add item 13 "Fertilization Plant".
TEST(advanced_chemistry_unlocks_hydroponifer_not_fertilization_t631planetname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    CHECK(star >= 0);
    if (star < 0) return;

    // Baseline: neither gated item is offered before the tech.
    auto base = listWith(c, star);
    CHECK(!has(base, 7));
    CHECK(!has(base, 13));

    // Grant restree row 10 exactly like the vendor completion pair
    // 0x46c4d+0x46c5d (owned+seen), the same hook the research screen uses.
    c.dbgSetSeenTech(ag::kPlayer, 10);
    auto after = listWith(c, star);
    CHECK(has(after, 7));    // Artificial Hydroponifer appears
    CHECK(!has(after, 13));  // Fertilization Plant does NOT
    // And the row that appears is named for item 7, not item 13.
    for (const auto& o : after)
        if (o.item == 7) CHECK(o.name == "Artificial Hydroponifer");
}

// P3 — item 13 is gated on its OWN tech (row 52), not on row 10: granting
// Ecosphere Phase Control is what admits it. Proves the gate is per-item, so
// "Fertilization Plant in the Advanced Chemistry slot" has no reachable state.
TEST(fertilization_requires_its_own_tech_row_52_t631planetname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = firstPlayerStar(c);
    if (star < 0) return;
    c.dbgSetSeenTech(ag::kPlayer, 52);
    auto v = listWith(c, star);
    CHECK(has(v, 13));   // Ecosphere Phase Control unlocks Fertilization
    CHECK(!has(v, 7));   // and does NOT unlock Hydroponifer
}

}  // namespace
