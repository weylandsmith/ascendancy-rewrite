// SPDX-License-Identifier: GPL-3.0-or-later

// tP19d-RACESLOT-RACEORDER — the race-filter strip picks its FACE FAMILY from
// the slot's race COLOUR BYTE, not from the slot index, and a slot at or beyond
// the race count has no family at all (it renders the grey member).
//
// Law source: docs/re/_wip_tP18RACECTRL.md F12/F13/F14.
//   PRODUCER (save-runtime code bytes, scripts/tP19d_frame_producer.py):
//     0x32006 mov  dx, [0x255b98]          ; word[state+0xd88] = race count
//     0x3200f test dx,dx ; jle end        ; PREDICATE i < count
//     0x32017 imul ebx, edx, 0x1ee         ; i * race-row stride
//     0x3201d mov  bl,  [ebx + 0x254e18]   ; race row i, BYTE +2 (colour byte)
//     0x32028 imul ebx, ebx, 5             ; 5 * colour byte
//     0x3202b mov  edx, [esi + 0xab]       ; the strip's control array
//     0x32031 add  ebx, 0x14               ; 20 + 5*colour
//     0x32034 mov  [ecx + edx + 0xc], bx   ; control[i].shapeframe
//   MEASUREMENT (20 saves of the live t=1086 sitting,
//   scripts/tP19d_raceslot_race.py + tP19d_discriminate.py): race-row byte +2 =
//   [0,1,6,2,2,0,0] with the count word 4, and the live strip paints family
//   bases [20,25,50,30] in slot order (tP18 F6 pixel measurement) = 20+5*{0,1,
//   6,2}. A scan of EVERY byte offset 0..0x1ed of the 494-byte race record finds
//   byte +2 as the ONLY offset whose rows 0..3 read [0,1,6,2] — so the family
//   index is neither the slot index (would give 20,25,30,35) nor the species
//   index (roster [19,2,11,0,9] gives bases 115/30/75/20/65, out of range).
#include "formats/shp.h"
#include "ui/mapchrome.h"

#include "harness.h"

#include <fstream>
#include <string>
#include <vector>

namespace {
namespace au = ascend::ui;

std::string readRepo(const char* rel) {
    std::ifstream f(std::string(ASCENDANCY_SOURCE_DIR) + "/" + rel,
                    std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}
}  // namespace

// P0 — THE FAMILY INDEX IS THE COLOUR BYTE. The measured live vector
// colour=[0,1,6,2] must produce the measured live family bases [20,25,50,30],
// and must NOT produce the windows.txt template column [20,25,30,35].
TEST(race_slot_family_is_the_colour_byte_not_the_slot_tp19d) {
    const int measured[4] = {0, 1, 6, 2};
    const int liveBases[4] = {20, 25, 50, 30};
    for (int i = 0; i < 4; i++) {
        CHECK(au::kRaceSlotFrameBase(i, measured[i]) == liveBases[i]);
        // 20 + 5*colour is the producer's arithmetic verbatim (imul 5; add 0x14).
        CHECK(au::kRaceSlotFrameBase(i, measured[i]) == 20 + 5 * measured[i]);
    }
    // The pre-tP19d slot-index law is REFUTED for slots 2 and 3 of this save.
    CHECK(au::kRaceSlotFrameBase(2, measured[2]) != au::kRaceSlotFrameBase(2));
    CHECK(au::kRaceSlotFrameBase(3, measured[3]) != au::kRaceSlotFrameBase(3));
    // Slot 0 is a coincidence of the two laws (colour 0 == slot 0) — pinned so
    // a future reader does not "simplify" the index away from the colour byte.
    CHECK(au::kRaceSlotFrameBase(0, 0) == au::kRaceSlotFrameBase(0));
    // Every colour byte 0..6 lands on one of the seven family bases.
    for (int c = 0; c < 7; c++)
        CHECK(au::kRaceSlotFrameBase(0, c) == 20 + 5 * c);
    // Out-of-range / absent colour data falls back to the windows.txt template
    // column (what the table itself carries before 0x32000 overwrites it).
    CHECK(au::kRaceSlotFrameBase(3, -1) == 35);
    CHECK(au::kRaceSlotFrameBase(6, 7) == 50);
    CHECK(au::kRaceSlotFrameBase(6, 99) == 50);
    // The members ride the family base: +2 visible, +3 hover, +4 grey.
    CHECK(au::kRaceSlotFrameVisible(2, 6) == 52);
    CHECK(au::kRaceSlotFrameHover(2, 6) == 53);
    CHECK(au::kRaceSlotFrameHidden(2, 6) == 54);
}

// P1 — THE RACE-COUNT BOUND. 0x32000's loop bound is word[state+0xd88], so a
// slot at or beyond the count never gets a shapeframe written and renders the
// grey member — and takes NO hover face, because the grey member has no
// brighter sibling (tP18 F5). Measured live at count 4: slots 1-4 chromatic,
// slots 5-7 achromatic (mean |max-min| 0.7), and tP18 F4 measured no hover face
// on those three.
// tP19f CORRECTION (docs/re/_wip_tP19FCLICK.md F5/F6): the FILTERED arm of this
// test was wrong for slots INSIDE the count. The vendor's painter jumptable
// (code 0x1f1744, arms 0->+4 1->+0 3->+1 5->+2 7->+3 on control word +0xa) gives
// a filtered-but-dealt slot +0/+1, and the grey +4 only for bit0 CLEAR = beyond
// the count. The old assertion conflated the two because every save in the
// corpus has mask 0xff, so no filtered-in-count slot was ever witnessed.
TEST(race_slot_beyond_the_race_count_is_grey_and_never_hots_tp19d) {
    const int count = 4;  // word[state+0xd88] measured 4 in the live save
    const int measured[7] = {0, 1, 6, 2, 2, 0, 0};
    for (int i = 0; i < 7; i++) {
        const bool inited = i < count;
        CHECK(au::raceSlotFace(i, true, false, measured[i], count) ==
              (inited ? au::kRaceSlotFrameVisible(i, measured[i])
                      : au::kRaceSlotFrameHidden(i, measured[i])));
        // Hover only ever reaches a slot the producer gave a family to.
        CHECK(au::raceSlotFace(i, true, true, measured[i], count) ==
              (inited ? au::kRaceSlotFrameHover(i, measured[i])
                      : au::kRaceSlotFrameHidden(i, measured[i])));
        // FILTERED: beyond the count stays grey; inside the count drops to the
        // family's plain pair (control flags 1/3, tP19f F6).
        CHECK(au::raceSlotFace(i, false, true, measured[i], count) ==
              (inited ? au::kRaceSlotFramePlainHot(i, measured[i])
                      : au::kRaceSlotFrameHidden(i, measured[i])));
    }
    // The grey member is FAMILY-INVARIANT (F14(3): frames 24/29/34/39/44/49/54
    // are seven byte-identical 16x16 faces), so "grey" must not depend on which
    // family an uninitialised slot nominally belongs to.
    CHECK(au::kRaceSlotFrameHidden(4, 2) == 34);
    CHECK(au::raceSlotFace(5, true, true, 6, count) ==
          au::kRaceSlotFrameHidden(5, 6));
    // Default arguments keep the pre-tP19d surface working (count 7 = all
    // slots initialised, colour -1 = the template column).
    CHECK(au::raceSlotFace(6, true, true) == au::kRaceSlotFrameHover(6));
    CHECK(au::raceSlotFace(6, true, true, -1, 7) == au::kRaceSlotFrameHover(6));
    CHECK(au::raceSlotFace(6, true, true, -1, 4) == au::kRaceSlotFrameHidden(6));
}

// P2 — THE FACE RECORDS, decoded with the PORT'S OWN decoder (shp.cpp, the
// shp.md canonical walk) and pinned against the LIVE PIXELS. This also
// CORRECTS the t425b/tP18 python walk, which read the +0/+4 members as 16x16
// {dark:191, bright:65} and the +2 as 17x17 {dark:191, bright:65, idx103:33}:
// the vendor's own numbers are +0/+4 = 17x17 {dark:191, bright:98} and +2 =
// 19x19 with L=T=-1 carrying {dark:191, bright:98, idx103:72}, and the LIVE
// strip matches the PORT decode exactly, not the python one — slot 1's 17x17
// rect measures 191 dark + 98 bright (191+98 = 289 = 17*17, i.e. NO white
// inside the rect) with 72 idx103 px in the 19x19 band at +/-1
// (work/r1/tP18RACECTRL2/BASE_park0.png, re-measured for this pin, and the
// same 191/98/72 for slots 2/3/4 of families 1/6/2). See
// docs/re/_wip_tP18RACECTRL.md F15 for what that refutes.
TEST(race_slot_grey_member_is_family_invariant_tp19d) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(std::string(ASCENDANCY_SOURCE_DIR) +
                      "/extracted/ascend01/data/1starmap.shp",
                  &err)) {
        CHECK(false);
        return;
    }
    struct Census {
        int w, h, left, top;
        std::vector<int> hist;
    };
    auto censusOf = [&](int rec) {
        Census c{0, 0, 0, 0, std::vector<int>(256, 0)};
        const auto& r = lib.record(rec);
        c.w = int(r.width);
        c.h = int(r.height);
        c.left = r.left;
        c.top = r.top;
        std::vector<uint8_t> px;
        if (lib.decode(rec, px))
            for (uint8_t b : px) c.hist[b]++;
        return c;
    };
    for (int fam = 0; fam < 7; fam++) {
        const int dark = 16 + 4 * fam, hot = 18 + 4 * fam, ringIn = 19 + 4 * fam;
        // +2 (visible): 19x19 at L=T=-1, 191 dark + 98 ring-inside px and 72
        // idx103 px — the 191+98 land in the 17x17 control rect and the 72 form
        // the +/-1 ring the live frames measure.
        const Census vis = censusOf(20 + 5 * fam + 2);
        CHECK(vis.w == 19 && vis.h == 19);
        CHECK(vis.left == -1 && vis.top == -1);
        CHECK(vis.hist[dark] == 191);
        CHECK(vis.hist[ringIn] == 98);
        CHECK(vis.hist[103] == 72);
        CHECK(vis.hist[0] == 0);
        // +3 (hover): same geometry, the HOT index where +2 has the dark one
        // (tP18 F5's measured pair idx16->idx18 for family 0).
        const Census ht = censusOf(20 + 5 * fam + 3);
        CHECK(ht.w == 19 && ht.h == 19);
        CHECK(ht.hist[hot] == 191);
        CHECK(ht.hist[dark] == 0);
        CHECK(ht.hist[ringIn] == 98);
        CHECK(ht.hist[103] == 72);
        // +4 (filtered): 17x17 (NO ring band at all), black + idx6 grey, and
        // IDENTICAL for every family — which is why a slot the producer never
        // initialised looks grey whichever family nominally owns it (P1).
        const Census hid = censusOf(20 + 5 * fam + 4);
        CHECK(hid.w == 17 && hid.h == 17);
        CHECK(hid.hist[0] == 191);
        CHECK(hid.hist[6] == 98);
        CHECK(hid.hist[103] == 0);
        CHECK(hid.hist[dark] == 0 && hid.hist[hot] == 0);
    }
    // The grey member is byte-identical across the seven families, so the
    // hidden face cannot depend on the family index.
    std::vector<uint8_t> a, b;
    CHECK(lib.decode(24, a) && lib.decode(54, b));
    CHECK(a == b);
    CHECK(lib.decode(29, b) && a == b);
    CHECK(lib.decode(39, b) && a == b);
}

// P3 — THE PAINT LEG READS THE COLOUR BYTE AND THE COUNT. Structural pin (the
// repo's readRepo pattern): the strip leg must pass BOTH new arguments, so a
// revert to the slot-index law fails here even if the pure law above is kept.
TEST(race_slot_paint_leg_passes_the_colour_byte_tp19d) {
    const std::string src = readRepo("rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const auto at = src.find("raceSlotFace(i, visible, hot, cbyte,");
    CHECK(at != std::string::npos);
    if (at == std::string::npos) return;
    const std::string near = src.substr(at - 1400, 1600);
    // cbyte is the per-slot colour byte, gated by the count (so an
    // uninitialised slot cannot smuggle a family through).
    CHECK(near.find("i < raceSlotCount ? int(raceColour[i]) : -1") !=
          std::string::npos);
    // The colour byte comes from the vendor's own assignment law, not a table.
    CHECK(src.find("assignRaceColours(0, camp.ownerCount(), &colourLcg, raceColour)") !=
          std::string::npos);
    CHECK(src.find("camp.ownerCount() > 7 ? 7 : camp.ownerCount()") !=
          std::string::npos);
    // The pre-tP19d three-argument call is gone from this leg.
    CHECK(src.find("raceSlotFace(i, visible, hot);") == std::string::npos);
}

// P4 — THE FACE RECORD'S SIGNED BBOX IS THE MEASURED CYAN RING, SO THE STRIP
// MUST BLIT THROUGH THE ANCHOR-CORRECT PATH (F15). The +2/+3 members are 19x19
// with L=T=-1: their 72 idx103 px form a hollow 19x19 perimeter that lands at
// rect-1..rect+17, which is EXACTLY the vendor's measured ring (live
// BASE_park0.png slot 1: ring x478..496 y448..466, 72 px, and a slot interior
// that is a clean two-colour {dark:191, bright:98} with ZERO cyan).
// blitShape composes dst{x,y,w,h} and IGNORES the bbox, so it put the ring at
// rect+0..rect+18 and smeared 33 cyan px across the face; blitShapeScaleF
// composes x + lround(scale*left), y + lround(scale*top) (vendortext.cpp:228-
// 232) and reproduces the vendor span exactly (port witness /tmp/p19drace3:
// ring x478..496 y448..466 px=72, interiors cyan-free).
TEST(race_slot_face_blit_uses_the_anchor_law_tp19d) {
    const std::string src = readRepo("rewrite/src/ui/ui.cpp");
    CHECK(!src.empty());
    const auto at = src.find("raceSlotFace(i, visible, hot, cbyte,");
    CHECK(at != std::string::npos);
    if (at == std::string::npos) return;
    const std::string near = src.substr(at, 400);
    // The leg blits through the anchor law, not the bbox-ignoring blitShape.
    CHECK(near.find("blitShapeScaleF(") != std::string::npos);
    CHECK(near.find("blitShape(ren, kLibs[iconLib], face") == std::string::npos);
}

// P5 — THE GEOMETRY ITSELF, on the shipped art: the +2 member's bbox is -1,-1
// and its idx103 px are the perimeter ONLY (72 = 19*4-4), so an anchor blit
// cannot put any cyan inside the 17x17 slot rect.
TEST(race_slot_face_record_bbox_is_the_ring_tp19d) {
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(std::string(ASCENDANCY_SOURCE_DIR) +
                      "/extracted/ascend01/data/1starmap.shp",
                  &err))
        return;
    for (int fam = 0; fam < 7; fam++) {
        const int rec = 20 + 5 * fam + 2;
        const auto& r = lib.record(rec);
        CHECK(r.width == 19 && r.height == 19);
        CHECK(r.left == -1 && r.top == -1);
        std::vector<uint8_t> px;
        if (!lib.decode(rec, px) || px.size() != size_t(19 * 19)) continue;
        int ring = 0, inner_cyan = 0;
        for (int y = 0; y < 19; y++)
            for (int x = 0; x < 19; x++) {
                if (px[size_t(y) * 19 + x] != 103) continue;
                ring++;
                if (x >= 1 && x <= 17 && y >= 1 && y <= 17) inner_cyan++;
            }
        CHECK(ring == 72);
        CHECK(inner_cyan == 0);  // a bbox-ignoring blit is what puts cyan inside
    }
}
