// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-1 (D43 planet-screen item 1, 2026-12-06) — ABANDON WORKS.
// The popup's Abandon button (msg id 53 = 0x35) routes to fn 0x38840 MODE 1
// (popup handler 0x3d84c, dispatch band re-read byte-exact at 0x3d343..0x3d377
// — see docs/re/_wip_tPLN2-1.md P4). THE LAW (0x389be..0x38a37):
//  * EMPTY CELL (slot byte 0xff, 0x389c1) -> recalc + return 0: SILENT no-op.
//  * REFUSAL (0x389e1..0x389ff) is SILENT and SINGLE: signext(MPOP[item]) >
//    WORD[rec+0x4a](cap) - WORD[rec+0x42](pop) AND slot word bit0 (active).
//    MPOP = item row BYTE +3 (0x389d6 loads row dword +0, sar 24 — P7
//    correction: NOT UPOP, which the build leg 0x38916 loads at +4).
//    Semantics: abandoning would drop the pop cap BELOW the population.
//  * DESTROY (0x38a05/0x38a09): slot byte := 0xff, word := 0.
//  * QUEUE CANCEL (0x38a13..0x38a1f): if WORD[rec+0x52] (the ordered build
//    cell) == this cell, then +0x52 := 0xffff AND +0x54 := 0xff — the queued
//    project keyed at this cell is cancelled WITH the cell.
//  * SHIP CELLS (popup cell byte 0x17): handler 0x3d84c first resolves the
//    cell's ship (0x396cc) and runs it through the SHIP DEATH HANDLER 0x49d2c
//    (docs/re/combat.md:98/230 "hull<1 -> 0x49d2c death") BEFORE the general
//    destroy leg (SEAM A1: 0x49d2c internals unread; the port analog erases
//    the orbiting record parented to this star).
//  * The popup DISMISSES UNCONDITIONALLY after the call (parent msg 0x32 at
//    0x3d888) — refusal shows nothing; the cell simply does not change.
// Port mapping: items/itemCells hold ACTIVE slots only, so an occupied cell
// is always "active" and the refusal gate reduces to the MPOP test.
#include "game/campaign.h"

#include "harness.h"

#include <cstdio>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;

inline const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::optional<ag::Campaign> seededCampaign(int seed = 2024) {
    static ag::StarStats stats;
    static std::vector<std::string> names;
    static ag::ResearchTree tree;
    static std::vector<ag::PlanetItem> items;
    static std::vector<ag::Gizmo> gizmos;
    static std::vector<ag::DipFile> ai;
    static bool loaded = false;
    if (!loaded) {
        std::string e;
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo() + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = seed;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

// itemId is private; the planitem table loads cheaply, so tests look ids up
// by name from a fresh load (the table is deterministic).
int itemByName(const std::string& name) {
    std::string e;
    auto items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", e);
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].name == name) return int(i);
    return -1;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// First SURFACE cell with no item on it (the port's occupied-cell test is
// `itemCells[i] == cell`; an unlisted cell is the vendor's byte 0xff).
int freeCell(const ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        bool taken = false;
        for (int oc : ps.itemCells)
            if (oc == cell) { taken = true; break; }
        if (!taken) return cell;
    }
    return -1;
}

TEST(abandon_removes_item_and_frees_cell_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int factory = itemByName("Factory");
    CHECK(star >= 0 && factory >= 0);
    if (star < 0 || factory < 0) return;
    const int cell = freeCell(c, star);
    if (cell < 0) return;
    c.addItemAtCellForTest(star, factory, cell);
    const int before = c.builtItemCount(star);
    // Factory MPOP 0 (planitem.txt row 0): the refusal gate 0 > cap-pop can
    // never fire, so this abandon MUST succeed whatever the pop.
    const bool ok = c.abandonCell(star, cell);
    CHECK(ok);
    CHECK(c.builtItemCount(star) == before - 1);
    // The cell is free again (no itemCells entry equals it).
    const auto& ps = c.planetAt(star);
    for (int oc : ps.itemCells) CHECK(oc != cell);
}

TEST(abandon_empty_cell_is_silent_noop_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int cell = freeCell(c, star);
    if (star < 0 || cell < 0) return;
    const int before = c.builtItemCount(star);
    // 0x389c1: empty slot byte -> recalc, return 0. No change, no crash.
    CHECK(!c.abandonCell(star, cell));
    CHECK(c.builtItemCount(star) == before);
}

TEST(abandon_refuses_when_mpop_would_drop_cap_below_pop_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    // A capacity-bearing item: Habitat (planitem row 3, MPOP 3 UPOP 1 —
    // probe-verified loaded name/values). Stage it on a free cell, then push
    // pop so that MPOP(3) > cap - pop while the item is STILL counted in
    // cap: cap = capBase + sum(MPOP); pop = cap-2 -> 3 > 2 REFUSES, and the
    // boundary pop = cap-3 -> 3 > 3 false ALLOWS (0x389f0 jle, strict >).
    const int hydro = itemByName("Habitat");
    CHECK(hydro >= 0);
    const auto* hp = c.planetItem(hydro);
    CHECK(hp && hp->mpop > 0);  // gate needs a capacity-bearing item
    if (!hp || hp->mpop <= 0) return;
    const int mpop = hp->mpop;
    const int cell = freeCell(c, star);
    if (cell < 0) return;
    c.addItemAtCellForTest(star, hydro, cell);
    const int cap = c.popCapAt(star);           // includes hydro's mpop
    c.setPopForTest(star, cap - (mpop - 1));    // mpop > cap-pop = mpop-1
    const int before = c.builtItemCount(star);
    CHECK(!c.abandonCell(star, cell));          // 0x38b92 silent refusal
    CHECK(c.builtItemCount(star) == before);    // nothing changed
    // Relax the gate to the boundary: pop = cap - mpop -> mpop > 0 is the
    // LAST refusing value only when mpop>0; one pop LOWER admits the abandon
    // (the boundary is STRICT >, 0x389f0 jle): pop = cap - mpop refuses iff
    // mpop > mpop false -> ALLOWED. Pin the exact boundary:
    c.setPopForTest(star, cap - mpop);
    CHECK(c.abandonCell(star, cell));
    CHECK(c.builtItemCount(star) == before - 1);
}

TEST(abandon_cancels_build_queue_keyed_at_the_cell_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    const int agri = itemByName("Agriplot");
    if (agri < 0) return;
    // tORBIT-CELL-B RE-STAGE: the cmd-2 WRITER vetoes an order onto an
    // ACTIVE cell (0x38a72 word2 bit0 -> refuse unless item 35), so the old
    // staging (factory ACTIVE on the cell, then queue agri ON IT) is a
    // vendor-ILLEGAL state. Vendor-legal queue-cancel staging: the cell
    // holds ONLY the queued item — byte1 = agri (0x38b1b order write), word2
    // bit0 CLEAR. Abandon reads byte1 (0x389be: != 0xff -> proceed), the
    // MPOP refusal at 0x389f2 fires only when bit0 is SET, so the queued
    // cell is never refused; 0x38a05 frees byte1 and 0x38a13 cancels the
    // queue keyed at +0x52.
    const int cell = freeCell(c, star);
    if (cell < 0) return;
    // pop = cap so freePop = cap - used >= Agriplot UPOP (1): the ORDER gate
    // (0x38922 freePop >= UPOP) must PASS for the queue to arm.
    c.setPopForTest(star, c.popCapAt(star));
    CHECK(c.orderProject(star, agri, cell));  // needs free pop
    CHECK(c.pendingCellFor(star) == cell);
    CHECK(c.pendingItemFor(star) == agri);
    // 0x38a13: cell == WORD[rec+0x52] -> +0x52 := 0xffff AND +0x54 := 0xff.
    CHECK(c.abandonCell(star, cell));
    CHECK(c.pendingCellFor(star) == -1);
    CHECK(c.pendingItemFor(star) == -1);
}

TEST(abandon_ship_cell_scuttles_the_orbiting_record_tpln2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int ship = itemByName("Ship");
    CHECK(star >= 0 && ship >= 0);
    if (star < 0 || ship < 0) return;
    const int cell = freeCell(c, star);
    if (cell < 0) return;
    // The port's built Ship occupies its ring/surface cell in items AND has
    // an orbiters_ record parented to the star (build-completion tail,
    // campaign.cpp 0x49c14 analog). Stage both.
    c.addItemAtCellForTest(star, ship, cell);
    ag::ShipInTransit sh;
    sh.owner = c.starOwner(star);
    sh.from = star;
    sh.target = star;
    sh.orbitStar = star;   // kind-3 analog (built ship stays in orbit)
    // tORBIT-CELL: the staging must carry the CELL BINDING, because the
    // vendor state never lacks it — 220 banked saves show 1720 item-23 slots
    // and ZERO without a ship-record marker
    // (scripts/tORBITCELL1_vendor_binding.py). A record with orbitCell == -1
    // is not a state the vendor can be in, so pinning against it pinned the
    // first-match behaviour by accident (test_orbitcell_torbitcell.cpp P3 is
    // the pin for the cell-keyed release, 0x3d856/0x3d862).
    sh.orbitCell = cell;   // 0x39760 word2 high byte == the record's cell
    auto orb = c.orbiters();
    orb.push_back(sh);
    c.setOrbitersForTest(std::move(orb));
    // 0x3d84c: cell item 0x17 -> ship death handler 0x49d2c FIRST, then the
    // destroy leg. Port analog: the orbiting record is erased AND the cell
    // item removed.
    CHECK(c.abandonCell(star, cell));
    CHECK(c.orbiters().empty());
    bool stillThere = false;
    for (int it : c.planetAt(star).items)
        if (it == ship) stillThere = true;
    CHECK(!stillThere);
}

}  // namespace
