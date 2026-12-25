// SPDX-License-Identifier: GPL-3.0-or-later

// tP10-SHIPNAME (docs/re/_wip_tP10SHIPNAME.md F1-F7, law block in
// ui/shipdesign.h). The vendor's ship-NAME dialog: TRIGGER PLANETALLOC msg-1
// tail 0x3ab55 (ship-arm cell w+0xb0 armed, sole stager call 0x3ab63);
// PREDICATE [SHIPDESSCREEN+0xab] != 0 (0x3c9ab test edx,edx / 0x3c9b8);
// RESOLVER modal 0x55748 (title getter 34 "Name Your Ship", buffer =
// design record +0x34 IN PLACE via 0x33c34, maxlen ecx=0x14, ONE OK button
// getter 30, no cancel). Pins below: the geometry arithmetic verbatim from
// 0x55748, the predicate truth table, the port's commit/hand-off laws, and
// the wiring source-scan (the tESC1/tPF1d source-scan pattern).
#include "harness.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>

#include "game/campaign.h"
#include "game/camsave.h"
#include "ui/shipdesign.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
namespace fs = std::filesystem;

const std::string& kRepo() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}

std::string slurp(const std::string& rel) {
    std::ifstream f(kRepo() + "/" + rel);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

// Fixture identical to test_pendingdesign_t631shipinproga2.cpp.
struct Tables {
    ag::StarStats stats;
    std::vector<std::string> names;
    ag::ResearchTree tree;
    std::vector<ag::PlanetItem> items;
    std::vector<ag::Gizmo> gizmos;
    std::vector<ag::DipFile> ai;
};
const Tables& saveTables() {
    static const Tables t = [] {
        Tables x;
        std::string err;
        auto st = ag::StarStats::load(kRepo() + "/extracted/ascend00/starstat.txt", &err);
        if (!st) std::abort();
        x.stats = *st;
        x.names = ag::loadStarNames(kRepo() + "/extracted/ascend00/names.txt", &err);
        x.tree = ag::ResearchTree::loadFromFile(
            kRepo() + "/extracted/ascend00/restree.txt", err);
        x.items = ag::loadPlanItems(kRepo() + "/extracted/ascend00/planitem.txt", err);
        x.gizmos = ag::loadGizmos(kRepo() + "/extracted/ascend00/gizmos.txt", err);
        for (int i = 0; i < 6; ++i) {
            ag::DipFile df;
            char path[256];
            std::snprintf(path, sizeof(path), "%s/extracted/ascend00/race%02d.dip",
                          kRepo().c_str(), i);
            if (!df.loadFromFile(path, &err)) std::abort();
            x.ai.push_back(std::move(df));
        }
        return x;
    }();
    return t;
}

ag::CampaignSaveTables tablesRef() {
    ag::CampaignSaveTables t;
    t.tree = &saveTables().tree;
    t.items = &saveTables().items;
    t.gizmos = &saveTables().gizmos;
    t.aiDip = saveTables().ai;
    return t;
}

std::optional<ag::Campaign> seededCampaign() {
    ag::CampaignConfig cfg;
    cfg.seed = 2024;
    cfg.aiCount = 6;
    cfg.freeForAll = true;
    ag::MapConfig mc;
    mc.seed = 2024;
    std::string err;
    ag::Galaxy g =
        ag::MapGenerator(mc, saveTables().stats, saveTables().names).generate();
    if (g.stars.empty()) return std::nullopt;
    auto camp = std::make_optional<ag::Campaign>(
        cfg, g, &saveTables().tree, saveTables().items, saveTables().gizmos,
        saveTables().ai, &err);
    if (!err.empty()) return std::nullopt;
    return camp;
}

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

bool armShipOrder(ag::Campaign& c, int& star, int& cell) {
    star = playerHome(c);
    if (star < 0) return false;
    const int ship = c.itemByName("Ship");
    if (ship < 0) return false;
    c.setPopForTest(star, c.popCapAt(star));
    cell = int(c.planetAt(star).surfaceCells);
    return c.orderProject(star, ship, cell);
}
}  // namespace

TEST(shipname_band_geometry_tP10Shipname) {
    // 0x55777 edi=0x9b; field x = (640-155)/2 .. +155 (0x557c2..0x557d9).
    // Band h = 4*w+5 (0x55772 shl 2 / 0x5577c add 5), y centred on 480
    // (0x557d1..0x557e7 sar arithmetic = (480-h)/2 for positive h).
    CHECK(au::kShipNameBandW == 0x9b);
    CHECK(au::kShipNameMaxLen == 20);  // ecx 0x14 at 0x3ab89 AND 0x3b08c
    CHECK(std::string(au::kShipNameTitle) == "Name Your Ship");  // getter 34
    CHECK(std::string(au::kShipNameOkLabel) == "OK");  // getter 30 at 0x55840
    for (int w : {5, 7, 8, 9}) {
        const int h = au::shipNameBandH(w);
        CHECK(h == 4 * w + 5);
        const auto f = au::shipNameFieldRect(w);
        CHECK(f.x0 == (640 - 0x9b) / 2);  // 242
        CHECK(f.x1 == f.x0 + 0x9b);       // 397
        CHECK(f.y0 == (480 - h) / 2);
        CHECK(f.y1 == f.y0 + h);
        // OK button 0x55886..0x558ac: x = field.x1-okw-10 .. field.x1-3,
        // y = field.y1-w-5 .. field.y1-2.
        const auto ok = au::shipNameOkRect(f, 12, w);
        CHECK(ok.x0 == f.x1 - 12 - 10);
        CHECK(ok.x1 == f.x1 - 3);
        CHECK(ok.y0 == f.y1 - w - 5);
        CHECK(ok.y1 == f.y1 - 2);
    }
}

TEST(shipname_predicate_tP10Shipname) {
    // 0x3ab5c cmp eax,0xffff / jge skip -> armed required; 0x3c9b6/0x3c9b8
    // test edx,edx / jne branch-B -> a BOUND design is required (unbound =
    // suppressed 0x3c9c0, no dialog).
    CHECK(!au::shipNameDialogOpens(false, true));  // fleet route: not armed
    CHECK(!au::shipNameDialogOpens(false, false));
    CHECK(!au::shipNameDialogOpens(true, false));  // 0x3c9b8 suppresses
    CHECK(au::shipNameDialogOpens(true, true));    // THE dialog
}

TEST(shipname_keystroke_cap_tP10Shipname) {
    // Seam N1 port default: printable ASCII, cap 20 (ecx 0x14 is MEASURED;
    // the widget-internal filter is not — labelled, not claimed).
    CHECK(au::shipNameAcceptChar('A', 0));
    CHECK(au::shipNameAcceptChar(' ', 0));  // 32 printable boundary
    CHECK(!au::shipNameAcceptChar(31, 0));
    CHECK(!au::shipNameAcceptChar(127, 0));
    CHECK(au::shipNameAcceptChar('~', 19));   // 20th char admitted
    CHECK(!au::shipNameAcceptChar('~', 20));  // cap 0x14 refuses the 21st
}

TEST(shipname_pending_name_law_tP10Shipname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    // The dialog's buffer IS the record field (0x3c999 + 0x33c34 in-place):
    // commit writes the queue pair, and a NON-ship queue refuses (0x3c9b6
    // predicate — no bound record, no dialog, no commit).
    CHECK(c.setPendingDesignName(star, "Halcyon"));
    CHECK(c.planetAt(star).pendingDesignNamed);
    CHECK(c.planetAt(star).pendingDesignName == "Halcyon");
    int other = -1;
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) != ag::kPlayer) { other = int(s.id); break; }
    if (other >= 0) CHECK(!c.setPendingDesignName(other, "Nope"));  // no ship
    // HULL CHANGE clears a typed name (redesign 0x49838..0x49867 re-copies
    // the class name UNCONDITIONALLY, ships.md S18 measured 4141/4141).
    CHECK(c.setPendingHullClass(star, 1));
    CHECK(!c.planetAt(star).pendingDesignNamed);
    CHECK(c.planetAt(star).pendingDesignName.empty());
}

TEST(shipname_completion_handoff_tP10Shipname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    CHECK(c.setPendingHullClass(star, 0));  // Small, 70 cost
    CHECK(c.setPendingDesignName(star, "Halcyon"));
    bool done = false;
    for (int t = 0; t < 300 && !c.over(); ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0) { done = true; break; }
    }
    CHECK(done);
    if (!done) return;
    // The vendor's completion 0x49c14 flips the SAME record kind 1->3, so
    // the name needs no move THERE; the port's record is BORN at completion,
    // so the hand-off must carry the typed name (named residue S16 closed).
    bool found = false;
    for (const auto& sh : c.orbiters()) {
        if (sh.orbitStar != star || sh.orbitCell != cell) continue;
        found = true;
        CHECK(sh.designName == std::string("Halcyon"));
    }
    CHECK(found);
}

TEST(shipname_save_roundtrip_tP10Shipname) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, cell = -1;
    if (!armShipOrder(c, star, cell)) return;
    CHECK(c.setPendingDesignName(star, "Halcyon"));
    fs::path p = fs::temp_directory_path() / "camsave_tp10shipname.sav";
    std::error_code ec;
    fs::remove(p, ec);
    std::string err;
    CHECK(ag::writeCampaignSave(c, p.string(), &err));
    auto b = ag::loadCampaignSave(p.string(), tablesRef(), &err);
    CHECK(b != nullptr);
    if (!b) { fs::remove(p, ec); return; }
    CHECK(b->planetAt(star).pendingDesignNamed);
    CHECK(b->planetAt(star).pendingDesignName == "Halcyon");
    std::string what;
    bool eq = ag::campaignStateEqual(c, *b, &what);
    CHECK(eq);
    if (!eq) std::printf("  first differing field: %s\n", what.c_str());
    fs::remove(p, ec);
}

TEST(shipname_wiring_tP10Shipname) {
    // SOURCE SCAN (the tESC1 pattern): the wiring statements exist and the
    // fleet-row route does NOT arm.
    const std::string ui = slurp("rewrite/src/ui/ui.cpp");
    // (a) the planet-screen routes arm (openShipDesign(..., true)) and the
    // fleet msg-5 route 0x51f5d does NOT (false).
    CHECK(ui.find("openShipDesign(\"row pick on armed cell\", true)") !=
          std::string::npos);
    CHECK(ui.find("openShipDesign(\"tile click with Ship pending\", true)") !=
          std::string::npos);
    const size_t fleet = ui.find("openShipDesign(\"fleet row msg-5 right press");
    CHECK(fleet != std::string::npos);
    if (fleet != std::string::npos)
        CHECK(ui.find("false)", fleet) < fleet + 200);
    // (b) the exit leg captures the ask BEFORE designShipStar dies, and the
    // arm is consumed either way (0x3ca6d clears w+0xb0 unconditionally).
    const size_t ask = ui.find("shipNameAsk = true;");
    CHECK(ask != std::string::npos);
    if (ask != std::string::npos) {
        CHECK(ui.find("shipNameStar = designShipStar;", ask) < ask + 200);
        CHECK(ui.find("shipNameArmed = false;", ask) < ask + 400);
        // the fire point runs on the planet screen (the vendor stager runs on
        // PLANETALLOC msg-1, i.e. the planet window's reopen frame).
        CHECK(ui.find("if (shipNameAsk && screen == kScreenPlanet)") > ask);
    }
    // (c) the modal input leg commits through the campaign setters (never
    // writes a name field directly).
    CHECK(ui.find("camp.setOrbiterDesignName(") != std::string::npos);
    CHECK(ui.find("camp.setPendingDesignName(") != std::string::npos);
    // (d) the time pump is suspended while the dialog is up (nested pump
    // 0x541a8/0x5526c/0x54250 suspends the outer pump).
    CHECK(ui.find("autoplay && !shipNameOpen") != std::string::npos);
    CHECK(ui.find("noticeQueue.empty() && !shipNameOpen") !=
          std::string::npos);
}
