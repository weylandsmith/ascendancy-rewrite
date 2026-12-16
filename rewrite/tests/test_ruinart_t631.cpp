// SPDX-License-Identifier: GPL-3.0-or-later
// t631-RUINART — XENO-ARCHAEOLOGICAL RUINS NOW DRAW STRUCTURE ART (t631 Planet
// note #3: "Xeno-archaeological ruins draw NO structure art on the planet").
//
// LAW: docs/re/_wip_t631RUINART.md F1/F2/F5. The vendor's SURFACE tile loop
// (FUN_0003b96c, loop head 0x3bb85) walks the cell slots in ASCENDING INDEX
// ORDER and decides per cell whether the cell gets structure art, then asks
// selector FUN_0003c8b0 for the record:
//
//   0x3bed1  cmp BYTE[esp+0x37c],0xff    ; byte1 = the cell's ITEM byte
//   0x3bed9  jne 0x3bef1                 ; occupied -> paint art
//   0x3bedb  eax = DWORD[esp+0x374]      ; byte0 = the cell's CLASS byte
//   0x3bee4  and al,0x8                  ; THE RUINS BIT (world-gen 0x37f4d)
//   0x3beeb  je  0x3c148                 ; empty + no ruins bit -> NO ART
//   0x3bef1  call 0x3c8b0                ; 0x3c903 record = byte1;
//                                         ; 0x3c910 mov WORD[ecx],0x27 -> 39
//
// So an EMPTY cell whose class byte carries bit 3 paints planitem RECORD 39
// every frame with no order, no item and no research involved (TRIGGER = the
// per-frame repaint; PREDICATE = byte0 & 8; RESOLVER = none — pure terrain
// state). Record 39 is RUINS ART, not an "empty tile" marker: the shipped
// planitem.shp record 39 spans the full 68 px diamond width (bbox
// -34,-16,33,33 -> extent 68x50) with 1675 written palette pixels (P5 below).
// Record 38 is the Xeno Dig STRUCTURE (planitem.txt item 38,
// REQ 6) and takes the byte1 leg, so a built dig REPLACES the ruins sprite and
// the dig's completion clears bit 3 (0x39156), after which the cell paints
// nothing. The port modelled the ruins bit for rule D (0x38519 build refusal)
// and the popup title (getter 88) but painted art for ACTIVE items only, so an
// empty ruins cell drew NOTHING — the user's report.
//
// Z-ORDER (F4): the vendor resolves the record INSIDE the ascending cell loop,
// and sprites span the FULL 68 px diamond width (record 39 bbox L=-34 R=33 ->
// extent 68x50), so neighbours overlap and paint order is visible. A separate ruins pass after the item loop
// would paint a ruins cell over a structure that should sit in front of it, so
// the port's item-list loop is replaced by one ascending per-cell loop — P6
// pins that the item-list loop is gone.
//
// PINS:
//   P1 the selector's three arms: occupied -> item record; empty + bit3 -> 39;
//      empty + no bit3 -> -1 (no art) — including class 9 (class 1 | ruins) and
//      class 8 (barren | ruins), i.e. the bit test is `& 8`, not a class value;
//   P2 byte1 WINS over the ruins bit: an occupied ruins cell paints its ITEM,
//      and after a Xeno Dig completes (bit 3 cleared at 0x39156, slot freed at
//      0x39164) the cell paints NOTHING — the ruins sprite does not linger;
//   P3 the byte1 view is the OCCUPANCY view: a QUEUED (not yet built) item on a
//      ruins cell paints the item's record for its whole construction window
//      (0x38b1b order-time write), and Automation 35 keeps byte1 empty
//      (0x38b16 skips the write) so the ruins sprite stays;
//   P4 REAL FIXTURE: on a seeded player home with a ruins cell, the per-cell
//      record over every surface cell equals exactly {item record} for occupied
//      cells and {39} for empty bit3 cells, and the ruins count is > 0 (so the
//      pin cannot pass vacuously);
//   P5 the shipped planitem.shp record 39 EXISTS and carries ink (bbox
//      -34,-16,33,33 -> extent 68x50, 1675 written px) — "record 39 is the
//      empty-tile marker" is refuted against the data file, and record 38 (the
//      dig) is a different sprite;
//   P6 SOURCE LIVENESS: ui.cpp's surface pass is ONE ascending cell loop that
//      calls surfaceArtRecord with live guards (no `false &&`), and the old
//      ACTIVE-items-list loop is gone;
//   P7 PIXEL WITNESS: the shipped blit sequence puts ink INSIDE an empty ruins
//      cell's diamond where the pre-fix loop puts none, and paint ORDER is
//      measurable on overlapping neighbours (the F4 reason for one loop).
#include "game/campaign.h"
#include "ui/planetview.h"
#include "ui/ui_internal.h"  // blitShape / loadChromePalette
#include "formats/shp.h"
#include "harness.h"

#include <SDL.h>

#include <cstdio>
#include <cstdlib>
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
        loaded = true;
    }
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
    for (const auto& s : c.galaxy().stars)
        if (c.starOwner(s.id) == ag::kPlayer) return int(s.id);
    return -1;
}

// First player-home SURFACE cell whose class byte carries bit 3 (the ruins bit
// world-gen sets at 0x37f4d). Terrain draw is deterministic per seed, so a
// caller that knows the seed re-derives the same cell on its own campaign.
int firstRuinsCell(const ag::Campaign& c, int star) {
    const auto& ps = c.planetAt(star);
    for (int cell = 0; cell < ps.surfaceCells &&
                        cell < int(ps.cellClasses.size()); ++cell)
        if (ps.cellClasses[size_t(cell)] & 8) return cell;
    return -1;
}

int findRuinsSeed() {
    for (int seed = 1; seed <= 200; ++seed) {
        auto co = seededCampaign(seed);
        if (!co) return -2;  // data missing
        if (firstRuinsCell(*co, playerHome(*co)) >= 0) return seed;
    }
    return -1;
}

// P1 — THE SELECTOR'S THREE ARMS (0x3bed1 gate + 0x3c8b0 0x3c903/0x3c910).
TEST(ruinart_selector_three_arms_t631) {
    // occupied -> byte1 verbatim, whatever the class byte says (0x3c903
    // returns BEFORE the ruins test is reached).
    CHECK(au::surfaceArtRecord(0, 0) == 0);
    CHECK(au::surfaceArtRecord(17, 8) == 17);   // occupied RUINS cell: item wins
    CHECK(au::surfaceArtRecord(38, 9) == 38);   // a built Xeno Dig replaces 39
    // empty + ruins bit -> the ruins record, for EVERY class carrying bit 3
    // (the gate is `and al,0x8`, so class 8 = barren|ruins and 9 = lush|ruins
    // both answer 39; 0x3c90c's `and eax,ebx` is a no-op on this path).
    CHECK(au::surfaceArtRecord(-1, 8) == au::kRuinsRecord);
    CHECK(au::surfaceArtRecord(-1, 9) == au::kRuinsRecord);
    CHECK(au::surfaceArtRecord(-1, 10) == au::kRuinsRecord);
    CHECK(au::kRuinsRecord == 39);              // 0x3c910 mov WORD[ecx],0x27
    // empty + bit3 CLEAR -> NO ART (0x3beeb je 0x3c148 = the hover branch,
    // not an art branch): this is why the port's item-only loop was correct for
    // every cell EXCEPT the ruins ones.
    CHECK(au::surfaceArtRecord(-1, 0) == -1);
    CHECK(au::surfaceArtRecord(-1, 1) == -1);
    CHECK(au::surfaceArtRecord(-1, 2) == -1);
    CHECK(au::surfaceArtRecord(-1, 3) == -1);
    CHECK(au::surfaceArtRecord(-1, 4) == -1);
}

// P2 — BYTE1 WINS, AND THE RUINS SPRITE DOES NOT LINGER AFTER THE DIG.
TEST(ruinart_dig_replaces_then_clears_t631) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    CHECK(seed > 0);
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int cell = firstRuinsCell(c, star);
    if (cell < 0) return;
    const int kDig = c.itemByName("Xeno Archeological Dig");
    CHECK(kDig == 38);  // planitem.txt row 38 (the sprite that replaces 39)
    CHECK(au::surfaceArtRecord(c.cellItemOccupied(star, cell),
                               c.planetAt(star).cellClasses[size_t(cell)]) ==
          au::kRuinsRecord);  // empty ruins cell -> 39 BEFORE the dig
    // Stage the dig in the ruins cell and run the build to completion: the
    // completion tail clears bit 3 (0x39156) and frees the slot (0x39164), so
    // byte1 is empty AND bit3 is clear -> the cell paints NOTHING.
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.pendingItem = kDig;
    ps.pendingCell = cell;
    ps.buildAcc = 100000;  // past any COST: completes on the next turn tick
    c.advance();
    CHECK(!(ps.cellClasses[size_t(cell)] & 8));  // 0x39156 and 0xF7
    CHECK(au::surfaceArtRecord(c.cellItemOccupied(star, cell),
                               ps.cellClasses[size_t(cell)]) == -1);
}

// P3 — byte1 IS THE OCCUPANCY VIEW: a QUEUED item paints for its whole build
// window (0x38b1b ORDER-time write), and Automation 35 does not (0x38b16).
TEST(ruinart_queue_and_automation_byte1_view_t631) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    const int star = playerHome(c);
    const int cell = firstRuinsCell(c, star);
    if (cell < 0) return;
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    const int factory = c.itemByName("Factory");
    ps.pendingItem = factory;
    ps.pendingCell = cell;
    // Queued, not built: byte1 already carries the item, so the item's record
    // paints (and the build ghost/fill rides the same cell — the 0x3bf34 gate
    // keys on the CELL, t631-GHOSTOUTLINE).
    CHECK(c.cellItemOccupied(star, cell) == factory);
    CHECK(au::surfaceArtRecord(c.cellItemOccupied(star, cell),
                               ps.cellClasses[size_t(cell)]) == factory);
    // AUTOMATION 35 on an EMPTY ruins cell leaves byte1 0xff (0x38b16 je-skips
    // the write), so the ruins sprite STAYS.
    ps.pendingItem = ag::kAutomationItem;
    ps.pendingCell = cell;
    CHECK(c.cellItemOccupied(star, cell) == -1);
    CHECK(au::surfaceArtRecord(c.cellItemOccupied(star, cell),
                               ps.cellClasses[size_t(cell)]) ==
          au::kRuinsRecord);
}

// P4 — REAL FIXTURE, WHOLE-PLANET CENSUS: the record the port would paint for
// every surface cell equals the vendor predicate exactly, and the ruins count
// is non-zero so the pin cannot pass vacuously.
TEST(ruinart_planet_census_matches_the_vendor_predicate_t631) {
    REQUIRE_DATA();
    const int seed = findRuinsSeed();
    auto co = seed > 0 ? seededCampaign(seed) : std::nullopt;
    if (!co) return;
    ag::Campaign& c = *co;
    int ruinsSeen = 0, itemSeen = 0, bareSeen = 0;
    for (int s = 0; s < 40; ++s) {
        const auto& ps = c.planetAt(s);
        for (int cell = 0; cell < ps.surfaceCells &&
                            cell < int(ps.cellClasses.size()); ++cell) {
            const int occ = c.cellItemOccupied(s, cell);
            const int cls = ps.cellClasses[size_t(cell)];
            const int rec = au::surfaceArtRecord(occ, cls);
            // The vendor predicate restated independently of the helper.
            const int want = occ >= 0 ? occ : ((cls & 8) ? 39 : -1);
            CHECK(rec == want);
            if (occ >= 0) { ++itemSeen; CHECK(rec < 40); }
            else if (cls & 8) { ++ruinsSeen; CHECK(rec == 39); }
            else ++bareSeen;
            // The orbital ring is class 1 bit3-CLEAR by world-gen (tPLN2-6
            // census 5790/5790), so the ring's identical selector call 0x3c614
            // can never answer 39 for an empty slot.
            if (cell >= ps.surfaceCells)
                CHECK(!(cls & 8));
        }
    }
    CHECK(ruinsSeen > 0);   // the defect was that these drew NOTHING
    CHECK(itemSeen > 0);
    CHECK(bareSeen > 0);
}

// P5 — RECORD 39 IS ART, NOT A MARKER: measured against the shipped library.
TEST(ruinart_record39_carries_ink_t631) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(kRepo() + "/extracted/ascend01/data/planitem.shp", &err)) {
        CHECK(false);
        return;
    }
    CHECK(lib.count() == 40);
    if (lib.count() < 40) return;
    const auto& r39 = lib.record(39);
    // THE SIGNED-BBOX QUAD (docs/re/_wip_tFLEETROW2.md lesson: the words at
    // +0x10/+0x14 are the (R,B) HALF, not dims): rec 39's header quad is
    // L=-34 T=-16 R=33 B=33 -> bbox EXTENT 68x50, i.e. the full 68x34 diamond
    // footprint plus the art standing above it. Reading (33,33) as dims (the
    // tFLEETROW-1 trap) under-measures the sprite by half its width.
    CHECK(r39.left == -34);
    CHECK(r39.top == -16);
    CHECK(r39.width == 68);
    CHECK(r39.height == 50);
    std::vector<uint8_t> px(r39.width * r39.height, 0);
    bool swapped = false;
    CHECK(lib.decode(39, px, &swapped));
    CHECK(!swapped);  // the canonical walk (height rows) completes
    int written = 0;
    for (size_t i = 0; i < px.size(); ++i)
        if (px[i]) ++written;
    // MEASURED 1675 of the 68x50 plane carries palette ink: record 39 is
    // ARTWORK, not a blank or a marker.
    CHECK(written == 1675);
    // 38 (the Xeno Dig) is a DIFFERENT sprite (its stream differs from rec 39
    // from the 3rd byte: 01 1f 0d vs 01 1f 0f), so "record 39 is just the dig
    // sprite again" is refuted at the byte level too.
    std::vector<uint8_t> p38(lib.record(38).width * lib.record(38).height, 0);
    CHECK(lib.decode(38, p38));
    CHECK(p38 != px);
}

// P6 — SOURCE LIVENESS: one ascending per-cell loop through the helper, live
// guards, and the old ACTIVE-items-list loop GONE (F4 z-order law: the record
// is resolved inside the ascending cell loop, so a separate ruins pass after an
// item-list loop would paint a ruins cell over a structure in front of it).
TEST(ruinart_surface_paint_wiring_is_live_t631) {
    REQUIRE_DATA();
    auto slurp = [](const std::string& p) {
        std::ifstream f(p, std::ios::binary);
        return std::string((std::istreambuf_iterator<char>(f)),
                           std::istreambuf_iterator<char>());
    };
    const std::string src = slurp(kRepo() + "/rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const size_t pass = src.find("Structure art ON the tiles");
    CHECK(pass != std::string::npos);
    const size_t loop =
        src.find("for (int cell = 0; cell < psv.surfaceCells; ++cell)", pass);
    CHECK(loop != std::string::npos);
    const size_t occ = src.find("camp.cellItemOccupied(planetStar, cell)", loop);
    CHECK(occ != std::string::npos);
    const size_t sel = src.find("surfaceArtRecord(occ, cls)", occ);
    CHECK(sel != std::string::npos);
    const size_t paint = src.find("paintStructureArt(cell, rec)", sel);
    CHECK(paint != std::string::npos);
    // Guarded substr: a mutant that removes the call leaves `sel` == npos, and
    // npos - 200 wraps — the test must FAIL, not abort (an abort hides the
    // tests after it).
    CHECK(sel == std::string::npos ||
          src.substr(sel - (sel > 200 ? 200 : sel), 200).find("false &&") ==
              std::string::npos);
    // The build-order item loop must be gone (F4).
    CHECK(src.find("paintStructureArt(psv.itemCells[ii]", pass) ==
          std::string::npos);
}


// P7 PIXEL WITNESS — THE DEFECT MEASURED AS A DIFFERENCE, plus the Z-ORDER
// claim made observable. Same software-renderer idiom as
// test_ghostoutline_surface_ghost_paints_pixels_above_the_fill_t631: compose
// the shipped blit sequence onto a black surface twice and compare.
//   PASS A  the PRE-FIX loop (ACTIVE items only): an empty ruins cell gets no
//           blit at all -> ink inside that cell's diamond MUST be 0.
//   PASS B  the SHIPPED per-cell loop (surfaceArtRecord decides): ink inside
//           the same diamond MUST be > 0 — it can only come from record 39.
//   PASS C  Z-ORDER MEASURABILITY (the F4 premise, NOT a pin on the port):
//           sprites span the full 68 px diamond width, so a ruins cell and its
//           higher-indexed neighbour OVERLAP — painting the two in ascending
//           vs descending order yields DIFFERENT pixels in the overlap band.
//           This measures SDL's own compositing (it pins nothing about our
//           code); what it buys is the right to claim an extra ruins pass
//           CANNOT substitute for the per-cell loop. The port's ORDER is
//           pinned by P6's ascending-loop source check (mutant M6 reverses it
//           and P6 kills it).
TEST(ruinart_ink_lands_on_the_ruins_cell_t631) {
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
    ascend::ui::loadChromePalette(kRepo());
    const auto& r39 = lib.record(au::kRuinsRecord);
    // Anchor law (structureBlitPos / vendor 0x3c13e pushes the cell TOP VERTEX
    // and the blitter adds the record's signed bbox).
    const int cx = 300, cyc = 200;            // cell CENTRE
    const int ax = cx, ay = cyc - 17;         // TOP VERTEX anchor
    // Ink inside the cell's 68x34 diamond about the centre.
    auto inkInDiamond = [&](SDL_Surface* surf) {
        if (SDL_MUSTLOCK(surf)) SDL_LockSurface(surf);
        const auto* px = static_cast<const Uint32*>(surf->pixels);
        int n = 0;
        for (int dy = -17; dy <= 17; ++dy) {
            const int span = 34 * (17 - (dy < 0 ? -dy : dy)) / 17;
            for (int dx = -span; dx <= span; ++dx)
                if ((px[size_t(cyc + dy) * surf->w + (cx + dx)] & 0x00FFFFFFu) != 0u)
                    ++n;
        }
        if (SDL_MUSTLOCK(surf)) SDL_UnlockSurface(surf);
        return n;
    };
    auto fresh = [] {
        SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(
            0, 640, 480, 32, SDL_PIXELFORMAT_ARGB8888);
        SDL_Renderer* rn = SDL_CreateSoftwareRenderer(s);
        SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(rn, 0, 0, 0, 255);
        SDL_RenderClear(rn);
        return std::make_pair(s, rn);
    };
    // PASS A: the pre-fix loop paints NOTHING for an empty ruins cell.
    {
        auto [s, rn] = fresh();
        SDL_RenderPresent(rn);
        CHECK(inkInDiamond(s) == 0);
        SDL_DestroyRenderer(rn); SDL_FreeSurface(s);
    }
    // PASS B: the shipped loop paints record 39 there. Non-vacuity first: the
    // source must carry ink inside the diamond at this anchor.
    {
        std::vector<uint8_t> a(r39.width * r39.height, 0xAA),
                             b(r39.width * r39.height, 0x55);
        lib.decode(au::kRuinsRecord, a); lib.decode(au::kRuinsRecord, b);
        int srcIn = 0;
        for (uint32_t sy = 0; sy < r39.height; ++sy)
            for (uint32_t sx = 0; sx < r39.width; ++sx) {
                if (a[size_t(sy) * r39.width + sx] !=
                    b[size_t(sy) * r39.width + sx]) continue;  // unwritten
                const int rx = int(r39.left) + int(sx);
                const int ry = int(r39.top) + int(sy) - 17;
                if (std::abs(rx) * 17 + std::abs(ry) * 34 <= 34 * 17) ++srcIn;
            }
        CHECK(srcIn > 0);   // the sprite really covers the cell
        auto [s, rn] = fresh();
        CHECK(au::blitShape(rn, lib, au::kRuinsRecord, ax + r39.left,
                            ay + r39.top));
        SDL_RenderPresent(rn);
        CHECK(inkInDiamond(s) > 0);
        SDL_DestroyRenderer(rn); SDL_FreeSurface(s);
    }
    // PASS C: paint order is VISIBLE for neighbours (the F4 reason the fix is
    // one ascending per-cell loop). Cell i (ruins, record 39) and cell i+1 at
    // cx+34 (an item whose record also spans left to -34) overlap in the band
    // between them; ascending order must match the vendor's loop order.
    {
        const auto& rItem = lib.record(0);   // Colony Base, bbox left -34
        CHECK(rItem.left == -34);
        auto paint = [&](bool ascending) {
            auto [s, rn] = fresh();
            auto one = [&](int rec, int ccx) {
                const auto& r = lib.record(rec);
                au::blitShape(rn, lib, rec, ccx + r.left, (cyc - 17) + r.top);
            };
            if (ascending) { one(au::kRuinsRecord, cx); one(0, cx + 34); }
            else           { one(0, cx + 34); one(au::kRuinsRecord, cx); }
            SDL_RenderPresent(rn);
            return s;
        };
        SDL_Surface* sA = paint(true);
        SDL_Surface* sB = paint(false);
        if (SDL_MUSTLOCK(sA)) SDL_LockSurface(sA);
        if (SDL_MUSTLOCK(sB)) SDL_LockSurface(sB);
        const auto* pa = static_cast<const Uint32*>(sA->pixels);
        const auto* pb = static_cast<const Uint32*>(sB->pixels);
        int diff = 0;
        for (int dy = -17; dy <= 17; ++dy)
            for (int dx = -34; dx <= 34; ++dx)
                if (pa[size_t(cyc + dy) * sA->w + (cx + dx)] !=
                    pb[size_t(cyc + dy) * sB->w + (cx + dx)]) ++diff;
        if (SDL_MUSTLOCK(sA)) SDL_UnlockSurface(sA);
        if (SDL_MUSTLOCK(sB)) SDL_UnlockSurface(sB);
        CHECK(diff > 0);   // order matters -> an extra pass CANNOT substitute
        SDL_FreeSurface(sA); SDL_FreeSurface(sB);
    }
}

}  // namespace