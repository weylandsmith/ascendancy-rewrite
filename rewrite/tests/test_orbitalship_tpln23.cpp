// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-3 ORBITAL SHIP ART LAW pins (D43 planet item 3).
// Law (docs/re/_wip_tPLN2-3.md T1/T2, cited from work/r331_disasm.txt):
//  * 0x3c8b0 (the orbital-slot art producer) HAS an item-23 branch at
//    0x3c91a: lib := WORD[ds:0x6fd60 + 2*specnum] (specnum = [ship+0x54]
//    >>16 resolved through the CELL's ship index via 0x3c96cc/0x3c929) and
//    record := BYTE[ship+0xaa] hull class (assert <4 at 0x3c94e; the
//    smship*.shp libs hold exactly 4 records). Caller scale 0x8000 (half).
//    The banked tPF-4 "no item-23 branch" claim is REFUTED.
//  * 34 banked saves (scripts/tPLN23_orbital_ship_probe.py): 169/169
//    kind-3 orbiters' +0x59 parent == a planet holding an item-23 orbital
//    cell; hull-class histogram {1:106, 2:7, 3:56} all inside 0..3.
//  * Ghost arm 0x3c3c3 (prologue gate 0x3ba72): empty cell + pick pending +
//    checker 0x3830c pass -> 0x3c84c selector art; the outline arm and the
//    ghost arm are mutually exclusive on +0xab (0x3c56a vs 0x3c3d4).
#include "ui/planetview.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <optional>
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

std::optional<ag::Campaign> seededCampaign(int seed) {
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

int playerHome(ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return s.id;
    return -1;
}

// P1 — CELL->ORBITER RESOLUTION (0x396cc word+2 ship-index analog): the
// helper resolves an orbital slot to the orbiters() record whose orbitStar
// AND orbitCell match; a record on another cell or another star is NOT
// returned. This is the indirection the art law needs (two orbiters on one
// star must resolve to their OWN cells).
TEST(orbital_ship_cell_resolution_tPLN23) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    const int surf = c.planetAt(star).surfaceCells;
    const int otherStar = star == 0 ? 1 : 0;

    ag::ShipInTransit a;  // star, ring slot 0
    a.owner = ag::kPlayer; a.from = star; a.target = star;
    a.orbitStar = star; a.orbitCell = surf + 0; a.hullClass = 1;
    ag::ShipInTransit b;  // star, ring slot 3
    b.owner = ag::kPlayer; b.from = star; b.target = star;
    b.orbitStar = star; b.orbitCell = surf + 3; b.hullClass = 3;
    ag::ShipInTransit cOther;  // another star
    cOther.owner = ag::kPlayer; cOther.from = otherStar; cOther.target = otherStar;
    cOther.orbitStar = otherStar;
    cOther.orbitCell = c.planetAt(otherStar).surfaceCells + 0;
    c.setOrbitersForTest({a, b, cOther});

    CHECK(au::orbitalShipForCell(c, star, 0) == 0);   // a
    CHECK(au::orbitalShipForCell(c, star, 3) == 1);   // b
    CHECK(au::orbitalShipForCell(c, star, 1) == -1);  // empty slot
    CHECK(au::orbitalShipForCell(c, otherStar, 0) == 2);
    CHECK(au::orbitalShipForCell(c, star, -1) == -1);
    CHECK(au::orbitalShipForCell(c, star, 10) == -1);
    CHECK(au::orbitalShipForCell(c, -1, 0) == -1);
}

// P2 — BUILD COMPLETION STAMPS THE CELL (0x396cc word+2 analog): after a
// Ship project completes, the orbiters() record carries orbitCell == the
// ring cell the item took in ps.itemCells (the value the paint law reads).
TEST(orbital_ship_build_stamps_cell_tPLN23) {
    REQUIRE_DATA();
    for (int seed : {2024, 11, 7, 99}) {
        auto co = seededCampaign(seed);
        if (!co) continue;
        ag::Campaign& c = *co;
        const int star = playerHome(c);
        if (star < 0) continue;
        const int shipId = c.itemByName("Ship");
        if (shipId != 23) continue;  // table drift: skip, never fake
        c.setTechRowOnlyForTest(ag::kPlayer, 1);  // Ship row req byte 1
        if (c.pendingItemFor(star) >= 0) continue;
        if (!c.orderProject(star, shipId)) continue;
        // t631-SHIPINPROG-A2: ship builds now price from the DESIGN RECORD
        // (0x394fd -> 0x4a41c hull table {70,170,240,410} + module industry),
        // not the planitem table's 20. Pick Small (70) so the 400-turn budget
        // holds at the fixture's IND.
        c.setPendingHullClass(star, 0);
        int turns = 0;
        while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
        if (c.pendingItemFor(star) >= 0) continue;  // never completed: skip
        // Find the item-23 cell and the orbiting record.
        const auto& ps = c.planetAt(star);
        int cell = -1;
        for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
            if (ps.items[i] == 23) cell = ps.itemCells[i];
        CHECK(cell >= ps.surfaceCells);  // orbital ring cell
        if (cell < 0) continue;
        const int k = cell - ps.surfaceCells;
        const int idx = au::orbitalShipForCell(c, star, k);
        CHECK(idx >= 0);  // the paint law can resolve the built ship
        if (idx >= 0) {
            CHECK(c.orbiters()[size_t(idx)].orbitStar == star);
            CHECK(c.orbiters()[size_t(idx)].orbitCell == cell);
        }
        return;
    }
    CHECK(false);  // no fixture seed completed a Ship build
}

// P3 — ORBITAL GHOST GATE (0x3ba72 prologue + 0x3c3c3 arm): the ghost shows
// on the HOVERED EMPTY slot iff a pick is pending and the placement checker
// admits the item there; occupied slots never ghost; the outline arm and the
// ghost arm are mutually exclusive on +0xab (0x3c56a vs 0x3c3d4).
TEST(orbital_ghost_gate_tPLN23) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    CHECK(co.has_value());
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    CHECK(star >= 0);
    if (star < 0) return;
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));  // t204 idiom
    const int surf = ps.surfaceCells;
    ps.items.clear();
    ps.itemCells.clear();
    const au::Pt slot0{20, 130}, offField{300, 300};
    const int orbitalItem = c.itemByName("Orbital Docks");  // ring item
    CHECK(orbitalItem >= 0);
    // Pending pick + empty hovered slot + checker pass -> ghost on THAT slot.
    const bool pass = au::placementBlock(c, star, orbitalItem, surf + 0) ==
                      au::PlacementBlock::None;
    CHECK(au::orbitalGhostVisible(c, star, 0, slot0, orbitalItem) == pass);
    // Only the hovered slot ghosts (per-slot +0xac compare).
    CHECK(!au::orbitalGhostVisible(c, star, 1, slot0, orbitalItem));
    // No pick pending -> no ghost (the ghost arm needs +0xab != 0xff).
    CHECK(!au::orbitalGhostVisible(c, star, 0, slot0, -1));
    // Off-field hover -> no ghost.
    CHECK(!au::orbitalGhostVisible(c, star, 0, offField, orbitalItem));
    // MUTUAL EXCLUSION (0x3c56a outline gate vs 0x3c3d4 ghost gate on +0xab):
    // with a pick pending the outline is OFF wherever the ghost is ON.
    if (au::orbitalGhostVisible(c, star, 0, slot0, orbitalItem))
        CHECK(!au::orbitalHoverOutline(c, star, 0, slot0, true));
    CHECK(au::orbitalHoverOutline(c, star, 0, slot0, false));
    // OCCUPIED slot: no ghost, no outline (EMPTY gate both arms).
    ps.items.push_back(orbitalItem);
    ps.itemCells.push_back(surf + 0);
    CHECK(!au::orbitalGhostVisible(c, star, 0, slot0, orbitalItem));
    CHECK(!au::orbitalHoverOutline(c, star, 0, slot0, false));
    // FOREIGN planet: hover dies unless Create-Colony mode item 5
    // (0x3ac02 guard, the tPLN2-2 T5 twin).
    int foreign = -1;
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) != ag::kPlayer) { foreign = s.id; break; }
    if (foreign >= 0) {
        CHECK(!au::orbitalGhostVisible(c, foreign, 0, slot0, orbitalItem));
        CHECK(au::orbitalGhostVisible(c, foreign, 0, slot0, 5) ==
              (au::placementBlock(c, foreign, 5,
                                  c.planetAt(foreign).surfaceCells) ==
               au::PlacementBlock::None));
    }
}

// P4 — SOURCE PINS: the ui.cpp orbital paint block must route item 23
// through orbitalShipForCell + the smship lib at HALF scale, and the ghost
// arm through orbitalGhostVisible (a grep pin asserting the wiring exists
// and the guards are LIVE — mutation-campaign lesson tSYS2-FRAME).
TEST(orbital_ship_art_wiring_tPLN23) {
    REQUIRE_DATA();
    auto slurp = [](const std::string& p) {
        std::ifstream f(p, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string src =
        slurp(kRepoDir() + "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    // The orbital block routes the Ship item through the cell->orbiter law.
    CHECK(src.find("orbitalShipForCell(") != std::string::npos);
    // Ship art goes through smshipLibs at 0.5 scale (0x3c632 esi=0x8000):
    // anchor on the blit call itself, not the helper call (comments sit
    // between them). tSYS2-SHIPART: the index variable is the OWNER
    // (smshipLibs[shipOwner]) — the vendor's WORD[ds:0x6fd60+2*i] index is the
    // owner index, measured on 642 saves / 2 lineages
    // (scripts/tSYS2SHIPART_owner_arbiter.py); the previous shipSpec anchor was
    // the refuted species key that caused D44 item 8.
    // t631-SHIPINPROG-B2 AMENDMENT: the anchor is now orbitalBlitAnchor (the
    // vendor's slot-centre + 0x23 law, S14/S15) so the .record(rec) bbox read
    // the old pin anchored on no longer exists — anchor on the blit call.
    const size_t blit = src.find("blitShapeScaleF(ren, smshipLibs[shipOwner], rec,");
    CHECK(blit != std::string::npos);
    CHECK(src.find("an.x, an.y, 0.5)", blit) < blit + 200);
    // t631-SHIPINPROG-B2: the build-cell paint is wired — the GHOST blit
    // precedes the real blit (vendor order 0x3c6c5 before 0x3c7b7), both
    // inside the orbital arm (law _wip_t631SHIPINPROG.md S12/S14/S15).
    const size_t ghostBlit =
        src.find("blitShapeFlatPen(ren, smshipLibs[shipOwner]", blit - 2000);
    CHECK(ghostBlit != std::string::npos);
    CHECK(ghostBlit < blit);  // ghost first, real second (0x3c6c5 -> 0x3c7b7)
    // LIVE guard (same idiom as the orbitalGhostVisible pin below — mutation
    // M6 of t631-SHIPINPROG-B2: gating the ghost blit behind `false &&` or
    // commenting it out must fail). The 120-byte window before the call
    // covers its `if (...)` guard line.
    CHECK(src.substr(ghostBlit > 120 ? ghostBlit - 120 : 0, 120)
              .find("false &&") == std::string::npos);
    CHECK(src.find("orbitalBuildProgressPx(camp, planetStar, k)", blit) !=
          std::string::npos);
    CHECK(src.find("orbitalBuildClip(o.y, buildP)", blit) != std::string::npos);
    // The ghost arm is wired with a LIVE guard (no `false &&`, no `//`).
    const size_t ghost = src.find("orbitalGhostVisible(");
    CHECK(ghost != std::string::npos);
    const std::string before = src.substr(ghost > 400 ? ghost - 400 : 0,
                                         ghost + 30);
    CHECK(before.find("false &&") == std::string::npos);
    // The refuted claim must not return as live code comment inside the
    // orbital block region (the tPF-4 "NO item-23 branch" claim).
    const size_t block = src.find("tPL-V2 ORBITAL SLOTS");
    CHECK(block != std::string::npos);
    const std::string region = src.substr(block, src.find("tPL-V2: the t406", block) - block);
    CHECK(region.find("has NO item-23 branch") == std::string::npos);
}

}  // namespace
