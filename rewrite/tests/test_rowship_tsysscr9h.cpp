// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-9h SYSTEM-VIEW LIST-ROW SHIP ARM pins (S3b port). Law
// ui/sysview.h + docs/re/_wip_tSYSSCR8.md F20/F22/F24/F25/F46/F50..F55.
// Witnesses: BPLM runs dbg-tSYSSCR9eA-a1/-a2/-a3 (mode law 3/3),
// dbg-tSYSSCR9gA-a1 + dbg-tSYSSCR9gB-a1 (2/2 IDENTICAL: CRELL view entry,
// mode_setter 0x32ee0 ebx=0x0 idx=0 chain ret 0x1683d = LOOP A ship writer;
// ship_arm 0x14d07 fired esi=0x27ee37 = ship-table rec33, chain ret
// 0x32c2f<-0x32aa2<-0x168b9; rec33 fields offline-verified on the run save:
// [+0x54]>>16=0 race, [+0x58]=4 kind, [+0x59]=0x256945 Crell, [+0x10] design
// 12, [+0x88]=1, [+0x8c]=[+0x98]=0x28, [+0xa7] byte3=3).
// Geometry witness (scripts/tSYSSCR9h_rowfit.py, this iteration): the ship
// art blob in dbg-tSYSSCR9gA-a1 79_crell_after.png has its LEFT EDGE at
// x471 EXACT = 525 + sysRowCenterOff(145), band y325..393 = law dest
// (471, 166+84*2-14) clipped by the list interior y393; a whole-interior
// dx/dy consensus scan put the law dest at the GLOBAL MAXIMUM (0.2515 vs
// next-best 0.124) — geometry CONFIRMED, colour = runtime team-block seam
// ([0x48c33] heap, zero in every save, tPF3) so raw-identity is NOT asserted.
#include "ui/sysview.h"

#include <cstdio>
#include <optional>

#include "formats/shp.h"
#include "game/campaign.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// Campaign fixture (test_sysview_t410 shape: vendor tables, seed 2024).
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
        auto st = ag::StarStats::load(kRepo + "/extracted/ascend00/starstat.txt", &e);
        if (!st) return std::nullopt;
        stats = *st;
        names = ag::loadStarNames(kRepo + "/extracted/ascend00/names.txt", &e);
        tree = ag::ResearchTree::loadFromFile(kRepo + "/extracted/ascend00/restree.txt", e);
        items = ag::loadPlanItems(kRepo + "/extracted/ascend00/planitem.txt", e);
        gizmos = ag::loadGizmos(kRepo + "/extracted/ascend00/gizmos.txt", e);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          ASCENDANCY_SOURCE_DIR, i);
            if (!df.loadFromFile(path, &e)) return std::nullopt;
            ai.push_back(std::move(df));
        }
        loaded = !items.empty();
    }
    if (!loaded) return std::nullopt;
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g = ag::MapGenerator(mc, stats, names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(cfg, g, &tree, items, gizmos, ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

TEST(rowship_mode_law_tsysscr9h) {
    // F46 mode law (live): test edi,0x80000000 / je 0x14d07 -> je taken =
    // SIGN CLEAR = ship arm. SIGN SET (0x80000000|idx, and -1) = planet arm.
    CHECK(au::sysRowIsShip(0));   // t9G LIVE: ebx=0 -> ship arm 0x14d07 FIRED
    // -1 (0xffffffff) has the SIGN BIT SET -> je NOT taken -> planet arm
    // (t9F live: row repaint ebx=0xffffffff chain ret 0x164f3 painted the
    // PLANET row Crell II).
    CHECK(!au::sysRowIsShip(-1));
    CHECK(!au::sysRowIsShip(int(0x80000000u)));
    CHECK(!au::sysRowIsShip(int(0x80000001u)));
}

TEST(rowship_own_gate_tsysscr9h) {
    // 0x14d3a..0x14d63: flag=-1 iff race==current OR contact>0. Truth table:
    CHECK(au::sysShipRowOwn(true, false));   // rec33: race 0 == race 0
    CHECK(au::sysShipRowOwn(true, true));
    CHECK(au::sysShipRowOwn(false, true));
    CHECK(!au::sysShipRowOwn(false, false));
}

TEST(rowship_teamblock_selector_tsysscr9h) {
    using B = au::SysShipBlit;
    // Non-own -> RAW unscaled (0x14f07/0x5caac).
    CHECK(au::sysShipBlit(false, 1, 0x28, 0x28, 19) == B::Raw);
    // Own [rec+0x88]<=0 -> +0x1600 (0x14dc6 jg not taken).
    CHECK(au::sysShipBlit(true, 0, 0, 0, 19) == B::Block1600);
    CHECK(au::sysShipBlit(true, -1, 9, 9, 19) == B::Block1600);
    // THE WITNESS PATH: rec33 c88=1>0, c8c*4=0xA0 >= c98=0x28 AND c8c=0x28
    // >=5 -> T17 sub-branch; T17[race0]=19 -> +0x600 (0x14e06 fallthrough,
    // the live t9G path).
    CHECK(au::sysShipBlit(true, 1, 0x28, 0x28, 19) == B::Block600);
    // T17==0 -> +0x300 (0x14e66); T17==0xd -> RAW (0x14ea9). The 0x14e19
    // gate jl skips the sub-branch when c8c*4 STRICTLY LESS c98: boundary
    // c8c=5,c98=20 (20>=20) TAKES it; c98=21 (20<21) takes +0x800.
    CHECK(au::sysShipBlit(true, 1, 5, 20, 0) == B::Block300);
    CHECK(au::sysShipBlit(true, 1, 5, 21, 0) == B::Block800);
    CHECK(au::sysShipBlit(true, 1, 5, 20, 0xd) == B::Raw);
    CHECK(au::sysShipBlit(true, 1, 5, 20, 19) == B::Block600);
    CHECK(au::sysShipBlit(true, 1, 5, 19, 19) == B::Block600);
    CHECK(au::sysShipBlit(true, 1, 4, 16, 19) == B::Block800);  // c8c<5
}

TEST(rowship_t17_table_tsysscr9h) {
    // F24: byte[0x12e17+494*r] MEASURED unanimous over banked saves
    // t377 41/42/60 + t1086 41. r0..4 = the tPF4 P6 smship permutation.
    CHECK(au::sysShipT17(0) == 19);
    CHECK(au::sysShipT17(1) == 2);
    CHECK(au::sysShipT17(2) == 11);
    CHECK(au::sysShipT17(3) == 0);
    CHECK(au::sysShipT17(4) == 9);
    CHECK(au::sysShipT17(9) == 38);
    CHECK(au::sysShipT17(16) == 205);
    CHECK(au::sysShipT17(20) == 0);
    CHECK(au::sysShipT17(-1) == -1);
    CHECK(au::sysShipT17(21) == -1);
}

TEST(rowship_dest_law_tsysscr9h) {
    // Witness constants: rec33 art = smship19 rec3 = 145x65 (bbox quad
    // -77,-42,67,22 measured this iteration); law dest row 2 =
    // (525 + off(145), 166 + 168 + off(65)) = (471, 320) — blob left edge
    // x471 EXACT in the t9G-a1 grab (F53/F54).
    CHECK(au::sysRowCenterOff(145) == -54);
    CHECK(au::sysRowCenterOff(65) == -14);
    const au::Pt d0 = au::sysShipRowDest(145, 65, 0);
    CHECK(d0.x == 471);
    CHECK(d0.y == 152);
    const au::Pt d2 = au::sysShipRowDest(145, 65, 2);
    CHECK(d2.x == 471);
    CHECK(d2.y == 320);
    CHECK(au::kSysShipArtRecIdx == 3);
    CHECK(au::kSysShipPipPitch == 5);   // 0x14fd5 add edi,5
    CHECK(au::kSysShipPipCap == 10);    // 0x14fdd cmp esi,0xa
}

TEST(rowship_rowlist_law_tsysscr9h) {
    // F46 LOOP A/B population law: ships first (own, at-star), then
    // own-race planets. Port data path = ShipInTransit from==star
    // (t256c GAP-ROW-16 seam; the ONLY ship state the port carries).
    REQUIRE_DATA();
    auto camp = seededCampaign();  // non-const: setFleetForTest
    if (!camp) { CHECK(!"fixture failed"); return; }
    // Home star = the player's owned star.
    int home = -1;
    for (int s = 0; s < int(camp->galaxy().stars.size()); ++s)
        if (camp->starOwner(s) == ag::kPlayer) { home = s; break; }
    if (home < 0) { CHECK(!"no player star"); return; }
    // No fleet: LOOP A empty -> exactly the one colonised-world planet row
    // (t406 one-planet model), planetIndex 0, ships first when present.
    auto rows = au::systemRowList(*camp, home);
    CHECK(rows.size() == 1);
    CHECK(!rows[0].ship);
    CHECK(rows[0].planetIndex == 0);
    // One player ship at home -> [ship, planet] (the t9G CRELL list shape
    // [ship idx0 mode0, Crell II idx1 mode 0x80000001]).
    auto f = camp->fleet();
    f.push_back({ag::kPlayer, home, home});
    camp->setFleetForTest(f);
    rows = au::systemRowList(*camp, home);
    CHECK(rows.size() == 2);
    CHECK(rows[0].ship);
    CHECK(rows[0].shipOwner == ag::kPlayer);
    CHECK(!rows[1].ship && rows[1].planetIndex == 0);
    // A ship whose FROM is a different star is NOT an at-star row (LOOP A
    // keeps [rec+0x59]==star ptr semantics).
    int other = -1;
    for (int s = 0; s < int(camp->galaxy().stars.size()); ++s)
        if (s != home) { other = s; break; }
    f.push_back({ag::kPlayer, other, home});
    camp->setFleetForTest(f);
    rows = au::systemRowList(*camp, home);
    CHECK(rows.size() == 2);  // the from==other ship is NOT listed at home
    // An AI ship at its own star never lists in the player's view rows
    // (LOOP A owner==race gate; the view is per-race). Fresh fleet on a
    // star the PLAYER DOES NOT OWN (any star != home can itself be
    // player-owned, and `other` above may equal it).
    int neutral = -1;
    for (int s = 0; s < int(camp->galaxy().stars.size()); ++s)
        if (camp->starOwner(s) != ag::kPlayer) { neutral = s; break; }
    if (neutral < 0) { CHECK(!"no neutral star in fixture"); return; }
    camp->setFleetForTest({{1, neutral, neutral}});
    rows = au::systemRowList(*camp, neutral);
    CHECK(rows.empty());  // star not player-owned: no planet row, no own ship
}

TEST(rowship_art_geometry_tsysscr9h) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary sm;
    std::string err;
    if (!sm.load(kRepo + "/extracted/ascend01/data/smship19.shp", &err)) {
        std::printf("SKIP-FAIL smship19.shp load: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    CHECK(sm.count() == 4);  // 4 records/file (tPF4 P6)
    // rec3 = the rec33 witness art (T17[race0]=19 -> smship19; [rec+0xa7]
    // byte3=3): content 145x65 (bbox quad -77,-42,67,22).
    const auto& r3 = sm.record(3);
    CHECK(int(r3.width) == 145);
    CHECK(int(r3.height) == 65);
    CHECK(r3.left == -77);
    CHECK(r3.top == -42);
    // rec1 = the t338-era F20/F25 prediction quad 96x42 (-46,-26,49,15).
    const auto& r1 = sm.record(1);
    CHECK(int(r1.width) == 96);
    CHECK(int(r1.height) == 42);
    CHECK(r1.left == -46);
    CHECK(r1.top == -26);
}

}  // namespace
