// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-LANES-4 (D44 item 5, art half): THE SYSTEM-VIEW LANE MARKER.
//
// MEASURED (docs/re/_wip_tSYS2LANES-F21.md F22..F24, work/r1/dbg-t338-
// 20261107-224027/10_state16_screen.png + work/r1/playcap/save/56.sav):
//  * The lane item DOES carry a sprite: library lanes.shp (batfx.txt line 2,
//    producer 0x1d62a `mov ebx,2`), record = lane+0x23 & 3 (0x1d612..0x1d627),
//    blitted by the renderer's kind-3 arm 0x1a6d8 at the item's PROJECTED STUB
//    point (WORD[item+0x25]/[+0x27]>>16) with scale DWORD[item+0xf].
//  * lanes.shp rec0 decodes EXACTLY (10276/10276 bytes) as 118x118 content at
//    bbox L-59 T-59 R58 B58 under the shipped header law (shp.cpp:161-183: for
//    k==0 the RLE stream starts at rec+0x08 and the bbox quad sits at
//    stream-0x10 == rec-0x08, the spare final directory slot). The earlier
//    "rec0 is a 58x58 partial walk" reading was the REFUTED raw-u32-pair law.
//  * rec0 at scale16 16100..16112 (0.2457) reproduces the on-screen marker
//    EXACTLY: 664 of 664 painted pixels identical palette indices, on BOTH
//    visible streaks of the t338 capture (scripts/tSYS2LANES4_witness8.py).
//    Runner-up rec2 (rec0's blue family + the 796-px pal218 red overlay) 55%,
//    rec1 2.7%, rec3 0.8%.
//  * The live save selects rec0: lane+0x23 & 3 histogram over all 58 lanes of
//    56.sav is {0: 50, 1: 8}, and all three viewer-admitted Icarus lanes are
//    rec 0.
//  * The marker is CENTRED on the stub: measured disc x125..154 y125..154 with
//    the pal-144 dropline's first pixel at (141,155) — the disc's bottom row
//    abuts the line. The hit rect is that sprite bbox (0x1a44c inclusive), so
//    "there is nothing at the end of the lines to click on" is fixed by
//    drawing the marker; the dropline itself is not a hit target (the updater
//    0x1c7b4 draws the line and adds no display-list entry).
#include "ui/sysview.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "formats/shp.h"
#include "harness.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace {
namespace au = ascend::ui;
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

// THE MEASURED MARKER (witness8): rec0 at the measured scale, bbox top-left
// (125,125) in the capture, 29x29 rendered.
constexpr double kMeasuredScale = 0.2457;
constexpr int kMeasuredW = 29, kMeasuredH = 29;

// THE LAW: lanes.shp rec0 is the lane marker record, 118x118 content,
// centre-anchored bbox. F22 (header law) + F24 (the 664/664 pixel match).
TEST(lanesprite_rec0_identity_tsys2lanes4) {
    REQUIRE_DATA();  // loads lanes.shp (tPUSH6 data-less census)
    ascend::formats::ShapeLibrary lib;
    std::string err;
    const bool ok = lib.load(kRepo + "/extracted/ascend01/data/lanes.shp", &err);
    CHECK(ok);
    if (!ok) return;
    CHECK(lib.count() == 4);  // the record selector lane+0x23 & 3 spans 0..3
    const auto& r = lib.record(au::kLaneShapeRecord);
    CHECK(r.width == 118);
    CHECK(r.height == 118);
    // Centre-anchored: the bbox straddles the anchor, so a blit at the stub
    // point puts the marker AROUND it (F24: measured disc centre (139.5,139.5)
    // == the anchor, dropline first pixel 15 px below).
    CHECK(r.left == -59);
    CHECK(r.top == -59);
    // The record decodes (the F22 correction: the raw-u32-pair read of rec0
    // yields a 58x58 partial walk and decode() fails; the bbox-diff law at
    // rec-0x08 decodes it EXACT-SPAN).
    // The rec-0 blue family that the t338 marker shows (witness6 TEST 1: rec0
    // covers every disc index except pal144, which is the dropline colour).
    // Transparency is the two-pass trick blitShapeScaleF uses: decode into a
    // buffer pre-filled 0xAA and another pre-filled 0x55; a cell whose bytes
    // END UP EQUAL was written by the decode (opaque), one that differs is a
    // transparent run the decoder skipped.
    std::vector<uint8_t> a, b;
    if (!lib.decode(au::kLaneShapeRecord, a) || a.empty()) {
        CHECK(false);
        return;
    }
    b = a;
    std::fill(a.begin(), a.end(), uint8_t(0xAA));
    std::fill(b.begin(), b.end(), uint8_t(0x55));
    CHECK(lib.decode(au::kLaneShapeRecord, a));
    CHECK(lib.decode(au::kLaneShapeRecord, b));
    CHECK(a.size() == size_t(118) * 118);
    int opaque = 0;
    bool has204 = false, has105 = false, has194 = false, has218 = false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) continue;  // transparent cell
        ++opaque;
        if (a[i] == 204) has204 = true;
        if (a[i] == 105) has105 = true;
        if (a[i] == 194) has194 = true;
        if (a[i] == 218) has218 = true;  // the rec2/rec3 red overlay index
    }
    CHECK(opaque == 10949);  // F22's measured opaque count, exactly
    CHECK(has204 && has105 && has194);
    // rec0 is the BLUE family: the 796-px pal218 pure-red overlay belongs to
    // rec2/rec3 (F18), so its absence here is what pins the record identity
    // against the two other records that also cover the marker's palette.
    CHECK(!has218);
}

// THE RENDERED SIZE LAW: rec0 at the measured scale renders 29x29, which is
// the measured marker extent (x125..154, y125..154 = 30 px box, 29 px of
// painted content), and the bbox lands centred on the anchor.
TEST(lanesprite_measured_scale_tsys2lanes4) {
    REQUIRE_DATA();  // loads lanes.shp (tPUSH6 data-less census)
    ascend::formats::ShapeLibrary lib;
    std::string err;
    if (!lib.load(kRepo + "/extracted/ascend01/data/lanes.shp", &err)) {
        CHECK(false);
        return;
    }
    const auto& r = lib.record(au::kLaneShapeRecord);
    const double s = kMeasuredScale;
    CHECK(int(std::lround(s * r.width)) == kMeasuredW);
    CHECK(int(std::lround(s * r.height)) == kMeasuredH);
    // Anchor (139.5,139.5) -> bbox top-left (139.5 - 59*0.2457, ...) = 125.
    const double ax = 139.5, ay = 139.5;
    CHECK(int(std::lround(ax + s * r.left)) == 125);
    CHECK(int(std::lround(ay + s * r.top)) == 125);
    // And the bottom edge lands 1 px above the measured dropline's first pixel
    // (141,155): the marker abuts the line rather than overlapping it.
    CHECK(int(std::lround(ax + s * r.left)) + kMeasuredW == 154);
    CHECK(int(std::lround(ay + s * r.top)) + kMeasuredH == 154);
}

// THE HIT LAW: with the sprite bbox supplied, the lane's hit target is the
// INCLUSIVE scale*bbox rect about the stub point (0x1a44c..0x1a4e3), NOT the
// +-4 px band on the dropline segment.
TEST(lanesprite_hit_rect_tsys2lanes4) {
    std::vector<au::LaneDrop> lanes;
    au::LaneDrop l;
    l.top = au::Pt{400, 100};   // the projected stub = the sprite anchor
    l.foot = au::Pt{400, 200};  // the dropline's plane foot
    l.lane = 5;
    l.farStar = 11;
    lanes.push_back(l);
    // The measured marker geometry: 118x118 bbox at scale 0.2457 -> 29x29
    // centred on the anchor, i.e. inclusive box 386..414 x 86..114.
    const au::SysHoverArt art{-59, -59, 118, 118};
    const double s = kMeasuredScale;
    auto hit = [&](int x, int y) {
        return au::sysHoverHit({}, {}, s, au::Pt{9999, 9999}, lanes,
                               au::Pt{x, y}, art, s);
    };
    CHECK(hit(400, 100).kind == au::SysHoverKind::Lane);  // centre (the stub)
    CHECK(hit(386, 86).kind == au::SysHoverKind::Lane);   // inclusive corner
    CHECK(hit(414, 114).kind == au::SysHoverKind::Lane);  // inclusive corner
    CHECK(hit(385, 86).kind == au::SysHoverKind::None);   // one px outside
    CHECK(hit(415, 114).kind == au::SysHoverKind::None);
    // THE DEFECT THIS ROW IS ABOUT: the marker's own extent is clickable, so a
    // point on the marker but FAR from the dropline line now hits the lane.
    CHECK(hit(388, 100).kind == au::SysHoverKind::Lane);
    CHECK(hit(400, 88).kind == au::SysHoverKind::Lane);
    // And the bare dropline below the marker is NOT a target once the sprite
    // is what the player sees (the updater's line adds no display-list entry).
    CHECK(hit(400, 150).kind == au::SysHoverKind::None);
    CHECK(hit(400, 200).kind == au::SysHoverKind::None);
    // The identity still rides along (the hover text needs the lane id and the
    // far endpoint for ' to <star>').
    const auto h = hit(400, 100);
    CHECK(h.index == 5 && h.farStar == 11);
    // PLANETS STILL WIN: topmost-wins order (planets painted last) is
    // unchanged by the lane rect growing.
    std::vector<au::OrbitDot> dots;
    au::OrbitDot d;
    d.planetIndex = 3;
    d.pos = au::Pt{400, 100};
    dots.push_back(d);
    std::vector<au::SysHoverArt> arts(1);
    arts[0] = au::SysHoverArt{-10, -10, 21, 21};
    const auto hp = au::sysHoverHit(dots, arts, 1.0, au::Pt{9999, 9999}, lanes,
                                    au::Pt{400, 100}, art, s);
    CHECK(hp.kind == au::SysHoverKind::Planet && hp.index == 3);
}

// NO-ART FALLBACK: without lanes.shp (the data-less harness) the declared
// +-4 px band still makes the dropline reachable, so the lane never becomes
// unclickable because art is missing.
TEST(lanesprite_noart_fallback_tsys2lanes4) {
    std::vector<au::LaneDrop> lanes;
    au::LaneDrop l;
    l.top = au::Pt{400, 100};
    l.foot = au::Pt{400, 200};
    l.lane = 5;
    l.farStar = 11;
    lanes.push_back(l);
    // Defaults (no laneArt): the SEAM H1 band, unchanged from tSYS2-HOVER-PORT.
    CHECK(au::sysHoverHit({}, {}, 1.0, au::Pt{9999, 9999}, lanes,
                          au::Pt{404, 150})
              .kind == au::SysHoverKind::Lane);
    CHECK(au::sysHoverHit({}, {}, 1.0, au::Pt{9999, 9999}, lanes,
                          au::Pt{405, 150})
              .kind == au::SysHoverKind::None);
}

// WIRING PINS: ui.cpp loads lanes.shp, blits rec kLaneShapeRecord at the
// stub point with the field sprite scale, and hands the same bbox to the hover
// test (drawn shape == hit shape, the vendor's one-display-list law).
TEST(lanesprite_wiring_tsys2lanes4) {
    std::ifstream f(kRepo + "/rewrite/src/ui/ui.cpp");
    std::string src((std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
    CHECK(!f.fail());
    CHECK(src.find("/extracted/ascend01/data/lanes.shp") != std::string::npos);
    CHECK(src.find("lanesLib.load(") != std::string::npos);
    // tSYS2LANES-7: the blit record is the flag selector (connector ? rec 1
    // : rec 0, the measured 56.sav lane+0x23&3 census {0:50,1:8}); the pin
    // accepts the selector form.
    const size_t blit = src.find("blitShapeScaleF(ren, lanesLib, laneRec,");
    CHECK(blit != std::string::npos);
    CHECK(src.find("ld.connector ? kLaneShapeRecordFlagged") != std::string::npos);
    // The blit anchors at the dropline's TOP = the projected stub point, and
    // uses the same scale law as the planet sprites (item+0xf, F11).
    const std::string tail = src.substr(blit, 240);
    CHECK(tail.find("ld.top.x, ld.top.y") != std::string::npos);
    CHECK(tail.find("sysFieldSpriteScale(systemCam.zs)") != std::string::npos);
    // The blit is INSIDE the lane-dropline loop (drawn next to its own line).
    const size_t loop = src.rfind("for (const auto& ld : systemLaneDrops(", blit);
    CHECK(loop != std::string::npos);
    CHECK(blit - loop < 3000);
    // Hover: the same record's bbox is handed to sysHoverHit.
    const size_t hover = src.find("SysHoverArt laneArt;");
    CHECK(hover != std::string::npos);
    CHECK(src.find("lanesLib.record(kLaneShapeRecord)") != std::string::npos);
    const std::string htail = src.substr(hover, 2200);
    // tP10-SUNSIZE extended the call with the sun's sprite bbox: the pin now
    // matches the full argument tail (laneArt, artScale, sunArt, artScale).
    CHECK(htail.find("laneArt, artScale, sunArt, artScale)") != std::string::npos);
}
}  // namespace
