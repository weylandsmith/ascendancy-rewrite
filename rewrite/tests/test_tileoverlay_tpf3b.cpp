// SPDX-License-Identifier: GPL-3.0-or-later

// tPF-3b TILE-OVERLAY + STRUCTURE-ART ANCHOR pins.
// Law: docs/re/_wip_tPF3.md F8..F11 (raw asm dumps of work/ascend_restored.bin;
// planitem.shp bbox census measured this session via the port's own loader).
//   1. OVERLAY GEOMETRY 0x3bc5b INSET vs 0x3bd4d TINY — both branches shrink the
//      SAME full vertex table (centre +-{34} x, +-{17} y): inset deltas
//      y+1/x-2/y-1/x+2 -> half-extents {32,16,32,16}; tiny deltas y+14/x-28/
//      y-14/x+28 -> {6,3,6,3}. Both strictly inside the full diamond.
//   2. LEGALITY = placement checker 0x3830c called with ITEM ARG 0xff
//      (mov edx,0xff @0x3c2c7), reduced at bytes: rule B 0x38493 GRANTS
//      unconditionally for 0xff (0x384af cmp dl,0xff / je 0x384d6), rule C
//      skipped, rule D 0x38519 vetoes rock, rule G vets all-inactive and skips
//      the probe when the cell's own slot is active.
//      => inset iff NOT rock AND (own slot active OR an ACTIVE 4-neighbour).
//      Barren (class 0) non-rock adjacent is INSET — F5's class gate REFUTED.
//   3. ANCHOR LAW: dest = (centre.x + recLeft, centre.y - 17 + recTop); the
//      measured planitem.shp surface records 0..21 are all left=-34 with top in
//      {-1..-18} (rec0 Colony Base -34,-9 H=43), so the port's old
//      (w/2, h/2) centring sat 5 px LOW for the CB (D28 P7).
//   4. PAINT WIRING (tPL-V1g CORRECTION): the full-boundary class-colour pass
//      is DELETED. F11's KEEP rested on t254, a FULLY BUILT planet whose
//      structure-sprite base plates draw the diamond edges AT the boundary —
//      the capture cannot separate plate art from a vector pass. The SPARSE
//      vendor refcap (scratchpad/planet-screen-iter-433-v-original.png) shows
//      pip-only non-adjacent tiles: 0/196 pen px on the full-boundary path
//      (scripts/tplv1g_refcap_probe.py), and the paint fn's only full-size
//      0x5bf71 site (0x3bec4) is HOVER-gated. The pin now asserts the pass-2
//      shape is GONE and the full-boundary line pattern survives ONLY at the
//      selected-tile affordance (exactly one site).
#include <cstdio>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

#include "formats/shp.h"
#include "game/campaign.h"
#include "ui/planetview.h"
#include "harness.h"

namespace {
namespace au = ascend::ui;
namespace ag = ascend::game;
inline const std::string& kRepoDir() {
    static const std::string s = ASCENDANCY_SOURCE_DIR;
    return s;
}
#define REQUIRE(cond)                        \
    do {                                     \
        CHECK((cond));                       \
        if (!(cond)) return;                 \
    } while (0)

// Fixture verbatim from test_planetview_t418b (same loaders, same seed).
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

int playerStarOf(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return s.id;
    return -1;
}

std::string slurp(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}
}  // namespace

TEST(tileoverlay_geometry_tpf3b) {
    // 1. The two vendor branches are shrinks of the full (34,17) diamond.
    const au::TileHalfExtents inset = au::tileOverlayHalfExtents(true);
    const au::TileHalfExtents tiny = au::tileOverlayHalfExtents(false);
    CHECK(inset.left == 32 && inset.right == 32 && inset.top == 16 && inset.bottom == 16);
    CHECK(tiny.left == 6 && tiny.right == 6 && tiny.top == 3 && tiny.bottom == 3);
    // Strictly inside the full diamond on EVERY side (D28 P2 "smaller").
    for (int k = 0; k < 2; k++) {
        const au::TileHalfExtents h = k ? tiny : inset;
        CHECK(h.left < 34 && h.right < 34 && h.top < 17 && h.bottom < 17);
    }
    // The inset is the 2px-x / 1px-y shrink of the full table: 34-2 and 17-1.
    CHECK(inset.left == 34 - 2 && inset.top == 17 - 1);
    // The tiny is the 28px-x / 14px-y shrink: 34-28 and 17-14.
    CHECK(tiny.left == 34 - 28 && tiny.top == 17 - 14);
}

TEST(tileoverlay_legality_tpf3b) {
    auto copt = seededCampaign();
    if (!copt) { printf("SKIP tileoverlay_legality_tpf3b: no vendor tables\n"); return; }
    ag::Campaign& c = *copt;
    const int star = playerStarOf(c);
    REQUIRE(star >= 0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int surf = ps.surfaceCells;
    REQUIRE(surf > 4);
    const int size = ag::Campaign::sizeClassFor(surf);
    REQUIRE(size >= 0);
    const auto& tt = c.terrainTables();

    ps.pop = 0;
    ps.cellClasses.assign(size_t(surf) + 10, 1);  // flat non-rock
    ps.items.clear();
    ps.itemCells.clear();

    // (a) NOTHING active -> rule G vetoes (0x386fc xor edi,edi) -> ALL tiny.
    for (int cell = 0; cell < surf; cell++)
        CHECK(au::tileOverlayInset(c, star, cell) == false);

    // Pick a cell with at least one in-range grid 4-neighbour.
    int rA = 0, cA = 0, A = -1;
    for (int cell = 0; cell < surf && A < 0; cell++) {
        if (!au::gridRowCol(tt, size, surf, cell, &rA, &cA)) continue;
        for (int d = 0; d < 4; d++) {
            const int r2 = rA + (d == 0 ? 1 : d == 1 ? -1 : 0);
            const int c2 = cA + (d == 2 ? -1 : d == 3 ? 1 : 0);
            const int n = au::gridCellFor(tt, size, r2, c2);
            if (n >= 0 && n < surf) { A = cell; break; }
        }
    }
    REQUIRE(A >= 0);
    REQUIRE(au::gridRowCol(tt, size, surf, A, &rA, &cA));

    ps.items = {0};
    ps.itemCells = {A};
    // (b) own-slot-active skips the adjacency probe (0x385ee) -> INSET.
    CHECK(au::tileOverlayInset(c, star, A) == true);
    // (c) an ACTIVE 4-neighbour grants (rule B exit) -> INSET.
    int nbr = -1;
    for (int d = 0; d < 4; d++) {
        const int r2 = rA + (d == 0 ? 1 : d == 1 ? -1 : 0);
        const int c2 = cA + (d == 2 ? -1 : d == 3 ? 1 : 0);
        const int n = au::gridCellFor(tt, size, r2, c2);
        if (n >= 0 && n < surf) { nbr = n; break; }
    }
    REQUIRE(nbr >= 0);
    CHECK(au::tileOverlayInset(c, star, nbr) == true);
    // (d) two steps away: no active neighbour -> veto -> TINY.
    int far = -1;
    for (int cell = 0; cell < surf; cell++) {
        int r = 0, col = 0;
        if (!au::gridRowCol(tt, size, surf, cell, &r, &col)) continue;
        bool adj = (cell == A);
        for (int d = 0; d < 4 && !adj; d++) {
            const int r2 = r + (d == 0 ? 1 : d == 1 ? -1 : 0);
            const int c2 = col + (d == 2 ? -1 : d == 3 ? 1 : 0);
            if (au::gridCellFor(tt, size, r2, c2) == A) adj = true;
        }
        if (!adj) { far = cell; break; }
    }
    if (far >= 0) CHECK(au::tileOverlayInset(c, star, far) == false);

    // (e) ROCK vetoes even with an active neighbour (rule D 0x38519; item 0xff
    //     never takes the dig arm, so nothing rescues it).
    ps.cellClasses[size_t(nbr)] = 1 | 8;
    CHECK(au::tileOverlayInset(c, star, nbr) == false);
    // (f) BARREN class 0 adjacent is INSET — the leg F5 got wrong (0x384af
    //     cmp dl,0xff / je 0x384d6 GRANT precedes any class test for 0xff).
    ps.cellClasses[size_t(nbr)] = 0;
    CHECK(au::tileOverlayInset(c, star, nbr) == true);
    // Rock on the cell's OWN active slot still vetoes (D precedes the own-skip).
    ps.cellClasses[size_t(A)] = 1 | 8;
    CHECK(au::tileOverlayInset(c, star, A) == false);
    ps.cellClasses[size_t(A)] = 1;

    // (g) Out-of-range and ring slots refuse rather than crash (the painter only
    //     overlays surface cells; ring slots are the orbital pass's domain).
    CHECK(au::tileOverlayInset(c, star, -1) == false);
    CHECK(au::tileOverlayInset(c, star, surf) == false);
    CHECK(au::tileOverlayInset(c, star, surf + 5) == false);
    CHECK(au::tileOverlayInset(c, -1, 0) == false);
}

TEST(structure_anchor_law_tpf3b) {
    // 3. dest = (centre.x + left, centre.y - 17 + top). Cited: 0x3c13e pushes
    //    esp+0x264 == the diamond TOP VERTEX y into FUN_0005caac, whose dest is
    //    anchor + record signed bbox; tileCenter() is the CENTRE = top + 17.
    const au::Pt ctr{410, 300};
    const au::Pt cb = au::structureBlitPos(ctr, -34, -9);
    CHECK(cb.x == 376 && cb.y == 274);
    const au::Pt zero = au::structureBlitPos(ctr, 0, 0);
    CHECK(zero.x == 410 && zero.y == 283);
    const au::Pt tall = au::structureBlitPos(ctr, -35, -31);
    CHECK(tall.x == 375 && tall.y == 252);
    // The 5 px the old centring was out at the CB's top edge: (300 - 43/2) =
    // 279 vs the law's 274.
    CHECK((ctr.y - 43 / 2) - cb.y == 5);
    // Anchor law is linear in the record bbox, never in width/height.
    CHECK(au::structureBlitPos(ctr, -34, -1).y == ctr.y - 18);
    CHECK(au::structureBlitPos(ctr, -34, -18).y == ctr.y - 35);
}

TEST(structure_anchor_bbox_census_tpf3b) {
    // 3b. MEASURED planitem.shp bbox law, read through the port's own loader so
    //     the pin tracks the decode law and not a transcription: surface items
    //     0..21 all carry left == -34 with top in {-1..-18}, so blitting is
    //     never a symmetric centring.
    ascend::formats::ShapeLibrary lib;
    std::string err;
    const std::string path =
        kRepoDir() + "/extracted/ascend01/data/planitem.shp";
    if (!lib.load(path, &err)) {
        printf("SKIP structure_anchor_bbox_census_tpf3b: %s\n", err.c_str());
        return;
    }
    const auto& r0 = lib.record(0);
    CHECK(r0.left == -34);
    CHECK(r0.top == -9);
    CHECK(r0.height == 43);
    for (int i = 1; i <= 21 && i < lib.count(); i++) {
        const auto& r = lib.record(i);
        CHECK(r.left == -34);
        CHECK(r.top >= -18 && r.top <= -1);
    }
    // Asymmetry proof: for rec0 the content box is NOT centred on the anchor.
    CHECK(r0.top != -int(r0.height) / 2);
}

TEST(tileoverlay_paint_wiring_tpf3b) {
    // 4. Source-text wiring pin (pixel-free leg; tPL-V1g corrected): the
    //    checker-driven overlay pass and the anchor law stay, the invented
    //    tile-art centring stays gone, and the FULL-boundary class-colour
    //    line pass is DELETED — its line pattern survives at exactly ONE
    //    site (the selected-tile affordance), never as a per-cell pass.
    const std::string src = slurp(kRepoDir() + "/rewrite/src/ui/ui.cpp");
    REQUIRE(!src.empty());
    CHECK(src.find("tileOverlayHalfExtents(") != std::string::npos);
    CHECK(src.find("tileOverlayInset(camp, planetStar, cell)") != std::string::npos);
    CHECK(src.find("structureBlitPos(c, sr.left, sr.top)") != std::string::npos);
    // The invented centring of tile art must stay gone.
    CHECK(src.find("c.x - int(sr.width) / 2") == std::string::npos);
    // tPL-V1g: full-boundary line calls exist ONLY at the HOVER affordance
    // (1 site). tPLN2-2 (docs/re/_wip_tPLN2-2.md T5/T6): the t418b selected-
    // tile WHITE diamond was the vendor HOVER law (msg 7 -> 0x3ac02 stores
    // the hovered cell; paint 0x3be53 draws the full-corner outline pal 150
    // on the hovered EMPTY cell only) — the affordance now keys on the
    // mouse, not the click, so the literal moved from `c.x` to `hc.x`.
    // Statement-anchored on the SDL call (comment-safe).
    size_t full_lines = 0;
    for (size_t p = src.find("SDL_RenderDrawLine(ren, hc.x - 34");
         p != std::string::npos;
         p = src.find("SDL_RenderDrawLine(ren, hc.x - 34", p + 1))
        full_lines++;
    CHECK(full_lines == 1);
    // tPLN2-2: the WHITE click-diamond must stay gone (the vendor outline is
    // pal 150, never white 255).
    CHECK(src.find("SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);\n                            SDL_RenderDrawLine(ren, c.x") ==
          std::string::npos);
    // The pass-2 class-pen product (tileEdgePaletteIndex feeding a
    // SetRenderDrawColor immediately before a full-boundary line) is gone:
    // tileEdgePaletteIndex survives ONLY inside the pass-3 overlay body.
    CHECK(src.find("tileEdgePaletteIndex(cell < int(psv.cellClasses.size())") ==
          std::string::npos);
    // tGREY-1: the per-cell pal-150 fill (pass 1) is likewise DELETED — the
    // filledDiamond definition and its paint call are both gone from the tree.
    CHECK(src.find("filledDiamond(") == std::string::npos);
}

TEST(tiny_fill_law_tpf3c) {
    // 5. tPF-3c F13 + tPF-3e F17 FILL LAW (SUPERSEDES the tPF-3c "solid class
    //    colour / class-0 never filled" reading — the fill-skip tests
    //    0x3bd31/0x3be2a read the FILL INDEX ladder, which never yields 0, so
    //    every class fills; see test_rampfill_tpf3e.cpp for the map law).
    //    Wiring pin: the painter consults the ladder and the law-data row.
    const std::string src = slurp(kRepoDir() + "/rewrite/src/ui/ui.cpp");
    REQUIRE(!src.empty());
    CHECK(src.find("tileOverlayFillIndex(cls)") != std::string::npos);
    CHECK(src.find("rampFillRow(") != std::string::npos);
    // The superseded stopgap stays gone.
    CHECK(src.find("tileOverlaySolidFill(") == std::string::npos);
}

TEST(disc_source_fill_tgrey1) {
    // tGREY-1 (D37 item 3): the overlay interior maps the ACTUAL screen under
    // the diamond — the decoded planet-disc record pixel — not the deleted
    // pass-1 constant. Vendor filler law 0x62d15 dst := TABLE[idx][dst]
    // (docs/re/_wip_tPF3.md F15/F18, docs/re/_wip_tGREY1.md P1/P2): the map
    // reads what is on screen, so with pass 1 gone the port must sample the
    // disc layer (0 outside the record = the field under the disc).
    const std::string src = slurp(kRepoDir() + "/rewrite/src/ui/ui.cpp");
    REQUIRE(!src.empty());
    // Statement-anchored (anti-comment, tSPEC-1 law): the interior source is
    // the disc pixel read, and the pen/interior select feeds it.
    CHECK(src.find("dsrc = discPix[size_t(sy) *") != std::string::npos);
    CHECK(src.find(": dsrc;") != std::string::npos);
    // The disc layer is DECODED (not just blitted) exactly once in the painter.
    CHECK(src.find("planalLibs[trow].decode(psize, discPix)") !=
          std::string::npos);
    // NO per-cell fill anywhere in the painter window: from the disc blit to
    // the orbital section, the ONLY 'SDL_RenderDrawLine(ren, hc.x -' line is
    // the HOVER affordance's first edge (tPLN2-2 renamed c.x -> hc.x when the
    // affordance became the vendor hover law; the overlay is an edge-set
    // point pass; tPL-V1g + tGREY-1). The tPLN2-2 HOVER FILL (0x3c2f3 pal-150
    // diamond) is a HOVERED-CELL-ONLY scanline loop anchored on "hc.x - span"
    // — a single gated cell, not a per-cell pass — so the pin anchors on the
    // full-boundary edge literal. An inlined PER-CELL fill re-adds an
    // occurrence.
    const size_t w0 = src.find("THE PLANET PICTURE under the grid");
    const size_t w1 = src.find("tPL-V2 ORBITAL SLOTS");
    REQUIRE(w0 != std::string::npos && w1 != std::string::npos && w1 > w0);
    size_t cellLines = 0;
    for (size_t p = src.find("SDL_RenderDrawLine(ren, hc.x - 34", w0);
         p != std::string::npos && p < w1;
         p = src.find("SDL_RenderDrawLine(ren, hc.x - 34", p + 1))
        cellLines++;
    CHECK(cellLines == 1);
    // Anti-vacuity: the ramp map still consumes the selected source.
    CHECK(src.find("chromePaletteArgb(\n                                            rmap[src])") !=
              std::string::npos ||
          src.find("rmap[src]") != std::string::npos);
    // The interior is NOT a constant palette index any more (tGREY-1): the
    // pen/interior ternary's false arm is the sampled source, never "150".
    CHECK(src.find("? penIdx\n                                            : 150;") ==
          std::string::npos);
}
