// SPDX-License-Identifier: GPL-3.0-or-later
// tPLN2-6 — THE PLANET POPUP "AUTOMATE" BUTTON (D43 planet item 6).
// LAW docs/re/_wip_tPLN26.md A1..A16 (work/r331_disasm.txt byte-exact):
//   ORDER (fn 0x38840 MODE 2, 0x38a38..0x38b89): gate = checker 0x3830c(
//   world, cell, 35) — rule F 0x38576: cell ACTIVE (word+2 bit0), cell item
//   != Ship (0x385a0), NOT already automated (0x385a6); rule D ruins veto;
//   REQUIRES row 51; pop headroom pop-used(+pending add-back 0x383dd) >=
//   UPOP(35)=1. NO empty-queue requirement (contrast mode 0 0x388e2): the
//   tail DISPLACES the queue. The cell's ITEM BYTE IS NOT TOUCHED (0x38b16
//   je-skip for item 35) — the structure stays while it is automated.
//   COST (0x394d8): the CELL'S item byte prices the queue (0x394f1); the x3
//   leg (0x39545) fires only when THAT byte == 35, i.e. the mode-0 build of
//   item 35 (0x38948 wrote byte1 := 35) — a popup Automate of a Factory
//   costs the Factory's COST, not 3.
//   COMPLETION (0x391fe..0x3920d): set the queue cell's state BIT 1 (the
//   ONLY bit-1 writer image-wide — no un-automate path), add NO item, pick
//   NO cell, queue reset 0x39290; event01 fires (0x39117 skips only item 23).
//   POPUP (0x3df4c fallthrough): a NON-EMPTY cell shows ONE line
//   "Automated <name> on <Colour> Square" (prefix iff bit1, 0x3dfbf;
//   suffix SURFACE-only, 0x3dffc); the square-description branch is the
//   EMPTY-cell branch.
#include "game/campaign.h"
#include "ui/indpopups.h"
#include "ui/planetview.h"
#include "ui/planetwin.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;

// The harness has CHECK only; REQUIRE = CHECK + bail (shape guards).
#define REQUIRE(x)                                                      \
    do {                                                               \
        if (!(x)) {                                                    \
            ++ascend::test::failures();                                                \
            std::printf("  FAILED\n  %s:%d REQUIRE %s\n", __FILE__,    \
                        __LINE__, #x);                                 \
            return;                                                    \
        }                                                              \
    } while (0)


inline const std::string& kRepo() {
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

int playerHome(const ag::Campaign& c) {
    for (size_t s = 0; s < c.galaxy().stars.size(); ++s)
        if (c.starOwner(int(s)) == ag::kPlayer) return int(s);
    return -1;
}

// A cell HOLDING an active structure: the home Colony Base cell (items/
// itemCells hold ACTIVE slots only).
int activeCell(ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
        if (ps.itemCells[i] >= 0) return ps.itemCells[i];
    return -1;
}
}  // namespace

// P1 — THE GATE (0x38a65 checker 0x3830c(world, cell, 35); rule F 0x38576):
// refuse an INACTIVE cell (0x3859c je 0x385b5), an ALREADY-AUTOMATED cell
// (0x385a6), a RUINS cell (rule D 0x38519, the port's cellClasses bit3);
// ACCEPT an active non-ship cell, queueing (cell, 35) WITHOUT touching the
// cell's item (0x38b16) and WITHOUT an empty-queue requirement (0x38a38 has
// no 0x388e2 gate — a queue in flight is DISPLACED, tail 0x38a9f).
TEST(automate_gate_law_tpln26) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    REQUIRE(co.has_value());
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    REQUIRE(star >= 0);
    c.setAllTechs(ag::kPlayer, true);  // REQUIRES row 51 (0x38364 leg)
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int cell = activeCell(c, star);
    REQUIRE(cell >= 0);
    REQUIRE(ps.items.size() >= 1);
    const int itemCount0 = int(ps.items.size());
    const int cellItem0 = c.cellItemAt(star, cell);
    REQUIRE(cellItem0 >= 0);

    // REFUSE: an EMPTY (inactive) cell — rule F 0x3859c. Find an empty one.
    int empty = -1;
    for (int cc = 0; cc < ps.surfaceCells && empty < 0; ++cc)
        if (cc != cell && c.cellItemAt(star, cc) < 0 &&
            !(ps.cellClasses[cc] & 8))
            empty = cc;
    REQUIRE(empty >= 0);
    CHECK(!c.automateCell(star, empty));
    CHECK(c.pendingItemFor(star) < 0);

    // REFUSE: RUINS cell (rule D: byte0&8 XOR item==38 vetoes).
    const int cls0 = ps.cellClasses[cell];
    ps.cellClasses[cell] = cls0 | 8;
    CHECK(!c.automateCell(star, cell));
    ps.cellClasses[cell] = cls0;

    // ACCEPT: active non-ship cell. Queue := (cell, 35); the cell's ITEM is
    // UNTOUCHED (the structure stays while it is automated).
    REQUIRE(c.automateCell(star, cell));
    CHECK(c.pendingItemFor(star) == 35);
    CHECK(c.pendingCellFor(star) == cell);
    CHECK(c.cellItemAt(star, cell) == cellItem0);
    CHECK(int(ps.items.size()) == itemCount0);

    // REFUSE: ALREADY AUTOMATED (0x38a8c bit1) — set the flag directly and
    // re-press.
    ps.cellAutomated[cell] = 1;
    CHECK(!c.automateCell(star, cell));
    ps.cellAutomated[cell] = 0;

    // PRE-EMPT (0x38a9f tail, no 0x388e2 empty-queue gate): queue Factory
    // first, then Automate — Automate REPLACES the queue (seam S2: the
    // vendor's queued-ship scuttle has no port analog; a non-ship queue is
    // simply displaced).
    const int factory = c.itemByName("Factory");
    REQUIRE(factory >= 0);
    int fcell = -1;
    for (int cc = 0; cc < ps.surfaceCells && fcell < 0; ++cc)
        if (cc != cell && c.cellItemAt(star, cc) < 0 &&
            !(ps.cellClasses[cc] & 8))
            fcell = cc;
    if (fcell >= 0 && c.orderProject(star, factory, fcell)) {
        CHECK(c.pendingItemFor(star) == factory);
        CHECK(c.automateCell(star, cell));  // displaces, NO empty-queue gate
        CHECK(c.pendingItemFor(star) == 35);
        CHECK(c.pendingCellFor(star) == cell);
    }
}

// P2 — COST OPERAND (0x394d8 0x394f1/0x39545, A12): a MODE-2 Automate queue
// is priced by the CELL'S item (automating the home Colony Base costs its
// table COST), NEVER 3x; the x3 belongs to the MODE-0 shape (a queue whose
// priced cell byte is 35 — the port prices a cell-less/empty-cell 35 queue
// as 3xCOST(35), the tSYSSCR-14 shape).
TEST(automate_cost_operand_tpln26) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    REQUIRE(co.has_value());
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    REQUIRE(star >= 0);
    c.setAllTechs(ag::kPlayer, true);
    const int cell = activeCell(c, star);
    REQUIRE(cell >= 0);
    const int cellItem0 = c.cellItemAt(star, cell);
    REQUIRE(cellItem0 >= 0);
    const ag::PlanetItem* ci = c.planetItem(cellItem0);
    const ag::PlanetItem* a35 = c.planetItem(35);
    REQUIRE(ci && a35);
    REQUIRE(c.automateCell(star, cell));
    // MODE-2: the CELL'S cost, not 3xCOST(35) (unless the cell IS a 35).
    CHECK(c.pendingCostFor(star) == ci->cost);
    CHECK(c.pendingCostFor(star) != 3 * a35->cost || ci->cost == 3 * a35->cost);
    // MODE-0 shape (orderProject 35, cell-less +0x52 == 0xffff): the
    // tSYSSCR-14 x3 stands (3xCOST(35) == 3).
    auto co2 = seededCampaign(11);
    REQUIRE(co2.has_value());
    ag::Campaign& c2 = *co2;
    const int star2 = playerHome(c2);
    REQUIRE(star2 >= 0);
    c2.setAllTechs(ag::kPlayer, true);
    if (c2.orderProject(star2, 35))
        CHECK(c2.pendingCostFor(star2) == 3 * a35->cost);
}

// P3 — COMPLETION (0x391fe..0x3920d + 0x39117 event01): advancing to the
// cost sets the QUEUE CELL's automated flag, adds NO item, keeps the
// structure, clears the queue, and fires the completion notice; the used-pop
// queued-35 charge (0x38e16) is gone after completion.
TEST(automate_completion_tpln26) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    REQUIRE(co.has_value());
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    REQUIRE(star >= 0);
    c.setAllTechs(ag::kPlayer, true);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int cell = activeCell(c, star);
    REQUIRE(cell >= 0);
    const int itemCount0 = int(ps.items.size());
    const int cellItem0 = c.cellItemAt(star, cell);
    REQUIRE(c.automateCell(star, cell));
    // The queued-35 UPOP charge (0x38e16: +UPOP(35)=1 while BYTE[+0x54]==35)
    // is live WHILE the order is queued, and gone once it completes (the
    // after-state is pinned at the end of this test). Measured pre-advance so
    // the charge is observed while BYTE[+0x54] is still 35.
    const int usedBefore = c.usedPopFor(star);
    CHECK(usedBefore == itemCount0 + 1);         // UPOP(35)==1 charge LIVE
    int turns = 0;
    while (c.pendingItemFor(star) >= 0 && turns < 400) { c.advance(); ++turns; }
    CHECK(c.pendingItemFor(star) < 0);           // 0x39296 +0x54 := 0xff
    CHECK(c.pendingCellFor(star) < 0);           // 0x39290 +0x52 := 0xffff
    CHECK(c.cellIsAutomated(star, cell));        // 0x3920d or BYTE[+2],0x2
    CHECK(int(ps.items.size()) == itemCount0);   // NO item added
    CHECK(c.cellItemAt(star, cell) == cellItem0);
    CHECK(!c.cellIsAutomated(star, (cell + 1) % ps.surfaceCells));  // ONLY
                                                                   // the queue cell
    // event01 fires (0x39117 skips ONLY item 23):
    bool notice = false;
    for (const auto& e : c.events())
        if (e.text.find("Construction of Automation is complete on") !=
            std::string::npos)
            notice = true;
    CHECK(notice);
    // The used-pop queued-35 charge is GONE with the queue (0x39296).
    CHECK(c.usedPopFor(star) == itemCount0);
}

// P4 — POPUP TEXT (0x3df4c fallthrough, A9): a NON-EMPTY cell shows ONE
// line "<[Automated ]name>[ on <Colour> Square]" — prefix iff the flag,
// suffix SURFACE-only (orbital drops it); the square-description branch
// belongs to EMPTY cells.
TEST(automate_popup_text_tpln26) {
    REQUIRE_DATA();
    auto co = seededCampaign(2024);
    REQUIRE(co.has_value());
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    REQUIRE(star >= 0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int cell = activeCell(c, star);
    REQUIRE(cell >= 0);
    const auto* pi = c.planetItem(c.cellItemAt(star, cell));
    REQUIRE(pi != nullptr);
    // NOT automated: name + " on <Colour> Square" (surface), NO prefix.
    // (The colour-word law itself is pinned by test_squarepopup_tpf2; here
    // the STRUCTURE of the line is what tPLN2-6 measures.)
    auto si = au::squareInfoLines(c, star, cell);
    REQUIRE(si.lines.size() == 1);
    CHECK(si.lines[0].text.compare(0, pi->name.size(), pi->name) == 0);
    CHECK(si.lines[0].text.find(" on ") != std::string::npos);
    CHECK(si.lines[0].text.size() > pi->name.size() + 4);  // colour word
    CHECK(si.lines[0].text.find("Automated") == std::string::npos);
    // automated: prefix appears.
    ps.cellAutomated[cell] = 1;
    si = au::squareInfoLines(c, star, cell);
    REQUIRE(si.lines.size() == 1);
    CHECK(si.lines[0].text.compare(0, 10, "Automated ") == 0);
    CHECK(si.lines[0].text.compare(10, pi->name.size(), pi->name) == 0);
    CHECK(si.lines[0].hold == 0xf);  // 0x3e054 draw y=2 hold 0xf
    // Orbital cell carrying an item: NO " on ... Square" suffix (0x3dffc).
    const int ring = ps.surfaceCells;
    ps.items.push_back(0);
    ps.itemCells.push_back(ring);
    auto si2 = au::squareInfoLines(c, star, ring);
    REQUIRE(si2.lines.size() == 1);
    CHECK(si2.lines[0].text.find(" on ") == std::string::npos);
    ps.items.pop_back();
    ps.itemCells.pop_back();
}

// P5 — BUTTON LAW COMPOSITION: popupButtonIds appends kPbAutomate exactly
// when the checker passes for item 35 (0x3d533 == the order gate), and the
// ui dispatch calls automateCell (wiring pin).
TEST(automate_button_wiring_tpln26) {
    auto withAuto = au::popupButtonIds(0, [](int item) { return item == 35; });
    bool hasAuto = false;
    for (int id : withAuto) hasAuto = hasAuto || id == au::kPbAutomate;
    CHECK(hasAuto);
    auto without = au::popupButtonIds(0, [](int) { return false; });
    for (int id : without) CHECK(id != au::kPbAutomate);
    // Cancel stays LAST on both paths (0x3d591..0x3d5a4).
    CHECK(!withAuto.empty() && withAuto.back() == au::kPbCancel);
    CHECK(!without.empty() && without.back() == au::kPbCancel);
    // WIRING: ui.cpp dispatches kPbAutomate to Campaign::automateCell and
    // dismisses UNCONDITIONALLY (0x3da8e + parent msg 0x32).
    std::ifstream f(std::string(kRepo()) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    const size_t at = src.find("id == ascend::ui::kPbAutomate");
    CHECK(at != std::string::npos);
    if (at != std::string::npos) {
        const std::string body = src.substr(at, 1600);
        CHECK(body.find("camp.automateCell(planetStar,") != std::string::npos);
        CHECK(body.find("planetPopup.clear()") != std::string::npos);
        CHECK(body.find("(no model)") == std::string::npos);  // refusal gone
    }
}

// P6 — WIRING PINS (source-text): the completion leg sets the flag at the
// 0x3920d analog; usedPopFor carries the queued-35 charge; placementBlock
// carries rule F. (Pure-law tests above are blind to a dropped call site.)
TEST(automate_wiring_pins_tpln26) {
    const std::string R = ASCENDANCY_SOURCE_DIR;
    auto slurp = [&R](const char* p) {
        std::ifstream f(R + p);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string camp = slurp("/rewrite/src/game/campaign.cpp");
    CHECK(camp.find("ps.cellAutomated[size_t(acell)] = 1;  // 0x3920d") !=
          std::string::npos);
    CHECK(camp.find("ps.cellAutomated[size_t(cell)] = 0;  // 0x38a09") !=
          std::string::npos);
    CHECK(camp.find("if (ps.pendingItem == kAutomationItem)") !=
          std::string::npos);
    CHECK(camp.find("ps.pendingItem = kAutomationItem;  // 0x38b26") !=
          std::string::npos);
    CHECK(camp.find("ps.pendingCell = cell;             // 0x38b12") !=
          std::string::npos);
    const std::string pv = slurp("/rewrite/src/ui/planetview.cpp");
    CHECK(pv.find("NotAutomatable") != std::string::npos);
    CHECK(pv.find("camp.cellIsAutomated(star, cell)") != std::string::npos);
    const std::string ip = slurp("/rewrite/src/ui/indpopups.cpp");
    CHECK(ip.find("\"Automated \"") != std::string::npos);
    CHECK(ip.find("camp.cellIsAutomated(star, cell)") != std::string::npos);
}
