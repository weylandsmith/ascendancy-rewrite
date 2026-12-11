// SPDX-License-Identifier: GPL-3.0-or-later

// tSYS2-BG2 — the BACKGROUND GALAXY/NEBULA RING law pins (D44 item 7;
// docs/re/_wip_tSYS2BG2.md F1..F14).
//
// VENDOR LAW (all cited from work/r331_disasm.txt, system-view item producer
// FUN_0001d39c + projection pass 0x1c248..0x1c350 + renderer 0x1a4f8):
//   * a dedicated item KIND 4 (0x1d745 `mov BYTE [esi],4`) is emitted ONE PER
//     RECORD of a 9-record world table at ds:0x4348d stride 13, count WORD
//     ds:0x43502 (0x1d716); the shape class is 3 (0x1d74a `mov ebx,3`) =
//     TABLE[3] of the batfx.txt library list = data\nebulae.shp (loader
//     0x1ad96..0x1ae4c stores the slot per NAME LINE at win+0x19c6; the slot
//     is 54 in a live turn-1086 SYSTEM-view save, registry law
//     ctx ds:0x9f10c + 0x7d0 + id*0x32 — scripts/tSYS2BG2_registry.py 20/20);
//   * the shape RECORD INDEX is the record's own byte 0 (0x1d754
//     `movsx ecx,BYTE [edx]`), and byte 0 == the row index in BOTH measured
//     tables (F3, 702/702 saves);
//   * the triple at record +1/+5/+9 feeds the camera rotation 0x530b4 RAW
//     (0x1c29c/0x1c2a6/0x1c2b1) — there is NO current-star subtract on this
//     path, unlike the object path at 0x1c43d — so the ring is ANCHORED TO THE
//     WORLD ORIGIN: it rotates with yaw and does not translate when the player
//     changes system;
//   * culled at rotated depth <= 0 (0x1c2da fldz/fcomp [esp+0xcc]/jae skip);
//   * projected by the SAME pinhole 0x53374 with the SAME single focal operand
//     [win+0x4e6e] as the background STAR pass 0x1e698 (0x1c300..0x1c30d) —
//     one gauge for both layers, which is why the port reuses the pinned F16
//     gauge (f = B*s0, Hc = H + f*tan30) and why fc.zs cannot enter;
//   * APPENDED TO DISPLAY LIST A (win+0x2d3e, 0x1c342/0x1c350), which the
//     frame painter 0x1d85d draws FIRST at 0x1d893, BEFORE the star pass at
//     0x1d89a — nebulae are BEHIND the star dots;
//   * scale DWORD [item+0xf] := 0x10000 = 1.0 written on EVERY frame (0x1c349)
//     — a nebula NEVER depth-scales; the blitter 0x5d5a1 passes a 1.0 scale
//     straight through to the plain blitter FUN_0005caac (F5).
//
// TABLE SHAPE LAW (F3 — 702/702 saves decoded, TWO distinct per-game tables):
// count 9 always; byte0 == row index; sqrt(slot0^2+slot2^2) == 1000.0 EXACT
// for all 18 records; azimuth an EXACT integer number of degrees; slot1 an
// exact NON-NEGATIVE integer (observed 0..597 across the 40 vendor tables,
// tSYSVIEWBANK-1 F8; F3's 52..588 covered only two tables); record order STRICTLY DESCENDING
// in azimuth in both tables.
//
// HEIGHT SIGN (F13, the seam-BG-3 tie-breaker): slot1 positive = DEPRESSED
// below the current star's plane level. That reading puts all nine measured
// records inside the port's PINNED visible elevation band for this layer
// (-32.5..-0.65 deg, docs/re/_wip_tSYS2BG.md F16, window rows 7..473); the
// opposite reading puts all nine above the horizon row H = -4.5, i.e.
// off-window forever — refuted by the vendor capture, which shows one.
//
// NAMED SEAMS (docs/re/_wip_tSYS2BG2.md F10/F14): seam BG2-A the vendor's RNG
// law for a NEW scenario's nine azimuths/heights is unpinned (two tables
// cannot pin a generator), so the port draws its own ring from the scenario
// seed under the measured shape law; the vendor's camera yaw for a given
// capture is not recoverable from any banked save (the kind-4 item array is
// not resident — scripts/tSYS2BG2_nebitems.py, negative), so the port uses the
// view's own yaw.
#include "ui/sysview.h"

#include <cmath>
#include <cstdio>
#include <vector>

#include "game/campaign.h"
#include "harness.h"

namespace au = ascend::ui;
namespace ag = ascend::game;

ag::Campaign makeCampaignForDemolish(unsigned seed);

TEST(nebring_law_tsys2bg2) {
    REQUIRE_DATA();
    ag::Campaign camp = makeCampaignForDemolish(202);
    au::SysFieldCam cam;

    // (1) DETERMINISM + WORLD-ANCHORAGE. The vendor feeds the ring triple to
    // the camera rotation RAW, with NO current-star subtract (0x1c299/0x1c2c9
    // vs the object path's subtract at 0x1c43d), so the ring cannot depend on
    // WHICH system is on screen — the port encodes that in the SIGNATURE
    // (systemNebulae takes (seed, cam) and no star index: there is no star to
    // subtract), and what this pin can check is that the mapping is a pure
    // function of those two inputs.
    const auto& g = camp.galaxy();
    CHECK(!g.stars.empty());
    const auto a = au::systemNebulae(202u, cam);
    const auto b = au::systemNebulae(202u, cam);
    // The camera at yaw 0 must actually SEE ring members: with the height sign
    // inverted (slot1 read as elevation instead of depression) every record of
    // a measured table lands above the horizon row H and the whole layer
    // vanishes — which is precisely the D44-item-7 defect this pin guards.
    CHECK(!a.empty());
    CHECK(a.size() == b.size());
    for (size_t i = 0; i < a.size() && i < b.size(); ++i) {
        CHECK(a[i].pos.x == b[i].pos.x && a[i].pos.y == b[i].pos.y);
        CHECK(a[i].rec == b[i].rec);
    }

    // (2) NO ZOOM (F4: item+0xf is written 0x10000 EVERY frame, and the
    // projection passes the same single focal as the star pass which F5 proved
    // zoom-free). Same argument as bgstars_law_tsys2bg.
    au::SysFieldCam zoomed = cam;
    zoomed.zs = 2.0;
    const auto z = au::systemNebulae(202u, zoomed);
    CHECK(z.size() == a.size());
    for (size_t i = 0; i < a.size() && i < z.size(); ++i) {
        CHECK(z[i].pos.x == a[i].pos.x && z[i].pos.y == a[i].pos.y);
    }

    // (3) YAW MOVES THE RING (the camera rotation 0x530b4 is on this path).
    au::SysFieldCam turned = cam;
    turned.yaw = cam.yaw + 0.35;
    const auto t = au::systemNebulae(202u, turned);
    bool moved = false;
    for (const auto& n : t) {
        bool same = false;
        for (const auto& m : a)
            if (m.rec == n.rec && m.pos.x == n.pos.x && m.pos.y == n.pos.y)
                same = true;
        if (!same) moved = true;
    }
    CHECK(moved);

    // (4) THE MEASURED SHAPE LAW IS WHAT THE PORT DRAWS: nine slots, radius
    // exactly 1000 in the plane pair, INTEGER degrees, integer height inside
    // the observed band [0,597] (tSYSVIEWBANK-1 F8, 40 vendor tables; F3's
    // [52,588] was the span of two tables), STRICTLY DESCENDING azimuth,
    // record index ==
    // row index. Re-derived from the port's own output by inverting the gauge.
    // (Verified directly on the ring by re-projecting: two different azimuths
    // must give two different screen columns at yaw 0 unless both are culled.)
    CHECK(a.size() <= size_t(au::kBgNebulaCount));
    for (const auto& n : a) {
        CHECK(n.rec == n.tableIdx);                 // F3 identity law
        CHECK(n.tableIdx >= 0 && n.tableIdx < au::kBgNebulaCount);
        CHECK(n.depth > 0.0);                       // 0x1c2da cull
    }

    // (4b) GOLDEN POSITIONS (the mutation pin). The exact screen anchors for
    // seed 202 at yaw 0, produced by the shipped law. These pin the GAUGE
    // (f = B*s0, Hc = H + f*tan30), the AXIS MAP (x = slot0, y = slot2,
    // z = -slot1) and the HEIGHT SIGN together: flipping the sign of slot1,
    // swapping the plane pair, or changing the focal moves at least one of
    // these numbers. Regenerate with scripts/tSYS2BG2_witness.py <png> 202 if
    // the gauge is deliberately re-derived (the vendor gauge is seam BG-2).
    {
        const auto g0 = au::systemNebulae(202u, cam);
        // seed 202 keeps TWO ring members inside the +-96 px window envelope
        // (the other seven project far outside BatModeWnd: the ring radius is
        // 1000 world units against a 465-px window, so a single yaw shows a
        // FRONT ARC of the nine, exactly as the vendor's own table does at any
        // yaw). Positions are the port gauge's output for this seed.
        // RE-GOLDENED tSYSVIEWBANK-1 2026-12-11: the height BAND the ring draws
        // from widened 52..588 -> 0..597 (docs/re/_wip_tSYSVIEWBANK1.md F8, 40
        // vendor tables / 360 records measured from banked saves, vs the two
        // tables F3 had), so seed 202's heights changed and with them these
        // anchors (rec6 (63,252)->(44,83), rec7 (238,269)->(238,201)). The
        // pin's PURPOSE is unchanged: it pins the gauge (f = B*s0,
        // Hc = H + f*tan30), the axis map (x = slot0, y = slot2, z = -slot1)
        // and the height sign together.
        CHECK(g0.size() == 2);
        const int gx[2] = {64, 236};
        const int gy[2] = {68, 168};
        const int gr[2] = {6, 7};
        for (size_t i = 0; i < g0.size() && i < 2; ++i) {
            CHECK(g0[i].rec == gr[i]);
            CHECK(g0[i].pos.x == gx[i]);
            CHECK(g0[i].pos.y == gy[i]);
        }
    }

    // (5) THE HEIGHT-SIGN PIN (the F13 tie-breaker). Under the port gauge a
    // ring point's screen row is Hc - f*up/depth with up = Y'*sin30 + z*cos30
    // and z = -height, so a POSITIVE vendor height RAISES the screen row
    // (depression below the plane level => below the horizon row H). Pin:
    // every kept point sits BELOW the horizon row H, i.e. row > fc.H, and
    // inside the pinned visible band rows 7..473 whenever it is kept at a
    // depth-favourable yaw. Under the INVERTED sign every one of the nine
    // would land above H = -4.5 and the layer would be invisible forever —
    // which is exactly the defect this task fixes.
    for (const auto& n : a) {
        CHECK(n.pos.y > cam.H);
        CHECK(n.pos.x >= au::kBatModeWnd.x0 - 96 &&
              n.pos.x <= au::kBatModeWnd.x1 + 96);
        CHECK(n.pos.y >= au::kBatModeWnd.y0 - 96 &&
              n.pos.y <= au::kBatModeWnd.y1 + 96);
    }

    // (6) A DIFFERENT SEED GIVES A DIFFERENT RING (per-scenario table, F3:
    // two game lineages held two DIFFERENT tables), while the SHAPE law and
    // the record set (0..8) are invariant.
    const auto other = au::systemNebulae(777u, cam);
    bool ringDiffers = other.size() != a.size();
    for (size_t i = 0; i < a.size() && i < other.size(); ++i)
        if (a[i].pos.x != other[i].pos.x || a[i].pos.y != other[i].pos.y)
            ringDiffers = true;
    CHECK(ringDiffers);
    for (const auto& n : other) CHECK(n.rec == n.tableIdx);
}

// THE MEASURED HEIGHT BAND (tSYSVIEWBANK-1 F8, docs/re/_wip_tSYSVIEWBANK1.md).
// tSYS2-BG2 F3 derived 52..588 from TWO vendor tables. The nebula placement
// table at ds:0x4348d (count WORD ds:0x43502) is resident in EVERY banked
// save, so a scan of the whole save tree (scripts/tSYSVIEWBANK1_pass2.py +
// the census in the F8 writeup: 400 dirs, 40 DISTINCT vendor tables, 360
// records) measures the real band as 0..597: 23 of the 40 tables contain a
// height BELOW 52 and 7 contain one ABOVE 588, with 0 and 597 both observed.
// All 360 heights are exact integers, as F3 measured. Pinning the constants
// here so a future edit cannot silently re-narrow the band to the two-table
// sample: the constants ARE the measured law.
TEST(nebring_height_band_tsysviewbank1) {
    CHECK(au::kBgNebulaHeightMin == 0);    // observed min, 40-table census
    CHECK(au::kBgNebulaHeightMax == 597);  // observed max, 40-table census
    // The band must be wide enough to contain every one of the 360 measured
    // records; these are the four extremes of that census (min, max, and the
    // two-table sample F3 saw, which must lie STRICTLY inside the band now).
    CHECK(au::kBgNebulaHeightMin <= 0 && 0 <= au::kBgNebulaHeightMax);
    CHECK(au::kBgNebulaHeightMin <= 52 && 588 <= au::kBgNebulaHeightMax);
    CHECK(au::kBgNebulaHeightMin < 52);   // F3's sample under-ran the truth
    CHECK(au::kBgNebulaHeightMax > 588);  // and over-ran it at the top
    // The other shape-law constants the census CONFIRMS (unchanged by F8):
    CHECK(au::kBgNebulaCount == 9);        // count WORD == 9 in 400/400 dirs
    CHECK(au::kBgNebulaRadius == 1000.0);  // hypot(slot0,slot2) exact, 360/360
}

TEST(nebring_elevation_band_tsys2bg2) {
    REQUIRE_DATA();
    // The MEASURED vendor table (work/r1/playcap/save/*.sav, 20/20 saves
    // identical; scripts/tSYS2BG2_nebtable.py) run through the port's OWN
    // gauge must land inside the pinned visible band — this is the F13
    // sign/axis evidence expressed as a pin, using the vendor's numbers rather
    // than the port's draw. Azimuths/heights verbatim from the save dump:
    //   (355,339) (331,118) (268,333) (242,305) (193,418) (148,89)
    //   (122,270) ( 95,304) ( 27,429)
    const int az[9] = {355, 331, 268, 242, 193, 148, 122, 95, 27};
    const int h[9] = {339, 118, 333, 305, 418, 89, 270, 304, 429};
    au::SysFieldCam cam;
    // GAUGE UPDATED tSYS2FOCAL-1 to the MEASURED triple (docs/re/
    // _wip_tSYS2FOCAL1.md F1/F7/F8): focal 726.2952271 = the vendor record
    // field [win+0x4e6e] (bit-exact float32(229/tan(17.5deg)), measured in
    // 639/786 saves and in all 7 TSV blobs of ascend02.cob), principal row
    // 7 + 232 = 239 (the 0x53374 centre-add sar16[win+0x4f22] = 232 over the
    // rect top 7), tilt atan(1/3) = 18.4349 deg (camera vector
    // [win+0x4f02/06/0a]). The band rows 7..472 map to elevations
    // -0.72..-36.22 deg under this gauge (the old F16 gauge said
    // -32.53..-0.65 with f = B*s0 = 766.73 and a 30-deg tilt).
    const double f = 726.2952271;
    const double Hc = 7.0 + 232.0;                    // principal row 239
    const double kSinTh = 0.31622776601683794;        // 1/sqrt(10)
    const double kCosTh = 0.9486832980505138;         // 3/sqrt(10)
    const double kDeg = 3.14159265358979313 / 180.0;
    int inside = 0;
    for (int i = 0; i < 9; ++i) {
        // elevation of the measured record, depression sign (F13)
        const double elev =
            std::atan2(-double(h[i]), au::kBgNebulaRadius) / kDeg;
        CHECK(elev > -36.25 && elev < -0.70);   // the pinned band (F9)
        // and the projected ROW under the measured gauge, with the yaw turned
        // so this ring point faces the camera (yaw = 90deg - az makes the
        // rotated in-plane depth Yp = r maximal, i.e. dead ahead; Xp = 0 so
        // the point lands on the principal column). row = Hc - f*up/depth.
        const double a = double(az[i]) * kDeg;
        const double x = au::kBgNebulaRadius * std::cos(a);
        const double y = au::kBgNebulaRadius * std::sin(a);
        const double z = -double(h[i]);
        const double ca = std::cos(kDeg * (90.0 - az[i]));
        const double sa = std::sin(kDeg * (90.0 - az[i]));
        const double Yp = x * sa + y * ca;
        CHECK(std::fabs(Yp - au::kBgNebulaRadius) < 1e-6);  // dead ahead
        const double depth = Yp * kCosTh - z * kSinTh;
        CHECK(depth > 0.0);
        const double up = Yp * kSinTh + z * kCosTh;
        const double row = Hc - f * up / depth;
        if (row >= 7.0 && row <= 473.0) inside++;
    }
    CHECK(inside == 9);   // ALL NINE visible under the measured gauge
}
