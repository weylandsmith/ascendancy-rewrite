// SPDX-License-Identifier: GPL-3.0-or-later
// tP16-HOTFACE-RAIL — THE MAP RAIL BUTTON HOVER FACE.
// Law source: docs/re/_wip_tP16HOTRAIL.md F1..F9 + ui/hudlayout.h
// (kRailFillCold/kRailFillHot/railHasHoverFace/railFillColour).
//
// THE LIVE WITNESS (F6/F9, scripts/tP16HOTRAIL_live.py on the production
// vendor session, pointer moved ONLY via r287_vncinput RFB->XTEST — the one
// motion channel SDL accepts, r287 header law; captures `import -window
// root`, game origin +80+100):
//   neutral (200,400)  -> all five map rows COLD navy (3771/3912/3859/3502/
//                         3733 px of (12,32,48), zero teal)
//   (553,184)          -> FLEET teal 3810 px, every other row still cold
//   (553,145)          -> STATUS teal 3664, FLEET restored to cold 3912
//   neutral again      -> ALL FIVE cold: leave clears, nothing is sticky
//   (553,223)          -> RESEARCH teal 3757
//   (553,262)          -> SPECIALAB teal 3400 — EXACTLY the corpus census
//                         value (F7), so corpus teal and live hover are the
//                         same face
//   (553,295)          -> RACES teal 3145 (the two raceflag faces eat fill px)
//   (553,325) Intel    -> NO teal AND no navy fill on the MAP: the row draws
//                         no fill on screen 1 at all (railActive fact). Its
//                         SPECIES-MENU hover was measured later
//                         (tP17-HOTFACE-INTEL, scripts/tP17INTEL_live.py):
//                         teal 4691 px full-rect, leave-clears — hover is
//                         universal, screen-gating is railActive's job.
// The FACE (px-by-px on dbg-t330 04_entered vs 11_scr_status, STATUS rect):
// 3925/4929 px changed; the dominant pair is navy (12,32,48)=pal242 -> teal
// (16,69,77)=pal150 with 3823 px; the remaining changed px are the mouse-arrow
// bitmap; the 1004 UNCHANGED px are the label text + SHAPEITEM icon. TRIGGER:
// mouse-move into the rect, no click (every hot step moved, never clicked).
// The corpus's apparent stickiness (F7) is a CAPTURE ARTEFACT: xsend warps do
// not deliver SDL-accepted motion, so the leave-repaint never fires in
// scripted sessions — the port must NOT model a click-sticky selected state.
#include "harness.h"
#include "formats/gamepal.h"
#include "ui/hudlayout.h"
#include "ui/statuslaw.h"

#include <array>
#include <fstream>
#include <string>

namespace {
namespace au = ascend::ui;
static const std::string kRepo = ASCENDANCY_SOURCE_DIR;
std::string readRepo(const char* rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel,
                    std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}
}  // namespace

// P0 — THE FILL TABLE ITSELF. railFillColour is the single picker the paint
// leg calls, so pinning its cells pins what the pixel becomes. Deleting the
// hot arm, swapping the two colours, or letting Intelligence take the hot arm
// all fail here.
TEST(rail_hover_fill_table_tp16hotrail) {
    CHECK(au::railFillColour(au::RailButton::Status, false).r == 12);
    CHECK(au::railFillColour(au::RailButton::Status, false).g == 32);
    CHECK(au::railFillColour(au::RailButton::Status, false).b == 48);
    CHECK(au::railFillColour(au::RailButton::Fleet, true).r == 16);
    CHECK(au::railFillColour(au::RailButton::Fleet, true).g == 69);
    CHECK(au::railFillColour(au::RailButton::Fleet, true).b == 77);
    // The four witnessed rows all have the hover face.
    CHECK(au::railHasHoverFace(au::RailButton::Status));
    CHECK(au::railHasHoverFace(au::RailButton::Fleet));
    CHECK(au::railHasHoverFace(au::RailButton::Research));
    CHECK(au::railHasHoverFace(au::RailButton::SpecialAbility));
    CHECK(au::railHasHoverFace(au::RailButton::Races));
    // Intelligence DOES have the hover face (tP17-HOTFACE-INTEL F2, live
    // vendor witness on the SPECIES MENU: cold navy n=4756 -> hover teal
    // t=4691 over its whole rect at (553,325) and (500,320), clearing on
    // leave; docs/re/_wip_tP17INTEL.md). The tP16 exclusion was this test's
    // invention from the MAP-side absence (no fill on screen 1 at all) — that
    // is a railActive fact (P2), not a hover-face fact.
    CHECK(au::railHasHoverFace(au::RailButton::Intelligence));
    CHECK(au::railFillColour(au::RailButton::Intelligence, true).r == 16);
    CHECK(au::railFillColour(au::RailButton::Intelligence, true).g == 69);
    CHECK(au::railFillColour(au::RailButton::Intelligence, true).b == 77);
    CHECK(au::railFillColour(au::RailButton::Intelligence, false).r == 12);
    CHECK(au::railFillColour(au::RailButton::Intelligence, false).b == 48);
}

// P1 — the two fills are game.pal indices 242 and 150 (the SAME pair the
// SHAPEFRAME widget law uses for the map/sysview control rows, tP14/tP15 —
// one palette pair, two mechanisms: well swap there, FILL swap here).
TEST(rail_hover_fills_are_pal_242_and_150_tp16hotrail) {
    REQUIRE_DATA();
    const std::string pal = readRepo("extracted/ascend01/data/game.pal");
    CHECK(pal.size() == 768);
    if (pal.size() != 768) return;
    ascend::formats::GamePalette gp;
    std::string err;
    if (!gp.load(kRepo + "/extracted/ascend01/data/game.pal", &err)) {
        CHECK(false);
        return;
    }
    uint8_t out[3];
    gp.rgb(242, out);
    CHECK(out[0] == au::kRailFillCold.r && out[1] == au::kRailFillCold.g &&
          out[2] == au::kRailFillCold.b);
    gp.rgb(150, out);
    CHECK(out[0] == au::kRailFillHot.r && out[1] == au::kRailFillHot.g &&
          out[2] == au::kRailFillHot.b);
    // Same values as the widget-law hot index (they may never drift apart).
    CHECK(au::kRailFillHot.r == 16 && au::kRailFillHot.g == 69);
    CHECK(au::kRailFillCold.r == 12 && au::kRailFillCold.b == 48);
}

// P2 — GEOMETRY: the hot-test set is the five MAP rows via railActive, the
// rects the witness poked are inside their own row and no neighbour's, and
// the rows are disjoint from each other EXCEPT the documented RACES /
// Intelligence overlap (286-316 vs 303-333) — which can never double-light:
// on the map Intelligence is inactive (railActive), and on the species menu
// RACES is inactive, so at most one hoverable row ever covers the overlap.
TEST(rail_hover_rects_and_active_set_tp16hotrail) {
    // The witness poke points (live steps S1/S2/S4/S5/S8) land on exactly one
    // active row each.
    const std::array<std::pair<int, int>, 5> pokes{{
        {553, 184}, {553, 145}, {553, 223}, {553, 262}, {553, 295}}};
    for (const auto& p : pokes) {
        int hits = 0;
        for (int i = 0; i < au::kRailButtonCount; i++) {
            const au::RailButton b = static_cast<au::RailButton>(i);
            if (!au::railActive(b, au::kScreenMap)) continue;
            if (au::inRect(au::kRail[i].rect, au::Pt{p.first, p.second})) hits++;
        }
        CHECK(hits == 1);
    }
    // Intelligence is inactive on the map (railActive law), so the
    // RACES/Intelligence rect overlap can never produce two hot rows.
    CHECK(!au::railActive(au::RailButton::Intelligence, au::kScreenMap));
    CHECK(au::railActive(au::RailButton::Intelligence, au::kScreenSpecies));
    // tP17 witness points: (553,325)/(500,320) sit in the Intel-exclusive
    // band y317-333; (553,295) (the RACES-open click) sits in the RACES-only
    // band y286-302. Screen 7: ONLY Intel is active (STATE "1 7"), so the
    // Intel-band points hit exactly 1 and the RACES-band point hits 0. Map:
    // the Intel-band points hit NOTHING active (Intel inactive, points below
    // RACES' y316 — that is tP16 F9 S6's "no fill on the map") while
    // (553,295) hits RACES exactly once.
    const std::array<std::array<int, 4>, 3> p17{{
        {{553, 325, 1, 0}}, {{500, 320, 1, 0}}, {{553, 295, 0, 1}}}};
    for (const auto& pr : p17) {
        const au::Pt p{pr[0], pr[1]};
        int hits7 = 0, hits1 = 0;
        for (int i = 0; i < au::kRailButtonCount; i++) {
            const au::RailButton b = static_cast<au::RailButton>(i);
            if (au::railActive(b, au::kScreenSpecies) && au::inRect(au::kRail[i].rect, p))
                hits7++;
            if (au::railActive(b, au::kScreenMap) && au::inRect(au::kRail[i].rect, p))
                hits1++;
        }
        CHECK(hits7 == pr[2]);
        CHECK(hits1 == pr[3]);
    }
    // The neutral point (200,400) — the witness's cold baseline — is outside
    // every rail rect.
    for (int i = 0; i < au::kRailButtonCount; i++)
        CHECK(!au::inRect(au::kRail[i].rect, au::Pt{200, 400}));
}

// P3 — WIRING: the ui.cpp rail paint leg reads the pointer at paint time and
// routes the fill through railFillColour (the mutation that deletes the hot
// arm must fail here as well as at P0).
TEST(rail_hover_wired_into_paint_tp16hotrail) {
    const std::string src = readRepo("rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const auto at = src.find("railFillColour(b, inRect(rc.rect, Pt{rfmx, rfmy}))");
    CHECK(at != std::string::npos);
    const auto get = src.find("SDL_GetMouseState(&rfmx, &rfmy)");
    CHECK(get != std::string::npos && get < at);
    // The fill is the law's colour, not a hard-coded triple any more.
    CHECK(src.find("SDL_SetRenderDrawColor(ren, railFill.r, railFill.g, railFill.b, 255);") !=
          std::string::npos);
}
