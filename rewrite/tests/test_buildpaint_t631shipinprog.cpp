// SPDX-License-Identifier: GPL-3.0-or-later
// t631-SHIPINPROG-B2 — THE ORBITAL BUILD-CELL PAINT LAW (anchor, ghost pen,
// progress clip). Law: docs/re/_wip_t631SHIPINPROG.md S12/S14/S15, from
// FUN_0003b96c loop 2 blit sites 0x3c6c5 (ghost) / 0x3c73b (real sprite).
//
// WHAT THE VENDOR DOES (all byte-level, work/ascend_restored.bin):
//  * ANCHOR: both orbital blits pass the SLOT CENTRE — the x accumulator is
//    seeded X+0x23 at 0x3c3ad (+0x46 per column 0x3c4a5) and blit #1 adds
//    0x23 to the y accumulator at 0x3c6d7 (blit #2 at 0x3c77c). FUN_0005d5a1
//    composes dest = anchor + scale*(L,T) ITSELF, so a call site that
//    pre-centres the sprite double-centres it: the pre-B2 port formula
//    o+(70 - w*0.5)/2 put the sprite CENTRE w_scaled/2 LEFT of the slot
//    centre (worst for the Enormous class — the user's "drawn in the wrong
//    place", t631 Planet note #5).
//  * BUILD GATE 0x3c649: WORD[PL+0x52] == this cell (the QUEUE cell) selects
//    the build arm for ANY item — ship or structure (t631 Planet note #2, the
//    missing greyed-out structure outline, is the same law).
//  * PROGRESS p = WORD[PL+0x50]*70/cost (0x3c653 imul 0x46, 0x3c67a idiv,
//    truncation), cost = the 0x394d8 picker (port: Campaign::pendingCostFor).
//  * GHOST 0x3c687..0x3c694: pen 242 (0xf2), or 150 (0x96) when the hovered
//    cell word +0xac names this slot; 0x76e30 fills the 256-byte flat pen
//    table, 0x5cf77 installs it, flags=1 -> the FULL sprite draws as one flat
//    colour at the SAME anchor and scale as the real sprite (esi feeds both).
//  * CLIP 0x3c71c: the patched copy's clip TOP = Y_slot + 0x46 - p; the
//    widget's own clip L/R/B are copied UNPATCHED (0x3c619..0x3c620 copies 5
//    dwords from widget+4; only +4 is written) — a TOP-ONLY half-plane, NOT a
//    70-px slot box (S15 correction 1). The blitter adds the clip origin back
//    into the corners (S14), so dest_abs = clipTop + (anchorY - clipTop) +
//    s*(L,T) = anchorY + s*(L,T): the sprite STAYS ANCHORED at every progress
//    and only the BOTTOM p PIXELS of the 70 px slot show.
//
// PINS (law-level, no SDL):
//   P1 anchor = origin + (35,35) for all ten slots (0x23 immediates);
//   P2 progress 0 before any accumulation; -1 on every non-build cell,
//      including a COMPLETED (active) cell and out-of-domain k;
//   P3 mid-build p = acc*70/cost with idiv truncation (exact fraction case);
//   P4 clamp: p saturates at 70 once acc >= cost (S14 "p>=70 -> whole sprite");
//   P5 pen law 242 / 150-hovered (0xf2/0x96);
//   P6 clip law: top = slotY + 70 - p, full-width half-plane, and the S14
//      cancellation clipTop + (anchorY - clipTop) == anchorY;
//   P7 the double-centring defect: for an anchor-centred bbox (L = -W/2, the
//      t254-witnessed planitem/smship shape) the ANCHOR law centres the
//      sprite at the slot centre while the pre-B2 formula lands w_scaled/2
//      to the left (the measured defect, arithmetic form).
#include "game/campaign.h"
#include "ui/planetview.h"
#include "harness.h"

#include <cstdio>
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

// Queue a Ship into orbital slot k0 of the player's home planet (the
// t631-SHIPINPROG armShipOrder pattern: pop at cap so the UPOP gate passes).
bool armShipQueue(ag::Campaign& c, int& starOut, int& kOut) {
    const int star = playerHome(c);
    if (star < 0) return false;
    const int ship = c.itemByName("Ship");
    if (ship < 0) return false;
    c.setPopForTest(star, c.popCapAt(star));
    const int cell = int(c.planetAt(star).surfaceCells);  // first orbital slot
    if (!c.orderProject(star, ship, cell)) return false;
    starOut = star;
    kOut = 0;
    return true;
}
}  // namespace

TEST(buildpaint_anchor_is_slot_centre_t631shipinprogb2) {
    // P1: anchor = origin + (35,35), all ten slots (0x23 immediates at
    // 0x3c3ad seed + 0x3c6d7/0x3c77c add; the +70 column/row pitch from
    // orbitalSlotOrigin tPL-V2).
    for (int k = 0; k < au::kOrbitalSlots; k++) {
        const Pt o = au::orbitalSlotOrigin(k);
        const Pt a = au::orbitalBlitAnchor(k);
        CHECK(a.x == o.x + 35);
        CHECK(a.y == o.y + 35);
        // The anchor is the CENTRE of the 70 px slot box.
        CHECK(a.x == o.x + au::kOrbitalPitch / 2);
        CHECK(a.y == o.y + au::kOrbitalPitch / 2);
    }
}

TEST(buildpaint_progress_gate_t631shipinprogb2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, k = -1;
    if (!armShipQueue(c, star, k)) return;
    // P2a: queued, acc 0 -> p == 0 (0x3c653: acc*70 = 0, idiv -> 0). The
    // build arm runs (ghost + zero-height clip), NOT the -1 non-build path.
    CHECK(c.buildAccFor(star) == 0);
    CHECK(au::orbitalBuildProgressPx(c, star, k) == 0);
    // P2b: every OTHER orbital slot is not the queue cell -> -1 (0x3c649
    // cmp WORD[PL+0x52],cell jne skips the build arm).
    for (int j = 1; j < au::kOrbitalSlots; j++)
        CHECK(au::orbitalBuildProgressPx(c, star, j) == -1);
    // P2c: out-of-domain k -> -1.
    CHECK(au::orbitalBuildProgressPx(c, star, -1) == -1);
    CHECK(au::orbitalBuildProgressPx(c, star, au::kOrbitalSlots) == -1);
    CHECK(au::orbitalBuildProgressPx(c, -1, 0) == -1);
}

TEST(buildpaint_progress_arithmetic_t631shipinprogb2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, k = -1;
    if (!armShipQueue(c, star, k)) return;
    // tP9-SHIPBUILD-B1: the order now seeds class 0 "Small" whose hull cost
    // is 70 (table {70,170,240,410}) — 70 | 70 makes EVERY quotient exact,
    // so the truncation sample below needs a hull whose cost does not divide
    // 70. Class 1 (170) is one HULL press away and keeps the pin's intent.
    CHECK(c.setPendingHullClass(star, 1));
    const int cost = c.pendingCostFor(star);
    CHECK(cost > 0);
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    // P3: p = acc*70/cost with SIGNED idiv truncation toward zero (0x3c67a).
    // Find an acc whose quotient is strictly fractional (cost ∤ acc*70) so
    // truncation — not rounding — is what produces p. Such an acc exists for
    // every cost that does not divide 70; scan 1..cost.
    long acc = -1;
    for (long a = 1; a <= cost; ++a)
        if ((a * 70) % cost != 0) { acc = a; break; }
    CHECK(acc > 0);  // cost | 70 would make every quotient exact (no ship
                     // cost in the table does; the pin skips if one ever did)
    if (acc < 0) return;
    ps.buildAcc = int(acc);
    CHECK(au::orbitalBuildProgressPx(c, star, k) == int(acc * 70 / cost));
    // The truncation itself: the rounded value differs from the truncated
    // one whenever the remainder is over half the divisor; assert the exact
    // truncated value AND that p sits strictly between 0 and 70 (mid-build).
    CHECK(au::orbitalBuildProgressPx(c, star, k) >= 0);
    CHECK(au::orbitalBuildProgressPx(c, star, k) < 70);
    // A second sample point on the same ramp.
    ps.buildAcc = cost / 2;
    CHECK(au::orbitalBuildProgressPx(c, star, k) == (cost / 2 * 70) / cost);
    // P4: acc >= cost -> p saturates at 70 (S14: p>=70 shows the whole sprite;
    // completion 0x39290 clears the build cell in the same tick the gate
    // passes, so >70 is only ever transient).
    ps.buildAcc = cost;
    CHECK(au::orbitalBuildProgressPx(c, star, k) == 70);
    ps.buildAcc = cost * 3 + 1;
    CHECK(au::orbitalBuildProgressPx(c, star, k) == 70);
}

TEST(buildpaint_completed_cell_is_not_a_build_cell_t631shipinprogb2) {
    REQUIRE_DATA();
    auto co = seededCampaign();
    if (!co) return;
    ag::Campaign& c = *co;
    int star = -1, k = -1;
    if (!armShipQueue(c, star, k)) return;
    // Run the build to completion.
    auto& ps = const_cast<ag::PlanetState&>(c.planetAt(star));
    ps.buildAcc = c.pendingCostFor(star) + 1;
    bool done = false;
    for (int t = 0; t < 200 && !c.over(); ++t) {
        c.advance();
        if (c.pendingItemFor(star) < 0) { done = true; break; }
    }
    CHECK(done);
    if (!done) return;
    // P2d: the COMPLETED cell (item now ACTIVE, queue empty) is NOT a build
    // cell: 0x3c649 tests the QUEUE CELL word +0x52, which the completion
    // reset 0x39290 clears — no ghost, no clip on a finished structure.
    CHECK(au::orbitalSlotItem(c, star, k) >= 0);  // cell is occupied now
    for (int j = 0; j < au::kOrbitalSlots; j++)
        CHECK(au::orbitalBuildProgressPx(c, star, j) == -1);
}

TEST(buildpaint_pen_law_t631shipinprogb2) {
    // P5: 0x3c68e mov $0xf2,%al (242); 0x3c694 mov $0x96,%al (150) when
    // widget+0xac == the slot cell.
    CHECK(au::orbitalBuildPen(false) == 242);
    CHECK(au::orbitalBuildPen(true) == 150);
}

TEST(buildpaint_clip_is_top_halfplane_with_anchor_cancellation_t631shipinprogb2) {
    // P6 (S15 correction 1 + S14 cancellation): the vendor patches ONLY the
    // clip TOP (0x3c71c -> copy+4) of a copy of the full-screen PLANETALLOC
    // widget clip; L/R/B pass through unpatched -> a TOP-ONLY half-plane,
    // NOT a 70-px slot box.
    for (int k = 0; k < au::kOrbitalSlots; k++) {
        const Pt o = au::orbitalSlotOrigin(k);
        const Pt a = au::orbitalBlitAnchor(k);
        for (int p = 0; p <= 70; p += 7) {
            const Rect r = au::orbitalBuildClip(o.y, p);
            CHECK(r.y0 == o.y + 70 - p);
            CHECK(r.x0 == 0);                       // x unclipped (full width)
            CHECK(r.x1 == au::kDisplayW - 1);
            CHECK(r.y1 == au::kDisplayH - 1);
            // S14: the blitter adds the clip origin back (dest_abs =
            // clipTop + y-param + s*(L,T), y-param = anchorY - clipTop), so
            // the sprite position is INVARIANT in p — the sprite stays
            // anchored and only its bottom p rows survive.
            const int clipTop = r.y0;
            CHECK(clipTop + (a.y - clipTop) == a.y);
            // Visible rows inside the slot box: exactly p (rows
            // [o.y+70-p, o.y+70) of the slot).
            const int visTop = r.y0 > o.y ? r.y0 : o.y;
            CHECK(o.y + 70 - visTop == (p < 70 ? p : 70));
        }
    }
}

TEST(buildpaint_anchor_fixes_double_centring_t631shipinprogb2) {
    // P7: the defect arithmetic. blitShapeScaleF composes dest_left =
    // x_passed + scale*L (vendortext.cpp:226-230 — the vendor's corner map).
    // The vendor passes the SLOT CENTRE (0x23 law). The pre-B2 port passed
    // o.x + (70 - w*0.5)/2, adding a SECOND centring: for the anchor-centred
    // bboxes the t254 witness measured (L = -W/2), the sprite centre landed
    // at o.x + 35 - w_scaled/2, i.e. w_scaled/2 LEFT of the slot centre —
    // ~20 px for class 0 and ~39 px for class 3 Enormous (the user's
    // "drawn in the wrong place").
    const Pt o = au::orbitalSlotOrigin(0);      // (13,119)
    const Pt a = au::orbitalBlitAnchor(0);      // (48,154)
    for (int w = 20; w <= 96; w += 4) {
        const double s = 0.5;                   // ship scale 0x8000
        const int L = -w / 2;                   // anchor-centred bbox (t254)
        // Anchor law (vendor): centre == slot centre for every scale.
        const double destNew = a.x + s * L;
        const double centreNew = destNew + s * w / 2.0;
        CHECK(centreNew == double(o.x + 35));
        // Pre-B2 formula: dest_left = o.x + (70 - w*s)/2 + s*L (integer
        // halving), so the centre lands at o.x + (70 - w*s)/2 — exactly
        // w_scaled/2 LEFT of the slot centre (w/4 px at scale 0.5: 5 px at
        // w=20, 24 px at w=96; the t631 screenshot's ~20/39 px offsets are
        // the vendor hull widths 80/156 through the same formula).
        const double destOld = (o.x + (70 - int(w * 0.5)) / 2) + s * L;
        const double centreOld = destOld + s * w / 2.0;
        CHECK(centreOld < centreNew);
        // Exact offset: centreOld = o.x + (70 - w/2)/2, centreNew = o.x + 35,
        // so the drift == 35 - (70 - w/2)/2 == w/4 == w_scaled/2.
        CHECK(centreNew - centreOld == double(w) / 4.0);
    }
}
