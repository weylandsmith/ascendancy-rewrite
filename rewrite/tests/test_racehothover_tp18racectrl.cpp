// SPDX-License-Identifier: GPL-3.0-or-later
// tP18-HOTFACE-RACECONTROLS — THE RACE-CONTROL STRIP'S HOVER FACE.
// Law source: docs/re/_wip_tP18RACECTRL.md F0..F6. Surface: the RACECONTROLS
// strip (windows.txt ln415-435, TYPE 3, PARENT COSMOSWnd, STATE "3 1 7 13",
// rect 474,442-632,472, SENDMESSAGE 62) and its seven RACEnCONTROL sub-rects
// 17x17 on a 22 px pitch (479/501/523/545/567/589/611, y 449-465).
//
// WHY THIS SURFACE NEEDED ITS OWN MEASUREMENT (tP15 F18(a)): it is TYPE 3, a
// THIRD vtable, so the 242->150 fill law of the rail buttons (tP16/tP17) and
// the idx-150/202 well law of the map control row (tP14/tP15) are NOT
// transferable to it by class. They are now measured NOT to apply: the census
// counts n242 == n150 == n202 == 0 in every slot in every frame.
//
// THE MEASUREMENT (live production vendor session, display :9, motion ONLY via
// r287_vncinput.py RFB->XTEST — zero clicks, so SENDMESSAGE 62 never fires and
// no race filter is toggled; scripts/tP18RACECTRL_live2.py, frames
// work/r1/tP18RACECTRL2/, census scripts/tP18RACECTRL_census.py, ref
// BASE_park0). Hovering slot N's rect centre changes 208 of its 289 px, of
// which 191 are the FACE and 17 the mouse arrow's grey edge, and the next
// parked frame returns to diff 0 (leave-clears, all seven slots):
//   slot1 (0,85,41)   -> (0,142,66)     lum 73.1 -> 104.2
//   slot2 (74,40,74)  -> (132,69,140)   lum 74.3 -> 108.1
//   slot3 (115,48,0)  -> (198,97,0)     lum 89.7 -> 126.2
//   slot4 (165,101,0) -> (231,190,66)   lum 148.2 -> 185.3
// FILTERED SLOTS 5-7 (the +4 grey member, cold mean lum 33.2): the ONLY change
// under the pointer is the 48 px mouse-arrow overlay (the same two grey pairs,
// (0,0,0)->(189,186,189) x31 and (99,97,99)->(132,134,132) x17, in all three
// frames). The FACE PIXELS DO NOT MOVE. So the predicate is
// `visible && pointer-in-rect`, not pointer alone.
//
// THE MECHANISM IS A STATIC ART SWAP, NOT A RUNTIME RAMP (scripts/
// tP18_face_family.py, canonical t425b row-walk over extracted/ascend01/data/
// 1starmap.shp): each slot owns FIVE records at base 20+5i (t425b family law),
// and every measured cold colour is that family's +2 member dominant index
// while every measured hot colour is the SAME family's +3 member dominant
// index, within the live x11 drift (L1 <= 5):
//   +2 idx16 (0,85,40)   -> +3 idx18 (0,142,69)     live (0,85,41)   -> (0,142,66)
//   +2 idx20 (73,40,77)  -> +3 idx22 (130,69,142)   live (74,40,74)  -> (132,69,140)
//   +2 idx40 (117,48,4)  -> +3 idx42 (195,97,4)     live (115,48,0)  -> (198,97,0)
//   +2 idx24 (166,101,4) -> +3 idx26 (227,190,65)   live (165,101,0) -> (231,190,66)
// Per pixel (slot 1, family base 20, sprite aligned at the rect origin minus
// (1,1), 289/289 agreement between the live dark mask and the +2 member's idx16
// mask): cold = 191 px idx16 + 98 px bright; hot = 144 px idx18 + 81 px bright
// + 64 px arrow, and 144+47(arrow-covered) == 191, 81+17 == 98 — every face
// pixel moved from the +2 member's dominant index to the +3 member's. A ramp
// would not land on static palette entries of two specific records.
//
// NEGATIVE CONTROLS (tP18 F2): the 5 px GAP between slots 1 and 2 (500,457) and
// the strip backdrop (476,444) each light NOTHING — so the predicate is
// per-slot-rect, not strip-level. Slots 5-7 as above. Leave-clears on all seven.
//
// NOT PORTED HERE (named seams, both UNMEASURED, D46): (a) the 19x19 white
// (idx103, (190,255,255)) 1-px ring the vendor draws at each VISIBLE slot's
// rect +/- 1 (72 px per visible slot x 4 visible slots = the 288 white px
// measured in the strip band, zero for the 3 filtered slots) — its producer is
// unmapped; (b) the vendor renders the +2/+3 members' OWN 33 idx103 outline px
// in the race's BRIGHT tone (slot1 (0,170,82) == pal idx19), not white, so the
// port's plain blitShape is wrong for those 33 px — the remap mechanism is
// unmapped (no 1starmap record carries the live {191,98} two-colour shape).
// Neither is part of the hover law and no pin below depends on either.
#include "ui/mapchrome.h"

#include "harness.h"

#include <array>
#include <fstream>
#include <string>

namespace {
namespace au = ascend::ui;

std::string readRepo(const char* rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel,
                    std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}
}  // namespace

// P0 — THE FACE PICKER ITSELF (behaviour, not plumbing). raceSlotFace is the
// single function the paint leg calls, so pinning its cells pins what the slot
// blits. Reverting to the pre-tP18 `visible ? +2 : +4` ternary fails the hot
// cell; reverting to the pre-tP19f `!visible -> +4` fails the filtered cells.
// tP19f tP19FCLICK F5/F6 CORRECTS the filtered cells: the vendor's painter 0x322f4
// picks `shapeframe + J[control+0xa]` (jumptable code 0x1f1744, all eight arms:
// 0->+4, 1->+0, 3->+1, 5->+2, 7->+3) and NEVER reads the race-visible mask, so a
// FILTERED slot takes +0/+1 (the family's plain pair, no white ring) and NOT the
// grey +4 — +4 is reachable only with control bit0 clear, which nothing but the
// loader ever sets. The hover bit (control bit1, fn 0x31f30) is gated on bit0
// ONLY, so a filtered slot still takes its bright member under the pointer.
TEST(race_slot_face_three_states_tp18racectrl) {
    for (int i = 0; i < 7; i++) {
        CHECK(au::raceSlotFace(i, true, false) == au::kRaceSlotFrameVisible(i));
        CHECK(au::raceSlotFace(i, true, true) == au::kRaceSlotFrameHover(i));
        // FILTERED (mask bit clear, slot within the race count): the plain pair,
        // bright under the pointer. NOT the grey member.
        CHECK(au::raceSlotFace(i, false, false) == au::kRaceSlotFramePlain(i));
        CHECK(au::raceSlotFace(i, false, true) == au::kRaceSlotFramePlainHot(i));
        // The hover member is the family's +3, distinct from every other face.
        CHECK(au::kRaceSlotFrameHover(i) == au::kRaceSlotFrameBase(i) + 3);
        CHECK(au::kRaceSlotFrameHover(i) != au::kRaceSlotFrameVisible(i));
        CHECK(au::kRaceSlotFrameHover(i) != au::kRaceSlotFrameHidden(i));
        CHECK(au::kRaceSlotFramePlain(i) == au::kRaceSlotFrameBase(i) + 0);
        CHECK(au::kRaceSlotFramePlainHot(i) == au::kRaceSlotFrameBase(i) + 1);
    }
    // Family bases are the windows.txt SHAPEFRAME column, verbatim ln429/435.
    CHECK(au::kRaceSlotFrameHover(0) == 23);  // RACE1CONTROL base 20 + 3
    CHECK(au::kRaceSlotFrameHover(6) == 53);  // RACE7CONTROL base 50 + 3
}

// P0b tP19f — GREY IS THE RACE-COUNT ARM ALONE. The grey +4 member is the
// vendor's "no such race in this game" face (control bit0 clear, set by the
// windows.txt loader loop 0x58ae6..0x58b3e for k < word[state+0xd88] and cleared
// by nothing), so it must depend on the COUNT and never on the filter mask.
TEST(race_slot_grey_is_the_count_arm_not_the_filter_tp19f) {
    for (int i = 0; i < 7; i++) {
        // Beyond the count: grey whether shown or hidden, hot or not.
        CHECK(au::raceSlotFace(i, true, false, -1, 0) ==
              au::kRaceSlotFrameHidden(i));
        CHECK(au::raceSlotFace(i, false, true, -1, 0) ==
              au::kRaceSlotFrameHidden(i));
    }
    // A filtered slot inside the count is NEVER grey (this is the tP19f fix;
    // the pre-tP19f picker returned +4 here).
    CHECK(au::raceSlotFace(0, false, false, 0, 7) != au::kRaceSlotFrameHidden(0));
    CHECK(au::raceSlotFace(0, false, false, 0, 7) == 20);  // family 0 + 0
    CHECK(au::raceSlotFace(0, false, true, 0, 7) == 21);   // family 0 + 1
    // The four measured live families (colour bytes [0,1,6,2], tP19d F12) in the
    // filtered state: 20+5*c + 0/+1, never the grey 24/29/54/34.
    const int cb[4] = {0, 1, 6, 2};
    const int plain[4] = {20, 25, 50, 30};
    const int plainHot[4] = {21, 26, 51, 31};
    for (int i = 0; i < 4; i++) {
        CHECK(au::raceSlotFace(i, false, false, cb[i], 4) == plain[i]);
        CHECK(au::raceSlotFace(i, false, true, cb[i], 4) == plainHot[i]);
    }
}

// P1 — THE MEASURED COLOUR PAIR, pinned against game.pal: for each of the four
// VISIBLE slots measured live, the +2 member's dominant palette index must
// carry the measured COLD rgb and the +3 member's must carry the measured HOT
// rgb. This is what makes the law "swap the member" rather than "brighten the
// colour": the two colours are two specific static palette entries.
TEST(race_slot_hot_member_is_the_measured_palette_pair_tp18racectrl) {
    REQUIRE_DATA();
    const std::string pal = readRepo("extracted/ascend01/data/game.pal");
    CHECK(pal.size() == 768);
    if (pal.size() != 768) return;
    auto rgb = [&](int i) {
        return std::array<int, 3>{
            (uint8_t(pal[i * 3]) << 2) | (uint8_t(pal[i * 3]) >> 4),
            (uint8_t(pal[i * 3 + 1]) << 2) | (uint8_t(pal[i * 3 + 1]) >> 4),
            (uint8_t(pal[i * 3 + 2]) << 2) | (uint8_t(pal[i * 3 + 2]) >> 4)};
    };
    auto eq = [](std::array<int, 3> a, int r, int g, int b) {
        return a[0] == r && a[1] == g && a[2] == b;
    };
    // slot 1: family base 20, +2 dominant idx16 -> +3 dominant idx18.
    CHECK(eq(rgb(16), 0, 85, 40));    // live cold  (0,85,41)
    CHECK(eq(rgb(18), 0, 142, 69));   // live hot   (0,142,66)
    // The hot entry is BRIGHTER at the same hue ordering (the measured law:
    // channel ordering preserved, luminance up ~+31).
    CHECK(rgb(18)[1] > rgb(16)[1]);
    CHECK(rgb(18)[0] + rgb(18)[1] + rgb(18)[2] >
          rgb(16)[0] + rgb(16)[1] + rgb(16)[2]);
    // The three other measured slots (families 25/50/30 in LIVE slot order 1..4
    // — the frame column is a RACE index, see F6, so these are pinned as
    // palette facts, not as slot indices).
    CHECK(eq(rgb(20), 73, 40, 77) && eq(rgb(22), 130, 69, 142));
    CHECK(eq(rgb(40), 117, 48, 4) && eq(rgb(42), 195, 97, 4));
    CHECK(eq(rgb(24), 166, 101, 4) && eq(rgb(26), 227, 190, 65));
    // The hover colour is NOT the rail/well hot index: this surface does not
    // use the 242->150 law (n150 == 0 in every measured slot frame).
    CHECK(!eq(rgb(au::kMapCtlWellHotIdx), 0, 142, 69));
}

// P2 — GEOMETRY: the hot predicate is PER SLOT RECT, so the gap between two
// slots and the strip backdrop must select nothing, and each slot centre must
// select exactly its own slot. This is what the two negative-control frames
// measured ((500,457) gap and (476,444) backdrop lit nothing).
TEST(race_slot_hot_rect_is_per_slot_not_strip_level_tp18racectrl) {
    CHECK(au::raceSlotFor(au::Pt{487, 457}) == 0);   // slot 1 centre
    CHECK(au::raceSlotFor(au::Pt{509, 457}) == 1);   // slot 2 centre
    CHECK(au::raceSlotFor(au::Pt{531, 457}) == 2);
    CHECK(au::raceSlotFor(au::Pt{553, 457}) == 3);
    CHECK(au::raceSlotFor(au::Pt{575, 457}) == 4);
    CHECK(au::raceSlotFor(au::Pt{597, 457}) == 5);
    CHECK(au::raceSlotFor(au::Pt{619, 457}) == 6);
    // The 5 px gaps between slots: no owner, so nothing can go hot.
    CHECK(!au::raceSlotFor(au::Pt{498, 457}).has_value());
    CHECK(!au::raceSlotFor(au::Pt{520, 457}).has_value());
    CHECK(!au::raceSlotFor(au::Pt{630, 457}).has_value());
    // Strip backdrop above the slots (the measured negative-control point).
    CHECK(!au::raceSlotFor(au::Pt{476, 444}).has_value());
    // Rect edges are inclusive (windows.txt rects are inclusive: 479..495).
    CHECK(au::raceSlotFor(au::Pt{479, 449}) == 0);
    CHECK(au::raceSlotFor(au::Pt{495, 465}) == 0);
    CHECK(!au::raceSlotFor(au::Pt{479, 448}).has_value());
    CHECK(!au::raceSlotFor(au::Pt{496, 465}).has_value());
}

// P3 — THE PAINT LEG CALLS THE PICKER with the pointer position read at paint
// time. Structural pin (the repo's readRepo pattern): the leg must not have
// reverted to the two-state ternary, and must gate `hot` on `visible`.
TEST(race_slot_paint_leg_uses_the_picker_tp18racectrl) {
    const std::string src = readRepo("rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    // tP19d: the picker takes the colour-byte vector too (vendor 0x32000
    // indexes the family off the race's colour byte, not the slot index).
    const auto at = src.find("raceSlotFace(i, visible, hot, cbyte");
    CHECK(at != std::string::npos);
    if (at == std::string::npos) return;
    const std::string near = src.substr(at - 700, 900);
    CHECK(near.find("SDL_GetMouseState(&hfx, &hfy)") != std::string::npos);
    CHECK(near.find("inRect(rs.rect, Pt{hfx, hfy})") != std::string::npos);
    // tP19f: the hover gate is the RACE-COUNT bound, not the filter mask — the
    // vendor's hover bit (control bit1, fn 0x31f30) is gated on bit0 (slot within
    // the race count) and says nothing about the shown/hidden bit2, so a filtered
    // slot still brightens (flags 1 -> +0, flags 3 -> +1; jumptable 0x1f1744).
    CHECK(near.find("i < raceSlotCount && inRect") != std::string::npos);
    CHECK(near.find("visible && inRect") == std::string::npos);
    // The pre-tP18 two-state form must be gone from this leg.
    CHECK(near.find("visible ? kRaceSlotFrameVisible") == std::string::npos);
}
