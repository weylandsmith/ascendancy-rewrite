// SPDX-License-Identifier: GPL-3.0-or-later
// tP10-SHIPCMD — THE PLANET FIELD POSITION SURVIVES A SAVE/LOAD, and the
// system-field click resolves an overlapping dot/ship by DEPTH.
// Law doc: docs/re/_wip_tP10SHIPCMD.md (F2 the defect, F3 the derivability
// measurement, F4 the tie-break). USER LAW D48 (docs/DECISIONS.md): "I am
// still unable to select a ship in the system view, or issue orders to it."
//
// THE DEFECT (F2, measured on the user's own save): the save format stores a
// planet's index + name ONLY (camsave.cpp writeCampaignStateInto), so
// Planet::fx/fz — the system view's field position (mapgen.h tQ11-PLANETPOS
// rec+0x00/+0x08 stand-in) — came back 0/0 from every load. 0,0 projects to
// the field's PRINCIPAL POINT at every camera, so a loaded game stacked EVERY
// planet of EVERY system on the sun's own pixel, and the click's dot-vs-ship
// tie then resolved to the dot every time (F4) — no ship was selectable in a
// LOADED game, which is exactly the witness. A fresh game never showed it
// because generation fills fx/fz; that is why the tP10-SHIPORDER pins passed.
//
// THE FIX (F3): the positions are DERIVED state — the layout draw is
// splitmix64(seed) for the layout set and splitmix64(seed, star slot) for the
// family, consuming no other stream — so the load path re-derives them with
// applyPlanetFieldPositions instead of the format carrying them (which would
// bump kSaveVersion and REFUSE every existing save, the user's included).
// Measured exact on the user's save before writing the fix (probe
// scripts/tP10SHIPCMD_probe.sh -> rewrite/tests/probe_tp10shipcmd.cpp `regen`
// leg): a regeneration from the save's own seed reproduces 100/100 star slots,
// 100/100 per-star planet counts and 313/313 planet NAMES.
//
// PINS
//  P1 round-trip: a campaign saved and reloaded carries the SAME fx/fz as the
//     campaign it was saved from (the pre-fix save returns 0/0 -> P1 fails).
//  P2 load == generate: the re-derived positions equal what mapgen generates
//     for the same (seed, slot, count) — bit-for-bit, so a load cannot shift a
//     planet the player already learned the position of.
//  P3 non-vacuity: the fixture galaxy is NOT all-zero (a pin that passes only
//     because both sides are 0/0 is the self-referential trap this suite's
//     forebears warn about).
//  P4 the tie-break: a dot and a ship at the SAME screen point resolve to the
//     SHIP (D48 L1), a strictly nearer dot wins, and a lone dot still wins
//     (the pre-fix `<=` screen-distance rule fails P4a).
//  P5 the index-space fix: hitOrbitDot returns a PLANET INDEX while the dot
//     vector is depth-SORTED, so the vector index must be resolved through
//     planetIndex — pin the resolver on a vector whose sort moved the dots.
#include "game/campaign.h"
#include "game/camsave.h"
#include "game/mapgen.h"
#include "ui/sysview.h"

#include "harness.h"

#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;

const fs::path kRepo = ASCENDANCY_SOURCE_DIR;

struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> dips;
    bool ok = false;
    Tables() {
        std::string e;
        const fs::path d0 = kRepo / "extracted/ascend00";
        auto st = ag::StarStats::load(d0 / "starstat.txt", &e);
        if (!st) return;
        stats = std::move(*st);
        names = ag::loadStarNames(d0 / "names.txt", &e);
        tree = ag::ResearchTree::loadFromFile((d0 / "restree.txt").string(), e);
        items = ag::loadPlanItems((d0 / "planitem.txt").string(), e);
        gizmos = ag::loadGizmos((d0 / "gizmos.txt").string(), e);
        for (int i = 0; i < 3; ++i) {
            ag::DipFile df;
            char p[256];
            std::snprintf(p, sizeof p, "race%02d.dip", i);
            if (!df.loadFromFile((d0 / p).string(), &e)) return;
            dips.push_back(std::move(df));
        }
        ok = true;
    }
};

ag::Campaign mkCamp(unsigned seed, Tables& t) {
    ag::MapConfig mc;
    mc.seed = seed;
    mc.starCount = 25;
    ag::Galaxy g = ag::MapGenerator(mc, t.stats, t.names).generate();
    ag::CampaignConfig cfg;
    cfg.seed = seed;
    cfg.aiCount = 3;
    std::string err;
    return ag::Campaign(cfg, g, &t.tree, t.items, t.gizmos, t.dips, {}, &err);
}

// P1 + P2 + P3: save -> load -> the field positions are the GENERATED ones,
// not zeros, for EVERY star and planet of the galaxy.
TEST(planet_field_pos_survives_save_tp10shipcmd) {
    REQUIRE_DATA();
    Tables t;
    if (!t.ok) { std::printf("SKIP ascend00 tables unreadable\n"); ++::ascend::test::skipped(); return; }
    ag::Campaign c = mkCamp(2139630524u, t);
    // P3 non-vacuity: generation must actually place the planets, or P1/P2
    // would pass against an all-zero galaxy.
    int nonzero = 0;
    for (const auto& s : c.galaxy().stars)
        for (const auto& p : s.planets)
            if (p.fx != 0.0 || p.fz != 0.0) nonzero++;
    CHECK(nonzero > 20);

    const fs::path tmp = fs::temp_directory_path() / "tp10shipcmd_rt.sav";
    std::string err;
    CHECK(ascend::game::writeCampaignSave(c, tmp.string(), &err));

    // The reader REFUSES a table-set whose dip fingerprint differs from the
    // save's, so the dip set is re-read from disk (DipFile is move-only).
    ag::CampaignSaveTables st;
    st.tree = &t.tree;
    st.items = &t.items;
    st.gizmos = &t.gizmos;
    {
        const fs::path d0 = kRepo / "extracted/ascend00";
        std::string e2;
        for (int i = 0; i < 3; ++i) {
            ag::DipFile df;
            char p[256];
            std::snprintf(p, sizeof p, "race%02d.dip", i);
            CHECK(df.loadFromFile((d0 / p).string(), &e2));
            st.aiDip.push_back(std::move(df));
        }
    }
    auto back = ascend::game::loadCampaignSave(tmp.string(), st, &err);
    if (!back) {
        std::printf("load failed: %s\n", err.c_str());
        CHECK(false);
        return;
    }

    CHECK(back->galaxy().stars.size() == c.galaxy().stars.size());
    int mismatch = 0, stillZero = 0, compared = 0;
    for (size_t k = 0; k < c.galaxy().stars.size() &&
                      k < back->galaxy().stars.size(); ++k) {
        const auto& a = c.galaxy().stars[k].planets;
        const auto& b = back->galaxy().stars[k].planets;
        if (a.size() != b.size()) { mismatch++; continue; }
        for (size_t j = 0; j < a.size(); ++j) {
            compared++;
            if (a[j].fx != b[j].fx || a[j].fz != b[j].fz) mismatch++;
            if (b[j].fx == 0.0 && b[j].fz == 0.0) stillZero++;
        }
    }
    CHECK(compared > 20);
    CHECK(mismatch == 0);   // P1 + P2
    CHECK(stillZero == 0);  // P3: none came back collapsed on the star
    std::error_code ec;
    fs::remove(tmp, ec);
}

// P4 (D48 steering, the deterministic second use of the user fixture):
// LOAD the reporter's own save (work/r1/evidence/tp10shipcmd_repro_03.sav,
// 'CSAV' v4, day 391, ship "Enterprise" at star Crell), ISSUE the move
// order the L3 lane click issues (issueShipOrder to a lane-adjacent star),
// SAVE, RELOAD, and the order survives on the record. This is the end-to-end
// save-side half of "issue orders to it": the UI leg is witnessed by
// scripts/tP10SHIPCMD_witness.sh S3b ("ui sysview lane order ship 0 ->
// Terpsichore"); this pin proves the order rides the save stream
// (ShipInTransit::orderTarget, written camsave.cpp:197, read :521/:535) so
// a day advance after reload still marches the ship. The fixture is READ
// ONLY (the copy is made to tmp; the evidence file is never written).
TEST(ship_order_survives_save_roundtrip_tp10shipcmd) {
    REQUIRE_DATA();
    const fs::path fixture =
        kRepo / "work/r1/evidence/tp10shipcmd_repro_03.sav";
    if (!fs::exists(fixture)) {
        std::printf("SKIP fixture %s absent\n", fixture.string().c_str());
        ++::ascend::test::skipped();
        return;
    }
    std::string err;
    auto a = ag::loadCampaignSaveWithTablesFor(fixture.string(),
                                               kRepo.string(), &err);
    if (!a) {
        std::printf("fixture load failed: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    // The fixture's own facts (probe_tp10shipcmd measured): one player
    // fleet, at Crell, no order yet.
    CHECK(a->turn() == 391);
    CHECK(a->fleet().size() >= 1);
    int crell = -1;
    for (const auto& s : a->galaxy().stars)
        if (s.name == "Crell") crell = int(s.id);
    CHECK(crell >= 0);
    if (crell < 0) return;
    CHECK(a->fleet()[0].orderTarget == -1);
    // A lane-adjacent star that is NOT the current one (issueShipOrder
    // refuses target==cur): first lane endpoint of Crell.
    int dest = -1;
    for (const auto& ln : a->galaxy().lanes)
        if (ln.a == crell || ln.b == crell) {
            dest = ln.a == crell ? ln.b : ln.a;
            break;
        }
    CHECK(dest >= 0);
    if (dest < 0) return;
    const int idx = a->issueShipOrder(ag::kPlayer, 0, -1, dest);
    CHECK(idx >= 0);
    if (idx < 0) return;
    CHECK(a->fleet()[size_t(idx)].orderTarget == dest);
    // Save + reload through the port's own save path.
    const fs::path tmp = fs::temp_directory_path() / "tp10shipcmd_ord.sav";
    CHECK(ascend::game::writeCampaignSave(*a, tmp.string(), &err));
    auto b = ag::loadCampaignSaveWithTablesFor(tmp.string(), kRepo.string(),
                                               &err);
    if (!b) {
        std::printf("roundtrip load failed: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    CHECK(b->fleet().size() == a->fleet().size());
    if (!b->fleet().empty() && size_t(idx) < b->fleet().size())
        CHECK(b->fleet()[size_t(idx)].orderTarget == dest);  // THE PIN
    // And the planet field positions survive the SAME roundtrip (P1 law
    // holds for the fixture, not just for generated campaigns).
    int stillZero = 0;
    for (const auto& s : b->galaxy().stars)
        for (const auto& p : s.planets)
            if (p.fx == 0.0 && p.fz == 0.0) stillZero++;
    CHECK(stillZero == 0);
    std::error_code ec;
    fs::remove(tmp, ec);
}

// P4 THE TIE-BREAK (F4). The vendor hit-tests ONE depth-sorted list BACKWARD
// (0x1a39c sort DESCENDING by [item+0x2f]; 0x1a3b8/0x1a3da backward walk), so
// the nearer-by-DEPTH item wins. Ties go to the ship: the vendor's clip order
// for equal depth is TRIGGER: UNKNOWN (t296 S6) and D48 L1 requires the ship
// to be selectable. The pre-fix rule was SCREEN DISTANCE with `<=`, which
// hands every coincident click to the dot -> P4a kills it.
TEST(field_click_tiebreak_tp10shipcmd) {
    // P4a coincident (the F2 collapse, and any ship parked on a planet):
    CHECK(au::sysFieldPickPrefersDot(/*dotHit*/ true, 7000.0,
                                     /*shipHit*/ true, 7000.0) == false);
    // P4b a strictly nearer dot wins (the vendor's backward walk meets the
    // nearer item first).
    CHECK(au::sysFieldPickPrefersDot(true, 6000.0, true, 7000.0) == true);
    CHECK(au::sysFieldPickPrefersDot(true, 8000.0, true, 7000.0) == false);
    // P4c a lone hit wins over no hit at all.
    CHECK(au::sysFieldPickPrefersDot(true, 7000.0, false, 7000.0) == true);
    CHECK(au::sysFieldPickPrefersDot(false, 7000.0, true, 7000.0) == false);
    CHECK(au::sysFieldPickPrefersDot(false, 0.0, false, 0.0) == false);
}

// P5 THE INDEX SPACES (F4b). hitOrbitDot returns the PLANET INDEX (the value
// sysSelDot holds and the paint leg compares), while systemOrbits returns the
// vector sorted DESCENDING by depth — so dots[planetIndex] is the WRONG dot
// whenever the sort moves it. Pin the resolver on a vector whose sort order
// differs from its planet order, including the collapsed case where every dot
// shares one screen point (the F2 shape, where hitOrbitDot's own tie-break
// picks the LAST iterate).
TEST(dot_index_resolution_tp10shipcmd) {
    std::vector<au::OrbitDot> dots(3);
    dots[0].planetIndex = 0; dots[0].pos = au::Pt{236, 239}; dots[0].depth = 9000.0;
    dots[1].planetIndex = 1; dots[1].pos = au::Pt{236, 239}; dots[1].depth = 8000.0;
    dots[2].planetIndex = 2; dots[2].pos = au::Pt{300, 200}; dots[2].depth = 7000.0;
    // systemOrbits sorts descending by depth; emulate that order.
    std::vector<au::OrbitDot> sorted{dots[2], dots[1], dots[0]};
    const int hit = au::hitOrbitDot(sorted, au::Pt{300, 200});
    CHECK(hit == 2);
    CHECK(au::sysDotVectorIndex(sorted, hit) == 0);   // NOT dots[2]
    // The collapsed-field shape: every dot at one pixel. The hit is whichever
    // the scan last matched; the resolver must return THAT vector slot, and it
    // must never index out of range.
    const int h2 = au::hitOrbitDot(sorted, au::Pt{236, 239});
    CHECK(h2 >= 0);
    const int vi = au::sysDotVectorIndex(sorted, h2);
    CHECK(vi >= 0 && vi < int(sorted.size()));
    CHECK(sorted[size_t(vi)].planetIndex == h2);
    CHECK(au::sysDotVectorIndex(sorted, 99) == -1);
}

}  // namespace
