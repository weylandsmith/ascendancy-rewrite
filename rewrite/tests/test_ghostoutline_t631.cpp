// SPDX-License-Identifier: GPL-3.0-or-later
// t631-GHOSTOUTLINE — THE SURFACE BUILD CELL PAINTS ITS OUTLINE (t631 Planet
// note #2: "a greyed-out structure outline isn't always displayed when a
// project has been queued").
// Law: docs/re/_wip_t631GHOSTOUTLINE.md F1/F3b. The SURFACE tile loop of the
// vendor paint fn FUN_0003b96c has its own build arm (the orbital loop's twin,
// which t631-SHIPINPROG-B2 ported): gate 0x3bf34 `mov ax,WORD[ds:0x43508+0x52];
// cmp eax,edx` — ONLY the queue cell takes it; inside, 0x3bf67/0x3bf89 compute
// p = WORD[PL+0x50] * 0x22 / cost (0x22 = 34 = the SURFACE cell height, NOT the
// orbital pitch 0x46; cost = the 0x394d8 picker on the cell's byte1), 0x3bf9b..
// 0x3bfba build the flat pen table (242, or 150 when widget+0xac == the cell),
// 0x3bff7 blits the GHOST through it at the cell's top-vertex anchor, and
// 0x3c019/0x3c023 patch the second blit's descriptor clip TOP to y_top + 0x22 -
// p so the real sprite fills upward from the cell floor (anchor cancellation
// identical to _wip_t631SHIPINPROG S14/S15). The selector 0x3c8b0 reads the
// slot's BYTE1 — the ORDER-time occupancy byte (0x38b1b) — so a QUEUED build
// paints for its whole construction window. The port's ps.items is the ACTIVE
// set (word2 bit0 — the income law 0x38ca4 requires it), so before this fix the
// queued surface cell painted NOTHING: that is the user's report.
//
// THE "ISN'T ALWAYS" HALF IS LAWFUL, NOT A BUG (F3): the order writer clears
// +0x52 (0x38af5 `mov WORD [esi+0x52],0xffff`) and stores the clicked cell ONLY
// when the item's table FLAG word has VALUE BIT 0x2 CLEAR (0x38b05 `and al,0x2`
// / 0x38b0c `jne 0x38b1e` skips the 0x38b12 store), so a cell-less order has
// +0x52 == 0xffff for its whole build and the 0x3bf34 gate NEVER matches — the
// vendor paints no ghost for those either. TABLE CENSUS (extracted/ascend00/
// planitem.txt, flags = bitmask of the FLAG column as economy.cpp packFlags
// packs it): EXACTLY FIVE items carry value bit 0x2 — 31 Alien Hospitality,
// 32 Interstellar Trucking, 33 Endless Party, 34 Scientist Takeover (the four
// ability items, all MPOP 0/UPOP 0/COST 1) and 37 Lush Growth Bomb. NO surface
// structure does: Tractor Beam (17), Orbital Docks (24), Orbital Cloaker (25)
// and the two Whoppers (29/30) carry value 4 = FLAG POSITION 2, which is NOT
// the cell-less bit. The port's orderProject already mirrors the flag law
// (campaign.cpp:2346 `ps.pendingCell = (pi->flags & 0x2) ? -1 : cell`), so the
// gate `pendingCell == cell` reproduces BOTH halves of the report.
//
// PINS:
//   P1 gate: p == 0 for a freshly-queued surface order at its cell, -1 for
//      every other cell and every cell of a cell-less order (the lawful half);
//   P2 arithmetic: p = acc*34/cost with idiv truncation, clamped [0,34]
//      (distinct from the orbital pitch 70 — a port that reused the orbital
//      helper fails here);
//   P3 the cell-less item (Tractor Beam, FLAG bit2 set) has pendingCell -1 and
//      therefore p == -1 EVERYWHERE, while a cell-taking item (Factory) has a
//      build cell — the "not always" pair measured on the real item table;
//   P4 the cancel/re-queue cycle the USER suspected: abandon cancels the queue
//      (0x38a13) so p == -1 on that cell again, and re-queueing re-arms p;
//   P5 clip: top = cellTop + 34 - p, top-only half-plane, and the anchor
//      cancellation identity clipTop + (anchorY - clipTop) == anchorY;
//   P6 SOURCE LIVENESS: ui.cpp's surface structure pass calls
//      surfaceBuildProgressPx / blitShapeFlatPen / surfaceBuildClip with LIVE
//      guards (no `false &&`) and the ghost blit precedes the real blit
//      (vendor order 0x3bff7 before 0x3c0c2).
#include "game/campaign.h"
#include "ui/planetview.h"
#include "ui/ui_internal.h"  // blitShape / blitShapeFlatPen / chromePaletteArgb
#include "formats/shp.h"
#include "harness.h"

#include <SDL.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace ag = ascend::game;
namespace au = ascend::ui;
using au::Pt;
using au::Rect;

inline const std::string& kRepo() {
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
        loaded = true;
    }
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

int playerHome(const ag::Campaign& c) {
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// A buildable SURFACE cell of the player's home world: empty (no ACTIVE item)
// and placement-legal (the same predicate the UI's click path uses).
int freeSurfaceCell(ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells; ++cell) {
        if (c.cellItemAt(star, cell) >= 0) continue;
        if (au::placementBlock(c, star, c.itemByName("Factory"), cell) !=
            au::PlacementBlock::None)
            continue;
        return cell;
    }
    return -1;
}
}  // namespace

TEST(ghostoutline_surface_queue_has_a_build_cell_t631) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    const int factory = c.itemByName("Factory");
    const int cell = freeSurfaceCell(c, star);
    if (factory < 0 || cell < 0) return;
    c.setPopForTest(star, c.popCapAt(star));
    CHECK(c.orderProject(star, factory, cell));
    // P1a: the queue cell IS the build cell; acc 0 -> p == 0 (the vendor still
    // paints the GHOST at p==0: 0x3bff7 runs unconditionally inside the gate).
    CHECK(c.pendingCellFor(star) == cell);
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == 0);
    // P1b: every OTHER surface cell is not the queue cell -> -1 (0x3bf34 jne).
    const auto& ps = c.planetAt(star);
    for (int other = 0; other < ps.surfaceCells; ++other)
        if (other != cell)
            CHECK(au::surfaceBuildProgressPx(c, star, other) == -1);
    // Out-of-domain.
    CHECK(au::surfaceBuildProgressPx(c, star, -1) == -1);
    CHECK(au::surfaceBuildProgressPx(c, -1, cell) == -1);
}

TEST(ghostoutline_surface_progress_is_over_34_not_70_t631) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int factory = c.itemByName("Factory");
    if (star < 0 || factory < 0) return;
    const int cell = freeSurfaceCell(c, star);
    if (cell < 0) return;
    c.setPopForTest(star, c.popCapAt(star));
    if (!c.orderProject(star, factory, cell)) return;
    const int cost = c.pendingCostFor(star);
    CHECK(cost > 0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    // P2: p = acc*34/cost, SIGNED idiv truncation (0x3bf67 imul 0x22, 0x3bf89
    // idiv). Find an acc whose quotient is strictly fractional so truncation —
    // not rounding — is what produces p.
    long acc = -1;
    for (long a = 1; a <= cost; ++a)
        if ((a * 34) % cost != 0) { acc = a; break; }
    CHECK(acc > 0);
    if (acc < 0) return;
    ps.buildAcc = int(acc);
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == int(acc * 34 / cost));
    CHECK(au::surfaceBuildProgressPx(c, star, cell) > 0);
    CHECK(au::surfaceBuildProgressPx(c, star, cell) < 34);
    // THE 34-vs-70 DISCRIMINATOR: the orbital pitch would give acc*70/cost,
    // which differs for every acc where acc*70/cost > 34 — i.e. once the build
    // is past ~48% the two laws part. acc == cost: 34 vs the orbital 70.
    ps.buildAcc = cost;
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == 34);
    // THE 34-vs-70 DISCRIMINATOR, other direction: a SURFACE queue cell is not
    // an orbital slot, so the orbital helper (pitch 70, keyed on
    // pendingCell == surfaceCells + k) must report -1 for it — the two arms are
    // keyed on disjoint cell ranges and neither borrows the other's pitch.
    CHECK(au::orbitalBuildProgressPx(c, star, 0) == -1);
    ps.buildAcc = cost * 3 + 1;
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == 34);  // clamp
    // Mid-build midpoint (truncation of cost/2 * 34 / cost).
    ps.buildAcc = cost / 2;
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == (cost / 2 * 34) / cost);
}

TEST(ghostoutline_celless_order_paints_no_ghost_lawfully_t631) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    if (star < 0) return;
    // THE FLAG CENSUS FIRST, measured off the loaded table, because the
    // cell-less bit is VALUE 0x2 (0x38b05 `and al,0x2`) and NOT flag position
    // 2 — Tractor Beam/Orbital Docks/Orbital Cloaker/the Whoppers all carry
    // value 4 and are NOT cell-less. EXACTLY five items carry value bit 0x2.
    std::vector<int> cellLess;
    for (int i = 0; i < 39; ++i) {
        const ag::PlanetItem* pi = c.planetItem(i);
        if (pi && (pi->flags & 2)) cellLess.push_back(i);
    }
    CHECK(cellLess == std::vector<int>({31, 32, 33, 34, 37}));
    // And no SURFACE structure (records 0..21) is cell-less, so every ordinary
    // surface order has a build cell: the missing-ghost report cannot be
    // explained by the flag law for a Factory/Agriplot/Laboratory queue.
    for (int i = 0; i <= 21; ++i) {
        const ag::PlanetItem* pi = c.planetItem(i);
        if (pi) CHECK((pi->flags & 2) == 0);
    }
    // THE "ISN'T ALWAYS DISPLAYED" HALF (F3): order a cell-less item. The
    // writer clears +0x52 (0x38af5) and 0x38b0c skips the cell store, so the
    // queue-cell gate 0x3bf34 never matches and the vendor paints NO ghost for
    // the whole build. Lush Growth Bomb (37, value bit 0x2) is the falsifier.
    const int bomb = c.itemByName("Lush Growth Bomb");
    if (bomb < 0) return;
    const ag::PlanetItem* pi = c.planetItem(bomb);
    if (!pi) return;
    CHECK((pi->flags & 2) != 0);  // the value-bit-0x2 premise, on the table
    const int cell = freeSurfaceCell(c, star);
    if (cell < 0) return;
    c.setPopForTest(star, c.popCapAt(star));
    if (!c.orderProject(star, bomb, cell)) return;  // legality varies by seed
    CHECK(c.pendingItemFor(star) == bomb);
    CHECK(c.pendingCellFor(star) == -1);  // 0x38b0c: FLAGS&2 -> +0x52 := 0xffff
    const auto& ps = c.planetAt(star);
    for (int other = 0; other < ps.surfaceCells; ++other)
        CHECK(au::surfaceBuildProgressPx(c, star, other) == -1);
    // ...and the OTHER half of "not always" on a FRESH queue: the same planet's
    // ordinary surface item DOES get a build cell. (No cancel is attempted
    // here: for a cell-less order the vendor's cancel leg 0x38a13 compares
    // +0x52 == cell and +0x52 is 0xffff, so what it does to the queue is NOT
    // established by this reading — left unpinned rather than guessed. The
    // cell-keyed cancel/re-queue cycle the user suspected is pinned separately
    // in ghostoutline_cancel_then_requeue_rearms_the_ghost_t631.)
    ag::Campaign c2 = *seededCampaign();
    const int star2 = playerHome(c2);
    const int factory = c2.itemByName("Factory");
    if (star2 < 0 || factory < 0) return;
    const int cell2 = freeSurfaceCell(c2, star2);
    if (cell2 < 0) return;
    c2.setPopForTest(star2, c2.popCapAt(star2));
    if (!c2.orderProject(star2, factory, cell2)) return;
    CHECK(c2.pendingCellFor(star2) == cell2);
    CHECK(au::surfaceBuildProgressPx(c2, star2, cell2) == 0);
}

TEST(ghostoutline_cancel_then_requeue_rearms_the_ghost_t631) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int factory = c.itemByName("Factory");
    if (star < 0 || factory < 0) return;
    const int cell = freeSurfaceCell(c, star);
    if (cell < 0) return;
    c.setPopForTest(star, c.popCapAt(star));
    if (!c.orderProject(star, factory, cell)) return;
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == 0);
    // P4: ABANDON the queued cell (0x38a13: +0x52 := 0xffff, +0x54 := 0xff).
    // The gate goes false everywhere — including on the SAME cell, which is
    // exactly the state the user suspected the cancel path left broken.
    CHECK(c.abandonCell(star, cell));
    CHECK(c.pendingItemFor(star) < 0);
    CHECK(c.pendingCellFor(star) == -1);
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == -1);
    // RE-QUEUE on the SAME cell re-arms: the order writer stores the cell again
    // (0x38b12), so the ghost is back on that cell and only that cell.
    CHECK(c.orderProject(star, factory, cell));
    CHECK(c.pendingCellFor(star) == cell);
    CHECK(au::surfaceBuildProgressPx(c, star, cell) == 0);
}

// P7 PIXEL WITNESS — THE DEFECT ITSELF, MEASURED AS A DIFFERENCE. The pre-fix
// port had NO surface build arm, so a queued structure's cell painted NOTHING
// while it built. This composes the shipped draw sequence onto a black
// software surface twice and compares:
//   PASS A  real sprite only, clipped to rows >= fillTop (fillTop = anchorY +
//           34 - p, the 0x3c019/0x3c023 patch)  -> ink above fillTop MUST be 0
//           (the clip cuts the sprite; this is the non-vacuity half).
//   PASS B  ghost blitShapeFlatPen at the anchor, then the same clipped real
//           blit                              -> ink above fillTop MUST be > 0
//           (that ink can only come from the ghost — exactly what the vendor's
//           0x3bff7 blit puts on screen and the port used to omit).
// Same software-renderer idiom as test_fleetrowclip_tfleetrow2clip.
TEST(ghostoutline_surface_ghost_paints_pixels_above_the_fill_t631) {
    REQUIRE_DATA();
    const std::string path = kRepo() + "/extracted/ascend01/data/";
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(path + "planitem.shp", &err)) {
        std::printf("    SKIP (planitem load: %s)\n", err.c_str());
        return;
    }
    if (lib.count() < 40) return;
    if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
        std::printf("    SKIP (SDL_InitSubSystem: %s)\n", SDL_GetError());
        return;
    }
    au::loadChromePalette(kRepo());
    // The pen must not be black, else PASS B's ink detector (any non-black)
    // could not see the ghost and the test would fail for the wrong reason.
    const Uint32 penRgb =
        au::chromePaletteArgb(au::orbitalBuildPen(false)) & 0x00FFFFFFu;
    CHECK(penRgb != 0u);
    const int rec = 0;  // Colony Base: bbox -34,-9 H=43 (shp.md S23.4), so it
                        // hangs 9 px above the cell top and spans past 34 px.
    const auto& r = lib.record(rec);
    const int anchorX = 300;
    const int anchorY = 200;      // the cell's TOP VERTEX (centre - 17)
    const int p = 17;             // half-built
    const int fillTop = anchorY + 34 - p;  // 0x3c019 add 0x22 / 0x3c021 sub p
    // The record must carry ink above fillTop in the SOURCE, or PASS A proves
    // nothing. Counted from the decode mask the blitters use (a==b == written).
    std::vector<uint8_t> da, db;
    int srcAbove = 0, srcBelow = 0;
    if (lib.decode(rec, da) && !da.empty()) {
        db = da;
        std::fill(db.begin(), db.end(), uint8_t(0x55));
        std::fill(da.begin(), da.end(), uint8_t(0xAA));
        lib.decode(rec, da);
        lib.decode(rec, db);
        for (uint32_t sy = 0; sy < r.height; sy++) {
            const int dy = anchorY + r.top + int(sy);
            for (uint32_t sx = 0; sx < r.width; sx++) {
                if (da[size_t(sy) * r.width + sx] !=
                    db[size_t(sy) * r.width + sx])
                    continue;
                const int dx = anchorX + r.left + int(sx);
                if (dx < anchorX - 40 || dx > anchorX + 40) continue;
                if (dy < fillTop) srcAbove++; else if (dy < anchorY + 34) srcBelow++;
            }
        }
    }
    CHECK(srcAbove > 0);
    CHECK(srcBelow > 0);

    auto countAbove = [&](bool withGhost) {
        SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(
            0, 640, 480, 32, SDL_PIXELFORMAT_ARGB8888);
        if (!surf) return -1;
        SDL_Renderer* ren = SDL_CreateSoftwareRenderer(surf);
        if (!ren) { SDL_FreeSurface(surf); return -1; }
        SDL_SetSurfaceBlendMode(surf, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);
        if (withGhost)
            CHECK(au::blitShapeFlatPen(ren, lib, rec, anchorX, anchorY, 1.0,
                                       au::orbitalBuildPen(false)));
        const Rect bc = au::surfaceBuildClip(anchorY, p);
        const SDL_Rect cr{bc.x0, bc.y0, bc.x1 - bc.x0 + 1, bc.y1 - bc.y0 + 1};
        SDL_RenderSetClipRect(ren, &cr);
        // The real blit takes the RAW top-left destination (blitShape ->
        // blitShapeCircular dst = {x,y,w,h}) = structureBlitPos's anchor + the
        // record bbox; the ghost helper takes the ANCHOR and adds the bbox
        // itself (ui_internal.h:134 anchor law). Same landing spot either way.
        CHECK(au::blitShape(ren, lib, rec, anchorX + r.left, anchorY + r.top));
        SDL_RenderSetClipRect(ren, nullptr);
        SDL_RenderPresent(ren);
        if (SDL_MUSTLOCK(surf)) SDL_LockSurface(surf);
        const auto* px = static_cast<const Uint32*>(surf->pixels);
        int n = 0;
        for (int cy = anchorY + r.top; cy < fillTop; cy++)
            for (int cx = anchorX - 40; cx <= anchorX + 40; cx++)
                // Cleared to opaque BLACK and both blits write opaque pixels,
                // so any non-black pixel is painted ink.
                if ((px[size_t(cy) * surf->w + cx] & 0x00FFFFFFu) != 0u) n++;
        if (SDL_MUSTLOCK(surf)) SDL_UnlockSurface(surf);
        SDL_DestroyRenderer(ren);
        SDL_FreeSurface(surf);
        return n;
    };
    // PASS A: clip alone leaves NOTHING above the fill line.
    CHECK(countAbove(false) == 0);
    // PASS B: adding the ghost blit (0x3bff7) puts ink there. THIS DIFFERENCE
    // is the user's missing outline, measured.
    CHECK(countAbove(true) > 0);
}

TEST(ghostoutline_surface_clip_law_t631) {
    // P5 (0x3c019 add 0x22 / 0x3c021 sub p; the y-param pushed at 0x3c09e is
    // y_top - clipTop, so dest_abs = clipTop + (anchorY - clipTop) + s*(L,T) =
    // anchorY + s*(L,T): the sprite stays anchored and only the BOTTOM p rows
    // of the 34 px cell show).
    for (int top = 100; top <= 400; top += 60) {
        for (int p = 0; p <= 34; p += 2) {
            const Rect r = au::surfaceBuildClip(top, p);
            CHECK(r.y0 == top + 34 - p);
            CHECK(r.x0 == 0);                     // x unclipped (top-only)
            CHECK(r.x1 == au::kDisplayW - 1);
            CHECK(r.y1 == au::kDisplayH - 1);
            const int clipTop = r.y0;
            CHECK(clipTop + ((top)-clipTop) == top);  // anchor cancellation
            const int visTop = r.y0 > top ? r.y0 : top;
            CHECK(top + 34 - visTop == (p < 34 ? p : 34));
        }
    }
}

TEST(ghostoutline_surface_paint_wiring_is_live_t631) {
    REQUIRE_DATA();
    auto slurp = [](const std::string& p) {
        std::ifstream f(p, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string src = slurp(kRepo() + "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    // The SURFACE structure pass must call the surface build helper (not the
    // orbital one) and paint ghost-then-real, with LIVE guards (the
    // t631-SHIPINPROG-B2 M6 lesson: a grep pin that only checks a call EXISTS
    // cannot kill a `false &&` disable-mutation).
    const size_t pass = src.find("Structure art ON the tiles");
    CHECK(pass != std::string::npos);
    const size_t gate = src.find("surfaceBuildProgressPx(", pass);
    CHECK(gate != std::string::npos);
    const size_t ghost = src.find("blitShapeFlatPen(", gate);
    CHECK(ghost != std::string::npos);
    const size_t clip = src.find("surfaceBuildClip(", ghost);
    CHECK(clip != std::string::npos);
    const size_t real = src.find("blitShape(ren, planitemLib, item,", clip);
    CHECK(real != std::string::npos);
    CHECK(src.find("surfaceBuildProgressPx(", ghost) == std::string::npos ||
          src.find("surfaceBuildProgressPx(", ghost) > real);  // one gate
    CHECK(src.substr(gate > 200 ? gate - 200 : 0, 200).find("false &&") ==
          std::string::npos);
    CHECK(src.substr(ghost > 200 ? ghost - 200 : 0, 200).find("false &&") ==
          std::string::npos);
    // THE PER-CELL LOOP (t631-RUINART supersedes the t631-GHOSTOUTLINE queued-
    // cell pass): the pass is ONE ascending cell loop over [0,surfaceCells)
    // through surfaceArtRecord (selector 0x3c8b0 + caller gate 0x3bed1), so the
    // queued cell needs no separate pass — cellItemOccupied already unions the
    // pending pair and the build gate 0x3bf34 keys on the CELL.
    const size_t loop = src.find("for (int cell = 0; cell < psv.surfaceCells; ++cell)", pass);
    CHECK(loop != std::string::npos);
    const size_t occ = src.find("camp.cellItemOccupied(planetStar, cell)", loop);
    CHECK(occ != std::string::npos);
    const size_t sel = src.find("surfaceArtRecord(occ, cls)", occ);
    CHECK(sel != std::string::npos);
    CHECK(src.find("paintStructureArt(cell, rec)", sel) != std::string::npos);
    CHECK(src.find("paintStructureArt(psv.itemCells[ii]", pass) ==
          std::string::npos);  // the ACTIVE-list loop is GONE (build order !=
                               // cell order — F4 z-order law)
}
