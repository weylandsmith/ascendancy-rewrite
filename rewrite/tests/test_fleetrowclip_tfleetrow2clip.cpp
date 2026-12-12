// SPDX-License-Identifier: GPL-3.0-or-later
// tFLEETROW-2-CLIP: the fleet-row ship art is CLIPPED TO THE ROW BAND.
// Law: docs/re/_wip_tFLEETROW2.md F1/F2/F3.
//
// THE LAW [two independent witnesses agreeing to within a pixel]:
//  (1) LIVE DEST STRUCT [MEASURED, t434b live stop 0x50d49, run
//      work/r1/dbg-t434b2-a1-20261120-034958]: the 24-byte dump
//      MEM_ARTSSHIPS#1_002E8974.BIN is six int32s
//      [pixptr 0x28a4f8, 8, 47, 603, 152, 625]. FUN_0005caac's prologue
//      (work/combat_decomp/5caac.c:33-49) reads param_1[1]/[2] as the CLIP
//      RECT x0/y0 (clamped >=0) and param_1[3]/[4] as x1/y1 (clamped against
//      the surface dims), and the empty-intersection test `iVar7<iVar5 ||
//      iVar8<iVar6 -> return -2` is a RECT test. The row walk (5caac.c:105)
//      stops when clipY1 < rowY, so the bounds are INCLUSIVE: the band is
//      x 8..603, y 47..152 == 596 x 106 px, and 152-47+1 == 106 == the
//      t253-measured row pitch kFleetRowPitch — bands tile with no seam.
//      Row i clips to y [47+106i, 152+106i] (per-row shift INFERRED from
//      pitch == height; the one live witness is row 0).
//  (2) USER SCREENSHOTS of the ORIGINAL game (scratchpad/tFLEETROW-
//      {Large,Enormous}-Shot-B.png, day-1254 save; work/r1/fleetrow_verdict.py):
//      Large and Enormous hulls sit FLUSH at guest x 8.2 with a straight
//      vertical cut down the full art height, and zero art pixels left of
//      the frame's inner edge (frame edge calibrated to guest x 7.5 from the
//      pale band end at screenshot x 11 / scale 1.4625 vs windows.txt FLEETWND
//      X0 7). Class-1 rows start at x 31..45 — nothing to clip. A constant
//      left edge over the full height is a clip signature, not a silhouette.
//
// WHY IT MATTERS: the composed origin (kFleetArtAnchorX 73 + the record's
// signed L; scripts/tFLEETROW2_clipbite.py over all 21 smship libs) puts
// class-2 art at x down to -6 and class-3 down to -6 (race 19: class 2 at
// x=7, class 3 at x=-4), so an unclipped blit paints OVER the window chrome.
// The fix clips; it does NOT clamp/shift/recentre the origin (that would
// mis-position every class — F2's explicit instruction).
#include "ui/fleetlist.h"
#include "ui/ui_internal.h"
#include "formats/shp.h"
#include "harness.h"

#include <SDL.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

namespace {
namespace au = ascend::ui;
namespace fs = std::filesystem;

// P1 THE CLIP RECT LAW: the banked dest struct values, inclusive bounds,
// and the pitch tiling (height == kFleetRowPitch, so consecutive rows tile
// with no gap and no overlap).
TEST(fleet_row_clip_rect_is_the_banked_band_tfleetrow2clip) {
    CHECK(au::kFleetArtClipX0 == 8);    // dest_struct[+4]
    CHECK(au::kFleetArtClipY0 == 47);   // dest_struct[+8]
    CHECK(au::kFleetArtClipX1 == 603);  // dest_struct[+12]
    CHECK(au::kFleetArtClipY1 == 152);  // dest_struct[+16], row 0
    // Inclusive height == the measured row pitch: bands tile exactly.
    CHECK(au::kFleetArtClipY1 - au::kFleetArtClipY0 + 1 ==
          au::kFleetRowPitch);
    // Row 0 is the witnessed band.
    const au::Rect r0 = au::fleetRowArtClip(0);
    CHECK(r0.x0 == 8 && r0.y0 == 47 && r0.x1 == 603 && r0.y1 == 152);
    // Rows tile with pitch 106 (row 1 starts where row 0 + pitch starts;
    // the top of row N+1 is one past the bottom of row N).
    const au::Rect r1 = au::fleetRowArtClip(1);
    CHECK(r1.y0 == 47 + 106 && r1.y1 == 152 + 106);
    CHECK(r1.y0 == r0.y1 + 1);
    const au::Rect r3 = au::fleetRowArtClip(3);
    CHECK(r3.y0 == 47 + 3 * 106 && r3.y1 == 152 + 3 * 106);
    // x-extent is row-invariant (window interior, not a row function — F1
    // scope note) and inside FLEETWND (7,7-632,472) with the scroll column
    // (kFleetArrowUp.x0 == 606) clear of the art.
    CHECK(r3.x0 == 8 && r3.x1 == 603);
    CHECK(au::kFleetArtClipX0 > 7);   // right of the FLEETWND frame edge
    CHECK(au::kFleetArtClipX1 < 606); // left of the scroll column
    // The last visible row (index 3) stays inside the window interior.
    CHECK(r3.y1 < 472);
}

// P2 THE BITE TABLE, recomputed from the vendor libraries: the composed
// origin (anchor + record L) leaves class 2/3 art hanging left of x=8 in
// most races — the clip is not a no-op. Class 0 is never clipped on the
// left in any of the 21 libs (so the fix is invisible for Small hulls,
// matching the user's class-1 screenshots showing no cut).
TEST(fleet_row_clip_bites_class2_and_3_tfleetrow2clip) {
    REQUIRE_DATA();  // needs extracted/ascend01/data/smship*.shp
    const std::string path =
        std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend01/data/";
    int nlibs = 0, clipped[4] = {0, 0, 0, 0};
    for (int race = 0; race < 21; race++) {
        ascend::formats::ShapeLibrary lib;
        std::string err;
        const std::string f =
            path + "smship" + (race < 10 ? "0" : "") + std::to_string(race) +
            ".shp";
        if (!lib.load(f, &err) || lib.count() < 4) continue;
        ++nlibs;
        for (int cls = 0; cls < 4; cls++) {
            const auto& r = lib.record(cls);
            const int composedLeft = au::kFleetArtAnchorX + r.left;
            if (composedLeft < au::kFleetArtClipX0) ++clipped[cls];
        }
    }
    CHECK(nlibs == 21);
    // Measured census (scripts/tFLEETROW2_clipbite.py): class 0 never,
    // class 1 in 3/21, class 2 in 9/21, class 3 in 20/21.
    CHECK(clipped[0] == 0);
    CHECK(clipped[1] == 3);
    CHECK(clipped[2] == 9);
    CHECK(clipped[3] == 20);
    // The witness lib: race 19 class 3 composes at x = 73 - 77 = -4 (the
    // tFLEETROW-1 F3 prediction the user's Enormous screenshot confirmed),
    // class 2 at x = 7 (1 px clipped), class 1 at x = 27 (no clip — the
    // t253 witness rows were class 1, which is why the old unclipped port
    // looked right on the banked screenshot).
    ascend::formats::ShapeLibrary l19;
    std::string err;
    CHECK(l19.load(path + "smship19.shp", &err));
    if (l19.count() >= 4) {
        CHECK(au::kFleetArtAnchorX + l19.record(3).left == -4);
        CHECK(au::kFleetArtAnchorX + l19.record(2).left == 7);
        CHECK(au::kFleetArtAnchorX + l19.record(1).left == 27);
    }
}

// P3 THE PIXEL TEST: draw the race-19 CLASS-3 record at the composed origin
// through the row clip on a software renderer, and measure the ink. Without
// the clip the art paints from x = -4; with it, the leftmost ink column is
// exactly x = 8 (the user's "flush at the frame, straight vertical cut"),
// and nothing paints above the band top or below the band bottom.
TEST(fleet_row_art_clips_at_the_band_tfleetrow2clip) {
    REQUIRE_DATA();
    const std::string path =
        std::string(ASCENDANCY_SOURCE_DIR) + "/extracted/ascend01/data/";
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(path + "smship19.shp", &err)) {
        std::printf("    SKIP (smship19 load: %s)\n", err.c_str());
        return;
    }
    if (lib.count() < 4) return;
    // Non-black sentinel palette: blitShape composes through
    // chromePaletteArgb, which without game.pal falls back to a grey ramp
    // 40 + idx*185/255 >= 40 per channel — so ANY painted pixel is >= 40
    // while the surface sentinel below is 0. Detection needs no palette.
    if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
        std::printf("    SKIP (SDL_InitSubSystem: %s)\n", SDL_GetError());
        return;
    }
    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(
        0, 640, 480, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!surf) {
        std::printf("    SKIP (surface: %s)\n", SDL_GetError());
        return;
    }
    SDL_Renderer* ren = SDL_CreateSoftwareRenderer(surf);
    if (!ren) {
        std::printf("    SKIP (renderer: %s)\n", SDL_GetError());
        SDL_FreeSurface(surf);
        return;
    }
    SDL_SetSurfaceBlendMode(surf, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    // Row 0 of the fleet window, class 3, race 19: composed origin
    // x = 73 + (-77) = -4, y = kFleetRowsTop + 45 + T.
    const auto& rec = lib.record(3);
    const int x = au::kFleetArtAnchorX + rec.left;
    const int y = au::kFleetRowsTop + au::kFleetArtAnchorDy + rec.top;
    CHECK(x == -4);
    // ABSOLUTE expected band from the banked dest struct — deliberately NOT
    // read back from fleetRowArtClip(), so a mutant that widens the helper
    // cannot make the pixel checks vacuous (M1 lesson).
    const int bx0 = 8, by0 = 47, bx1 = 603, by1 = 152;
    // NON-VACUITY: the class-3 record must actually carry ink in the source
    // columns that land at x < 8 (composed x -4 => source col 0 maps to x -4,
    // so source cols 0..11 land at x -4..7). Decode the record's written-pixel
    // mask the same way blitShape does (decode twice, differing fill).
    {
        std::vector<uint8_t> a, b;
        if (lib.decode(3, a) && !a.empty()) {
            b = a;
            std::fill(b.begin(), b.end(), uint8_t(0x55));
            std::fill(a.begin(), a.end(), uint8_t(0xAA));
            lib.decode(3, a);
            lib.decode(3, b);
            bool ink_left_of_band = false;
            for (uint32_t sx = 0; sx < 12 && sx < rec.width; sx++)
                for (uint32_t sy = 0; sy < rec.height; sy++)
                    if (a[size_t(sy) * rec.width + sx] ==
                        b[size_t(sy) * rec.width + sx]) {
                        const int dx = x + int(sx);
                        const int dy = y + int(sy);
                        if (dx < bx0 && dy >= by0 && dy <= by1)
                            ink_left_of_band = true;
                    }
            // Without the clip this ink paints at x < 8 over the chrome —
            // the exact defect the user's screenshots show absent.
            CHECK(ink_left_of_band);
        }
    }
    const au::Rect band = au::fleetRowArtClip(0);
    // The helper must agree with the banked struct for the pixel test to
    // prove anything about the draw path.
    CHECK(band.x0 == bx0 && band.y0 == by0 && band.x1 == bx1 &&
          band.y1 == by1);
    SDL_Rect clip{band.x0, band.y0, band.x1 - band.x0 + 1,
                  band.y1 - band.y0 + 1};
    SDL_RenderSetClipRect(ren, &clip);
    CHECK(au::blitShape(ren, lib, 3, x, y));
    SDL_RenderSetClipRect(ren, nullptr);
    SDL_RenderPresent(ren);  // surface-backed software renderer: writes
                             // through to surf->pixels (present is a no-op)

    // Scan the software surface directly (RenderPresent on a surface-backed
    // renderer writes through to the surface).
    if (SDL_MUSTLOCK(surf)) SDL_LockSurface(surf);
    const auto* px = static_cast<const Uint32*>(surf->pixels);
    auto inkAt = [&](int cx, int cy) {
        if (cx < 0 || cx >= surf->w || cy < 0 || cy >= surf->h) return false;
        const Uint32 v = px[size_t(cy) * surf->w + cx];
        const Uint32 r = (v >> 16) & 0xff, g = (v >> 8) & 0xff, b = v & 0xff;
        return r >= 40 || g >= 40 || b >= 40;
    };
    // (a) ZERO ink left of x=8 anywhere in the band rows (the user's
    // "no warm pixels left of the frame" witness).
    int leftmost = -1;
    for (int cx = 0; cx < bx0; cx++)
        for (int cy = by0; cy <= by1; cy++)
            if (inkAt(cx, cy)) { leftmost = cx; break; }
    CHECK(leftmost == -1);
    // (b) ink AT the band's left edge — the flush cut the user measured at
    // guest x 8.2 (screenshot scale 1.4625).
    bool edge_ink = false;
    for (int cy = by0; cy <= by1; cy++)
        if (inkAt(bx0, cy)) { edge_ink = true; break; }
    CHECK(edge_ink);
    // (c) nothing above the band top or below the band bottom (the class-3
    // record tops at y = 97 - 42 = 55 > 47 here, so the top check guards
    // the worst-lib case; the BOTTOM is the live test: record bottom
    // y = 97 + 43 = 140 < 152 — inside, so nothing may appear below).
    int below = 0;
    for (int cy = by1 + 1; cy < by1 + 1 + 40; cy++)
        for (int cx = bx0; cx <= bx1; cx++)
            if (inkAt(cx, cy)) below++;
    CHECK(below == 0);
    int above = 0;
    for (int cy = 0; cy < by0; cy++)
        for (int cx = 0; cx <= bx1; cx++)
            if (inkAt(cx, cy)) above++;
    CHECK(above == 0);
    // (d) the right edge: class-3 race 19 composes x -4..140 (width 145),
    // far inside x1=603 — ink must stop well before the scroll column.
    int rightmost = -1;
    for (int cx = bx1; cx >= bx0; cx--) {
        bool any = false;
        for (int cy = by0; cy <= by1; cy++)
            if (inkAt(cx, cy)) { any = true; break; }
        if (any) { rightmost = cx; break; }
    }
    CHECK(rightmost >= bx0);
    CHECK(rightmost <= 140);  // composed right edge 73 + R(67) = 140
    if (SDL_MUSTLOCK(surf)) SDL_UnlockSurface(surf);
    SDL_DestroyRenderer(ren);
    SDL_FreeSurface(surf);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

// P4 SOURCE PIN: the fleet draw site must set the clip around the row blit
// and clear it after (a revert to the unclipped blit fails here).
TEST(fleet_row_clip_is_applied_at_the_draw_site_tfleetrow2clip) {
    const fs::path p =
        fs::path(ASCENDANCY_SOURCE_DIR) / "rewrite/src/ui/ui.cpp";
    std::ifstream f(p);
    CHECK(f.is_open());
    if (!f.is_open()) return;
    std::stringstream ss;
    ss << f.rdbuf();
    const std::string src = ss.str();
    // The fleet block (after "screen == kScreenFleet") sets the clip from
    // fleetRowArtClip before the smshipLib blit and clears it after.
    const size_t fleet = src.find("screen == kScreenFleet");
    CHECK(fleet != std::string::npos);
    if (fleet == std::string::npos) return;
    const size_t clip = src.find("fleetRowArtClip(int(i))", fleet);
    const size_t blit = src.find("blitShape(ren, smshipLib, rowRec", fleet);
    const size_t clr = src.find("SDL_RenderSetClipRect(ren, nullptr)", blit);
    CHECK(clip != std::string::npos);
    CHECK(blit != std::string::npos);
    CHECK(clr != std::string::npos);
    if (clip != std::string::npos && blit != std::string::npos &&
        clr != std::string::npos) {
        CHECK(clip < blit);  // rect built BEFORE the blit
        CHECK(clr > blit);   // cleared AFTER it
        // The clip must be SET (not just built) between the rect and the
        // blit — forward search, so a deleted set call is npos, not a
        // vacuous pass (M4 caught this: rfind npos > clip is TRUE).
        const size_t setclip =
            src.find("SDL_RenderSetClipRect(ren, &sdlClip)", clip);
        CHECK(setclip != std::string::npos);
        CHECK(setclip < blit);
    }
    // The origin math is UNCHANGED: anchor + record L/T (F2: no clamp).
    CHECK(src.find("kFleetArtAnchorX + rowRecInfo.left") != std::string::npos);
    CHECK(src.find("kFleetArtAnchorDy + rowRecInfo.top") != std::string::npos);
}

}  // namespace
