// SPDX-License-Identifier: GPL-3.0-or-later
// t410 SYSTEM VIEW + SCREEN STACK pins: the state-16 console table (rects/
// messages verbatim windows.txt), the SHAPEFRAME->record identity + t394
// dims-parity law on the REAL 16battle.shp, the orbital layout law, the
// screen law for id 16, and THE CHAIN (1 -> 16 -> 17 with Escape unwinding
// one level per press — the queue row's named closer). Citations:
// ui/sysview.h header, docs/re/_wip_t410.md F1-F4.
#include "ui/sysview.h"
#include "ui/statuslaw.h"

#include <cstdio>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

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

// Campaign fixture (same shape as test_planetview_t406 — loads the vendor
// tables; nullopt without data, every caller REQUIRE_DATA()s).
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
}  // namespace

// ---- the screen stack: THE CHAIN (named closer of queue row t410) ---------
TEST(sysview_escape_chain_t410) {
    au::ScreenStack st(au::kScreenMap);
    CHECK(st.top() == au::kScreenMap);
    // map -> system view -> planet view (planet.txt info00 route one).
    st.push(au::kScreenSystemView);
    CHECK(st.top() == au::kScreenSystemView);
    st.push(au::kScreenPlanet);
    CHECK(st.top() == au::kScreenPlanet);
    CHECK(st.depth() == 3);
    // Escape unwinds ONE level per press (t252 measured pixel-diff law):
    // 17 -> 16 (NOT straight to the map — the chain depth is the point).
    CHECK(st.escape());
    CHECK(st.top() == au::kScreenSystemView);
    CHECK(st.escape());
    CHECK(st.top() == au::kScreenMap);
    // At the bottom Escape returns false: the standing port quit (t388 law).
    CHECK(!st.escape());
    CHECK(st.top() == au::kScreenMap);
}

TEST(sysview_stack_no_duplicate_levels_t410) {
    au::ScreenStack st(au::kScreenMap);
    st.push(au::kScreenSystemView);
    st.push(au::kScreenPlanet);
    // Re-entering a screen that is already below truncates to it — the
    // stack never stacks a second copy, so unwind depth == navigation depth
    // (the t299 escape-ladder gap class).
    st.push(au::kScreenSystemView);
    CHECK(st.depth() == 2);
    CHECK(st.top() == au::kScreenSystemView);
    st.push(au::kScreenPlanet);
    st.push(au::kScreenStatus);
    // Not-present screens stack (t252: intel opened FROM the species menu
    // Escapes back TO the species menu, not to the galaxy — so a rail-opened
    // screen sits ABOVE what was open); present screens truncate to them.
    CHECK(st.depth() == 4);
    CHECK(st.top() == au::kScreenStatus);
    CHECK(st.levels()[0] == au::kScreenMap);
}

// ---- the state-16 console table (windows.txt verbatim) --------------------
TEST(sysview_console_table_t410) {
    // Rects/messages are the windows.txt state-16 records (file order,
    // _wip_t410 F1 census). A drift here means the table was hand-edited.
    using au::SysCtl;
    CHECK(au::kSysCtlCount == 17);
    struct Exp { const char* name; int x0, y0, x1, y1, msg; };
    const Exp exp[17] = {
        {"TOGGRID",     557, 403, 587, 433, 74},
        {"BATROTLEFT",  479, 403, 493, 433, 50},
        {"BATROTRIGHT", 494, 403, 509, 433, 51},
        {"BATZOOMIN",   518, 403, 548, 418, 54},
        {"BATZOOMOUT",  518, 419, 548, 433, 55},
        {"RECENTER",    596, 442, 626, 472, 71},
        {"TOGELEV",     596, 403, 626, 433, 76},
        {"ABANDON",     479, 442, 548, 472, 84},
        {"My^Items",    479, 103, 548, 133, 804},
        {"Other^Items", 557, 103, 626, 133, 805},
        {"Repeat",      531, 55,  574, 85,  809},
        {"Pass",        479, 55,  522, 85,  807},
        {"Auto",        583, 55,  626, 85,  808},
        {"W",           479, 103, 509, 133, 810},
        {"S",           518, 103, 548, 133, 811},
        {"Z",           557, 103, 587, 133, 813},
        {"I",           596, 103, 626, 133, 812},
    };
    for (int i = 0; i < 17; ++i) {
        const au::SysCtlControl& cc = au::kSysCtl[i];
        CHECK(std::string(cc.name) == exp[i].name);
        CHECK(cc.rect.x0 == exp[i].x0 && cc.rect.y0 == exp[i].y0);
        CHECK(cc.rect.x1 == exp[i].x1 && cc.rect.y1 == exp[i].y1);
        CHECK(cc.sendMessage == exp[i].msg);
    }
    // Hit law: centre of a rect hits it; outside all rects is None.
    CHECK(au::sysCtlFor({572, 418}) == SysCtl::TogGrid);
    CHECK(au::sysCtlFor({611, 457}) == SysCtl::Recenter);
    CHECK(au::sysCtlFor({100, 240}) == SysCtl::None);
    // LAST MATCH WINS resolves the table's own overlaps (t264 scan law):
    // W/S sit inside My^Items' span (file order puts W/S later).
    CHECK(au::sysCtlFor({490, 110}) == SysCtl::W);
    CHECK(au::sysCtlFor({530, 110}) == SysCtl::S);
    // The gutter between the console clusters is inert.
    CHECK(au::sysCtlFor({470, 420}) == SysCtl::None);
}

// ---- SHAPEFRAME->record identity + dims parity on the REAL lib -----------
TEST(sysview_shape_identity_parity_t410) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary lib;
    std::string e;
    if (!lib.load(kRepo + "/extracted/ascend01/data/16battle.shp", &e)) {
        CHECK(!"16battle.shp failed to load");
        return;
    }
    CHECK(lib.count() == 20);  // dims census work/r1/t410_16battle_dims.py
    // No full-screen record exists (F3): the backdrop test must decline it.
    for (int i = 0; i < lib.count(); ++i) {
        const auto& r = lib.record(i);
        CHECK(r.width < 600 || r.height < 400);
    }
    for (int i = 0; i < au::kSysCtlCount; ++i) {
        const au::SysCtl c = static_cast<au::SysCtl>(i);
        const au::SysCtlControl& cc = au::kSysCtl[i];
        const int rec = au::sysCtlShapeRecord(c);
        // tSYSSCR-1 [measured, docs/re/_wip_tSYSSCR1.md F9/F13]: ALL 17
        // SHAPEFRAME identities CONFIRMED by exact-colour fit vs the t338
        // live capture. MyItems FR7 / Abandon FR8 are NO LONGER refused:
        // their records carry NONZERO bbox offsets (k7 left=3 top=1 content
        // 63x28 inside rect 70x31; k8 left=2 top=1 66x29) and fit 1.00 at
        // that offset — the t410 dims-parity REFUSE was the heuristic being
        // wrong, not the mapping.
        CHECK(rec == cc.shapeFrame);  // IDENTITY law (t394, now 17/17)
        if (rec < 0 || rec >= lib.count()) continue;
        const auto& r = lib.record(rec);
        if (c == au::SysCtl::MyItems) {
            CHECK(r.width == 63 && r.height == 28 && r.left == 3 &&
                  r.top == 1);
            continue;
        }
        if (c == au::SysCtl::Abandon) {
            CHECK(r.width == 66 && r.height == 29 && r.left == 2 &&
                  r.top == 1);
            continue;
        }
        // DIMS PARITY: shape == rect minus 1 on both axes (t394 law re-run).
        // tA1 BBOX-DIFF LAW: content == the full inclusive rect span.
        CHECK(int(r.width) == cc.rect.x1 - cc.rect.x0 + 1);
        CHECK(int(r.height) == cc.rect.y1 - cc.rect.y0 + 1);
    }
    // tSYSSCR-1: the W/S/Z/I records (k12/k13/k15/k14) are the DEVICE-MODE
    // faces — exactly the 31x31 rects; in the no-ship OBJECT mode the vendor
    // paints the wide k7/k9 faces over that row (F11 rect algebra, F13 fit:
    // k12..k15 match NOTHING in the t338 capture, 0.17..0.44 best).
    for (au::SysCtl c : {au::SysCtl::W, au::SysCtl::S, au::SysCtl::Z,
                         au::SysCtl::I}) {
        const auto& r = lib.record(au::sysCtlShapeRecord(c));
        CHECK(int(r.width) == 31 && int(r.height) == 31);
    }
}

// ---- tSYSSCR-1: the 16battle.TMP full-screen chrome record ---------------
TEST(sysview_tmp_backdrop_tsysscr1) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary lib;
    std::string e;
    if (!lib.load(kRepo + "/extracted/ascend01/data/16battle.tmp", &e)) {
        CHECK(!"16battle.tmp failed to load");
        return;
    }
    // F3: the .tmp files are shape containers (magic '1.10'), n=1, record 0
    // full-screen 640x480 — the state-16 chrome (geometry EXACT vs the t338
    // capture at frame/divider/console: F4; palette bit-replication: F5).
    CHECK(lib.count() == 1);
    const auto& r = lib.record(0);
    CHECK(r.width == 640 && r.height == 480);
    // decode walks (the V-law k==0 stream at rec+8): must complete.
    std::vector<uint8_t> px;
    CHECK(lib.decode(0, px));
    CHECK(px.size() == size_t(640) * 480);
}

// ---- tSYSSCR-1: spectral-class names (static.txt 178..190 verbatim) ------
TEST(sysview_star_class_tsysscr1) {
    // The 13 starstat TYPE_0..TYPE_12 names in slot order; the t338 capture
    // self-verifies slot 12: Icarus (type 12) header reads "Red Dwarf".
    CHECK(std::string(au::sysStarClass(0)) == "Blue Giant");
    CHECK(std::string(au::sysStarClass(1)) == "Pink-Red Giant");
    CHECK(std::string(au::sysStarClass(12)) == "Red Dwarf");
    CHECK(au::sysStarClass(13) == nullptr);
    CHECK(au::sysStarClass(-1) == nullptr);
}

// ---- orbital layout law ----------------------------------------------------
TEST(sysview_orbit_layout_t410) {
    // angle wrapped into [0, 2pi), deterministic; radius ladder linear.
    for (int i = 0; i < 64; ++i) {
        CHECK(au::orbitAngle(i) >= 0.0 && au::orbitAngle(i) < 6.283185307179586);
        CHECK(au::orbitAngle(i) == au::orbitAngle(i));  // pure
    }
    CHECK(au::orbitAngle(0) == 0.0);
    CHECK(au::orbitRadius(0) == 60.0);
    CHECK(au::orbitRadius(4) == 60.0 + 34.0 * 4);
    // FIT LAW (the ui systemCam default focal, zs = 1): the outer ring of a
    // 5-body system (196 px) sits inside the BatModeWnd half-height 232.
    CHECK(au::orbitRadius(4) <= 232.0);
    // hitOrbitDot on hand-built dots: at the dot, near it, far from it.
    std::vector<au::OrbitDot> dots;
    au::OrbitDot a; a.planetIndex = 0; a.pos = au::Pt{100, 100}; a.radius = 7;
    au::OrbitDot b; b.planetIndex = 2; b.pos = au::Pt{300, 200}; b.radius = 4;
    dots.push_back(a); dots.push_back(b);
    CHECK(au::hitOrbitDot(dots, {100, 100}) == 0);
    CHECK(au::hitOrbitDot(dots, {305, 203}) == 2);
    CHECK(au::hitOrbitDot(dots, {100, 300}) == -1);
}

TEST(sysview_orbit_dots_campaign_t410) {
    REQUIRE_DATA();
    const auto camp = seededCampaign();
    if (!camp) { CHECK(!"fixture failed"); return; }
    au::SysFieldCam cam;  // tSYSSCR-2: the measured field camera replaces
                          // the cosmos Camera3d for the system field
    // Find one owned star and one neutral star (seeded 2024 campaign).
    int owned = -1, neutral = -1;
    for (const auto& s : camp->galaxy().stars) {
        if (camp->starOwner(s.id) == ag::kPlayer && owned < 0) owned = s.id;
        if (camp->starOwner(s.id) < 0 && neutral < 0) neutral = s.id;
    }
    CHECK(owned >= 0);
    CHECK(neutral >= 0);
    if (owned < 0 || neutral < 0) return;
    const auto odots = au::systemOrbits(*camp, owned, cam);
    const auto& s = camp->galaxy().stars[size_t(owned)];
    CHECK(int(odots.size()) == int(s.planets.size()));  // every body shows
    // Colonisation law: ONE PlanetState per star (t406) -> planet INDEX 0 is
    // the colonised world, the rest are bare. tP9SYSDEPTH-1: the vector is
    // now sorted DESCENDING by the vendor depth key (0x1a39c sort law,
    // docs/re/_wip_tP9SYSWITE1.md W11), so the colonised body is found by
    // planetIndex, not by vector position.
    const au::OrbitDot* colonised = nullptr;
    for (const auto& d : odots) if (d.colonised) colonised = &d;
    CHECK(colonised && colonised->planetIndex == 0);
    for (const auto& d : odots) if (d.planetIndex != 0) CHECK(!d.colonised);
    CHECK(!odots.empty() && odots[0].owner == ag::kPlayer);
    // tP9SYSDEPTH-1: the vector IS depth-sorted descending (0x1a39c sort of
    // list OBJ win+0x1d36 under comparator 0x1a364 = DESCENDING by float
    // item+0x2f = the perspective divisor; renderer 0x1a4f8 then walks
    // forward = far-first painter's algorithm).
    for (size_t i = 1; i < odots.size(); ++i)
        CHECK(odots[i - 1].depth >= odots[i].depth);
    // Neutral system: no dot is colonised.
    const auto ndots = au::systemOrbits(*camp, neutral, cam);
    for (const auto& d : ndots) CHECK(!d.colonised);
    // Determinism: same inputs, same pixels (zero rng).
    const auto again = au::systemOrbits(*camp, owned, cam);
    CHECK(again.size() == odots.size());
    for (size_t i = 0; i < again.size() && i < odots.size(); ++i) {
        CHECK(again[i].pos.x == odots[i].pos.x);
        CHECK(again[i].pos.y == odots[i].pos.y);
    }
    // Out-of-domain star: empty, never a crash.
    CHECK(au::systemOrbits(*camp, -1, cam).empty());
    CHECK(au::systemOrbits(*camp, int(camp->galaxy().stars.size()) + 5, cam)
              .empty());
}

// ---- the screen law for id 16 ---------------------------------------------
TEST(sysview_screen_law_t410) {
    CHECK(au::kScreenSystemView == 16);  // windows.txt STATE id, t338 edx
    CHECK(au::screenKnown(au::kScreenSystemView));
    CHECK(std::string(au::screenShapeLib(au::kScreenSystemView)) ==
          "16battle.shp");  // TYPE-100 ln1140-1142 EXPLICIT naming
    CHECK(std::string(au::screenName(au::kScreenSystemView)) ==
          "System Display");  // help.txt ln1149 verbatim
    // COSMOSWnd's STATE list "4 1 3 7 13" excludes 16: NO rail button is
    // active in the system view (the t369 NEXTTURN-stuck note, table-cited).
    for (int b = 0; b < au::kRailButtonCount; ++b)
        CHECK(!au::railActive(static_cast<au::RailButton>(b),
                              au::kScreenSystemView));
    // 13 (NEGSCREEN) stays unknown; 16 joins the known set.
    CHECK(!au::screenKnown(13));
}

// ---- tSYS2-A: the row-click selection law + the measured field marker ------
// Witnesses (docs/re/_wip_tSYS2A.md F3/F4b/F6, offline pixel measurement of
// the banked debugger captures): t9G gB CRELL 79_crell_after -> 81_row_after
// (click (543,250) row band 1, banked fn_entry edx=0x2701d4 Crell II) and
// t9E a1 VEGA 11_ve_after -> 13_row_after (click (543,268), banked row-1
// Vega II). The marker: 25x24 px 1-px white hollow rect, CRELL
// (279,204)-(303,227), VEGA (231,203)-(255,226), centred on the body's
// floating position, painted UNDER the body art.
TEST(sysview_rowhit_tsys2a) {
    // Witness clicks both land in ROW BAND 1 (the banked fn_entry record is
    // the row-1 object in both runs).
    CHECK(au::sysRowHit(au::Pt{543, 250}) == 1);
    CHECK(au::sysRowHit(au::Pt{543, 268}) == 1);
    // Band algebra: interior 474,142-632,394 / pitch 84 (name bands
    // 147/231/315). Row 0 = the top band, row 2 ends exactly at 394.
    CHECK(au::sysRowHit(au::Pt{480, 142}) == 0);
    CHECK(au::sysRowHit(au::Pt{480, 225}) == 0);
    CHECK(au::sysRowHit(au::Pt{480, 226}) == 1);
    CHECK(au::sysRowHit(au::Pt{480, 310}) == 2);
    CHECK(au::sysRowHit(au::Pt{480, 393}) == 2);
    // Outside the list = no row (the console buttons are hit FIRST in the
    // ui.cpp chain; sysRowHit itself must stay list-local).
    CHECK(au::sysRowHit(au::Pt{480, 394}) == -1);   // y1 exclusive
    CHECK(au::sysRowHit(au::Pt{480, 141}) == -1);   // above the list
    CHECK(au::sysRowHit(au::Pt{474, 200}) == -1);   // frame column x0
    CHECK(au::sysRowHit(au::Pt{475, 200}) == 0);    // interior starts x0+1
    CHECK(au::sysRowHit(au::Pt{632, 200}) == 0);
    CHECK(au::sysRowHit(au::Pt{633, 200}) == -1);
    CHECK(au::sysRowHit(au::Pt{238, 250}) == -1);   // the field, not the list
}

TEST(sysview_selmarker_tsys2a) {
    // THE WITNESS RECTS (measured px, both pairs): box = pos - (12,12) ..
    // pos + (12,11) inclusive => 25 px wide, 24 px tall.
    const au::Rect c = au::sysSelBox(au::Pt{291, 216});  // CRELL dot pos
    CHECK(c.x0 == 279 && c.y0 == 204 && c.x1 == 303 && c.y1 == 227);
    const au::Rect v = au::sysSelBox(au::Pt{243, 215});  // VEGA dot pos
    CHECK(v.x0 == 231 && v.y0 == 203 && v.x1 == 255 && v.y1 == 226);
    CHECK(c.x1 - c.x0 + 1 == au::kSysSelBoxW);  // 25 measured
    CHECK(c.y1 - c.y0 + 1 == au::kSysSelBoxH);  // 24 measured
}

// WIRING PINS (the grep-style precedent = starclick_wiring_tstarclick): the
// row-click selection + marker paint must stay WIRED in ui.cpp, not just
// available as pure functions.
TEST(sysview_rowclick_wiring_tsys2a) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    // (1) the state-16 click chain consults sysRowHit AFTER the console
    // buttons (the else-if chain order = console first, list second, field
    // third — the windows.txt hit-order law).
    const size_t ctl = src.find("const SysCtl ctl = sysCtlFor(p);");
    const size_t row = src.find("sysRowHit(p)");
    const size_t dots = src.find("const auto dots = systemOrbits(camp, selected,");
    CHECK(ctl != std::string::npos && row != std::string::npos &&
          dots != std::string::npos);
    if (ctl == std::string::npos || row == std::string::npos ||
        dots == std::string::npos)
        return;
    CHECK(ctl < row && row < dots);
    // (2) the row branch SETS the selection state (sysSelRow + sysSelDot).
    // tP10-SHIPCMD-L2 WINDOW WIDENING (docs/re/_wip_tP10SHIPL2_F2.md F4):
    // the sysRowHit branch now BRANCHES FIRST on pane mode — in ship-detail
    // mode (sysSelRow>=0 && sysSelShip>=0) the click runs the vendor mode-2
    // arm 0x15fed gizmo-row handler; the object-list arm (which sets
    // sysSelRow/sysSelDot) follows in the else. The pin window covers both
    // arms; the ordering law (console < rowhit < dots) is unchanged.
    const std::string blk = src.substr(row, 5900);  // tP10-OTHERITEMS widened (mode-branch insert)
    CHECK(blk.find("sysSelRow = row;") != std::string::npos);
    CHECK(blk.find("sysSelDot = rows[size_t(row)].ship") != std::string::npos);
    // (3) the field painter draws the marker when d.planetIndex == sysSelDot
    // (the measured 25x24 white hollow rect, sysSelBox).
    const size_t mk = src.find("if (d.planetIndex == sysSelDot)");
    CHECK(mk != std::string::npos);
    if (mk != std::string::npos) {
        const std::string mblk = src.substr(mk, 400);
        CHECK(mblk.find("sysSelBox(d.pos)") != std::string::npos);
        CHECK(mblk.find("255, 255, 255") != std::string::npos);
    }
    // (4) the OLD uncited colonised-dot ring is GONE (the witness entry frames
    // show no ring around colonised bodies — _wip_tSYS2A F3/F6).
    CHECK(src.find("colonised ring (CVD: shape, not colour alone)") ==
          std::string::npos);
    // (5) fresh-entry resets: the sysSelDot reset sites and the sysSelRow
    // reset sites are the SAME COUNT (fresh-entry law: the row selection must
    // never leak across system-view entries; both reset together at every
    // entry site — two entry sites + the declarations).
    auto count = [&src](const std::string& needle) {
        int n = 0;
        size_t p = 0;
        while ((p = src.find(needle, p)) != std::string::npos) {
            ++n;
            p += needle.size();
        }
        return n;
    };
    const int dotReset = count("sysSelDot = -1") +
                         count("sysSelDot = sysSelRow = -1");
    const int rowReset = count("sysSelRow = -1");  // incl. the paired site
    CHECK(dotReset >= 2);
    // tP10-SHIPCMD-L2: the My^Items PANE-EXIT arm (vendor 0x158c0, msg 804:
    // [win+0xb9] := 1, repaint — it does NOT touch the field selection
    // [win+0xaf]) clears sysSelRow WITHOUT sysSelDot. That arm is one legal
    // unpaired sysSelRow reset: the detail-pane selection and the
    // field-marker selection are SEPARATE vendor bytes (0xac vs 0xaf), so
    // leaving the field marker up while the pane returns to the object list
    // is the measured behaviour. tP10-SHIPCMD-L6 adds the SECOND legal
    // unpaired site: the accepted-attack commit tail (0x15e7e/0x15e9b, the
    // same [win+0xb9]:=1 pane reset, again without touching [win+0xaf]).
    // tP10-SHIPL6-TARGETS adds the THIRD and FOURTH: the planet-target and
    // lane-target accepted-attack commit tails (0x4c794/0x4ca50 accept ->
    // the SAME 0x1b9b4 mode-clear + 0x15e7e/0x15e9b pane reset, [win+0xaf]
    // untouched — docs/re/_wip_tP10SHIPL6TARGETS.md F10 post-commit law).
    // tP10-REPEAT-PORT adds the FIFTH: the Repeat arm's shared commit tail
    // 0x15e7c ([win+0xb9]:=1 + [win+0xb1]:=0 at 0x15e9b, [win+0xaf] the
    // selected FIELD object untouched — docs/re/_wip_tP10PANECTRLS.md F16;
    // the arm 0x15ad6 zeroes [win+0xb0] BEFORE posting, so the rail store
    // is gone too — the port's sysSelRow/sysSelGizRow/sysArmedGiz drop,
    // sysSelShip stands).
    // Entry sites still reset both together.
    // tP10-OTHERITEMS +1: the Other^Items arm 0x158f3 clears the pane row
    // selection like the My^Items arm (F1: byte-identical shape, mode 4).
    CHECK(rowReset == dotReset + 6);
    CHECK(count("pane -> object list") >= 1);  // the My^Items exit is wired
}

// ---- tSYS2-FRAME (D43 item 1): the upper-right button FRAME --------------
// MEASURED law (docs/re/_wip_tSYS2FRAME.md F2-F6, offline on the t338 live
// capture dbg-t338-20261107-224027/10_state16_screen.png + the decoded
// 16battle.shp/.tmp planes; scripts/tSYS2frame_attr.py, tSYS2frame_k10.py,
// tSYS2frame_tiling.py, tSYS2frame_bbox.py):
//   * 16battle.tmp rec0 paints ZERO px above y141 over the rail x474..632
//     (band census header 0/8109, row1 0/4929, gutter 0/2703, row2 0/4929,
//     gutter 0/1272) — that hole IS the user's "frame is missing around the
//     buttons in the upper right".
//   * 16battle.shp RECORD 10 blitted at (466,0) IS the upper-rail chrome:
//     exact-colour fit 13756/14132 painted px = 0.9734 with a SHARP +-1px
//     optimum (13445 -> 5411/5365 one px off), residual entirely inside the
//     dynamic header band y10..33 x482..629 (name/class/sun/emblem, painted
//     OVER the chrome).
//   * the two chrome records TILE the rail with ZERO overlap (k10 rows
//     y0..140, .tmp rows y141..478) and their union is 3824/3824 = 1.0000
//     exact on the divider column x466..473.
TEST(sysview_rail_frame_tsys2frame) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary lib;
    std::string e;
    if (!lib.load(kRepo + "/extracted/ascend01/data/16battle.shp", &e)) {
        CHECK(!"16battle.shp failed to load");
        return;
    }
    CHECK(lib.count() > au::kSysRailFrameRec);
    // THE MEASURED CONSTANTS (F4/F5): record 10 at anchor (466,0). Mutating
    // any of them moves the pin — the fit is a sharp +-1px optimum (13445
    // exact at (466,0) vs 5411/5365 one px off) and k11/k19 fail the identity
    // checks below, so a wrong constant cannot pass this test.
    CHECK(au::kSysRailFrameRec == 10);
    CHECK(au::kSysRailFrameX == 466);
    CHECK(au::kSysRailFrameY == 0);
    const auto& r = lib.record(au::kSysRailFrameRec);
    // The ANCHOR IS THE CONTENT CORNER: bbox left/top are zero, so the blit
    // needs no bbox offset (contrast k7 MyItems (3,1) / k8 ABANDON (2,1)).
    CHECK(r.left == 0 && r.top == 0);
    // The record covers the measured rail region x466..638 y0..140 from the
    // anchor (the tA1 bbox-diff dims read gives 174x142; the walk yields the
    // same extent).
    CHECK(int(r.width) >= 173);
    CHECK(int(r.height) >= 141);
    CHECK(au::kSysRailFrameX + int(r.width) >= 639);  // x466+173 = x638 inclusive
    CHECK(au::kSysRailFrameY + int(r.height) >= 141);
    // The measured chrome plane: decode and check the painted footprint spans
    // the full rail width in the gutter rows AND paints ZERO px inside the
    // five upper button rects (windows.txt verbatim rects) — the wells are
    // transparent, so the button faces land on the chrome unchanged.
    std::vector<uint8_t> px;
    if (!lib.decode(au::kSysRailFrameRec, px)) { CHECK(!"k10 decode"); return; }
    const int W = int(r.width), H = int(r.height);
    CHECK(px.size() == size_t(W) * size_t(H));
    auto paintedAt = [&](int sx, int sy) {
        const int x = sx - au::kSysRailFrameX, y = sy - au::kSysRailFrameY;
        return x >= 0 && y >= 0 && x < W && y < H && px[size_t(y) * W + x] != 0;
    };
    // full-width chrome rows (the measured full-paint rows: 0..6, 38..54,
    // 86..102, 134..140 — tSYS2-FRAME F5): every column painted.
    for (int sy : {0, 3, 40, 50, 90, 100, 135, 140})
        for (int sx = 466; sx <= 638; sx++)
            if (!paintedAt(sx, sy)) { CHECK(!"rail frame gutter row unpainted"); sx = 639; }
    // ZERO paint inside each button rect (the wells belong to the FACE
    // records) — and this is the IDENTITY discriminator among the THREE
    // 174x142 records the lib holds: k11 paints 496 px and k19 paints 4340 px
    // inside those same rects, and only k10 fills all eight measured gutter
    // rows (1384 px vs 907 for both k11 and k19); tools/tframe_ident.cpp.
    const au::Rect kBtns[] = {{479, 55, 522, 85},   {531, 55, 574, 85},
                              {583, 55, 626, 85},   {479, 103, 548, 133},
                              {557, 103, 626, 133}};
    for (const auto& b : kBtns) {
        int n = 0;
        for (int y = b.y0; y <= b.y1; y++)
            for (int x = b.x0; x <= b.x1; x++)
                if (paintedAt(x, y)) n++;
        CHECK(n == 0);
    }
    // The eight measured full-width chrome rows (0..6, 38..54, 86..102,
    // 134..140) are FULLY painted: 8 rows x 173 columns = 1384 px (k11/k19
    // paint only 907 — the identity discriminator above).
    {
        int gut = 0;
        for (int sy : {0, 3, 40, 50, 90, 100, 135, 140})
            for (int sx = 466; sx <= 638; sx++)
                if (paintedAt(sx, sy)) gut++;
        CHECK(gut == 8 * 173);
    }
    // The divider column x466..473 is painted for the record's WHOLE height
    // (the .tmp paints y141..478 of the same column: 3824/3824 union exact).
    for (int y = 0; y < H; y++)
        for (int x = 466; x <= 473; x++)
            if (!paintedAt(x, y)) { CHECK(!"divider column unpainted"); y = H; }
    // The .tmp backdrop must NOT paint the upper rail (else the two records
    // would overlap and the tiling law would be wrong).
    ascend::formats::ShapeLibrary tmp;
    if (!tmp.load(kRepo + "/extracted/ascend01/data/16battle.tmp", &e)) {
        CHECK(!"16battle.tmp failed to load");
        return;
    }
    std::vector<uint8_t> tp;
    if (!tmp.decode(0, tp)) { CHECK(!"tmp rec0 decode"); return; }
    int overlap = 0;
    for (int y = 0; y < H; y++)
        for (int x = 466; x <= 638; x++)
            if (paintedAt(x, y) && tp[size_t(y) * 640 + x] != 0) overlap++;
    CHECK(overlap == 0);
}

// WIRING PIN (grep-style precedent sysview_rowclick_wiring_tsys2a): the frame
// blit must stay WIRED into the state-16 paint path, before the console faces,
// and the invented kLane viewport rect must stay REMOVED (measured: zero
// (120,120,120) px on any of the four viewport edges; its right edge sat ON
// the divider chrome column the two records paint 3824/3824 exact).
TEST(sysview_rail_frame_wiring_tsys2frame) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    // (1) the blit call exists EXACTLY ONCE. tSYS2-DETAIL UPDATE: the call
    // is now MODE-SELECTING (frame record k10 default / k19 planet-detail /
    // k11 ship-detail per wip_tSYS2DETAIL F3, fit 1.0000 on both row-click
    // witnesses); the pinned anchor is the call head + the default record.
    const std::string call = "blitShape(ren, kLibs[6],";
    size_t frameBlit = src.find(call);
    CHECK(frameBlit != std::string::npos);
    CHECK(src.find(call, frameBlit + 1) == std::string::npos);
    CHECK(src.find("kSysRailFrameRec,\n                      kSysRailFrameX") !=
          std::string::npos);
    // (2) THE GUARD IS LIVE: the immediately-preceding statement is the
    // un-negated state-16 gate (a `false &&`/`!(...)` guard would keep the
    // text and kill the paint — the mutation this pin exists to catch).
    const size_t ifPos = src.rfind("if (", frameBlit);
    CHECK(ifPos != std::string::npos);
    const std::string guard = src.substr(ifPos, frameBlit - ifPos);
    CHECK(guard.find("screen == kScreenSystemView") != std::string::npos);
    CHECK(guard.find("kLibs[6].count() > 10") != std::string::npos);
    CHECK(guard.find("false") == std::string::npos);
    CHECK(guard.find("!") == std::string::npos);
    CHECK(guard.find("//") == std::string::npos);  // the call is not commented out
    // (3) ORDER: the .tmp full-screen backdrop first, then the rail frame,
    // then the console faces + header text (all downstream of `faces`).
    const size_t tmpBlit = src.find("blitShape(ren, kLibs[10], 0, 0, 0)");
    const size_t faces = src.find("const int batLib = libFor(kScreenSystemView)");
    CHECK(tmpBlit != std::string::npos && faces != std::string::npos);
    if (tmpBlit == std::string::npos || faces == std::string::npos) return;
    CHECK(tmpBlit < frameBlit);
    CHECK(frameBlit < faces);
    // (4) the invented grey viewport rect stays GONE from the state-16 branch
    // (the clip stays): no RenderDrawRect(&vf) and no kLane colour in it.
    const size_t vfx = src.find("SDL_Rect vf{kBatModeWnd.x0 - 1");
    CHECK(vfx != std::string::npos);
    const std::string vblk = src.substr(vfx, 700);
    CHECK(vblk.find("SDL_RenderDrawRect(ren, &vf)") == std::string::npos);
    CHECK(vblk.find("kLane.r") == std::string::npos);
}

// WIRING PIN tSYS2-SUN (D43 item 3; docs/re/_wip_tSYS2SUN.md F1/F6, t338
// capture column census x233..239 y230..330): the SUN is an OBJECT standing
// on the plane at the disc CENTRE (stalk foot plane (-0.13,-0.11) via the
// F9 camera law) with its OWN 1-px pal144 (211,255,8) dropline under the
// disc (69 pure stalk px at x236 y248..322; neighbours hold only warm disc
// colours -> the disc overpaints the stalk top => draw stalk BEFORE disc).
// The port previously drew glow circles with NO stalk.
TEST(sysview_sunstalk_wiring_tsys2sun) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    const size_t sun = src.find("const Pt sun = fieldProject(\n                            systemCam, 0.0, 0.0,\n                            sysSunHeightCells(systemCam.zs));");
    CHECK(sun != std::string::npos);
    if (sun == std::string::npos) return;
    // (1) the foot projection fieldProject(systemCam, 0, 0, 0) exists and
    // (2) a pal144 stalk line foot->sun is drawn BEFORE the glow circles
    // (the stalk-first order is the measured overpaint law).
    const size_t foot = src.find("fieldProject(systemCam, 0.0, 0.0, 0.0)", sun);
    CHECK(foot != std::string::npos && foot - sun < 1200);
    const size_t stalkCol = src.find("SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);", sun);
    const size_t stalkLine = src.find("SDL_RenderDrawLine(ren, sunFoot.x, sunFoot.y, sun.x, sun.y);", sun);
    // tP10-SUNSIZE: the sun's BODY is now the suns.shp sprite (the old
    // filledCircle(...,12) glow is the no-lib fallback at the measured r9);
    // the stalk-first ordering law is unchanged, so pin the ordering against
    // whatever the body draw is — the first body op after the stalk line.
    const size_t glow = src.find("blitShapeScaleF(", sun);
    CHECK(stalkCol != std::string::npos);
    CHECK(stalkLine != std::string::npos);
    CHECK(glow != std::string::npos);
    if (stalkCol == std::string::npos || stalkLine == std::string::npos ||
        glow == std::string::npos) return;
    CHECK(stalkCol < stalkLine);
    CHECK(stalkLine < glow);   // stalk UNDER the disc (t338 overpaint law)
}

// tP10-SUNSIZE WIRING PIN (docs/re/_wip_tP10SUNSIZE.md F1..F6): the field sun
// is the STAR's ART RECORD, not a glow circle. Legs: (a) the vendor's field
// star item is built with CLASS 1 = suns.shp and RECORD = star type
// (_wip_tSYS2PLANETART F4, _wip_tSYS2LANES-F20) and renderer 0x1a4f8's shape
// arm 0x1a6d8 blits [item+7] at scale [item+0xf]; (b) the t338 field sun's
// index set is EXACTLY suns.shp rec [star sunType]'s warm set (probe3/probe7:
// rec 12 covers all 22 measured warm families, no other record does); (c) its
// measured field extent is 18x19 px and rec 12's bbox-diff content 76x77 at
// the field sprite scale 0.25 (0x1c5a3..0x1c77d) draws 19x19. The old three
// flat filledCircle glow rings (25 px across) were wrong in both size and
// substance; the "vendor sun is 195x50" premise was a scattered-family bbox
// over the sun PLUS two warm planets (F1 refutes it).
TEST(sysview_sunart_wiring_tp10sunsz) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    const size_t sun = src.find("auto drawSun = [&] {");
    CHECK(sun != std::string::npos);
    if (sun == std::string::npos) return;
    const std::string body = src.substr(sun, 6200);
    // the body is the suns.shp record for THIS star, at the field sprite scale
    CHECK(body.find("statusSunSelector(") != std::string::npos);
    CHECK(body.find("kLibs[7]") != std::string::npos);   // suns.shp (t427 order)
    CHECK(body.find("blitShapeScaleF(") != std::string::npos);
    CHECK(body.find("sysFieldSpriteScale(systemCam.zs)") != std::string::npos);
    // the flat glow survives ONLY as the no-lib fallback (inside the
    // `if (!artDrawn)` guard), and at the MEASURED disc radius 9, not 12.
    const size_t guard = body.find("if (!artDrawn)");
    CHECK(guard != std::string::npos);
    CHECK(body.find("filledCircle(ren, sun.x, sun.y, 9)") > guard);
    CHECK(body.find("filledCircle(ren, sun.x, sun.y, 12)") == std::string::npos);
    // and the hover hit shape follows the drawn shape (sysHoverHit sunArt arg)
    const size_t hv = src.find("SysHoverArt sunArt;");
    CHECK(hv != std::string::npos);
    CHECK(src.find("laneArt, artScale, sunArt, artScale)") > hv);
}

// ---- tSYS2-LANES-P: the lane dropline LAW (docs/re/_wip_tSYS2LANES.md
// F14/F15/F16) ---------------------------------------------------------------
// Vendor: system-view kind-3 lane items are VERTICAL droplines stub ->
// plane-foot (updater 0x1bfa4 arm 0x1c607 reads the lane cached triple =
// unit(B-A)*(25/22|B-A|+2000), direction EXACT 58/58 in 56.sav; 0x1c7b4
// replaces y with the plane constant; 0x1c9a7 colour test stub-above-plane),
// pal144 above / pal114 below, visibility = lane+0x20 & viewer mask (F3).
TEST(sysview_lanes_law_tsys2lanesp) {
    REQUIRE_DATA();
    const auto camp = seededCampaign();
    if (!camp) { CHECK(!"fixture failed"); return; }
    au::SysFieldCam cam;
    int home = camp->homeStarFor(ag::kPlayer);
    if (home < 0) { CHECK(!"no home star"); return; }
    const auto drops = au::systemLaneDrops(*camp, home, cam);
    // Every drop corresponds to a lane INCIDENT to home and visible; count
    // matches the incident-and-visible census.
    int expect = 0;
    for (size_t li = 0; li < camp->galaxy().lanes.size(); ++li)
        if ((camp->galaxy().lanes[li].a == home ||
             camp->galaxy().lanes[li].b == home) &&
            camp->laneVisibleTo(int(li), ag::kPlayer))
            ++expect;
    CHECK(int(drops.size()) == expect);
    // Stub radius: the horizontal radius of every stub is kLaneStubCells
    // (the stub lies ON the lane direction at fixed field radius).
    const auto& hs = camp->galaxy().stars[size_t(home)];
    size_t k = 0;
    for (size_t li = 0; li < camp->galaxy().lanes.size() && k < drops.size(); ++li) {
        const auto& ln = camp->galaxy().lanes[li];
        if (!(ln.a == home || ln.b == home) ||
            !camp->laneVisibleTo(int(li), ag::kPlayer)) continue;
        const int other = ln.a == home ? ln.b : ln.a;
        const auto& fs = camp->galaxy().stars[size_t(other)];
        double dx = double(fs.x) - hs.x, dy = double(fs.y) - hs.y,
               dz = double(fs.z) - hs.z;
        const double n = std::sqrt(dx*dx + dy*dy + dz*dz);
        if (n < 1e-9) continue;
        dx /= n; dy /= n; dz /= n;
        const double ca = std::cos(cam.yaw), sa = std::sin(cam.yaw);
        // foot projects the plane point (R*rot(dir), 0); invert the field
        // camera depth from the foot row to check the horizontal radius.
        const double Yf = au::fieldDepthY(cam, drops[k].foot.y);
        const double Xf = (drops[k].foot.x - cam.cx) /
                          ((drops[k].foot.y - cam.H) * cam.s0);
        // The stub is at 3-D radius kLaneStubCells (z = dz*R), so its
        // HORIZONTAL radius is R*sqrt(dx^2+dy^2) <= R — the invariant the
        // screen pins is DIRECTION: the foot's plane point is parallel to
        // the yaw-rotated lane direction (cross product ~0 within the
        // +-0.5 px quantisation of the foot, ~+-1.1 cells at Y=13).
        const double rX = dx * ca - dy * sa, rY = dx * sa + dy * ca;
        const double rn = std::sqrt(rX * rX + rY * rY);
        const double cross = std::fabs(Xf * rY - Yf * rX) / (rn + 1e-9);
        CHECK(std::fabs(cross) < 1.5);
        // The horizontal radius never exceeds the stub radius.
        CHECK(std::sqrt(Xf * Xf + Yf * Yf) <= au::kLaneStubCells + 1.5);
        // abovePlane flag == sign of the strategic z component (axis map
        // z->height, the named G2 seam).
        CHECK(drops[k].abovePlane == (dz >= 0.0));
        ++k;
    }
    // Yaw law: rotating the layout spins the lane stubs.
    au::SysFieldCam cam2; cam2.yaw = 1.5707963267948966;
    const auto d2 = au::systemLaneDrops(*camp, home, cam2);
    CHECK(d2.size() == drops.size());
    if (d2.size() == drops.size() && !drops.empty()) {
        bool anyDiffers = false;
        for (size_t i = 0; i < d2.size(); ++i)
            if (d2[i].foot.x != drops[i].foot.x || d2[i].foot.y != drops[i].foot.y)
                anyDiffers = true;
        CHECK(anyDiffers);  // yaw really spins the lane layout
    }
    // Out-of-domain: empty, never a crash.
    CHECK(au::systemLaneDrops(*camp, -1, cam).empty());
    CHECK(au::systemLaneDrops(*camp,
          int(camp->galaxy().stars.size()) + 5, cam).empty());
}

// Wiring pin: ui.cpp draws the lane droplines pal144/pal114 BEFORE the sun
// pass (the t338 streaks never overpaint the sun glow bbox).
TEST(sysview_lanes_wiring_tsys2lanesp) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    const size_t lanes = src.find("systemLaneDrops(camp, selected,");
    CHECK(lanes != std::string::npos);
    if (lanes == std::string::npos) return;
    const size_t colAbove = src.find("SDL_SetRenderDrawColor(ren, 211, 255, 8, 255);", lanes);
    const size_t colBelow = src.find("SDL_SetRenderDrawColor(ren, 121, 0, 0, 255);", lanes);
    const size_t line = src.find("SDL_RenderDrawLine(ren, ld.foot.x, ld.foot.y,", lanes);
    CHECK(colAbove != std::string::npos);
    CHECK(colBelow != std::string::npos);
    CHECK(line != std::string::npos);
    // Drawn BEFORE the sun/stalk pass (systemOrbits + sun block follow).
    const size_t orbits = src.find("const auto dots = systemOrbits(camp, selected, systemCam);", lanes);
    CHECK(orbits != std::string::npos);
    CHECK(line < orbits);
}

// ---- tSYS2-HOVER-PORT (D44 item 4) ---------------------------------------
// The system-screen hover popup law (docs/re/_wip_tSYS2HOVER.md F1..F9):
// fn 0x1d7dc kind table 0x1d840 builds the text from static.txt ids
// 3/4/5/8/9/10 (extracted/ascend00/static.txt:22/25/28/37/40/43 — the five
// user witnesses ARE these strings) and the tail 0x1d9ab stages it through
// the text drawer 0x2fb38 at FIXED (win.x1-200, win.y1-30) = (265,442),
// left-aligned, NO frame (windows.txt state 16 has no tooltip class).
TEST(sysview_hover_text_tsys2hover) {
    REQUIRE_DATA();
    const auto camp = seededCampaign();
    if (!camp) { CHECK(!"fixture failed"); return; }
    const int home = camp->homeStarFor(ag::kPlayer);
    if (home < 0) { CHECK(!"no home star"); return; }
    const auto& s = camp->galaxy().stars[size_t(home)];
    CHECK(!s.planets.empty());

    // SUN arm (0x1d989): getter(3) 'Sun %s' with the STAR name, ink 0xf3
    // (the 0x1de3b default survives the sprintf — F8).
    {
        const auto t = au::sysHoverText(*camp, home,
            au::SysHover{au::SysHoverKind::Sun, -1, false, -1}, "");
        CHECK(t.line1 == "Sun " + s.name);
        CHECK(t.line2.empty());
        CHECK(t.inkPal == 0xf3);
    }
    // PLANET arm OWNED (0x1db4f + 0x1db76 fallthrough): 'Planet <name>' +
    // line2 'Owned by <race>' (getter(5), the 0x1dbdc strcat idiom), ink
    // 0x13+4*T18[owner] -> the census race-0 value 0x13 (t9M: T18 is
    // run-random, only T18[0]=0 is census-stable).
    {
        const auto t = au::sysHoverText(*camp, home,
            au::SysHover{au::SysHoverKind::Planet, 0, true, -1}, "Human");
        CHECK(t.line1 == "Planet " + s.planets[0].name);
        CHECK(t.line2 == "Owned by Human");
        CHECK(t.inkPal == 0x13);
    }
    // PLANET arm UNOWNED (0x1db76 cmp 0xff -> je tail): NO SECOND LINE.
    // This is the 'Planet Highbeam II' witness — one line, white.
    {
        const auto t = au::sysHoverText(*camp, home,
            au::SysHover{au::SysHoverKind::Planet, 0, false, -1}, "Human");
        CHECK(t.line1 == "Planet " + s.planets[0].name);
        CHECK(t.line2.empty());          // the witness: NO owner line
        CHECK(t.inkPal == 0xf3);
    }
    // PLANET out-of-domain index: no text (never invent a name).
    {
        const auto t = au::sysHoverText(*camp, home,
            au::SysHover{au::SysHoverKind::Planet, 999, true, -1}, "x");
        CHECK(t.line1.empty() && t.line2.empty());
    }
    // LANE arm (0x1dcfd): getter(8) 'Star Lane'; SEAM H4 — 'Red Link'
    // (lane+0x23 bit0) has no port model field so it is NEVER emitted. The
    // ' to <far star>' appendage (getter(10) + endpoint name) draws ONLY
    // when the endpoint star is visible to the viewer (gate 0x1dd9a on the
    // endpoint's +0x17 twin = starSelectableBy); the gate skips ONLY the
    // appendage — the name still draws (F6).
    {
        int visLane = -1, visFar = -1, invLane = -1, invFar = -1;
        for (size_t li = 0; li < camp->galaxy().lanes.size(); ++li) {
            const auto& ln = camp->galaxy().lanes[li];
            if (ln.a != home && ln.b != home) continue;
            const int far = ln.a == home ? ln.b : ln.a;
            const bool v = camp->starSelectableBy(far, ag::kPlayer);
            if (v && visLane < 0) { visLane = int(li); visFar = far; }
            if (!v && invLane < 0) { invLane = int(li); invFar = far; }
        }
        if (visLane >= 0) {
            const auto t = au::sysHoverText(*camp, home,
                au::SysHover{au::SysHoverKind::Lane, visLane, false, visFar},
                "");
            CHECK(t.line1 == "Star Lane to " +
                             camp->galaxy().stars[size_t(visFar)].name);
            CHECK(t.inkPal == 0xf3);
        } else {
            // A fixture with NO visible lane endpoint can still assert the
            // negative arm below; record the absence rather than pass silently.
            CHECK(camp->galaxy().lanes.empty() == false);
        }
        if (invLane >= 0) {
            const auto t = au::sysHoverText(*camp, home,
                au::SysHover{au::SysHoverKind::Lane, invLane, false, invFar},
                "");
            // The gate skips the APPENDAGE only: bare 'Star Lane' (the user
            // witness) and NEVER 'Red Link' (SEAM H4, no port field).
            CHECK(t.line1 == "Star Lane");
            CHECK(t.line1.find("Red Link") == std::string::npos);
        }
        // Out-of-domain far star -> bare name, never a crash or a name.
        const auto t = au::sysHoverText(*camp, home,
            au::SysHover{au::SysHoverKind::Lane, 0, false, -1}, "");
        CHECK(t.line1 == "Star Lane");
    }
    // NONE: the vendor no-hover case stages NOTHING (0x1d984 jmp 0x1d9e8).
    {
        const auto t = au::sysHoverText(*camp, home, au::SysHover{}, "");
        CHECK(t.line1.empty() && t.line2.empty());
    }
    // The anchor is the cited fixed (win.x1-200, win.y1-30) = (265, 442).
    CHECK(au::kSysHoverTextAnchor.x == 265);
    CHECK(au::kSysHoverTextAnchor.y == 442);
}

// THE HIT LAW (fn 0x1a3b8): the PAINTED list is iterated BACKWARD so the
// TOPMOST (last-drawn) item wins; the RECT arm is inclusive on both ends
// (0x1a44c..0x1a4e3 skip only ja/jb strict-outs). The port's paint order is
// lanes -> sun -> planets, so priority is planets > sun > lanes.
TEST(sysview_hover_hit_tsys2hover) {
    // Synthetic dots/lanes: the law is pure geometry, no campaign needed.
    std::vector<au::OrbitDot> dots;
    au::OrbitDot a; a.planetIndex = 3; a.pos = au::Pt{100, 100};
    au::OrbitDot b; b.planetIndex = 7; b.pos = au::Pt{300, 200};
    b.colonised = true;
    dots.push_back(a); dots.push_back(b);
    // Sprite bboxes scaled by artScale (blitShapeScaleF's dst law): a 95x95
    // record at scale 0.25 centred bbox (-48,-48) -> 24x24 at (76,76)..(99,99).
    std::vector<au::SysHoverArt> arts(2);
    arts[0] = au::SysHoverArt{-48, -48, 95, 95};
    arts[1] = au::SysHoverArt{-48, -48, 95, 95};
    const double sc = 0.25;
    const au::Pt sun{100, 300};
    std::vector<au::LaneDrop> lanes;
    au::LaneDrop l; l.top = au::Pt{400, 100}; l.foot = au::Pt{400, 200};
    l.lane = 5; l.farStar = 11;
    lanes.push_back(l);

    // Inside a sprite bbox -> that planet, and the OWNED flag rides along.
    auto h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{90, 90});
    CHECK(h.kind == au::SysHoverKind::Planet && h.index == 3);
    CHECK(h.owned == false);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{310, 210});
    CHECK(h.kind == au::SysHoverKind::Planet && h.index == 7 && h.owned);
    // INCLUSIVE bounds: the exact corner hits; one px outside misses. Sprite
    // bbox at scale 0.25: x0 = 100 + round(0.25*-48) = 88, w = round(0.25*95)
    // = 24 -> inclusive box (88,88)..(111,111).
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{88, 88});
    CHECK(h.kind == au::SysHoverKind::Planet && h.index == 3);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{87, 88});
    CHECK(h.kind != au::SysHoverKind::Planet);
    // TOPMOST WINS (0x1a3da backward iteration): a dot painted LATER wins a
    // overlap. Put a third dot on top of dot 3's box, painted last.
    au::OrbitDot c; c.planetIndex = 9; c.pos = au::Pt{100, 100};
    std::vector<au::OrbitDot> three{a, b, c};
    std::vector<au::SysHoverArt> arts3{arts[0], arts[1], arts[0]};
    h = au::sysHoverHit(three, arts3, sc, sun, lanes, au::Pt{90, 90});
    CHECK(h.index == 9);  // last-painted wins, not first-listed
    // NO-SPRITE fallback: art w==0 -> the DECLARED radius-9 circle (F7: the
    // kind-5 circle arm belongs to the OTHER hover lists; declared, not
    // cited). d2 == 81 hits, 100 misses.
    std::vector<au::SysHoverArt> noart(2);
    h = au::sysHoverHit(dots, noart, sc, sun, lanes, au::Pt{300, 209});
    CHECK(h.kind == au::SysHoverKind::Planet && h.index == 7);
    h = au::sysHoverHit(dots, noart, sc, sun, lanes, au::Pt{300, 210});
    CHECK(h.kind == au::SysHoverKind::None);
    // SUN (tP10-SUNSIZE): the hit shape is the DRAWN sun. With no suns.shp
    // (sunArt.w == 0) the port draws the fallback glow disc at radius 9 (the
    // measured 18x19 field disc, docs/re/_wip_tP10SUNSIZE.md F1), so the box
    // is 19x19 inclusive: dy 9 hits, dy 10 misses. A point on the sun beats a
    // lane but loses to a planet sprite.
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{100, 309});
    CHECK(h.kind == au::SysHoverKind::Sun);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{100, 310});
    CHECK(h.kind == au::SysHoverKind::None);
    // WITH suns.shp the sun's hit rect is the SPRITE bbox at the field sprite
    // scale, inclusive on all four edges (the same RECT arm 0x1a44c..0x1a4e3
    // the planets use): rec 12's bbox (-38,-39) 76x77 at scale 0.25 about
    // sun(100,300) -> x0 = 100+round(-9.5) = 90, y0 = 300+round(-9.75) = 290,
    // w = h = round(19) = 19 -> inclusive box (90,290)..(108,308).
    const au::SysHoverArt sunArt{-38, -39, 76, 77};
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{90, 290}, {}, 0.0,
                        sunArt, sc);
    CHECK(h.kind == au::SysHoverKind::Sun);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{108, 308}, {}, 0.0,
                        sunArt, sc);
    CHECK(h.kind == au::SysHoverKind::Sun);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{89, 290}, {}, 0.0,
                        sunArt, sc);
    CHECK(h.kind == au::SysHoverKind::None);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{109, 308}, {}, 0.0,
                        sunArt, sc);
    CHECK(h.kind == au::SysHoverKind::None);
    // A planet sprite painted LATER still wins the overlap (topmost-wins
    // 0x1a3da ordering holds across kinds with the sprite sun rect too).
    h = au::sysHoverHit(dots, arts, sc, au::Pt{100, 100}, lanes,
                        au::Pt{95, 95}, {}, 0.0, sunArt, sc);
    CHECK(h.kind == au::SysHoverKind::Planet && h.index == 3);
    // LANE: the +-4 px band on the SEGMENT (not the infinite line) — SEAM H1
    // half-width, named not measured.
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{404, 150});
    CHECK(h.kind == au::SysHoverKind::Lane && h.index == 5 && h.farStar == 11);
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{405, 150});
    CHECK(h.kind == au::SysHoverKind::None);
    // Beyond the segment ends: no hit (segment distance, not line distance).
    h = au::sysHoverHit(dots, arts, sc, sun, lanes, au::Pt{400, 210});
    CHECK(h.kind == au::SysHoverKind::None);
    // Empty field -> None (the vendor no-hover case draws no text).
    CHECK(au::sysHoverHit({}, {}, sc, sun, {}, au::Pt{10, 10}).kind ==
          au::SysHoverKind::None);
}

// WIRING PIN: ui.cpp re-hits on SDL_MOUSEMOTION inside BatModeWnd and draws
// the text at the CITED fixed anchor; the invented '[yours]/[other]/[neutral]'
// star line is GONE (F8: no vendor counterpart at that anchor).
TEST(sysview_hover_wiring_tsys2hover) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    // (1) the motion leg re-hits the painted field (the vendor re-runs
    // 0x1bdb4 + the builder 0x1d7dc on EVERY hover msg, 0x1bb1a).
    const size_t motion = src.find("if (ev.type == SDL_MOUSEMOTION)");
    CHECK(motion != std::string::npos);
    const size_t hitCall = src.find("h = sysHoverHit(hdots, arts, artScale, sunPt,");
    CHECK(hitCall != std::string::npos);
    CHECK(hitCall > motion);
    // (2) the draw leg uses the CITED anchor constant and BOTH lines.
    const size_t draw = src.find("txt.draw(ren, kSysHoverTextAnchor.x,");
    CHECK(draw != std::string::npos);
    const std::string blk = src.substr(draw, 600);
    CHECK(blk.find("ht.line1") != std::string::npos);
    CHECK(blk.find("ht.line2") != std::string::npos);
    CHECK(blk.find("kPopupLinePitch") != std::string::npos);
    // (3) the invented system-screen status line is REMOVED (F8: no vendor
    // counterpart at that anchor). The cosmos map (kCosmosWnd, line ~2946)
    // keeps its OWN '[yours]/[neutral]' info line — a different surface the
    // F8 finding never covered — so the pin targets what ONLY the deleted
    // line used: the '[other]' string and the kBatModeWnd.y1 - 34 anchor.
    CHECK(src.find("\"  [other]\"") == std::string::npos);
    CHECK(src.find("kBatModeWnd.y1 - 34") == std::string::npos);
    // (4) the anchor constant is the cited (x1-200, y1-30).
    std::ifstream h(std::string(ASCENDANCY_SOURCE_DIR) +
                    "/rewrite/src/ui/sysview.h");
    std::string hs((std::istreambuf_iterator<char>(h)),
                   std::istreambuf_iterator<char>());
    CHECK(hs.find("kBatModeWnd.x1 - 200") != std::string::npos);
    CHECK(hs.find("kBatModeWnd.y1 - 30") != std::string::npos);
}
