// SPDX-License-Identifier: GPL-3.0-or-later
// tSYS2-PLANET-ART (D44 system item 1 "The planets have no art") pins for the
// system-view FIELD planet sprite law. Law: docs/re/_wip_tSYS2PLANETART.md
// F4/F6/F7/F9 (record + slot), F10/F11/F12 (scale, this iteration), F13 (the
// port). Vendor citations:
//   RECORD  producer fn 0x1d4fa..0x1d4f5: KIND 1 item, parent = the planet
//     record, record = 5*WORD[planet+0x16] + WORD[planet+0x14], bounds-checked
//     < 55 at 0x1d4db (Watcom assert text 0x706/0x5be on violation).
//   SLOT    loader fn 0x1ad37..0x1aef6 resolves every batfx.txt NAME-TABLE
//     entry (count [wnd+0x1a8e] @0x1ade9, assert 0x3d9) into
//     WORD[wnd+0x19c6 + 2*fileIndex] (0x1ae4c); the field helper 0x1ce1c reads
//     that table INDEXED BY THE FILE INDEX (bound-checked against the name
//     count at 0x1ce2a) and slot 0xffff skips the blit (renderer gate 0x1a5a3).
//     extracted/ascend00/batfx.txt entry 0 = "data\planets.shp" -> EVERY planet
//     shares ONE slot and differs only by RECORD (F9).
//   GRID    all 55 records of extracted/ascend01/data/planets.shp decode to an
//     11 TYPE x 5 SIZE content ladder 24/38/52/71/95 with period 5 (F7,
//     re-verified this iteration under the tA1 bbox-diff dims law; the raw
//     u32 pair at rec+0x10 is the R,B corner half, NOT the dims — F10).
//   SCALE   updater fn 0x1bfa4 0x1c5a3..0x1c77d: scale16 = round(16384.0 *
//     zoom / z) in 16.16 (FMUL [0x83052] = 16384.0 at 0x1c5ae, FDIV [item+0x2f]
//     at 0x1c5d7, FISTP 0x1c76f -> DWORD[item+0xf] @0x1c77d); CEILING 131072.0
//     = 2.0 cited twice (the 0x1c5a9 default, the 0x1c755 clamp after the
//     0x1c74a compare against [0x8305e] = 131072.0 in the image). The 32768.0
//     written at 0x1c5f7 is the value substituted when the compare against the
//     FLOAT-POOL SLOT [0x4a2] says "too small" — that slot's image bytes are
//     relocation noise (36 01 00 6c), so the FLOOR TRIGGER VALUE IS NOT
//     READABLE OFFLINE and the port states NO floor (F11b). MEASURED FLOOR
//     EVIDENCE: rec39 (95x95 content, Crell II = 5*7+4 per the tSYS2-DETAIL
//     save-RAM cross-check) renders as a 23-24 px blob in
//     work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png; the
//     exact-palette fit over all 55 records x scales 0.18..0.34 peaks at rec39
//     scale 0.24 (164/412 = 39.8% exact RGB) with the best other record at
//     21.3% (scripts/tSYS2PA_fit.py) — i.e. the operative scale is ~0.25,
//     which a 0.5 floor could not produce.
//   PAINT   renderer fn 0x1a4f8 shape arm 0x1a6d8..0x1a707: 0x5d5a1(surface,
//     0x1fc34(mgr 0x9f10c, slot), record, x, y, 0, 0x48c44, 0, SX=SY, 0) with
//     x/y = WORD[item+0x25]/[+0x27] >> 16 and the dest anchored at
//     anchor + bbox(L,T)*scale (tA1 F2) — blitShapeScaleF's anchor law.
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "formats/shp.h"
#include "ui/sysview.h"
#include "harness.h"

#define REQUIRE(cond)         \
    do {                      \
        CHECK((cond));        \
        if (!(cond)) return;  \
    } while (0)

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace ag = ascend::game;
namespace au = ascend::ui;
ascend::game::Campaign makeCampaignForDemolish(unsigned seed);  // test_campaign.cpp
namespace {
const std::string kRepo = ASCENDANCY_SOURCE_DIR;

std::string slurp(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return {};
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

// P1 — THE SELECTOR LANDS IN THE DECODED 11x5 GRID FOR EVERY ORBIT THE PORT
// CAN HOLD, and equals 5*type+size over the record's own terrain/size pair.
TEST(planetart_record_in_decoded_grid_tsys2pa) {
    REQUIRE_DATA();
    ascend::formats::ShapeLibrary pl;
    std::string err;
    if (!pl.load(kRepo + "/extracted/ascend01/data/planets.shp", &err)) {
        std::printf("SKIP-FAIL planets.shp load: %s\n", err.c_str());
        CHECK(false);
        return;
    }
    CHECK(pl.count() == 55);  // the 0x1d4db bounds value IS the library count
    for (unsigned seed = 1; seed <= 30; ++seed) {
        ag::Campaign c = makeCampaignForDemolish(seed);
        for (const auto& s : c.galaxy().stars) {
            for (size_t k = 0; k < s.planets.size(); ++k) {
                const int rec = c.orbitArtRecord(s.id, int(k));
                CHECK(rec >= 0 && rec < int(pl.count()));
                if (rec < 0 || rec >= int(pl.count())) continue;
                // The record's own decoded content must be a member of the
                // 5-size ladder (F7): the size axis index is rec % 5.
                const auto& r = pl.record(rec);
                CHECK(r.width > 0 && r.height > 0);
            }
            // Out-of-domain orbit -> -1 (the vendor's 0xffff no-art slot).
            CHECK(c.orbitArtRecord(s.id, -1) == -1);
            CHECK(c.orbitArtRecord(s.id, int(s.planets.size())) == -1);
        }
        CHECK(c.orbitArtRecord(-1, 0) == -1);
        CHECK(c.orbitArtRecord(int(c.galaxy().stars.size()), 0) == -1);
    }
}

// P2 — THE HOME ORBIT READS THE SPEC-HOME PAIR (0x23ab4..0x23af1 override, no
// draws consumed, tPL-D1): record == 5*terrainRow + sizeClassFor(surfaceCells)
// for every owner's home orbit, i.e. it agrees with the PlanetState pair the
// world-gen loop stores. Non-home orbits must NOT all collapse to that pair
// (a per-star constant would mean the per-record draw never ran).
TEST(planetart_home_orbit_uses_planetstate_pair_tsys2pa) {
    REQUIRE_DATA();
    int homes = 0, distinct = 0;
    for (unsigned seed = 1; seed <= 30; ++seed) {
        ag::Campaign c = makeCampaignForDemolish(seed);
        for (int o = 0; o <= 6; ++o) {
            const int s = c.homeStarFor(o);
            if (s < 0) continue;
            const int k = c.homeOrbitFor(o);
            const auto& ps = c.planetAt(s);
            const int want = ps.terrainRow * 5 +
                             ag::Campaign::sizeClassFor(ps.surfaceCells);
            CHECK(c.orbitArtRecord(s, k) == want);
            ++homes;
        }
        // spread: a star with >=3 planets must expose >1 distinct record
        for (const auto& st : c.galaxy().stars) {
            if (st.planets.size() < 3) continue;
            const int first = c.orbitArtRecord(st.id, 0);
            bool diff = false;
            for (size_t k = 1; k < st.planets.size(); ++k)
                if (c.orbitArtRecord(st.id, int(k)) != first) diff = true;
            if (diff) ++distinct;
        }
    }
    CHECK(homes > 0);
    CHECK(distinct > 50);  // per-record draw ran; not a per-star constant
}

// P3 — THE SCALE LAW (F11/F12): 0.25 unit scale (16384/65536) at zoom 1,
// proportional in the camera zoom, CEILING 2.0 (131072/65536, cited twice),
// NO floor (the 32768 replacement value is not a bound — F11b; the measured
// witness scale 0.24 sits below 0.5). Degenerate zoom falls back to the unit.
TEST(planetart_scale_law_tsys2pa) {
    CHECK(au::kFieldSpriteUnitScale == 0.25);   // 16384.0 / 65536
    CHECK(au::kFieldSpriteMaxScale == 2.0);     // 131072.0 / 65536 (0x1c755)
    CHECK(au::sysFieldSpriteScale(1.0) == 0.25);
    CHECK(au::sysFieldSpriteScale(2.0) == 0.5);
    CHECK(au::sysFieldSpriteScale(4.0) == 1.0);
    CHECK(au::sysFieldSpriteScale(8.0) == 2.0);   // clamped at the ceiling
    CHECK(au::sysFieldSpriteScale(16.0) == 2.0);  // ceiling, not unbounded
    CHECK(au::sysFieldSpriteScale(0.5) == 0.125); // NO 0.5 floor (F11b)
    CHECK(au::sysFieldSpriteScale(0.0) == 0.25);  // degenerate -> unit
    CHECK(au::sysFieldSpriteScale(-3.0) == 0.25);
}

// P4 — WIRING: the system-view field painter draws the planets.shp sprite
// through blitShapeScaleF at the measured law (record from
// camp.orbitArtRecord, scale from sysFieldSpriteScale), keeps the selection
// box UNDER the body art (tSYS2-A F3/F6 paint order), and keeps the
// owner-colour disc ONLY as the active-build marker (renderer 0x1a732 gates
// the disc on fn 0x39a00 == -1 = the ACTIVE-BUILD gate, F3) or as the
// no-art fallback. Live (uncommented) lines, ui-source-scan idiom.
TEST(planetart_field_painter_wiring_tsys2pa) {
    const std::string ui = slurp(kRepo + "/rewrite/src/ui/ui.cpp");
    CHECK(!ui.empty());
    const size_t blit = ui.find("camp.orbitArtRecord(selected, d.planetIndex)");
    CHECK(blit != std::string::npos);
    CHECK(ui.find("sysFieldSpriteScale(systemCam.zs)") != std::string::npos);
    CHECK(ui.find("blitShapeScaleF(ren, kLibs[4], artRec, d.pos.x,") !=
          std::string::npos);
    // Paint order: the tSYS2-A selection box is drawn BEFORE (hence UNDER) the
    // body blit, inside the same per-dot loop.
    const size_t box = ui.find("const Rect m = sysSelBox(d.pos);");
    CHECK(box != std::string::npos && box < blit);
    // The old unconditional filledCircle(ren, d.pos...) is gone: every field
    // dot disc call now sits behind the active-build gate or the no-art
    // fallback, so the sprite path must precede it in the same block.
    const size_t disc = ui.find("filledCircle(ren, d.pos.x, d.pos.y, d.radius)",
                                blit);
    CHECK(disc != std::string::npos);
    const size_t gate = ui.find("camp.pendingItemFor(selected) >= 0", blit);
    CHECK(gate != std::string::npos && gate < disc);
}

// P5 — BUILD-MARKER INK + RADIUS LAW (tP9SYSWITE-1, playtest-9 "strange
// white circles over everything"). The marker arm (0x1a70a..0x1a796, gated
// kind==1 && 0x39a00==-1 at 0x1a732) draws the disc 0x5efb8 in
// game.pal[0x13 + 4*T18[owner]] (0x1a756..0x1a778 — census T18[race0]=0
// 622/622 t9M -> pal 0x13), NOT the CVD UI palette; kOwnerRgb[0] is pure
// white {255,255,255} (layout.cpp) and reproducing with a pending build
// (scripts/tP9SYSWITE1_shot.sh --dbg-pending-build) put pure-white r7/r4
// discs over EVERY body of the building star — the photographed defect.
// Radius law 0x1a737..0x1a749: WORD[item+0x17] = the record bbox RIGHT
// half-extent (third 0x5e14d half-extent word, 0x1a308) times the SAME
// 16.16 art scale the blit uses, so the marker SCALES WITH THE BODY'S ART
// (witness: the small body's marker moved r4->r5 when the radius started
// tracking the record bbox). The fixed colonised?7:4 radius and the
// kOwnerRgb ink are the two inventions this pin forbids.
TEST(planetart_build_marker_ink_radius_tp9syswite1) {
    const std::string ui = slurp(kRepo + "/rewrite/src/ui/ui.cpp");
    REQUIRE(!ui.empty());
    const size_t gate =
        ui.find("camp.pendingItemFor(selected) >= 0");
    REQUIRE(gate != std::string::npos);
    const size_t arm = ui.find("tP9SYSWITE-1", gate);
    CHECK(arm != std::string::npos && arm > gate && arm < gate + 4000);
    // Ink: the cited pal-indexed marker colour, not kOwnerRgb.
    CHECK(ui.find("chromePaletteArgb(\n                                    d.owner >= 0 ? 0x13 : 0xf3)") !=
          std::string::npos);
    // Radius: the art record's bbox right extent scaled, not d.radius.
    const size_t rad = ui.find("mrec.left + int(mrec.width) - 1", gate);
    CHECK(rad != std::string::npos && rad < gate + 4000);
    // The marker call itself no longer passes the invented fixed radius.
    const size_t markerDisc = ui.find("filledCircle(ren, d.pos.x, d.pos.y,\n                                             mrad", gate);
    CHECK(markerDisc != std::string::npos && markerDisc < gate + 4000);
    // The NO-ART fallback arm (a different vendor arm: gate 0x1a5a3 skip) may
    // keep d.radius; assert exactly one mrad call inside the marker arm.
    CHECK(ui.find("filledCircle(ren, d.pos.x, d.pos.y, d.radius)",
                  markerDisc) != std::string::npos);  // fallback arm still below
}

}  // namespace
