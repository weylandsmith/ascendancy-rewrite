// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// t410: THE SYSTEM VIEW (state 16, the vendor's "System Display") + THE
// SCREEN STACK (the map -> system -> planet chain the owner "never found":
// D13 "haven't found any way to pull up the system view screen, or planet
// view screen"). Pure (no SDL); pins tests/test_sysview_t410.cpp; working
// log docs/re/_wip_t410.md (F1-F4).
//
//   STATE IDENTITY [verified, two independent citations, _wip_t410 F1/F2]:
//   windows.txt: EXACTLY 20 records carry STATE "1 16" — BatModeWnd TYPE 4
//   rect 7,7-465,472 (== the COSMOSWnd rect; CURSORSHAPE 2, HELPINDEX
//   batmode ln1178-1190), BatControlWnd TYPE 19 rect 0,0-0,0 (parent-only,
//   NEVER a hit target — t338), BatListWnd TYPE 10 474,142-632,394
//   SHAPEFRAME 7, and the console buttons tabled verbatim in kSysCtl below.
//   t338 LIVE: SET-STATE fn 0x56e10 entered edx=0x10 on core 0x2bc35c when
//   the galaxy-map Icarus pip (238,282) was clicked; 13 oracle reads
//   state==16 through the battery (docs/re/_wip_t338.md ln49/57-58/80).
//   COSMOSWnd's own STATE list is "4 1 3 7 13" — NO 16 — so in the vendor
//   system view the galaxy rail/children are NOT live (the t369 playtest
//   "NEXTTURN clicks STUCK in the system view" note is now table-cited).
//
//   ENTRY LAW: a single LEFT click on a star pip on the map (t338 measured
//   the entry on a pip click; t293/t296 measured the FLEET-ROW jump into the
//   same view). NOT double-click — no vendor record or witness says double.
//   Empty-space clicks stay silent + inert (t404 MapClick law; t312
//   MEASURED that sprite/empty clicks in the vendor system view select
//   nothing either).
//
//   CHAIN LAW: planet.txt info00 (ln16) verbatim — "There are two ways to
//   access a planet. The first is by entering the System Display, and then
//   selecting the planet by clicking on it"; help batmode page 2 (ln1170-
//   1176) — "You can view a selected planet by clicking it again." Escape
//   unwinds ONE level per press [verified t252 pixel-diff 82k -> 3.4k
//   intel -> species -> galaxy; corroborated t369 system-view]. The full
//   chain is 1 -> 16 -> 17; Esc 17->16, Esc 16->1, Esc 1 = the standing
//   port quit (t388 law).
//
//   CHROME [verified TYPE-100 ln1140-1142]: STATENUMBER 16 SHAPEFILE
//   DATA\16BATTLE.SHP — the system view IS art-backed (unlike FLEET, t391:
//   no 18*.shp exists).
//   tSYSSCR-1 CORRECTION [measured, docs/re/_wip_tSYSSCR1.md F3/F4/F5]: the
//   full-screen chrome is DATA\16BATTLE.TMP record 0 (640x480, magic '1.10'
//   — the .tmp files are shape containers; t410's "no full-screen record"
//   was a .shp-only census). Geometry agreement with the t338 live capture
//   is EXACT at three independent regions (outer frame x0..6/x633..639/
//   y0..6/y473..479, divider x466..473, console bezels y403..472 x474..632:
//   3360+2704+4026 px, zero disagreement); the unpainted interior (field,
//   header, button rows, list) is BLACK in the capture (BatModeWnd
//   BACKGRNDCOLOR 0 windows.txt). Palette law: live rgb == game.pal[idx]
//   bit-replicated (v<<2)|(v>>4) — EXACT on 31 indices / 21,389 px across
//   two independent captures (F5/F9); the port's chrome palette already
//   applies this law (t425c "bit-exact 900/900").
//   CONSOLE FACES [F9/F13, exact-colour fit vs the t338 capture at the
//   windows.txt rects, best offset +-4]: ALL 17 SHAPEFRAME->record
//   IDENTITIES CONFIRMED — k1..k6, k9, k16..18 fit 1.00 at offset (0,0);
//   k7 (My^Items) fits 1.00 at the record's OWN bbox offset (left=3, top=1;
//   content 63x28 inside rect 70x31) and k8 (ABANDON) at (2,1) (66x29 in
//   70x31) — the t410 "off-parity refuse" was WRONG: the bbox offsets
//   (Record.left/top, the shp.cpp placement law) close the parity. The two
//   TYPE-25 TOGGLES (TOGGRID k0, TOGELEV k6, windows.txt BUTTONSTATE 1) fit
//   1.00 ONLY through the t425c well swap 242->80 (ON well maroon
//   (89,24,56)=pal80; raw navy pal242 fit 0.00). W/S/Z/I (k12/k13/k15/k14)
//   fit NOTHING in the capture because in the no-ship OBJECT mode the vendor
//   paints the WIDE faces k7 (rect My^Items spans W+S) and k9 (Other^Items
//   spans Z+I) over that row (F11 rect algebra); k12..15 are the DEVICE-mode
//   faces (seam S1, needs a ship-selected capture).
//   FIELD [F10/F13]: interior PURE BLACK; grid lines pal97 (20,93,142)
//   (13,006 px dominant, blue ramp 97/98/99); stalks pal144 (211,255,8).
//   HEADER (rail y0..49, backdrop paints nothing there): star NAME green
//   pal19 (0,170,81) at (515,10), spectral CLASS white at (515,19) — class
//   names static.txt slots 178..190 = the 13 starstat TYPE_0..TYPE_12 names
//   (capture self-verifies: Icarus type 12 -> "Red Dwarf"). Sun disc +
//   owner emblem = SEAMS S2b/S2 (no native-record fit found).
//   LIST (BatListWnd 474,142-632,394, interior black): My^Items default =
//   OWNED objects (help myitem verbatim); row i name pal19 at (477,
//   147+84*i) (measured bands 147/231/315, pitch 84). Row sphere art +
//   row-click routing = seams S3.
//
//   ORBITAL LAYOUT [tQ11-PLANETPOS — MEASURED VENDOR LAW, replaces the port's
//   golden-angle spiral, which is REFUTED]: each planet carries its own field
//   position (Planet::fx/fz, the port's stand-in for vendor planet-record
//   +0x00/+0x08 with y == 0; docs/re/_wip_tQ11PLANETPOS.md W1/W2 witness,
//   W6/W7 census, table in game/mapgen.h). systemOrbits projects that triple
//   through the field camera at CAMERA HEIGHT (sysSunHeightCells, tSYSZOOM F5)
//   and spins it by fc.yaw exactly as systemLaneDrops does (the vendor rotates
//   the matrix win+0x4e46; the port has no matrix). Colonised dot == planet
//   index 0 iff the star is owned (t406: the port models ONE PlanetState per
//   star, the per-star colonised world).
//
//   SHIPS: tSYSSCR-9h PORTED the ship list-row arm (S3b, see the
//   tSYSSCR-9 section at the bottom of this header): the BatListWnd row
//   list is [own ships at star, own-race planets] per the F46 LOOP A/B law,
//   ships drawn via smship{kShipShapeFile[race]} rec 3 at the t8 centering
//   law dest. The DATA PATH remains the t256c GAP ROW 16 seam —
//   ShipInTransit{owner,from,target} is the ENTIRE ship state (per-ship
//   design/idle state = OQ-019); per-ship name and the design->art-recidx
//   mapping are named seams. The order family (My^Items/Other^Items/W/S/Z/I/
//   Pass/Auto/Repeat) therefore still seam-logs. ABANDON (TYPE 31, msg 84)
//   is REFUSED, never wired: t369 live, a misaimed console click opened
//   "Are you sure you want to abandon Vega II?" — this button destroys
//   planets.

#include <array>
#include <cmath>
#include <optional>
#include <vector>

#include "game/campaign.h"
#include "ui/cam3d.h"
#include "ui/layout.h"
#include "ui/statuslaw.h"

namespace ascend::ui {

// ---- the screen stack (the chain's spine) ---------------------------------
// Bottom level is always the map. push() records a level (truncating deeper
// levels if the screen is already present — reopening a rail screen never
// stacks a duplicate of itself above an open screen). escape() pops ONE
// level and returns false at the bottom (the caller's standing Esc-quit).
class ScreenStack {
  public:
    explicit ScreenStack(int bottom = kScreenMap) : s_{bottom} {
        // The chain is 3 deep; reserve so topRef() can never dangle when
        // the ui loop holds a reference across pushes.
        s_.reserve(8);
    }
    void push(int screen);
    int top() const { return s_.back(); }
    int& topRef() { return s_.back(); }
    bool escape();
    int depth() const { return int(s_.size()); }
    const std::vector<int>& levels() const { return s_; }

  private:
    std::vector<int> s_;
};

// ---- the state-16 console (windows.txt records VERBATIM, file order) ------
// NOTE: None = -1 so the enum VALUE equals the kSysCtl ARRAY INDEX (the
// hit scan casts the array index straight to SysCtl).
enum class SysCtl : int {
    None = -1,
    TogGrid,       // TYPE 25 msg 74  557,403-587,433 FR0
    RotateLeft,    // TYPE 0  msg 50  479,403-493,433 FR1
    RotateRight,   // TYPE 0  msg 51  494,403-509,433 FR2
    ZoomIn,        // TYPE 0  msg 54  518,403-548,418 FR3
    ZoomOut,       // TYPE 0  msg 55  518,419-548,433 FR4
    Recenter,      // TYPE 0  msg 71  596,442-626,472 FR5
    TogElevation,  // TYPE 25 msg 76  596,403-626,433 FR6
    Abandon,       // TYPE 31 msg 84  479,442-548,472 FR8 (REFUSED)
    MyItems,       // TYPE 32 msg 804 479,103-548,133 FR7 (seam, off-parity)
    OtherItems,    // TYPE 0  msg 805 557,103-626,133 FR9
    Repeat,        // TYPE 0  msg 809 531,55-574,85   FR17
    Pass,          // TYPE 0  msg 807 479,55-522,85   FR16
    Auto,          // TYPE 0  msg 808 583,55-626,85   FR18
    W,             // TYPE 0  msg 810 479,103-509,133 FR12
    S,             // TYPE 0  msg 811 518,103-548,133 FR13
    Z,             // TYPE 0  msg 813 557,103-587,133 FR15
    I,             // TYPE 0  msg 812 596,103-626,133 FR14
};

// The windows.txt PARENT of a state-16 console record. tSYS2-ROWCLICK F5:
// the 17 console records split into TWO parent windows and that split IS the
// detail-mode suppression boundary (see sysCtlSuppressedInDetail).
enum class SysCtlParent : int { kBatMode, kBatControl };

struct SysCtlControl {
    const char* name;  // windows.txt NAME verbatim
    Rect rect;         // verbatim
    int sendMessage;   // verbatim SENDMESSAGE
    int shapeFrame;    // verbatim SHAPEFRAME (-1 = none)
    // windows.txt PARENT verbatim (BatModeWnd / BatControlWnd) — tSYS2-ROWCLICK.
    SysCtlParent parent;
};

// tSYS2-ROWCLICK (D44 item 6) — THE DETAIL-MODE SUPPRESSION LAW.
// Clicking a planet ROW puts the rail in object-DETAIL mode. The vendor's
// detail repaint (fn 0x16420, mode!=0 arm) BLACK-FILLS the upper rail
// x466..639 y0..141 and paints the body disc + the k19 frame record
// (174x141 at (466,0)) — so it STRUCTURALLY CANNOT touch the console below
// the frame. MEASURED on the banked vendor witness pair
// work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
// 81_row_after.png (per-band changed px, x466..639):
//   hdr 0-49 6146 | row1 55-85 5194 | row2 103-133 4885 | list 142-394 16286
//   gap 395-402 0 | row4 403-433 0 | row5 442-472 0
// i.e. ZERO pixels change below y=395, and the console face art survives
// byte-identical (non-bg px 5394 before == 5394 after in each console band).
// THE DISCRIMINATOR IS THE PARENT WINDOW, not a y threshold: windows.txt
// (extracted/ascend00/windows.txt ln 1193..1420) puts Pass/Repeat/Auto
// (y55..85), My^Items/Other^Items and W/S/Z/I (y103..133) under
// BatControlWnd — the window whose frame the detail repaint replaces — while
// TogGrid/RotateLeft/RotateRight/ZoomIn/ZoomOut/TogElevation (y403..433) and
// Recenter/Abandon (y442..472) are children of BatModeWnd, the FIELD window
// (rect 7,7-465,472), which the repaint never touches. The two sets are
// exactly separated by the measured y=395/403 boundary, so the parent field
// is the law and the y cut is its consequence.
inline bool sysCtlSuppressedInDetail(SysCtlParent p) {
    return p == SysCtlParent::kBatControl;
}
// File order of the state-16 records (_wip_t410 F1 census). Hit law =
// LAST MATCH WINS (t264): W/S/Z/I (later records) beat the My^Items span
// they sit inside, exactly as the vendor table orders them.
extern const SysCtlControl kSysCtl[17];
inline constexpr int kSysCtlCount = 17;

// tP14-HOTFACE CONSOLE HOT-FACE WELL LAW (docs/re/_wip_tP14PANEPIC.md F9,
// 40-frame census of the t338 corpus work/r1/dbg-t338-20261107-224027,
// 2026-12-28): the console button UNDER THE POINTER repaints its SHAPEFRAME
// through the palette-translation blitter so well idx 242 renders as
// kSysCtlWellHotIdx; every other index in the face is byte-identical
// hot-vs-cold (frame 12->13 diff: 1025 px 242->150, zero other index
// changes; hot->hot across a mode switch: 0 px). NOT a pressed/pane-mode
// face — frames 25-32/39-40/43-44 keep BOTH pane buttons cold with the mode
// unchanged whenever the pointer is off them, and the momentary hold-axis
// buttons (msg 50/54, no displayable state) go warm under the pointer too.
// TYPE-25 toggle ON+hover takes the OTHER hot arm (0x31a30 [win+0xab]==-1:
// slot [pal_base+0xf2]=0xca): TOGGRID ON is maroon idx 80 cold (730 px) and
// idx 202 (77,60,85) 660 px in the only two frames whose pointer is inside
// its rect (27/28 at 572,418). Toggle OFF+hover is UNWITNESSED (both toggles
// were ON all session) — the code's else-arm says 242->150, ported as such.
// Mechanism (EVIDENCE-ROLE): TRIGGER mouse-over dispatch 0x317d4
// (DAT_0007d35e == [win+0x41]); PRESENTATION 0x31a30 remap blit
// FUN_0005cf77/0x5cf96, cold arm FUN_000317bc plain blit FUN_0005caac —
// the same widget family as the ship-design tab hover
// (_wip_t631SHIPBUILD2R2 F4/F5) and the t425c toggle-ON swap (242->80).
inline constexpr int kSysCtlWellHotIdx = 150;     // navy -> teal (16,69,77)
inline constexpr int kSysCtlWellOnHotIdx = 202;   // ON+hover -> (77,60,85)

// The console control owning p (file-order scan, last match wins); None
// outside every rect.
SysCtl sysCtlFor(Pt p);

// The 16battle.shp record for a control under the SHAPEFRAME->record
// IDENTITY law (t394; tSYSSCR-1: ALL 17 identities CONFIRMED by exact-
// colour fit vs the t338 capture, header). -1 only for None.
int sysCtlShapeRecord(SysCtl c);

// tSYSSCR-1: the spectral-class name for a star type (0..12) — static.txt
// slots 178..190 verbatim, the starstat TYPE_0..TYPE_12 order. nullptr out
// of domain (never fabricate a name).
const char* sysStarClass(int typeIdx);

// ---- orbital layout helpers [SUPERSEDED for planets by tQ11-PLANETPOS] -----
// kGoldenAngle / orbitAngle / orbitRadius were the port's PLANET layout law
// (radius 3 + 2*i, angle i*kGoldenAngle). tQ11-PLANETPOS REFUTED that as
// vendor law — planets now come from the measured lookup table in
// game/mapgen.h (docs/re/_wip_tQ11PLANETPOS.md W6/W7) — so NOTHING IN src/
// calls orbitAngle/orbitRadius any more (they survive only pinned by
// test_sysview_t410 as the historical law). kGoldenAngle's LAST consumer was
// sysShipLayout (the ship scatter), RETIRED by tQ11-SHIPARM-PORT — ships now
// carry the measured record triple (docs/re/_wip_tQ11SHIPARMPORT.md); the
// constant survives only for orbitAngle's historical pin. Do not reuse
// orbitAngle/orbitRadius for planets or ships.
inline constexpr double kGoldenAngle = 2.399963229728653;  // pi*(3-sqrt(5))
inline constexpr double kOrbitBase = 60.0;
inline constexpr double kOrbitPitch = 34.0;
double orbitAngle(int i);   // wrapped into [0, 2pi) — superseded, see above
double orbitRadius(int i);  // px in field space — superseded, see above

// ---- tSYSSCR-2 THE MEASURED FIELD CAMERA (docs/re/_wip_tSYSSCR2.md F5/F8) --
// The vendor state-16 field is a SQUARE GRID of unit cells on a plane, drawn
// through a TILTED PINHOLE (measured on the t338 capture: constant-depth rows
// are FLAT horizontal lines at y = H + B/(DC+Y) — 27 rows fit rms 0.72 px;
// constant-X spines are straight with spacing s(y) = s0*(y-H), 6-row fit
// resid +-0.5 px; disc chord w(y) = s0*(y-H)*sqrt(R^2-Y^2), 5-chord fit rms
// 3.1 px). GAUGE HONESTY (F8): a single image fixes ONLY the observables
// (H,B,DC,R,s0,cx); the pitch/height/focal split is a 1-parameter family
// (sin th = C*s0; pitch 15..45 deg all reproduce the rest image). The port
// renders the GAUGE-FREE 2D law; the gauge 30 deg (sin th = 0.5 exactly,
// h = 18.70 cells, D = 40.97 cells, f = 722 px) is a DOCUMENTED choice used
// only to project heights above the plane (sun lift, body stalks).
// t631-SYSARTFLICKER (user note System-1 "planet art ... stopped drawing it.
// Then later, it started drawing it again"): the VENDOR'S ZOOM BAND, measured.
// The zoom handler 0x1ce68 clamps its camera-to-plane distance EVERY PUMP
// (work/r331_disasm.txt 0x1ced2..0x1cefc):
//   0x1cec2 fld  [ebx+0x4f16]        ; zoom (camera-to-plane distance)
//   0x1cec8 fmul [esp+0x4]           ; *= (1 + edx*0.01*speed)
//   0x1cecc fst  [ebx+0x4f16]
//   0x1ced2 fcomp [ebx+0x4e6e] / 0x1cedb jae / 0x1cedd mov eax,[ebx+0x4e6e]
//   0x1ceeb fcomp [ebx+0x4f1a] / 0x1cef4 jbe / 0x1cef6 mov eax,[ebx+0x4f1a]
//   0x1cefc mov  [ebx+0x4f16], eax   ; then 0x1cf02 rebuilds the matrices and
//                                     0x1cf15 recomputes R
// VALUES MEASURED 20/20 readable saves (scripts/tSYSARTFLICKER_zoomclamp.py;
// BatModeWnd object at ds 16632100, magic 0x12345678, tSYSVIEWBANK-1 base law):
//   LOWER [win+0x4e6e] = 726.295227  (the same word the projector 0x53374
//                                     calls read as its focal — _wip_tSYS2BG2 F8)
//   UPPER [win+0x4f1a] = 7300.080566 (also the sprite-scale numerator at
//                                     0x1c5a3 `fld [ecx+0x4f1a]; fmul
//                                     ds:0x83052`=16384.0, so the sprite scale
//                                     16384*UPPER/depth == 0.25 AT the record
//                                     distance — which is the tSYS2-PLANETART
//                                     F11 measured 0.25, cross-checking this
//                                     reading of 0x4f1a)
//   live  [win+0x4f16] = 7051.628906 in every one of the 20 saves
// ZOOM DIRECTION: zoom-in presses step edx = -10 (factor 0.9, handler
// 0x1ce71..0x1cebe), so SMALLER distance = zoomed IN; the saved/opening camera
// sits 3.4% below the UPPER bound, i.e. the original's maximum zoom-OUT is
// essentially the view it opens with — the user's System-2 ask ("a maximum zoom
// out value that's just larger than all of the objects in the system") — and
// the zoom-IN range is 7300.08/726.295 = 10.05x.
// THE PORT'S zs IS THE MAGNIFICATION INVERSE (zs = record/zoom, the FOCAL-4
// mapping in fieldGridLines), so the band maps INVERTED:
inline constexpr double kSysZoomDistanceRecord = 7051.628906;   // [win+0x4f16]
inline constexpr double kSysZoomDistanceMin = 726.295227;       // [win+0x4e6e]
inline constexpr double kSysZoomDistanceMax = 7300.080566;      // [win+0x4f1a]
inline constexpr double kSysZoomZsMin =
    kSysZoomDistanceRecord / kSysZoomDistanceMax;   // 0.9659659 (max zoom OUT)
inline constexpr double kSysZoomZsMax =
    kSysZoomDistanceRecord / kSysZoomDistanceMin;   // 9.7090393 (max zoom IN)

// The clamp itself, applied to the port's zs AFTER each pump step. Pure so it
// can be pinned without a renderer (test_syszoomclamp_tsysartflicker). The
// vendor clamps the DISTANCE; clamping the inverse at the inverted bounds is
// the same operation (1/max <= 1/z <= 1/min for z > 0, and every term is
// positive: 726.295 > 0).
inline double sysZoomClampZs(double zs) {
    if (!(zs > 0.0)) return kSysZoomZsMin;  // non-positive zs is a broken
                                           // camera, not a zoom level: the
                                           // vendor's distance can never reach
                                           // 0 (its lower bound is the focal),
                                           // and zs <= 0 would divide by zero
                                           // in fieldChord / invert the field.
    if (zs < kSysZoomZsMin) return kSysZoomZsMin;
    if (zs > kSysZoomZsMax) return kSysZoomZsMax;
    return zs;
}

// ---- t631-SYSZOOM THE VENDOR FIELD AFFINE (docs/re/_wip_tSYSZOOM.md F1..F7)
// The tSYSSCR-2 FIT GAUGE (y = H + zs*B/(DC+Y), horizon H ABOVE the window)
// is RETIRED for projection: it reproduced the t338 ladder at zs=1 only, and
// its zoom term scales every row's offset from a point outside the window, so
// zs>1.111 pushed the far rim past BatModeWnd y1=472 and zs 6.59 emptied the
// field (user note System-1, _wip_tSYSARTFLICKER F6). The VENDOR law is a
// pinhole over a plane whose HEIGHT rides the zoom scalar:
//   Yw = 0.125*zoom - z          (0x1c780/0x1e068: plane y = zoom*ds:0x83206)
//   czm = sin*Yw + cos*Zw + zoom ; cym = cos*Yw - sin*Zw + t   (0x53324 affine,
//                                                            0x53374 pinhole)
//   sx = floor(f*Xw/czm + 0.5) + 236 ; sy = floor(f*cym/czm + 0.5) + 239
// with f = 726.2952271 [win+0x4e6e], sin/cos = 1/sqrt10 / 3/sqrt10
// ([win+0x4f06]/[win+0x4f0a]), t = 0.0000665 [win+0x4e8e] — the SAME record
// constants fieldGridLines already uses. Zoom is an ADDITIVE DEPTH term, so
// the plane row 321.86 and the sun row 239.0 are ZOOM-INVARIANT (zoom cancels
// in cym/czm when Yw ∝ zoom): zooming spreads the field horizontally about
// the SUN and magnifies sprites (scale = 16384*[win+0x4f1a]/czm, F1), it does
// NOT translate the field off-screen. VERIFICATION (zero free parameters,
// scripts/tSYSZOOM_geom_invariance.py): the 27-row t338 ladder 27/27 EXACT
// under floor(+0.5) (rms 0.000 vs the fit gauge's 0.857 unrounded), plane
// centre (236,322), sun core row 239.0 (measured 237.4 sprite centroid), sun
// stalk 69 px (t338 F1/F8 measured 69 px at x236 EXACT), fan spacing
// 14.79/17.03/21.37 vs measured 14.70/17.11/21.25, grid-ring rim rows
// 249.24/453.13 vs measured 249..253/452..453.
inline constexpr double kFieldFocal = 726.2952271;        // [win+0x4e6e]
inline constexpr double kFieldSinTilt = 0.31622776601683794;  // [win+0x4f06]
inline constexpr double kFieldCosTilt = 0.9486832980505138;   // [win+0x4f0a]
inline constexpr double kFieldAffineT = 0.0000665;        // [win+0x4e8e]
inline constexpr double kFieldPcX = 236.0;   // rect left 7 + word 229 (FOCAL-3 F2)
inline constexpr double kFieldPcY = 239.0;   // rect top 7 + word 232
inline constexpr double kFieldPlaneRatio = 0.125;  // plane y = 0.125*zoom (ds:0x83206)
// WORLD UNIT: the grid MAJOR step (step -32.0/line ds:0x65a @0x1e365, majors
// every 5th line = 160 world units). The port's grid CELL is this unit.
inline constexpr double kFieldWorldPerCell = 160.0;
// The grid LATTICE centre sits +16 world units (half a cell) off the camera
// axis on both axes (seed 2256 = 16 + 160*14, 0x1dfa3..0x1e034) — that half
// cell IS the measured central-spine column 238 (FOCAL-3 F4). It is a lattice
// property, NOT an item property: the sun's measured stalk column is x236 =
// kFieldPcX exactly (t338 F1/F8), i.e. items carry no anchor.
inline constexpr double kFieldLatticeAnchor = 16.0;
// The grid ring radius per unit zoom: [win+0x4f2a] = 35 in 20/20 saves and
// 0x1cda0 computes R = 2*zoom*tan(deg2rad*35*0.5), measured R/zoom =
// 0.630598 (20/20) — so the DRAWN RADIUS is zoom*tan(17.5 deg): a FIXED
// ANGLE ring (screen half-width f*tan17.5 = 229.0 px at every zoom).
inline constexpr double kFieldRingTanHalf = 0.31529876;   // tan(17.5 deg)
// Horizon row of the affine (239 - f*tan(atan(1/3))): ABOVE the window top
// y=7, so no horizon is ever visible (the tSYSSCR-2 fan-law finding, now
// derived instead of fitted).
inline constexpr double kFieldHorizonRow =
    kFieldPcY - kFieldFocal * kFieldSinTilt / kFieldCosTilt;   // -3.10

struct SysFieldCam {
    // LEGACY FIT GAUGE (tSYSSCR-2 F9, scripts/tSYSSCR2_fidelity.py) — NO
    // LONGER USED BY fieldProject since t631-SYSZOOM (the affine above
    // reproduces its 27-row ladder exactly AND is zoom-correct). Kept
    // because test_focalpin_tsys2focal2 pins the fit as the historical
    // cross-check of the record focal (B*s0*cos(tilt) = f within 0.15%) and
    // test_nebring_tsys2bg2 uses H as the below-horizon row (the affine's
    // kFieldHorizonRow agrees with it to 1.4 px, seam FOCAL-3).
    double H = -4.50;
    double B = 15831.7;
    double DC = 48.60;
    double R = 13.98;
    double s0 = 0.04843;
    int cx = 236;         // principal column (measured sun stalk column x236,
                          // t338 F1/F8; the grid spine is 238 = cx + the
                          // lattice anchor's 1.65 px)
    // Zoom (BATZOOMIN/OUT msgs 54/55 = the cosmos dial family t416): the
    // vendor scales the PINHOLE focal, i.e. scales (y-H) and (x-cx) about
    // the PRINCIPAL POINT (cx,H) — NOT the window centre.
    // t631-SYSARTFLICKER: the vendor CLAMPS its zoom scalar every pump and the
    // port had NO bound at all (ui.cpp pump `zs *= 1/sysZoomF`, the sole zs
    // writer). MEASURED clamp pair (scripts/tSYSARTFLICKER_zoomclamp.py,
    // BatModeWnd object ds 16632100 magic 0x12345678, IDENTICAL 20/20 readable
    // saves 41..60.sav): [win+0x4e6e] LOWER 726.295227 (the same word the
    // projector 0x53374 calls read as the focal — docs/re/_wip_tSYS2BG2.md F8),
    // [win+0x4f1a] UPPER 7300.080566, live saved zoom [win+0x4f16]
    // 7051.628906. The clamp code is the zoom handler 0x1ce68 tail
    // 0x1ced2..0x1cefc (fcomp [ebx+0x4e6e] / jae / mov eax,[ebx+0x4e6e];
    // fcomp [ebx+0x4f1a] / jbe / mov eax,[ebx+0x4f1a]; mov [ebx+0x4f16],eax),
    // then 0x1cf02 rebuilds the matrices and 0x1cf15 recomputes R. The port's
    // zs is the magnification INVERSE (zs = kSysZoomRecord/zoom, the FOCAL-4
    // mapping), so the band maps to [record/UPPER, record/LOWER] =
    // [0.9659659, 9.7090393]: the saved camera sits 96.6% of the way to the
    // zoom-OUT bound, i.e. the original lets you zoom out only 3.4% past the
    // view it opens with and IN by 9.7x — the user's System-2 ask ("a maximum
    // zoom out value that's just larger than all of the objects in the
    // system"). NAMED RESIDUE, NOT FIXED HERE (docs/re/_wip_tSYSARTFLICKER.md
    // F4, for t631-SYSZOOM): the clamp bounds the DRIFT but cannot by itself
    // keep the bodies on screen, because this gauge scales every row's offset
    // from H = -4.50 while the vendor's plane row is zoom-INVARIANT (its zoom
    // is an ADDITIVE depth term czm = y/sqrt10 + 3z/sqrt10 + zoom with the
    // plane height itself y = 0.125*zoom, so sy = 239 + f*0.11858541*zoom /
    // (1.0395284*zoom) = 321.86 at EVERY zoom). Port row at zs 1.47 already
    // puts the far rim below BatModeWnd y1 = 472.
    double zs = 1.0;
    // Spin (BATROTLEFT/RIGHT msgs 50/51): the vendor latches the cosmos pump
    // (same SENDMESSAGE ids, t416 law). [INFERRED] the system view spins the
    // field about the disc centre; the port rotates the LAYOUT (visually
    // equivalent for yaw; pitch tilt stays seam S7).
    double yaw = 0.0;
};
// The vendor zoom scalar for this camera (0x1cda0/0x1e068 read the ZOOM, the
// port carries its magnification inverse zs; FOCAL-4 mapping).
inline double sysZoomScalar(double zs) {
    return zs > 0.0 ? kSysZoomDistanceRecord / zs : kSysZoomDistanceRecord;
}
// Screen row of a PLANE point at depth Y (cells from the disc centre,
// POSITIVE = AWAY from the camera). Vendor affine 0x53324 + pinhole 0x53374
// with the plane height law y = 0.125*zoom (0x1c780/0x1e068). Zoom-INVARIANT
// at Y=0 (row 321.86 at every zs) — the defect t631-SYSARTFLICKER F6 named.
double fieldRowY(const SysFieldCam& fc, double Y);
// Inverse: plane depth (cells) of a screen row; 0 outside the ring band.
double fieldDepthY(const SysFieldCam& fc, double y);
// Grid-ring chord half-width in px at row y (0 outside the ring). RING, not
// painted-disc: the drawn ring radius is zoom*tan(17.5 deg) world units
// (R = 2*zoom*tan(17.5) at 0x1cda0, R/zoom = 0.630598 measured 20/20 saves —
// scripts/tSYSZOOM_zoomwords.py), a FIXED ANGLE so its screen half-width
// f*tan17.5 = 229.0 px is zoom-invariant. The painted disc ellipse
// (tSYSSCR2 F1: widest 221 px at y~346) sits 1-13 px INSIDE this ring —
// named seam ZOOM-1, the ring is what the grid law measures.
double fieldChord(const SysFieldCam& fc, double y);
// Horizontal px per world CELL at a screen row (the fan spacing law; measured
// 14.79/17.03/21.37 px at rows 300/346/435 vs t338's 14.70/17.11/21.25).
double fieldCellPx(const SysFieldCam& fc, double y);
// Inverse of fieldProject's X at a known plane depth (t410's lane-direction
// check): X cells for a screen column.
double fieldDepthX(const SysFieldCam& fc, double x, double Y);
// Project a plane point (X,Y cells, z cells ABOVE the plane) to screen px
// through the vendor affine (constants + the 27/27 ladder verification above).
// ITEMS carry NO lattice anchor (the sun's measured stalk column is x236 =
// kFieldPcX, t338 F1/F8); the GRID lattice adds kFieldLatticeAnchor inside
// fieldGridLines, which is why the grid's central spine measures x238.
Pt fieldProject(const SysFieldCam& fc, double X, double Y, double z = 0.0);
// tP10-SHIPCMD-L4 (docs/re/_wip_tP10SHIPL4.md F4/F8): the ANALYTIC INVERSE of
// fieldProject at a chosen world height — the empty-space point-order pick.
// The vendor's hover fn 0x1bb70 ray-intersects the cursor against the camera
// plane (0x5303c/0x5324c, plane triple [win+0x1d1e]) and stores the world
// triple [win+0x1d0a/0e/12]; this is the same geometry solved through the
// port's pinned affine (algebraically exact inverse of fieldProject at the
// given height; the ray-vs-plane INTERSECTION METHOD at a CHOSEN height is
// the labelled part — the affine itself is the t631-SYSZOOM 27/27 law).
// Returns the world triple in the SHIP-RECORD frame (posX/posY/posZ: posY is
// the height axis the affine consumes as Yw, tQ11SHIPARMPORT W0), yaw
// un-rotated exactly as systemShipObjects rotates it on the way out.
// heightWorldYw is the Yw gauge (posY frame) the ray-plane intersection
// plane sits at; the plane itself is at planeRatio*zoom (kFieldPlaneRatio).
struct FieldPoint {
    double x = 0.0, y = 0.0, z = 0.0;  // world units, posY = height axis
};
inline FieldPoint fieldUnproject(const SysFieldCam& fc, double sx, double sy,
                                 double heightWorldYw) {
    const double zoom = sysZoomScalar(fc.zs);
    const double Yw = heightWorldYw;
    const double u = sy - kFieldPcY;
    const double den = u * kFieldCosTilt + kFieldFocal * kFieldSinTilt;
    FieldPoint fp;
    if (den == 0.0) return fp;
    const double Zw =
        (kFieldFocal * (kFieldCosTilt * Yw + kFieldAffineT) -
         u * (kFieldSinTilt * Yw + zoom)) /
        den;
    const double czm = kFieldSinTilt * Yw + kFieldCosTilt * Zw + zoom;
    if (czm <= 0.0) return fp;
    // fieldProject's X leg is f * (X_cells * W) / czm with X_cells*W the
    // WORLD X, so the camera-frame world X is (sx - pcx) * czm / f. The
    // forward applies NO yaw (systemShipObjects rotates before projecting);
    // the un-rotation here is the inverse of THAT rotation.
    const double Xw = (sx - kFieldPcX) * czm / kFieldFocal;
    // Un-rotate the yaw (forward law systemShipObjects: Xw = posX*ca -
    // posZ*sa, Zw = posX*sa + posZ*ca).
    const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
    fp.x = Xw * ca + Zw * sa;
    fp.z = -Xw * sa + Zw * ca;
    fp.y = Yw;
    return fp;
}
// The z-DRAG height law (vendor click fn 0x1bd80, F2/F8d): the pending Yw
// slot = (clickY - windowTop - 240) * [win+0x4f16] * DS+0x465(=0.00125) +
// [win+0x1d22]. Window top is 7 (kBatModeWnd rect), so the zero row is 247
// in logical window coords. [win+0x1d22] is read as the CAMERA-PLANE BASE
// 0.125*zoom (kFieldPlaneRatio*sysZoomScalar) — a LABELLED INFERENCE: the
// slot's stored value was not dumped, but the camera sits IN its own plane
// (czm = 0 at Yw = planeRatio*zoom) and only this reading lands the anchor
// row 247 ON the field plane, which is the rubber band's observed rest
// position. Yw gauge (posY frame): grows DOWNWARD in world height, so a
// cursor BELOW row 247 lowers the point.
inline double sysPointHeightWorldYw(const SysFieldCam& fc, double screenY) {
    const double zoom = sysZoomScalar(fc.zs);
    return kFieldPlaneRatio * zoom + (screenY - 247.0) * zoom * 0.00125;
}
// The hover ray solve (0x1bb70, F4): the cursor ray intersected with the
// FIELD PLANE (the camera-plane triple [win+0x1d1e] — the plane at
// Yw = 0.125*zoom, the same plane every dropline foot sits on; the camera
// itself sits far above it at Yw ~ -0.316*zoom, so field-rect rows 7..472
// all meet it at finite points — the parallel row is the horizon at row
// -3.1, off-field). The hover's Y slot is the plane; the CLICK arm 0x1bd80
// then overwrites ONLY the Y slot with the row law above (F2), which is
// what lifts the point off the ground and grows the rubber band.
// VALIDITY: czm > 0 only (the vendor clip-rebuild's own cull, 0x1c2da) —
// rays at or above the horizon row (-3.1, off the BatModeWnd rect) solve to
// no finite point. NO disc clamp: the vendor's ghost follows the cursor
// anywhere in the field rect (the plane extends past the drawn disc; the
// march step that decides how far a point order actually travels is the
// labelled residue at the march leg), and clamping would break the
// cursor->point->screen round-trip the ghost's draw depends on.
inline bool fieldHoverPoint(const SysFieldCam& fc, double sx, double sy,
                            FieldPoint& out) {
    const double zoom = sysZoomScalar(fc.zs);
    const double u = sy - kFieldPcY;
    const double den = u * kFieldCosTilt + kFieldFocal * kFieldSinTilt;
    const double Yw = kFieldPlaneRatio * zoom;
    out.y = Yw;
    if (den == 0.0) return false;
    const double Zw =
        (kFieldFocal * (kFieldCosTilt * Yw + kFieldAffineT) -
         u * (kFieldSinTilt * Yw + zoom)) /
        den;
    const double czm = kFieldSinTilt * Yw + kFieldCosTilt * Zw + zoom;
    if (czm <= 0.0) return false;
    const double Xw = (sx - kFieldPcX) * czm / kFieldFocal;
    const double ca = std::cos(fc.yaw), sa = std::sin(fc.yaw);
    out.x = Xw * ca + Zw * sa;
    out.z = -Xw * sa + Zw * ca;
    return true;
}
// tP9SYSDEPTH-1 (docs/re/_wip_tP9SYSWITE1.md W11): the vendor's DEPTH KEY for
// the system-field display list is item+0x2f = the THIRD output of the camera
// transform 0x530b4 (out[2] at [eax+0x8]) — the same slot the pinhole 0x53374
// divides by (`fld1; fdiv [eax+0x8]` 0x53389/0x5338b), i.e. the perspective
// divisor. That quantity is exactly fieldProject's czm term; this is that
// term extracted so fieldProject and the sort key have ONE source of truth.
// LARGER = FARTHER (0x1c2da culls the item unless it > 0 before storing).
double fieldDepth(const SysFieldCam& fc, double X, double Y, double z = 0.0);
// THE SUN STANDS AT THE WORLD ORIGIN, so its height above the plane is the
// CAMERA HEIGHT 0.125*zoom world units (0x1c404 forces bit-0x10 items' y to
// the camera plane [win+0x1d22]=0 while the grid plane sits 0.125*zoom BELOW
// it; docs/re/_wip_tSYSZOOM.md F5). In cells that is
// 0.125*7051.628906/160 = 5.509085 AT THE RECORD ZOOM, and it scales as 1/zs
// because the cells are fixed world units. Supersedes the t338 fit value 5.4,
// which was this same camera height fitted at zs=1. Consequence: the sun's
// screen row is the principal row 239 AT EVERY ZOOM (zoom cancels) — user
// note System-2 "zoom-in focal point = THE SUN", derived not tuned — and its
// stalk to the plane is the measured 69 px (t338 F1/F8, x236 y248..322).
inline constexpr double kSunHeightWorld = 0.125;   // world units per zoom
inline double sysSunHeightCells(double zs) {
    // world height 0.125*zoom, in cells of 160/zoom units.
    return kSunHeightWorld * sysZoomScalar(zs) / kFieldWorldPerCell;
}

// ---- tSYS2FOCAL-4 THE VENDOR FIELD GRID LATTICE (docs/re/_wip_tSYS2FOCAL4.md
// F1..F5) --------------------------------------------------------------
// THE GRID IS NOT DRAWN THROUGH fieldProject. The vendor grid drawer
// FUN_0001df1c (called from the state-16 frame painter 0x1d85d at 0x1d905
// behind the TOGGRID gate + the rotate-inhibit bit [win+0x4f2f]&1 — tSYS2BG
// F1/F3) walks a WORLD-SPACE SQUARE LATTICE on the plane and projects each
// chord end through the window's own affine [win+0x4e86] + pinhole 0x53374
// with the SAME centre words as the background star pass (sar16[+0x4f20]/
// [+0x4f22] = 229/232 -> screen (236,239) with the line renderer's rect-
// origin add; tSYS2FOCAL-3 F2/F3 — there is NO separate grid origin).
// LATTICE (FUN_0001df1c 0x1df50..0x1e034, constants read out of a save under
// the OQ-011 pointer law, obj1 shift applied):
//   R      = [win+0x4f2a] = 4446.7402 world units; R/zoom == 0.630598 in
//            60/60 banked saves — but EVERY banked save holds the SAME zoom
//            7051.6289, so that ratio is a ONE-POINT measurement (seam
//            FOCAL-4a). R is in 1/32-cell world units; /320 = 13.896 of the
//            fit gauge's MAJOR cells — the fit R=13.98 is 0.6% off the record.
//   N      = round(R*0.03125) + 2                       (0x1df77/0x1df90,
//            ds:0x64a = 0.03125)
//   start  = ((round(R*0.00625)+2)>>1)*160 + 16, MINUS 160 if that exceeds
//            round(R*0.00625)*32 + 16      (0x1dfa3..0x1e034, ds:0x64e;
//            at the record R: 160*15+16-160 = 2256)
//   step   = -32.0 world units/line                      (ds:0x65a @0x1e365)
//   MAJORS every 5th line (idiv 5 @0x1e2e9), colour pal97; MINORS pal104
//   ONLY while R < 960.0 (ds:0x83202 test @0x1e056; ebx=-1 -> draw skipped
//   0x1e313). At the record R only the 27 MAJORS of N=141 draw.
//   TWO CHORD FAMILIES: family 1 fixes x = start-32k and chords
//   z = +-sqrt((R/2)^2 - x^2) (0x1e0b7..0x1e375); family 2 fixes z and
//   chords x (0x1e3c3..0x1e689). The lattice centre sits HALF A CELL (+16
//   world units) off the camera axis — that half cell IS the measured
//   column-238 anchor (tSYS2FOCAL-3 F4).
// PROJECTION (0x53324 affine [win+0x4e86] then 0x53374, MEASURED from the
// BatModeWnd record, identical in all 60 banked saves):
//   cxm = x ; cym = (3/sqrt10)*y - (1/sqrt10)*z + 0.0000665 ;
//   czm = (1/sqrt10)*y + (3/sqrt10)*z + zoom        [rows (1,0,0|0)
//   sx = floor(f*cxm/czm + 0.5) + 236               (0,.9486833,-.3162278|
//   sy = floor(f*cym/czm + 0.5) + 239                0.0000665)(0,.3162278,
//   f = 726.2952271 [win+0x4e6e]                     .9486833|zoom)]
//   plane y = zoom*0.125 + [win+0x1d22], the origin triple [win+0x1d1e/22/26]
//   = (0,0,0) in every banked save (ds:0x83206 = 0.125).
// ZOOM COUPLING: the record pairs zoom [win+0x4f16]=7051.6289 with
// R=4446.7402 (ratio 0.630598 in 60/60 saves). The port's fc.zs is the
// screen-scale (magnification) inverse of the vendor zoom scalar (ui.cpp
// pump: zs *= 1/factor), so the grid runs at zoom_port = 7051.6289/zs,
// R = 4446.7402/zs, plane = 0.125*zoom_port — the disc silhouette stays put
// on screen while line density scales, and MINORS appear once
// 4446.7402/zs < 960 i.e. zs > 4.632. Seam FOCAL-4a: the vendor R-recompute
// writer 0x1cd9e..0x1ce0f composes R from [win+0x4f26] (0.0 in every save)
// through ds:0x8843c (deg2rad) * 0.5 * zoom * 2, which cannot produce the
// saved 4446.7402 from 0 — the dial's R-update path is UNMEASURED; the
// constant ratio is the measured fact and the port keeps it.
// VALIDATION (F5): at zs=1 this reproduces the t338 ladder 27/27 rows
// EXACT (253,257,...,440; mean delta +0.000 px), row-346 spine crossings
// median gap 17.04 px vs measured 17.11, and scores F1 0.8374 on
// scripts/tSYSSCR2_fidelity.py's OWN metric vs the t338 mask — ABOVE the
// F9 fit's 0.8121 (scripts/tSYS2FOCAL3_score.py). The fit gauge and this
// record camera are the SAME model (H/B/DC derived from the record land
// 0.6-0.9% off the fit). t631-SYSZOOM SUPERSEDES that split: fieldProject now
// RUNS this record affine (docs/re/_wip_tSYSZOOM.md F6, 27/27 on the same
// ladder with zero fitted parameters), so grid and objects share ONE law.
struct FieldGridLine {
    Pt a, b;
    int colour;  // palette index: 97 major, 104 minor (0x1e00b/0x1dfe9)
};
std::vector<FieldGridLine> fieldGridLines(const SysFieldCam& fc);

// THE SUN'S LIFT IS THE CAMERA HEIGHT, NOT A FIT: kSunLiftCells /
// sysSunHeightCells are defined with the affine block above (t631-SYSZOOM F5 —
// the t338 fit value 5.4 WAS 0.125*zoom/160 at the record zoom).
// Body lift above the plane: THERE IS NO CONSTANT. A field body (planet item,
// kind 1) rides the CAMERA HEIGHT exactly like the sun, so its lift is
// sysSunHeightCells(fc.zs) — zoom-scaled, 5.509 cells at the record zoom —
// and the vertical screen stalk (40..110 px, tSYSSCR-1 F1) is the drop from
// that point to the plane point, not a per-body height knob.
// tQ11-BODYLIFT (2026-12-23, docs/re/_wip_tQ11BODYLIFT.md) DELETES the former
// `kBodyLiftCells = 2.5` and REFUTES t631-SYSZOOM F7 law (c) for planets by
// direct measurement: the three kind-1 items in the banked tP9SHIPGONE W3
// paint dump draw at rows 216/258/234, the camera-height projection of their
// own record triples gives 215/258/234 (<=1 px, depth word EXACT 3/3) and the
// 2.5-cell lift gives 257/307/279 (off by 41..49 px). F7's "planet row 284 is
// 45 px below the camera-height row 239" was never a height measurement — 239
// is the camera-height row only at the WORLD ORIGIN (that is F5's sun result),
// and its (287,284) witness is the port's own retired fit-gauge row
// (test_sysfield_tsysscr2.cpp history), not a vendor row. Lane stubs keep law
// (c) — their world triples really are zoom-free (0x1c607); only the PLANET
// claim was wrong.

// tSYS2-PLANET-ART (D44 item 1; docs/re/_wip_tSYS2PLANETART.md F11/F12/F13):
// the SHAPE SCALE the system-view renderer applies to a field body, as a float
// multiplier. Vendor updater fn 0x1bfa4 0x1c5a3..0x1c77d computes, per item,
//   scale16 = round(16384.0 * zoom / z)          (0x1c5ae FMUL [0x83052] =
//                                               16384.0, FDIV [item+0x2f] = the
//                                               item depth at 0x1c5d7, FISTP
//                                               0x1c76f -> DWORD[item+0xf])
// with the CEILING 131072.0 (= 2.0 in 16.16) cited twice — the 0x1c5a9 default
// it initialises to and the 0x1c755 clamp past the 0x1c74a compare against
// [0x8305e] (verified image bytes 00 00 00 48). The 32768.0 written at 0x1c5f7
// is the value substituted when the compare against the FLOAT-POOL SLOT
// [0x4a2] says "too small" — that slot's image bytes are relocation noise
// (0x36 0x01 0x00 0x6c), so the FLOOR TRIGGER VALUE IS NOT READABLE OFFLINE and
// the port states NO floor (F11b: the 32768 replacement value is not a bound
// the result must respect; MEASURED, F12: the witness body renders at ~0.24-0.25,
// which a 0.5 floor could not produce).
// 16384/65536 == 0.25, so AT THE DEFAULT CAMERA (zoom == the item depth z) the
// sprite is a QUARTER size — the measured value: rec39 (95x95 content, Crell II
// = 5*7+4) renders as a 23-24 px blob, best exact-palette fit at 0.24 with the
// next-best of all 55 records at half the score (scripts/tSYS2PA_fit.py).
// FLOAT[item+0xb] (the per-item multiplier applied AFTER both clamps at
// 0x1c767) is 1.0 for the items 0x1a270 builds (0x1a281), so it drops out of
// this law. The port's camera zoom scalar zs is the vendor's zoom and the port's
// field model has no per-item depth (seam S9), so z == zoom and the ratio is
// the constant quarter — scaling with zs is what the vendor's zoom term does.
inline constexpr double kFieldSpriteUnitScale = 0.25;   // 16384 / 65536
inline constexpr double kFieldSpriteMaxScale = 2.0;     // 131072 / 65536 (0x1c755)
inline double sysFieldSpriteScale(double zoom) {
    const double s = kFieldSpriteUnitScale * (zoom > 0.0 ? zoom : 1.0);
    return s > kFieldSpriteMaxScale ? kFieldSpriteMaxScale : s;
}

struct OrbitDot {
    int planetIndex = -1;
    Pt pos{};           // screen px (sphere centre, lift applied)
    Pt base{};          // screen px of the PLANE point (stalk foot)
    int radius = 0;
    bool colonised = false;
    int owner = -1;  // Campaign::starOwner semantics (-1 neutral, 0 player)
    // tP9SYSDEPTH-1 (docs/re/_wip_tP9SYSWITE1.md W11): the vendor's display
    // list item+0x2f DEPTH KEY = the perspective divisor (0x530b4 out[2],
    // the slot 0x53374 divides by). LARGER = FARTHER. systemOrbits returns
    // the vector sorted DESCENDING by this (the vendor's 0x1a39c sort under
    // comparator 0x1a364, 0x1d81c/0x1d823) so PAINT ORDER = far-first and
    // the backward hit-walk picks the NEAREST body.
    double depth = 0.0;
};

// One dot per star-record planet name (the vendor view shows every body;
// the t244 dossier: "planet-icons row selects planet"). tQ11-PLANETPOS
// REPLACES THE PORT LAYOUT LAW: the golden-angle spiral (radius 3 + 2*i,
// angle i*kGoldenAngle) is REFUTED as vendor law — the vendor's planet record
// carries the field position itself (rec+0x00 x, rec+0x08 z, y == 0) and that
// triple comes from the measured lookup table in game/mapgen.h
// (docs/re/_wip_tQ11PLANETPOS.md W1/W2 witness, W6/W7 census). The PROJECTION
// is unchanged: the measured tSYSSCR-2/t631-SYSZOOM affine below, with the
// body at CAMERA HEIGHT (tSYSZOOM F5: 0x1c404 forces bit-0x10 items' world y
// to the camera plane), not at the old kBodyLiftCells constant.
std::vector<OrbitDot> systemOrbits(const ascend::game::Campaign& camp,
                                   int star, const SysFieldCam& fc);

// Nearest dot within `radius` px of p, or -1 (the planet.txt info00 click).
// RETURNS THE PLANET INDEX (the value sysSelDot holds and the paint leg
// compares with `d.planetIndex == sysSelDot`), NOT the vector slot — the
// vector is depth-sorted by systemOrbits, so the two orderings differ; use
// sysDotVectorIndex to get the slot (tP10-SHIPCMD F4b).
int hitOrbitDot(const std::vector<OrbitDot>& dots, Pt p, int radius = 9);

// tP10-SHIPCMD F4b: the VECTOR SLOT of the dot hitOrbitDot named by planet
// index, or -1. The pre-fix click path indexed `dots[hit]` directly, which
// read some OTHER planet's position/colonised flag as soon as the depth sort
// moved the dots (tP9SYSDEPTH-1 sorted systemOrbits descending; the click path
// predates that sort and was never updated).
inline int sysDotVectorIndex(const std::vector<OrbitDot>& dots,
                             int planetIndex) {
    if (planetIndex < 0) return -1;
    for (int i = 0; i < int(dots.size()); ++i)
        if (dots[size_t(i)].planetIndex == planetIndex) return i;
    return -1;
}

// tP10-SHIPCMD F4 (docs/re/_wip_tP10SHIPCMD.md): THE DOT-vs-SHIP CLICK
// TIE-BREAK IS DEPTH, NOT SCREEN DISTANCE. THE VENDOR LAW: the system field is
// ONE depth-sorted display list — the frame pre-pass 0x1d7dc sorts list OBJ at
// 0x1a39c with comparator 0x1a364 (DESCENDING by float [item+0x2f]) and the
// hit-test 0x1a3b8 walks it BACKWARD (0x1a3da `dec edi; sub esi,4`), so of two
// overlapping items the NEAREST-BY-DEPTH one wins. sysHoverHit already
// implements exactly this for planets/sun/lanes (sysview.cpp's reverse-paint
// priority); the click path instead compared SCREEN distance with `<=`, which
// hands every coincident click to the DOT — and the arm it resolved into
// CLEARS the ship selection. That is the mechanism of the D48 playtest-12
// witness "I am still unable to select a ship in the system view": once every
// planet dot sat on the sun's own pixel (F2, the load-time fx/fz defect) the
// ship could never win the tie. Ties go to the SHIP: the vendor's clip-array
// order for equal depth is TRIGGER: UNKNOWN (t296 S6 — the clip hit-slot
// geometry was never traced), and D48 L1 requires a ship to be selectable, so
// the ambiguous case resolves toward the law rather than against it. NAMED
// CHOICE, not a measured vendor law.
inline bool sysFieldPickPrefersDot(bool dotHit, double dotDepth, bool shipHit,
                                   double shipDepth) {
    if (!shipHit) return dotHit;
    if (!dotHit) return false;
    return dotDepth < shipDepth;
}

// ---- tSYS2-LANES-P STAR-LANE DROPLINES (D43 item 4; MEASURED law,
// docs/re/_wip_tSYS2LANES.md F14/F15/F16) ----------------------------------
// The vendor system view draws each lane of the CURRENT system as a VERTICAL
// DROPLINE from a stub point down to its foot on the camera plane — NOT a
// star-to-star chord (that law is the cosmos-map drawer 0x284bc; the system-
// view kind-3 arm supersedes it): updater fn 0x1bfa4 kind-3 arm 0x1c607
// reads the lane record's CACHED TRIPLE (lane+8/+c/+10 if lane+0 == current
// star, else +0x14/18/1c — 0x1c613/0x1c63c, slot bit set at producer
// 0x1d662), projects it (0x53324/0x53374), and 0x1c7b4 draws the line from
// that point to (stub.x, PLANE, stub.z) — same x/z, y := the plane constant
// [esp+0x108]. COLOUR (0x1c9a7): stub.y - plane >= 0 -> pal144 (211,255,8),
// else pal114 (121,0,0) — a depth test, not a per-lane colour (0x1a525/
// 0x1a531: colour 0x90 iff item+0x1f != 0 else 0x72). NO red path in this
// family (F12: lane+0x23 bit0 red is the cosmos 0x29bb0 law only).
// THE STUB (probe4, 56.sav 58/58 EXACT): the cached triple is the lane
// DIRECTION at radius 25/22*|B-A| + 2000 strategic units (cos(dir)=1.00000
// all 58 lanes, lstsq resid 2e-4, |T| 2023..2372), pointing FROM the current
// star TOWARD the far endpoint (slot choice 0x1d659). The port's field frame
// has no strategic-unit scale (G2 seam open: probe6 refuted any single
// rotation+uniform scale into the F9 camera — spread 2.64), so the stub is
// placed at a FIXED FIELD-CIRCLE radius kLaneStubCells along the lane
// direction: probe5 solved the two t338 streaks' stubs at horizontal radius
// 12.58/13.55 cells (dropline inversion of the F9 camera, top-end fit err
// 2.98/3.29 px) — 13.0 cells, inside the disc rim R=13.98. AXIS MAP
// strategic (x,y)->plane, z->height = [UNVERIFIED] G2 seam (t338 fits need
// different axis perms per streak; the port states its map explicitly).
// VISIBILITY: lane rec+0x20 & viewer mask (F3: 56.sav mask 0x01 admits
// 49/58 incl all three Icarus lanes) = Campaign::laneVisibleTo.
// PAINT ORDER: before the sun/stalk pass (t338: the streaks abut but never
// overpaint the sun glow bbox x154..349 y197..247; vendor lanes-vs-sun item
// order unmeasured — the witness frames are non-overlapping).
inline constexpr double kLaneStubCells = 13.0;
// tSYS2-LANES-4 (D44 item 5 art half; docs/re/_wip_tSYS2LANES-F21.md F22..F24):
// the vendor ALSO draws a SPRITE at each lane's projected stub point — the
// renderer's kind-3 blit arm 0x1a6d8 (library = batfx.txt line 2 = lanes.shp
// via the class table WORD[wnd+0x19c6+2*class] with class 2 at producer
// 0x1d62a, record = lane+0x23 & 3 at 0x1d612..0x1d627, scale DWORD[item+0xf],
// anchor WORD[item+0x25]/[+0x27]>>16 = the projected stub). MEASURED to a
// 664/664 EXACT palette-index match on BOTH visible streaks of the t338
// capture (scripts/tSYS2LANES4_witness8.py): lanes.shp REC 0 at scale16
// 16100..16112 (0.2457), centre-anchored, 29x29 px on screen — see F24.
// SEAM L1 (tSYS2LANES-7 CLOSED): the port's game::Lane now carries the
// flag word analogue (`connector` = lane+0x23 bit0, the group-pass
// provenance bit; docs/re/_wip_tSYS2LANES6.md F3/F4). The selector value
// lane+0x23 & 3 is MEASURED in 56.sav: {0: 50 lanes, 1: 8 lanes} — the 8
// flagged connectors select REC 1, unflagged lanes REC 0 (F23). The rec-0
// art fit is 664/664 (above); the rec-1 art itself is undrawn in the banked
// captures (no visible flagged lane in the t338 field), so rec1 renders
// whatever lanes.shp rec1 holds (F21 P1b: decodes exactly, 118x119).
inline constexpr int kLaneShapeRecord = 0;
inline constexpr int kLaneShapeRecordFlagged = 1;   // lane+0x23&3 == 1
struct LaneDrop {
    Pt top{};           // stub point projected (lift kLaneStubCells)
    Pt foot{};          // its foot on the plane (z=0) projected
    bool abovePlane = true;  // pal144 iff true (0x1c9a7 depth test)
    // tSYS2-HOVER-PORT: the hover text law needs the lane's identity (the
    // ' to <far star>' appendage names the FAR endpoint, 0x1dd66..0x1dd84
    // slot law — lane+0 == current star, so [lane+4] is the far one).
    int lane = -1;      // galaxy lane index
    int farStar = -1;   // the endpoint star the hover text names
    // tSYS2LANES-7: the lane's connector flag (game::Lane::connector, the
    // lane+0x23 bit0 analogue). Drives the 'Red Link' hover overwrite
    // (0x1dd33/0x1dd45) and the lanes.shp record selector lane+0x23 & 3
    // (0x1d612; live census 56.sav {0:50, 1:8} -> flagged lanes = rec 1).
    bool connector = false;
};
std::vector<LaneDrop> systemLaneDrops(const ascend::game::Campaign& camp,
                                      int star, const SysFieldCam& fc);

// ---- tSYS2-HOVER-PORT THE SYSTEM-SCREEN HOVER POPUP (D44 item 4) ---------
// THE VENDOR LAW (docs/re/_wip_tSYS2HOVER.md F1..F9, all cited there):
// the BatModeWnd message handler 0x1b91c hit-tests the PAINTED display list
// (win+0x1d36 == the list renderer 0x1a4f8 paints — WHAT IS DRAWN IS WHAT IS
// HOVERABLE, one list) via fn 0x1a3b8, iterated BACKWARD (0x1a3da `dec edi;
// sub esi,4` — the LAST-DRAWN/topmost item wins), then ALWAYS re-runs the
// text builder 0x1d7dc (0x1bb1a): the popup is bare anchored text redrawn
// per hover event, NOT a window (windows.txt state 16 has no tooltip class).
// HIT GEOMETRY (0x1a44c..0x1a4e3): RECT arm inclusive, scale*bbox + the
// item's projected point. The system-field builder 0x1d39c emits kinds
// 0 sun / 1 planet / 3 lane / 2 ship / 4 decor only — ALL RECT-arm; the
// kind-5 circle arm (d2 <= 0x50, 0x1a433) belongs to the OTHER two hover
// lists, so the port's radius-9 circle is NOT vendor law here: it stays the
// DECLARED no-sprite fallback, never cited.
// PORT MAPPING (paint order lanes -> sun -> planets, so reverse-paint hit
// priority = planets > sun > lanes; SEAM H1: the vendor lane bbox half-width
// rides the unreadable scale constant at image offset 0x3a5, BELOW the
// restored obj0 base 0x14bb0 — the port uses a NAMED +-4 px band on the
// dropline segment, NOT a measured value):
//   PLANET: the DRAWN sprite bbox — blitShapeScaleF's own rect law
//           (dst = pos + round(scale*bbox.left/top), size = round(scale*W/H),
//           inclusive), scale = sysFieldSpriteScale(zoom). No sprite (artRec
//           < 0 / lib empty) -> the DECLARED radius-9 fallback circle.
//   SUN:    the DRAWN sun shape (drawn shape = hit shape law; the vendor sun
//           item is RECT-arm like every system-field kind, F7). With sunArt
//           supplied (tP10-SUNSIZE: the sun is now the suns.shp sprite, so its
//           drawn shape is scale*bbox about the projected point, exactly like
//           the planets) the hit rect is that bbox, inclusive. Without it
//           (no suns.shp) the fallback is the port's drawn glow disc.
//   LANE:   +-4 px band (SEAM H1) on the vertical dropline segment.
enum class SysHoverKind : int { None = -1, Planet = 0, Sun = 1, Lane = 2 };
struct SysHover {
    SysHoverKind kind = SysHoverKind::None;
    int index = -1;    // Planet: planetIndex; Lane: lane index; Sun: -1
    bool owned = false;   // Planet: the dot's colonised flag (0x1db76 gate)
    int farStar = -1;     // Lane: the endpoint star ' to <star>' names
};
// Unscaled sprite bbox of the drawn planet art (the kLibs[4] record fields);
// w == 0 means "no sprite drawn" -> the declared circle fallback.
struct SysHoverArt {
    int left = 0, top = 0, w = 0, h = 0;
};
// TOPMOST-WINS hit test (0x1a3b8 backward iteration mapped onto the port's
// paint order). Caller gates p inside kBatModeWnd (the vendor hit-tests
// within the window; mouse coords are window-relative 0x1bb79/0x1bb99).
// laneArt/laneScale (tSYS2-LANES-4): the LANES SPRITE's unscaled bbox and the
// scale it is drawn at. Defaults {}/0 keep the DECLARED +-4 px band (SEAM H1)
// for callers with no lanes.shp; when supplied, the vendor's RECT arm governs
// the lane too: hit rect = scale*bbox + the item's projected point, INCLUSIVE
// (0x1a44c..0x1a4e3), i.e. the clickable thing IS the marker the player sees
// at the line's end (D44 item 5).
SysHover sysHoverHit(const std::vector<OrbitDot>& dots,
                     const std::vector<SysHoverArt>& arts, double artScale,
                     Pt sun, const std::vector<LaneDrop>& lanes, Pt p,
                     const SysHoverArt& laneArt = {}, double laneScale = 0.0,
                     const SysHoverArt& sunArt = {}, double sunScale = 0.0);

// THE TEXT LAW (fn 0x1d7dc kind table 0x1d840, static.txt ids 3/4/5/8/9/10
// verbatim, extracted/ascend00/static.txt:22/25/28/37/40/43):
//   SUN    'Sun <starName>'                                    ink 0xf3
//   PLANET 'Planet <name>'; owner byte 0xff (unowned) -> NO second line
//          (0x1db76 cmp/je tail — the 'Planet Highbeam II' witness); owned
//          -> line2 'Owned by <race>' (0x1dbdc strcat idiom), ink
//          0x13+4*T18[owner] (0x1dbf5..0x1dc13) — T18 is run-random
//          (t9M CLOSED-INELIGIBLE), the port keeps the census-stable
//          race-0 value: owned -> 0x13 green, unowned -> 0xf3 white (the
//          sysHeaderNameInk law).
//   LANE   'Star Lane'; SEAM H4: the 'Red Link' overwrite (lane+0x23 bit0,
//          ship-in-lane state) has NO port model field — show 'Star Lane'
//          only, never invent the flag. Then append ' to <far star>' ONLY
//          when the far endpoint star is visible to the viewer: the vendor
//          gate 0x1dd9a tests BYTE[endpoint+0x17] & (1<<viewer), and +0x17
//          is the starSelVis_ twin per the OQ-026 mask map -> the port gate
//          is Campaign::starSelectableBy(far, player) (NOT laneVisibleTo:
//          the gate reads the ENDPOINT STAR's twin, not the lane mask).
//          The gate skips ONLY the appendage — the lane name still draws
//          (F6 correction: je 0x1d9ab jumps to the DRAW tail with the name
//          already in the buffer).
// SHIP hover = SEAM H2 (OQ-019: ShipInTransit carries no name datum) — the
// port draws NOTHING for ships. ownerName is resolved by the CALLER from
// the species roster (ui.cpp dipName pattern); empty -> 'Player'.
struct SysHoverText {
    std::string line1, line2;
    int inkPal = 0xf3;  // game.pal index: 0xf3 white, 0x13 owned-planet
};
SysHoverText sysHoverText(const ascend::game::Campaign& camp, int star,
                          const SysHover& hit, const std::string& ownerName);
// SEAM H1 lane half-width (named, NOT measured — see the hit-law note above).
inline constexpr int kSysLaneHoverHalfWidth = 4;
// DECLARED fallback (NOT vendor law — the system-field items are all
// RECT-arm; the radius is the kind-5 circle sqrt(0x50) from the OTHER two
// hover lists): planet hover when no sprite is drawn.
inline constexpr int kSysHoverFallbackRadius = 9;

// ---- tSYS2-BG THE DECORATIVE BACKGROUND STAR FIELD (D43 item 6; MEASURED
// law, docs/re/_wip_tSYS2BG.md F1..F14) ------------------------------------
// The vendor state-16 frame painter 0x1d85d calls fn 0x1e698 (0x1d89a) as
// LAYER 3 — after the fill, BEFORE the object lists. That pass iterates ALL
// T galaxy stars (0x1e7e8 count = T), skips the current star (the all-zero
// triple cull 0x53018 — the sun never appears in its own field), rotates
// (star - current) by the CAMERA 3x3 (0x530b4) and projects through the
// pinhole 0x53374 WITHOUT the camera-position subtract 0x53324 that the
// object pass inserts (F13). Both screen coords are therefore PURE RATIOS
// (F14): the field ROTATES with yaw and NEVER ZOOMS (grep-proof: the pass
// body 0x1e698..0x1e9d9 reads the yaw/pitch pair 0x4f20/0x4f22 and zero
// times the zoom scalars 0x4f16/0x4f1a — F5). The D43-6 datum is the coded
// law, not an approximation.
// SPRITE = 4*star-type + distance-class (0x1e97b reads the star record's
// first WORD = the star type; 0x1e786 shl 2 + class), class from the
// camera-space RANGE d = |star - current| (rotation-invariant):
//   d > 660 -> 0 (farthest), 440 < d <= 660 -> 1, 220 < d <= 440 -> 2,
//   d <= 220 -> 3 (nearest)   (0x1e98a fadd -440.0, thresholds 0/220 at
//   0x1e9b5/0x1e9ba; probe2: all four classes exercised, 2730/4970/3810/740
//   over 250 viewpoints of 5 banked saves).
// SPRITE LIBRARY = cos_star.shp ("STAR_SHAPES", windows.txt:208): 55
// records, the first 52 = 13 types x 4 classes of dots (rec 0..15 4x4,
// 16..39 2x2, 40..51 dims-zero = blit NOTHING; F7 — the same 4*type+cls law
// the port already ships for the new-game preview, title.cpp t200/tNG-F).
// SEAMS (named, docs/re/_wip_tSYS2BG.md + docs/re/_wip_tSYS2FOCAL1.md): BG-2
// IS CLOSED (tSYS2FOCAL-1): the vendor focal [win+0x4e6e] = 726.2952271 is
// measured in 639/786 saves AND in all 7 TSV blobs of ascend02.cob, where it
// is bit-exactly float32(229 / tan(35.0deg/2)) — half the BatModeWnd width
// over half the record's 35.0-deg FOV field (the float immediately before it).
// The window block holds the COB camera record verbatim at the same relative
// offsets (rotation pair, FOV, focal, aspect 1.0, 1e5), which is why no
// `mov [reg+0x4e6e]` literal exists. The port now USES the measured triple:
// focal 726.2952271, principal point = rect origin + (229,232) = (236,239)
// (the 0x53374 centre-adds sar16[win+0x4f20/0x4f22]), camera tilt atan(1/3) =
// 18.4349 deg (window camera vector [win+0x4f02/06/0a] = (0,0.3162277,
// 0.9486833), |v|=1.0). Cross-check: this triple puts the horizon at row
// -3.10 against the t338 capture's independently-fitted H = -4.50 (1.4 px).
// The superseded F16 gauge (f = B*s0 = 766.73, tilt 30 deg, Hc = 438.2) was
// the PLANE-PROJECTED form: B*s0 = f/cos(atan(1/3)) to 0.15%, and the plane
// row law is tilt-independent, which is why the capture fit could not see the
// tilt error. BG-3 the vendor's axis map for the star triple (G2) is still
// unmeasured — the port uses its established map (x,y = plane, z = height,
// the systemLaneDrops convention), camera at the current star.
struct BgStar {
    Pt pos{};      // screen px (BatModeWnd coords)
    int starIdx = 0;  // galaxy star index (fallback tint needs the type)
    int type = 0;  // star type (the sprite index base word, 0x1e97b)
    int rec = 0;   // cos_star record = 4*type + class
    int cls = 0;   // 0 farthest .. 3 nearest (tint dimmer when blit fails)
    bool blips = true;  // false for dims-zero records (types 10..12): the
                        // vendor blit walks zero rows = draws NOTHING (the
                        // t200 law the port already ships in title.cpp)
};
// The background field for viewpoint star `star`: every OTHER galaxy star
// (no visibility test — F12: the pass iterates all T, no lane/mask test),
// culled when the rotated depth <= 0 (the vendor z>0 gate 0x1e900) or when
// the point falls outside BatModeWnd (the 0x5caac window clip). fc.zs is
// DELIBERATELY IGNORED (the measured no-zoom law). Pure: same inputs ->
// same outputs.
std::vector<BgStar> systemBackground(const ascend::game::Campaign& camp,
                                     int star, const SysFieldCam& fc);

// ---- tSYS2-BG2 THE BACKGROUND GALAXY/NEBULA RING (D44 item 7; MEASURED law,
// docs/re/_wip_tSYS2BG2.md F1..F14) ------------------------------------------
// The vendor paints PICTURES behind the system, not just star dots: a
// dedicated item KIND 4 whose shape library is nebulae.shp. The producer
// (system-view item producer FUN_0001d39c, 0x1d716..0x1d759) emits ONE kind-4
// item per record of a 9-record world table at ds:0x4348d stride 13
// (count WORD ds:0x43502 == 9 in 702/702 banked saves):
//     record byte 0  -> the nebulae.shp RECORD INDEX (0x1d754 movsx ecx,[edx])
//     record +1/+5/+9 -> three floats = the world position (0x1c29c/0x1c2a6/
//                        0x1c2b1)
//     class 3        -> TABLE[3] of the batfx.txt library list = nebulae.shp
//                       (loader 0x1ad96..0x1ae4c stores the slot per LINE;
//                       batfx.txt line 3 = "data\nebulae.shp"; runtime
//                       shape-cache slot 54 measured in 20/20 live saves)
// The projection pass (0x1c299..0x1c350) feeds the triple RAW to the camera
// rotation 0x530b4 -- NO current-star subtract, unlike the object path at
// 0x1c43d -- so the ring is anchored to the WORLD ORIGIN: it rotates with yaw
// and does NOT translate when you change system. It then goes through the SAME
// pinhole 0x53374 with the SAME single focal [win+0x4e6e] as the star pass, is
// culled at rotated-depth <= 0 (0x1c2da), is APPENDED TO DISPLAY LIST A
// (win+0x2d3e) which the frame painter 0x1d85d draws FIRST (0x1d893) BEFORE
// the star pass 0x1e698 (0x1d89a) -- so nebulae sit BEHIND the star dots and
// behind everything else in the view -- and its scale is written 0x10000 = 1.0
// (16.16) on EVERY frame (0x1c349), so a nebula NEVER depth-scales: the art
// draws at its record size.
// THE TABLE'S SHAPE LAW (F3, 702/702 saves, two distinct tables):
//   * count 9, always;
//   * record byte 0 == the record's own row index (identity, both tables);
//   * sqrt(slot0^2 + slot2^2) == 1000.0 EXACTLY for all 18 records -> slot0/
//     slot2 are the IN-PLANE pair and SLOT 1 IS THE HEIGHT (F13: the star
//     triple is near-isotropic so it cannot break the axis tie; the ring can);
//   * the azimuth atan2(slot2, slot0) is an EXACT INTEGER NUMBER OF DEGREES
//     (every one of 18 within 0.01 deg) -> the generator draws an integer
//     degree, then stores 1000*cos / 1000*sin;
//   * slot1 is an exact NON-NEGATIVE INTEGER (observed span 0..597 across the
//     40 vendor tables of docs/re/_wip_tSYSVIEWBANK1.md F8 — two records sit
//     at exactly 0; F3's 52..588 was the span of only two tables);
//   * RECORD ORDER IS DESCENDING AZIMUTH in both independent tables
//     (A: 355,331,268,242,193,148,122,95,27 / B: 349,335,286,252,212,164,
//     133,90,50) -- 1/9! each, so the sort is the law, not a coincidence.
// SIGN OF THE HEIGHT (F13, the seam-BG-3 tie-breaker): under the MEASURED
// background gauge (tSYS2FOCAL-1: f = 726.2952271, principal row 239, tilt
// atan(1/3); visible band elevations -36.2..-0.7 deg = window rows 7..472 —
// supersedes the F16 fit f = B*s0, Hc = H + f*tan30, band -32.5..-0.65),
// reading slot1 as
// DEPRESSION below the current star's plane level puts ALL NINE records inside
// the visible band (measured -5.09..-23.22 deg for the playcap table); reading
// it as elevation puts ALL NINE above the horizon row H = -4.5, i.e. off-window
// forever -- contradicted by the vendor capture, which shows one. So the port
// feeds the projector (x = slot0, y = slot2, z = -slot1).
// NOT MEASURED, NAMED SEAMS (never stubbed silently):
//  * the RNG law that picks the 9 azimuths/heights for a NEW scenario. Two
//    observed tables cannot pin a generator, so the port draws its OWN ring
//    from campaign.scenarioSeed() under the measured shape law above (n=9,
//    r=1000, integer degrees, integer height in the observed band, sorted
//    DESCENDING by azimuth, record index == row index). SEAM BG2-A: the ring's
//    ABSOLUTE azimuths differ from a vendor game's; its SHAPE law, its radius,
//    its elevation band, its rotation behaviour and its record choice do not.
//  * the vendor's camera yaw for a given capture is not recoverable from any
//    banked save (F14: the kind-4 item array is not resident in the saves), so
//    the port uses the view's OWN yaw -- the same control that rotates the star
//    field, which is the behaviour the user reported as already correct.
//  * which record a vendor game assigns to which row beyond the identity law
//    (byte 0 == row index) is unmeasured; the port uses the identity.
//  * the vendor's kind-4 draw gate [win+0x504a] is a SAVED display option,
//    init 0xffffffff = ON (F8); it has no port analogue and no measured
//    control, so the port draws unconditionally.
struct SysNebula {
    Pt pos{};        // screen px of the projected ring point (the ANCHOR: the
                     // record's own signed bbox is centred on it, hotspot
                     // (-29,-35) of a 72x63 box per the library metadata)
    int rec = 0;     // nebulae.shp record index == the table row index
    int tableIdx = 0;// the ring slot 0..8 (descending-azimuth order)
    double depth = 0;// rotated camera depth (>0 kept, the 0x1c2da cull)
};
// The ring for a viewpoint. `seed` is the scenario seed (per-scenario ring,
// like the vendor's per-scenario table). NO star argument: the vendor feeds
// the ring triple to the camera rotation RAW, with no current-star subtract
// (0x1c299..0x1c2c9 vs the object path's subtract at 0x1c43d), so the ring is
// world-origin anchored and does NOT move when you change system. fc.zs is
// IGNORED exactly as the star pass ignores it (same single focal operand, and
// scale written 0x10000 every frame). Pure: same inputs -> same outputs.
std::vector<SysNebula> systemNebulae(unsigned seed, const SysFieldCam& fc);
// The ring's vendor parameters (exposed for the pins). tNEBRNG-1 closes the
// GENERATOR (0x22728, docs/re/_wip_tNEBRNG1.md F1/F2): n = 9 rows
// (WORD ds:0x43502, clamped at 0x22743), radius EXACTLY 1000.0 (0x227b9
// 0x447a0000), azimuth az_i = 40*i + (rand()%30) - 15 degrees, height
// h_i = rand() % 600, row byte = i. The azimuths are therefore quasi-regular
// (stride 40 deg with a +-15 deg jitter), NOT a sorted random draw: measured
// consecutive gaps over the 360 banked records run 14..68 deg.
inline constexpr int kBgNebulaCount = 9;         // WORD ds:0x43502, 702/702
inline constexpr double kBgNebulaRadius = 1000.0;  // 0x227b9, exact in 360 records
inline constexpr int kBgNebulaHeightSpan = 600;  // 0x22816: idiv 0x258 = 600
// OBSERVED height band (a consequence of the %600 law, not a clamp): the
// 40-table census (docs/re/_wip_tSYSVIEWBANK1.md F8) measures 0..597 across
// 360 vendor records; the law's range is 0..599 and 598/599 simply were not
// sampled. tSYS2-BG2 F3's 52..588 was a two-table sample.
inline constexpr int kBgNebulaHeightMin = 0;
inline constexpr int kBgNebulaHeightMax = 597;

// THE GENERATOR ITSELF (0x22728), exposed for the pins. Returns the ring's
// nine rows in GENERATION ORDER (= the vendor's row order, since the vendor
// writes row i at record i and never sorts). `azDeg` is the GENERATOR's
// azimuth az_i = 360/n*i + (rand()%step) - step/2 normalised to [0,360): the
// vendor stores slot+1 = R*cos(az), slot+9 = -R*sin(az), so a consumer using
// (x = slot0, y = slot2) must negate it. `height` is the vendor slot +5 value.
struct NebulaRingRow { int azDeg; int height; };
std::array<NebulaRingRow, 9> nebulaRingTable(unsigned seed);

// ---- tP9-SHIPGONE-3 THE SYSTEM-FIELD SHIP OBJECTS (MEASURED law,
// docs/re/_wip_tP9SHIPGONE1.md S1/S2/S5g/S5h/S5i) --------------------------
// The vendor's frame painter 0x1d85d draws EVERY state-4 (in-system) ship at
// the current star as a field OBJECT: the producer 0x1d39c ship loop
// 0x1d6a9..0x1d712 builds one kind-2 item per ship admitted by the predicate
// 0x22304 (state-4 ships with [ship+0x59] == the star record; states 1/2/3
// orbited and 5 lane-transit ships are ABSENT — live-confirmed: 13/13
// state-4 Atropos ships present, the ONE state-3 orbited ship absent, run
// tP9SHIPGONE-20261222-145312). NO owner gate (measured owners {0:3,1:3,2:7}
// in one field). Per item (banked item dump MEM_W3_PAINT#0_ITEMS, 13/13):
//   SHAPE LIB  = WORD[ds:0x6fd60 + 2*owner] (0x1d6f7) = the owner's
//                smship{roster[owner]}.shp slot (tSYS2-SHIPART owner-index
//                law, re-confirmed live owner 0->14, 1->15, 2->16);
//   FRAME      = byte3 of [ship+0xa7] = the HULL CLASS (0x1d6f1; hull-1 ships
//                frame 1, the hull-3 'Stainer' frame 3) — the SAME
//                sysShipArtRec law as the fleet list row;
//   SCALE      = 16384 (0.25) on all 13 items at the record camera — the
//                same 0x1c76f scale law as the planets, floor 16384 (S5i-2:
//                every item whose formula 16384*zoom/czm < 16384 reads
//                exactly 16384, 18/18 consistent);
//   DROPLINE   = sprite point (+0x25/+0x27) -> PLANE FOOT (+0x29/+0x2b),
//                drawn for EVERY item before the sprite gate (0x1a54d), colour
//                gate 0x1a525 [item+0x1f]: pal144 (211,255,8) above the plane,
//                pal114 (121,0,0) at plane level — MEASURED 13/13 (the one
//                plane-level ship carries f1f=0, the 12 lifted carry -1);
//   DEPTH      = item+0x2f interleaves with the planets and the star
//                (7817..8324 vs planets 6726..8013, star 7453) — ships join
//                the ONE depth-sorted display list (tP9SYSDEPTH-1 sort), they
//                are NOT a separate pass.
// POSITION (tQ11-SHIPARM-PORT — the labelled scatter is RETIRED): the vendor's
// per-ship position IS the record's +0x9e/+0xa2/+0xa6 float triple (36
// writers, ZERO inside the paint region [0x1a000,0x1f000) while the paint
// region READS it 7x — 0x1a00f..0x1a026 copies it to window scratch,
// 0x1c6a9..0x1c6c3 stages it into the projection scratch; 13/13 banked kind-2
// triples are exact multiples of 32 = the S68 quantizer stamp; the yaw-32
// capture's post-paint save is byte-identical to the never-painted live save —
// docs/re/_wip_tQ11SHIPARM W1b). The triple projects through the SAME pinned
// field affine as the planets with the record's y consumed as Yw DIRECTLY
// (z-arg = (0.125*zoom - y)/160): the fit reproduces the 3 witness ships'
// screen px to <=1 px and item+0x2f depth EXACTLY (0.00 delta) at the capture
// camera zs = kSysZoomDistanceRecord/7453.4917 — docs/re/_wip_tQ11BODYLIFT.md
// W2 + _wip_tQ11SHIPARMPORT W0. THE RETIRED SCATTER (sysShipLayout golden-
// angle ladder, radius band 4.9..13.4, lift = 1.4*r) is REFUTED as a law by
// the same fit: the witness lift/r ratio is NOT constant (1.262..1.777 over
// the 13, _wip_tQ11SHIPARMPORT W1), and the triple reproduces all 13 rows
// where no lift/r law can. The port carries the triple on ShipInTransit
// (posX/posY/posZ, campaign.h) — seeded at arrival by the 0x21f58 placement
// law, (0,0,0) = star origin default for ships that never arrived.
struct SysShipObj {
    int fleetIndex = -1;   // index into Campaign::fleet()
    int owner = -1;        // ship owner (the shape-lib slot law)
    int hullClass = 3;     // raw hull class (0x1d6f1 byte3 source)
    int artRec = 3;        // shape FRAME = sysShipArtRec(hullClass) (0x1d6f7
                           // WORD table measured owner 0->14,1->15,2->16; the
                           // frame byte is the hull class — hull-1 ships frame
                           // 1, the hull-3 'Stainer' frame 3)
    Pt pos{};              // sprite anchor (the lifted point, screen px)
    Pt foot{};             // dropline foot on the camera plane (screen px)
    double depth = 0.0;    // the item+0x2f sort key (fieldDepth at pos)
    bool abovePlane = true;  // [item+0x1f] colour gate (foot.y > pos.y)
};
// THE ADMISSION PREDICATE (0x22304 state-4 arm 0x2237a + producer re-check
// 0x1d6bb, mapped onto the port's record split — fleetlist.h kind table):
// a fleet_ record IN SYSTEM (orbitStar < 0, no lane order pending) whose
// CURRENT star (target, the [ship+0x59] analog — fleetRowDatumStar) is the
// viewed star. Orbiters (kind 3) and lane-transit ships (kind 5) are
// excluded exactly as the vendor predicate excludes them. NO owner gate.
inline bool sysShipFieldAdmit(const ascend::game::ShipInTransit& s,
                              int star) {
    return s.orbitStar < 0 && s.orderTarget < 0 && s.target == star;
}
// The admitted ships as field objects, sorted DESCENDING by the vendor depth
// key (the tP9SYSDEPTH-1 painter order: farthest first).
std::vector<SysShipObj> systemShipObjects(const ascend::game::Campaign& camp,
                                          int star, const SysFieldCam& fc);

// ---- tP10-SHIPORDER THE SHIP CLIP HIT TEST + THE SELECT PREDICATE ---------
// docs/re/_wip_tP10SHIPORDER.md F2/F3. The vendor's system field carries one
// CLIP per admitted ship (clip rebuild 0x1d39c: `0x1d6bb cmp byte[ebp+0x58],4
// / jne skip`, kind stamped 2 at 0x1d6e6, record at [clip+1]) and a left
// click inside the BatModeWnd rect resolves through the clip tables
// (0x1b070 bounds gate -> 0x1b91c dispatcher -> 0x1b9f6 `cmp dl,2` ship arm).
// THE SELECT PREDICATE (0x1b9f6..0x1ba39, verbatim): clip kind == 2 AND the
// window mode is 0 AND `[[clip+1]+0x54]>>16 == BYTE ds:0x7458e` (MY ship) AND
// `[ship+0x88] > 0` (MOVES) -> `[win+0xb7] := 2` SELECTED; anything else
// leaves the mode alone, and a click that resolves to NO clip deselects
// (0x1b93d -> 0x1ca38).
// THE PORT'S HIT TEST IS A LABELLED APPROXIMATION (F5.2): the vendor's clip
// hit-slot array producer is uncited (t296 S6 honest negative), so the port
// hits the NEAREST admitted ship within kSysHoverFallbackRadius (the same
// 9-px fallback the measured hover law uses) instead of a measured clip rect.
// THE MOVES GATE IS OMITTED (F5.3): ShipInTransit carries no movement-points
// field, so the port predicate is kind-4-analog + owner ONLY — a named seam,
// not an equivalence claim.
inline bool sysShipSelectable(const ascend::game::ShipInTransit& s,
                              int playerOwner) {
    // kind-4 analog (sysShipFieldAdmit's kind test, without the star test —
    // the vendor's clip list only ever holds admitted ships, so a ship that
    // is not in this system is never hit-tested in the first place).
    return s.orbitStar < 0 && s.orderTarget < 0 && s.owner == playerOwner;
}
// Index into `objs` of the ship the click hits, -1 for none (nearest-centre
// within `radius`, the same tie-break law as hitOrbitDot).
int sysShipHit(const std::vector<SysShipObj>& objs, Pt p,
               int radius = kSysHoverFallbackRadius);

// ---- tGIZMO-TARGETMODE THE TARGET-MODE CURSOR LAW ------------------------
// docs/re/_wip_tGIZMOTARGET.md F1 (runtime bytes of save 54.sav via
// scripts/tP10SHIPL2_decode.py; byte-identical in work/r331_disasm.txt
// 8412..8435). fn 0x1be10 is THE cursor chooser for the active window:
//   0x1be13 [eax+0x41] == ds:0x7d35e  -> only the ACTIVE window sets a cursor
//   0x1be1e bl = [eax+0xb7]           -> the window MODE byte (0 idle,
//                                      1 TARGET-SELECT, 2 ship-selected,
//                                      3 z-drag; 0x1b7dd/0x1ba39/0x1b103)
//   0x1be24 edx = [eax+0xb8]          -> the window's CURSORSHAPE base
//                                        (windows.txt: only TWO windows carry
//                                        the key — BatModeWnd L1186 and
//                                        cosmos L216, both value 2)
//   0x1be2a mode 1        -> edx += 8   (TARGET MODE)
//   0x1be34 mode 2 or 3   -> edx += 6
//   0x1be41 [eax+0xaf] != 0 -> edx += 1  (A CLIP IS UNDER THE CURSOR)
//   0x1be4b -> fn 0x5a1e4 -> fn 0x30a60(lib, id) = select MOUSE.SHP record id
//                                            (geometry query 0x64ea9, call
//                                            site 0x30aa7; t344 S1.3/S3.4)
// So for the SYSTEM VIEW (base 2) the six reachable records are
//   mode 0: 2 / 3     mode 1 (TARGET): 10 / 11     mode 2|3: 8 / 9
// THE GLYPH CONTENT (mouse.shp decoded with the t61/t197 codec + game.pal
// 6-bit scaled, 12 records, k2/k3/k8..k11 all 16x16 bbox (-8,-8,8,8) = the
// hotspot is the CENTRE):
//   k2  green ramp {146..151,193,240}      idle, nothing under the cursor
//   k3  blue ramp {96..101,144,145}+yellow  idle, a clip under the cursor
//   k10 LIGHT-BLUE ramp ONLY {105..107,109..111,151}  target mode, no clip
//   k11 k10's blue ramp PLUS reds {81,82,83}          target mode + clip
// k11 IS the user's D48a witness ("cursor is a plain circle over non-targets
// and swaps to a reticule — light-blue ring + red cross — over a targetable
// object"): the ring is k10, the cross is the red addition.
// HONEST NOTE ON THE WITNESS: the measured +1 term is `[win+0xaf] != 0`, i.e.
// ANY clip under the cursor (the system field's clip list carries sun/planet/
// lane/ship/decor kinds, 0x1d39c), NOT "a targetable clip". Targetability is
// what the LEADER-LINE COLOUR says (sysTargetLineColor below), not the cursor.
// THE PORT'S CLIP SET is the click arm's own hit set (sysHoverHit + sysShipHit
// with the same depth tie-break), so "a clip is hovered" means "the click
// would resolve to an object" — the closest faithful reading.
enum class SysCursorMode : int {
    kIdle = 0, kTarget = 1, kShipSelected = 2, kHeightDrag = 3,
};
// The MOUSE.SHP record index for (mode, clip-under-cursor), `base` being the
// window's CURSORSHAPE value (2 for BatModeWnd AND cosmos — windows.txt only
// ever sets 2, so no other base is reachable in the port).
inline int sysCursorShape(SysCursorMode mode, bool clipHovered, int base = 2) {
    const int off = mode == SysCursorMode::kTarget
                        ? 8
                        : (mode == SysCursorMode::kShipSelected ||
                           mode == SysCursorMode::kHeightDrag)
                              ? 6
                              : 0;
    return base + off + (clipHovered ? 1 : 0);
}
// THE LEADER-LINE COLOUR LAW (docs/re/_wip_tGIZMOTARGET.md F2; the vendor's
// HOVER leg 0x1b2d9..0x1b384 posts msg 0x322 with the HOVERED clip and keeps
// ONLY the accept bit: `cmp eax,-1` -> edi = 0xf3, else edi stays 0x6b, then
// the 0x5bf71 line drawer writes edi as the palette index per pixel
// (`mov BYTE PTR [edi],al` 0x5c4b8)). game.pal 6-bit scaled: 0xf3 =
// (255,255,255) WHITE, 0x6b = (68,109,161) dark slate. help.txt batlw page 2
// says the same thing in prose: "The line pointing at the target you have
// selected will be WHITE if you are IN RANGE, or DARK if you are OUT of
// range" — the line is the RANGE/TARGET-FLAG GATE MADE VISIBLE.
inline int sysTargetLineColor(bool accepted) { return accepted ? 0xf3 : 0x6b; }

// THE HOVER TARGET RECORD (docs/re/_wip_tGIZMOTARGET.md F2/F3): what the
// hover leg resolved the cursor's clip to, plus the validator's verdict the
// leader-line colour rides. kind 0 = nothing hovered (the 0x1b25b arm clears
// [win+0xaf], so NO line); 1 planet, 2 ship, 3 lane (the msg-0x322 action
// kinds 2/3/4 of the click arm 0x1b96a..0x1b984, minus the sun — a sun clip
// carries no targetable record). `tip` is the LINE'S ENDPOINT: the hovered
// clip's screen anchor, the clip +0x25/+0x27 the drawer reads with sar 16
// (ship/planet pos, lane STUB point — the projected stub, not the foot).
struct SysTargetHover {
    int kind = 0;
    int index = -1;      // planetIndex / fleetIndex / lane index
    Pt tip{};
    bool accepted = false;  // the QUERY predicate's verdict (no mutation)
};

// ---- tSYS2-A THE FIELD SELECTION MARKER (D43 item 2; MEASURED law,
// docs/re/_wip_tSYS2A.md F3/F4b/F6) ----------------------------------------
// The vendor marks the SELECTED system object with a 1-px PURE-WHITE (255,
// 255, 255) HOLLOW RECTANGLE in BatModeWnd, measured on TWO independent
// row-click witness pairs (t9G gB CRELL 79->81, t9E a1 VEGA 11->13; offline
// scripts/tSYS2a_rowclick_measure{2,3,4,5}.py):
//   GEOMETRY: 25x24 px BOTH witnesses (CRELL (279,204)-(303,227), VEGA
//     (231,203)-(255,226)); top+bottom rows full 25 px, side columns 1 px
//     (24 px each); fill ratio 0.14-0.16 = hollow; ZERO such pixels in the
//     BEFORE frames (drawn only for the selection).
//   ANCHOR: CENTRED on the body's floating (lifted) position, NOT the stalk
//     foot: CRELL sphere-blob centre (292.0,214.5) vs box centre (291.0,
//     215.5) = +1/+1; VEGA (245.0,217.0) vs (243.0,214.5) = -2/-2.5 (blob
//     asymmetry; the stalk-column-centre hypothesis is REFUTED as anchor —
//     it coincides in x only). PORT MAPPING: centre = OrbitDot.pos (the
//     lift-applied projected point).
//   PAINT ORDER: under the body art (VEGA's bottom border row is 15/25 px —
//     the sphere overpaints it), so draw marker BEFORE the body.
// SELECTION STATE LAW (same witnesses, F4b): the row click selects (fn
// 0x16741 mode-2 arm; live chain fn_entry ebx=0x80000001 THEN mode_setter
// 0x16c0d), the FIELD otherwise stays identical blob-for-blob. The detail-
// panel repaint (header object name+art, list -> build slots) is a NAMED
// SEAM pending its own measurement — port scope here is the selection +
// marker (the D43-2 complaint "I can't select anything" is the missing
// selection state + marker).
inline constexpr int kSysSelBoxW = 25;  // measured, both witnesses
inline constexpr int kSysSelBoxH = 24;  // measured, both witnesses
// The marker rect for a body at its floating position pos (INCLUSIVE
// corners): x pos.x-12..pos.x+12 (25 px), y pos.y-12..pos.y+11 (24 px).
// Reproduces BOTH witnesses exactly: CRELL box (279,204)-(303,227) at dot
// pos (291,216); VEGA (231,203)-(255,226) at pos (243,215).
inline Rect sysSelBox(Pt pos) {
    return Rect{pos.x - 12, pos.y - 12, pos.x + 12, pos.y + 11};
}

// ---- cited state-16 chrome rects (windows.txt, verbatim) ------------------
inline constexpr Rect kBatModeWnd{7, 7, 465, 472};      // TYPE 4 ln1178
inline constexpr Rect kBatControlWnd{0, 0, 0, 0};       // TYPE 19 (never hit)
inline constexpr Rect kBatListWnd{474, 142, 632, 394};  // TYPE 10 FR7
// tSYS2-HOVER-PORT: the FIXED hover-text anchor (win.x1-200, win.y1-30) =
// (265, 442) for BatModeWnd 7,7,465,472 (tail 0x1d9ab staging:
// EDX=[win+0x10]-0xc8, EBX=[win+0x14]-0x1e; window rect fields
// +8/+c/+10/+14 = x0/y0/x1/y1). NOT cursor-following; line 2 rides
// +kPopupLinePitch (the 0x2fb38 newline split 0x2fbf8); flags p1=0 =
// LEFT-aligned; NO frame/box is staged anywhere in the vendor path (F8).
inline constexpr Pt kSysHoverTextAnchor{kBatModeWnd.x1 - 200,
                                        kBatModeWnd.y1 - 30};

// ---- tSYS2-FRAME UPPER-RAIL CHROME (D43 item 1; docs/re/_wip_tSYS2FRAME.md
// F2-F6, MEASURED on the t338 live capture dbg-t338-20261107-224027/
// 10_state16_screen.png) ------------------------------------------------------
// The 16battle.tmp rec0 backdrop paints ZERO px above y141 over the rail
// (band census: header 0/8109, row1 0/4929, gutter 0/2703, row2 0/4929,
// gutter 0/1272; it DOES paint y395..472) — the missing upper-right button
// FRAME is 16battle.shp RECORD 10 BLIT AT (466,0): exact-colour fit
// 13756/14132 = 0.9734 with a sharp +-1px optimum; every residual px lies in
// the dynamic header band y10..33 x482..629 that paints OVER the chrome; the
// two chrome records tile with ZERO overlap (k10 rows y0..140, .tmp y141..478)
// and their union is 3824/3824 = 1.0000 exact on the divider column x466..473.
// k10's bbox is left=0/top=0 (174x142 under the tA1 bbox-diff law) so the
// anchor IS the content corner, and it paints ZERO px inside the five upper
// button rects — the faces land on it unchanged.
inline constexpr int kSysRailFrameRec = 10;  // 16battle.shp record index
inline constexpr int kSysRailFrameX = 466;   // measured anchor (sharp +-1px)
inline constexpr int kSysRailFrameY = 0;

// ---- tSYS2-A ROW HIT LAW (D43 item 2) -------------------------------------
// BatListWnd interior 474,142-632,394 (windows.txt verbatim); rows are the
// 84-px pitch bands (name bands measured 147/231/315, pitch 84 — tSYSSCR-1
// F12/F15). Row band i spans y [142+84i, 142+84(i+1)) across the interior:
// the witness clicks (543,250) and (543,268) both land in band 1 (226..310)
// = the row-1 objects (Crell II / Vega II) — CONFIRMED by the banked
// fn_entry edx = the row-1 record in both runs (t9G gB / t9E a1;
// docs/re/_wip_tSYS2A.md F4b). Returns the row index or -1 outside the list.
// (kSysRowPitch is declared with the row-rect constants below.)
int sysRowHit(Pt p);

// ---- tSYSSCR-7c HEADER SUN DISC (MEASURED law, docs/re/_wip_tSYSSCR7.md
// F13..F17; BPLM runs dbg-tSYSSCR7b-a1 + dbg-tSYSSCR7b2-a1 rc=0) ----------
// The header disc is suns.shp RECORD [star sun-type] (star-record WORD +0;
// census 15 stars span 0..12 < 13 = record count, Vega=11; RAM table
// 0x3bbb24 magic '1.10' byte-identical to extracted/ascend01/data/suns.shp),
// drawn RAW (no palette translation — the vendor's 0x8458/0x8b008 tables are
// SUB-PIXEL STEP-DELTAS added to the source pointer, disasm 0x5dda2/0x5ddbd,
// NOT palette maps) at scale pair 0x3333 = 0.2/0.2 16.16 by FN 0x5d5a1 at
// call site 0x165b3 in window proc 0x16420 msg-0x1c01, AFTER the band fill
// (0x5e940 @0x1646a) and the backdrop record blit (0x5caac @0x1650e) —
// LAST WRITER at the core pixel (BPLM chain fill(0)->backdrop(200)->
// blit(87), 2/2 repaint cycles identical).
// DEST RECT {474,7,632,37} SURFACE coords (screen = surface + (2,7), F12
// correction); CANVAS-ANCHOR LAW (F17, fit to the measured landing): every
// suns.shp k>=1 record carries the canvas header u16 quad (149,149,75,75)
// and the signed bbox (L,T,R,B) is canvas-relative ANCHOR coords, so the
// vendor lands the canvas anchor at rect.origin + scale*anchor and the
// content at anchor + scale*(L,T) — exactly blitShapeScaleF's convention.
// FIT CHECK (Vega rec11, bbox -45,-45..40,43 = 86x89): anchor
// (474+15, 7+15) = (489,22) surface, content top-left (480,13), core source
// (col 37, row 10) value 87 lands surface (487,15) == THE BPLM-ARMED CORE
// PIXEL EXACTLY (screen (489,22) vs t338-measured (489.5,21.5)); blob
// surface x480..496 y13..30 vs measured blob cols 482..496 rows 13..29
// (left cols sample transparent padding). Max-extent record k3 (bbox
// -70,-71, 139x142 -> 28x28 px) still lands INSIDE the clip rect — no
// clipping needed.
inline constexpr double kSysSunScale = 0.2;           // 0x3333/0x10000
inline constexpr int kSysSunRectX0 = 474;             // surface coords (F15)
inline constexpr int kSysSunRectY0 = 7;
inline constexpr int kSysSunCanvasAnchor = 75;        // canvas 149x149 (75,75)
inline constexpr int kSysSunScreenDx = 2;             // surface->screen (F12)
inline constexpr int kSysSunScreenDy = 7;
// The canvas-anchor point in SCREEN coords: rect origin + round(0.2*75) +
// (2,7) = (491, 29). Pass as the ANCHOR to blitShapeScaleF with
// kSysSunScale; the record's own bbox places the content (rec11 -> dest
// (482,20) size 17x18, core screen (489,22)).
Pt sysSunDiscAnchor();

// tSYSSCR-8 (docs/re/_wip_tSYSSCR8.md F7..F13): SYSTEM-VIEW LIST-ROW PLANET
// SPHERE (S3 CLOSED BY MEASUREMENT). BPLM fire dbg-tSYSSCR8-a4 (ve#1, eip
// 0x5d5a1-family unscaled blit 0x5caac called 0x14c70 from list-row painter
// fn 0x14bc0): the row sphere is planets.shp RECORD 5*terrain+size drawn
// UNSCALED (the t3 "100px x 0.38" 1/3-scale numerology at 0x2cdcc is a
// DIFFERENT painter — it never fired at a list row). DEST LAW: row rect
// {525, 166+84*i, 562, 203+84*i} SCREEN coords (row-0 rect == the t338
// blob bbox EXACTLY, fire-stack esp+0x74..0x80 {203,562,166,525}); content
// top-left = rect origin + centering off, off = trunc-toward-zero half of
// (rect-extent 37 - record dim) per axis (vendor 0x2ff3f form
// (dd-(dd>>31))>>1): off(24)=+6 off(38)=0 off(52)=-7 off(72)=-17 off(96)=-29.
// SIZE VARIATION IS THE RECORD BBOX (24/38/52/70-72/95-96 px quads; the
// +-1 per-record deviations are REAL — use the record's own w/h, never a
// class constant). WITNESS (t338 capture, offline, 2026-12-02): row 0 rec11
// (terr2 size1) dest (525,166) 0/1175 opaque-px mismatch; row 2 rec31
// (terr6 size1) dest (525,334) 0/1119. Row 1 residual = ship-row overlay
// chrome drawn AFTER the sphere by the same fn (ship arm 0x14d07) — seam
// S3b, does not gate this law.
inline constexpr int kSysRowRectX0 = 525;
inline constexpr int kSysRowRectY0 = 166;
inline constexpr int kSysRowPitch = 84;      // name bands 147/231/315 (F12)
inline constexpr int kSysRowRectExtent = 37; // x1-x0 == y1-y0 (fire stack)
inline int sysRowCenterOff(int dim) {
    const int dd = kSysRowRectExtent - dim;
    return (dd - (dd >> 31)) >> 1;  // vendor arith halve (F10)
}

// ---- tSYSSCR-9 THE LIST-ROW SHIP ARM (S3b; docs/re/_wip_tSYSSCR8.md
// F20/F23/F25/F46/F50..F55; BPLM witnesses dbg-tSYSSCR9gA-a1 + 9gB-a1 2/2,
// dbg-tSYSSCR9eA 3/3) -------------------------------------------------------
// MODE LAW (F46, live 3/3+2/2): fn 0x14bc0 branches test edi,0x80000000/je
// 0x14d07 — je taken means the SIGN BIT IS CLEAR -> SHIP ARM: the per-row
// mode WORD (list+0xcb+8*idx, setter 0x32ee0) routes: mode >= 0 (LOOP A
// ship writer 0x16823-38 stores ebx=0; t9G LIVE ebx=0 -> ship arm fired) =
// SHIP ARM; SIGN SET (0x80000000|planet_idx, LOOP B writer 0x16877; live
// ebx=0x80000001 = Crell II idx1 t9G; and the -1 insert-default repaint
// ebx=0xffffffff painted the PLANET row live t9F) = planet arm.
inline bool sysRowIsShip(int mode) { return mode >= 0; }

// ROW-LIST POPULATION LAW (F46 LOOP A/B, live: at the CRELL entry the setter
// fired idx0 ship-mode THEN the painter ran ship arm at idx0; Crell II took
// idx1, mode 0x80000001): ships first (records kind==4 && owner==current
// race, 0x167cb/0x1681e), then own-race planets (0x1683f/0x1686e). The port
// DATA PATH is the t256c GAP-ROW-16 seam: ShipInTransit{owner,from,target}
// is the entire ship state (campaign.h:130), so "own ship AT this star" ==
// fleet entry owner==kPlayer && from==star; the vendor's at-station ship
// records (kind 4, [rec+0x59]==star ptr) have no port-side analogue beyond
// this (named seam — no per-ship design/idle state exists to model).
struct SysRow {
    bool ship = false;
    int shipOwner = 0;    // race index (rec+0x54>>16 semantics)
    int planetIndex = -1;  // planet row only
    // tSYSSCR-9j: pip-count age input (ShipInTransit.birthTurn, vendor
    // [rec+0x52] analogue) — feeds sysShipPipCount ONLY.
    int shipBirth = 0;
    // tSYSSCR-9k: hull class (ShipInTransit.hullClass, vendor [rec+0xa7]
    // byte3 analogue) — feeds sysShipArtRec ONLY (art recidx == hull class).
    int shipHull = 3;
    // tP10-SHIPORDER: index into Campaign::fleet() for a SHIP row (-1 for a
    // planet row). The vendor's row click selects the OBJECT (fn 0x16741
    // mode-2 arm -> [win+0xaf]), and the field highlight 0x1d662 marks ANY
    // clip whose record is that object — so a ship row selection must be
    // resolvable to the field sprite the marker paints on. The port's row
    // list is generated by the LOOP A enumeration below, so the index is
    // recorded there rather than re-derived.
    int shipFleetIndex = -1;
    // tP10-OTHERITEMS (docs/re/_wip_tP10OTHERITEMS.md F4/F9): the PLANET
    // row's owner byte [pl+0x57] analogue — kPlayer for a colony of the
    // viewer, another race id for a foreign colony, -1 for an UNCOLONISED
    // world (vendor 0xFF; the F9 save census shows 0xFF planets inside the
    // star's [core+0x46] array, which is the FULL planet array, not a colony
    // list). Ship rows leave it at the kPlayer default (unused there).
    int planetOwner = ascend::game::kPlayer;
};
std::vector<SysRow> systemRowList(const ascend::game::Campaign& camp,
                                  int star);

// tP10-OTHERITEMS (docs/re/_wip_tP10OTHERITEMS.md F3/F4/F9): the Other^Items
// (btn 805, pane mode 4) row list — the SAME two-loop painter fn 0x16754 with
// BOTH owner predicates INVERTED (mode-4 arm 0x16c17: LOOP A `cmp
// [ship+0x54]>>16,[DS 0x7458e]; je next` keeps FOREIGN ships, LOOP B `cmp
// [pl+0x57],[DS 0x7458e]; je next` keeps every planet the VIEWER does not own
// — including UNCOLONISED worlds, whose owner byte 0xFF != actor; measured
// 26 mode-4 rows vs 25 mode-1 rows across the live save ring, F9). Row order
// ships-then-planets and the insert calls are mode-identical (F4), so the
// row-mode word sign law (sysRowIsShip) holds unchanged.
// PORT MODEL NOTE (named seam, F9 agreement table): the vendor's LOOP B
// predicate is PER-PLANET owner; the port models ownership per STAR
// (starOwner + ONE colonised orbit per star, t406), so the port's inverted
// predicate is "orbit != the star-owner's colony orbit" — an uncolonised
// orbit is never the viewer's, matching the vendor's 0FF rows; multi-colony
// foreign stars collapse to the port's single-colony model (t406 gap, not a
// mode-4 gap).
std::vector<SysRow> systemRowListOther(const ascend::game::Campaign& camp,
                                       int star, int viewer);

// tP10-OTHERITEMS F10 PLANET-ROW NAME INK (runtime bytes 0x14c6b..0x14cbf,
// save 48.sav; T18 table re-measured unanimous across saves 54/55/56.sav at
// runtime 0x254e18 stride 494): default ink 0xf3 WHITE; if the planet has an
// owner ([pl+0x57] != 0xFF) the flag blit 0x53dd8 fires AND the ink becomes
// 0x13 + 4*T18[owner]. T18[0]=0 -> 0x13 pal19 green, i.e. the mode-1 own
// planet row keeps exactly the green the port already draws; foreign colonies
// get their race ramp (T18 = {0,1,6,2,2,0,...} -> 0x13,0x17,0x2b,0x1b,0x1b).
// The vendor NEVER indexes T18 with 0xFF (the je at 0x14c81 skips the ramp),
// so -1 (the port's uncolonised sentinel) returns white, no out-of-range read.
inline int sysPlanetNameInk(int owner) {
    static const int kT18[21] = {0, 1, 6, 2, 2, 0, 0, 0, 0, 0, 255,
                                 168, 0, 0, 0, 0, 14, 0, 0, 0, 0};
    if (owner < 0) return 0xf3;  // 0x14c81: no owner -> default white, no flag
    const int t18 = (owner < 21) ? kT18[owner] : 0;
    return 0x13 + 4 * t18;
}

// ---- tP10-SHIPCMD-L2 THE SHIP-CONTEXT PANE (USER LAW D48 L2) -------------
// Law source: docs/re/_wip_tP10SHIPL2_F2.md F2..F7 (runtime-byte decodes of
// fn 0x156d4 msg dispatch / mode-2 arm 0x168c6 / painter 0x15218, save 49.sav).
// The vendor's right pane has FOUR modes in [win+0xb9] (0 none, 1 object
// list, 2 SHIP detail, 3 planet detail, 4 OtherItems) and a filter byte
// [win+0xba] with EXACTLY five writers, all inside the msg handler:
//   msg 0x324 (My^Items btn 804) -> 0x158c0: mode := 1
//   msg 0x325 (Other^Items 805)  -> 0x158f3: mode := 4
//   msg 0x32A (W btn 810)        -> 0x16286: filter := 0
//   msg 0x32B (S btn 811)        -> 0x15926: filter := 1
//   msg 0x32C (I btn 812)        -> 0x1594c: filter := 4
//   msg 0x32D (Z btn 813)        -> 0x15972: filter := 5
//   msg 0x1c01 row click         -> 0x15ebf arm 0x15f2e/0x15f35: a SHIP row
//     (0x32f34 high bit CLEAR) sets kind=3 + mode := 2 (THE L2 TRIGGER).
// Each filter setter is `cmp [win+0xba],K; je skip; store; repaint 0x16754`.
enum class SysPaneMode : int {
    kNone = 0,
    kObjectList = 1,   // 0x158c0 (My^Items)
    kShipDetail = 2,   // 0x15f35  (row click on a ship row)
    kPlanetDetail = 3, // 0x15f25  (row click on a planet row)
    kOtherItems = 4,   // 0x158fe  (Other^Items)
};
// The category-tab filter byte [win+0xba]. The four values are the W/S/I/Z
// buttons' measured stores; the vendor help texts (help.txt batlw/batls/
// batelse/batspec) name them Weapons / Shields / Additional Components /
// Special Components.
enum class SysGizFilter : int {
    kWeapons = 0,   // W btn 810 -> 0x16286 store 0
    kShields = 1,   // S btn 811 -> 0x15926 store 1
    kPassive = 4,   // I btn 812 -> 0x1594c store 4
    kSpecials = 5,  // Z btn 813 -> 0x15972 store 5
};
// THE INCLUDE LAW (0x16a32..0x16a6d; design record = cidx*0x6a + DS 0x7650c,
// category byte +0x32, flag word +0x33): INCLUDE iff (cat == filter AND
// PASSIVE bit clear) OR (PASSIVE bit set AND filter == 4). bit 0x80 = the
// gizmos.md §1 PASSIVE flag; help batelse names tab I "the PASSIVE items on
// your ship". CLOSURE CHECK (F5): the four tabs partition all 76 gizmos
// exactly once — 10 weapons + 6 shields + 23 passive + 37 specials = 76.
// `cat` is the GizmoCat value (== vendor design[+0x32], economy.cpp
// loadGizmos v[0]) and `flags` the vendor flag word (bit 128 = PASSIVE).
inline bool sysShipPaneIncludes(int cat, int flags, SysGizFilter filter) {
    const bool passive = (flags & 0x80) != 0;
    if (passive) return filter == SysGizFilter::kPassive;
    const int f = static_cast<int>(filter);
    // Filters 0/1/5 admit their own category only. Filter 4 admits NOTHING
    // else (0x16a58: category-equal + PASSIVE-clear falls to the 0x16a61
    // test, PASSIVE-clear -> SKIP).
    if (f == int(SysGizFilter::kWeapons) || f == int(SysGizFilter::kShields) ||
        f == int(SysGizFilter::kSpecials))
        return cat == f;
    return false;
}
// The W/S/Z/I button -> filter map (windows.txt SENDMESSAGE verbatim:
// W=810 S=811 I=812 Z=813; the dispatch tree 0x156ec..0x15735 keys on
// 0x32A/0x32B/0x32C/0x32D). -1 = not a filter button.
inline int sysGizFilterForCtl(int sendMessage) {
    switch (sendMessage) {
        case 810: return int(SysGizFilter::kWeapons);
        case 811: return int(SysGizFilter::kShields);
        case 812: return int(SysGizFilter::kPassive);
        case 813: return int(SysGizFilter::kSpecials);
        default: return -1;
    }
}
// THE ROW MODE WORD (0x32ee0 store arg ebx built at 0x1697d..0x169d9; feeds
// painter 0x15218's grey legs). Inputs: the gizmo design record (category,
// flags, per-day-use budget design[+0x42] ~ Gizmo::numUses, power cost
// design[+0x36] ~ Gizmo::power), the slot word [edi+1] (charges left today —
// the port models a slot as CHARGED unless told otherwise), and the ship's
// POWER [rec+0x88] (pership-spec.md +0x88 multi-turn budget).
//   0x1697d flags bit 0x20 CLEAR ->
//         design[+0x42] != 0 && charges == 0 -> 2  ("(depleted)", str table
//                                                    index 0, 0x153d5)
//         shipPower < design[+0x36]          -> 3  ("(insufficient power)",
//                                                    str table index 1)
//   0x169b0 flags bit 0x80 SET   -> 500 + cidx
//   0x169c6 cat == 2 (drive)     -> 600 + cidx
//   0x169d9 cat == 4 (generator) -> 700 + cidx
//   else                          -> 0   (normal row; the ONLY mode the
//                                          selection bar paints, 0x15250)
// TOGGLEABLE (bit 0x20) items take NO grey mode (0x1697d skips them).
inline int sysShipRowMode(int cat, int flags, int perDayUses,
                          int chargesLeft, int powerMinusCost, int gizmoIdx) {
    // VENDOR ORDER IS SEQUENTIAL, NOT SHORT-CIRCUIT (0x1697d..0x169e7 read
    // end-to-end: the grey stores jmp 0x169b0, and the 500/600/700 stores
    // OVERWRITE ebx — so a PASSIVE item that also reads grey takes the 500+
    // mode, and a cat-4 item takes 700 over everything. The grey modes 2/3
    // survive ONLY for cat {0,1,3,5} non-passive items.
    int mode = 0;
    if ((flags & 0x20) == 0) {
        if (perDayUses != 0 && chargesLeft == 0) mode = 2;
        else if (powerMinusCost < 0) mode = 3;
    }
    // The 500/600/700 stores OVERWRITE (ebx is re-stored, not guarded):
    // 0x169b0 passive -> 500+cidx, then 0x169c6 cat==2 -> 600+cidx (drives,
    // which are all passive, land at 600), then 0x169d9 cat==4 -> 700+cidx
    // (generators land at 700). Scanners (cat 3, all passive) and the 7
    // passive cat-5 items keep 500+cidx.
    if ((flags & 0x80) != 0) mode = 500 + gizmoIdx;
    if (cat == 2) mode = 600 + gizmoIdx;
    if (cat == 4) mode = 700 + gizmoIdx;
    return mode;
}
// THE ROW-CLICK LAW (msg 0x1c01 mode-2 arm 0x15fed, F4): a row click on a
// gizmo row resolves the ring slot via 0x32fa4, then
//   0x1603e PASSIVE (bit 0x80)      -> ret -1 (NOT selectable, no state)
//   0x16058 TOGGLEABLE (bit 0x20)   -> call 0x49e78(ship, slot) = TOGGLE,
//                                      then self-relay msg 0x1c01 (repaint)
//   else                            -> [win+0xb0]=1, [win+0xb1]=rowrec
//                                      (SELECTED-SYSTEM store); and when
//                                      NOTARGET (bit 0x40) is CLEAR the
//                                      0x16094..0x1611b leg ARMS the ship's
//                                      target-request block [ship+0x62]=1,
//                                      [ship+0x63]=rowrec, kind 5 — the L6
//                                      attack-order precondition (ported as
//                                      the armed flag; the target-click leg
//                                      is D48 L6, not this task).
enum class SysShipRowClick : int {
    kIgnored,      // PASSIVE row (0x1603e ret -1)
    kToggle,       // TOGGLEABLE row: toggle the system, repaint
    kSelect,       // select only (NOTARGET set: no target arming)
    kSelectArmed,  // select + arm awaiting-target ([ship+0x62]=1, kind 5)
};
inline SysShipRowClick sysShipRowClickOf(int flags) {
    if ((flags & 0x80) != 0) return SysShipRowClick::kIgnored;
    if ((flags & 0x20) != 0) return SysShipRowClick::kToggle;
    if ((flags & 0x40) != 0) return SysShipRowClick::kSelect;
    return SysShipRowClick::kSelectArmed;
}
// THE SHIP-DETAIL ROW LIST: the selected ship's gizmo ring (rec+0xab, stride
// 7, count [rec+0x15a] — port ShipInTransit::designSlots, 25 slots, 0xff
// empty) filtered by the include law, IN SLOT ORDER (the 0x16919..0x16a2d
// loop walks the ring forward, 0x16a00 `add edi,7`). Returns gizmo indices.
inline std::vector<int> sysShipPaneRows(const std::array<uint8_t, 25>& slots,
                                        SysGizFilter filter,
                                        const int* catOf, const int* flagsOf) {
    std::vector<int> out;
    for (uint8_t s : slots) {
        if (s == 0xff) continue;  // 0x16a2a skip-empty
        if (sysShipPaneIncludes(catOf[s], flagsOf[s], filter))
            out.push_back(int(s));
    }
    return out;
}

// OWN-ROW GATE (0x14d3a..0x14d63, capstone re-verified t9H): flag=-1 (own)
// iff race == byte[0x7458e] (current race) OR contact-fn 0x4aa84(rec) > 0.
// The contact fn is UNREAD — the port predicate Campaign::playerKnows is the
// NAMED SEAM for that branch (rows the vendor lists are own-race anyway;
// LOOP A filters owner==race before insert).
inline bool sysShipRowOwn(bool raceIsCurrent, bool contact) {
    return raceIsCurrent || contact;
}

// TEAM-BLOCK SELECTOR (0x14dbb..0x14f05, capstone-verified t9H; F20(3)):
// NOT own -> RAW unscaled blit (0x14f07/0x5caac). Own: [rec+0x88]<=0 ->
// block [0x48c33]+0x1600; else if [rec+0x8c]*4 >= [rec+0x98] AND [rec+0x8c]
// >= 5 -> T17[race]==0 -> +0x300, ==0xd -> RAW, else -> +0x600; else ->
// +0x800. WITNESS rec33 (t9G a1+a2 offline-verified: c88=1, c8c=c98=0x28,
// T17[race0]=19) selects +0x600 — matches the live 0x14e06 fallthrough.
// t9H called the block contents a RUNTIME-HEAP seam ("zero in every save");
// t9i REFUTED that: the [ds:0x48c33] family is readable from banked saves by
// the pointer law and block +0x600 is byte-identical across 30 run dirs / 602
// saves — the tables are embedded law data in ui/teamblock_law.h, and the
// blit direction screen := TABLE[src] is verified in bytes (0x5cf77 install +
// 0x5cf96 read at 0x5d1c1). Pixel witness: +0x600 reproduces 0.7579 of the
// vendor ship-row pixels at the law dest (471,320) vs 0.0427 raw, 0.9455 with
// the post-blit painters (name text, pip column) masked; the other arms score
// 0.000..0.061 (docs/re/_wip_tSYSSCR9i.md F2). Residual named seam: blocks
// are measured for the DEFAULT-RACE (race 0) corpus only.
enum class SysShipBlit { Raw, Block1600, Block800, Block300, Block600 };
inline SysShipBlit sysShipBlit(bool own, int c88, int c8c, int c98,
                               int t17) {
    if (!own) return SysShipBlit::Raw;
    if (c88 <= 0) return SysShipBlit::Block1600;
    if (c8c * 4 >= c98 && c8c >= 5) {
        if (t17 == 0) return SysShipBlit::Block300;
        if (t17 == 0xd) return SysShipBlit::Raw;
        return SysShipBlit::Block600;
    }
    return SysShipBlit::Block800;
}

// Selector arm -> the [ds:0x48c33] block OFFSET the vendor pushes to 0x5cf77
// (0x14dc8:+0x1600 / 0x14e24:+0x800 / 0x14e66:+0x300 / 0x14ecc:+0x600); Raw
// -> 0 (no install, the 0x5caac untranslated blit).
inline int sysShipBlitBlockOffset(SysShipBlit b) {
    switch (b) {
    case SysShipBlit::Block1600: return 0x1600;
    case SysShipBlit::Block800: return 0x800;
    case SysShipBlit::Block300: return 0x300;
    case SysShipBlit::Block600: return 0x600;
    case SysShipBlit::Raw: return 0;
    }
    return 0;
}

// SELECTOR ARGS for the port's single ship-row datum. The port has no
// per-ship damage/fuel state (t256c GAP-ROW-16: ShipInTransit{owner,from,
// target} is the whole model), so the selector inputs are the WITNESS record
// values — rec33 read live at the ship-arm fire (dbg-tSYSSCR9gA-a1 esi=
// 0x27ee37, fields offline-verified on its own save: [+0x88]=1, [+0x8c]=
// [+0x98]=0x28 -> the 0x14e06 fallthrough, T17[race] picks the block). These
// are the values that SELECT the +0x600 block the pixel witness fit
// (docs/re/_wip_tSYSSCR9i.md F2); a future per-ship state replaces them and
// the selector law above already covers every arm.
inline constexpr int kSysShipWitnessC88 = 1;
inline constexpr int kSysShipWitnessC8c = 0x28;
inline constexpr int kSysShipWitnessC98 = 0x28;

// T17 = byte[0x12e17 + 494*race] (F22 stride correction 57->494; F24 values
// MEASURED unanimous across 4 banked saves; r0..4 = 19,2,11,0,9 == the tPF4
// P6 smship permutation kShipShapeFile). Values 255/254/205 = non-human
// race slots (measured, uninterpreted). Out-of-domain -> -1 (never invent).
inline int sysShipT17(int race) {
    static const int kT17[21] = {19, 2, 11, 0, 9, 255, 255, 0, 0, 38, 255,
                                 254, 0, 0, 37, 1, 205, 0, 0, 0, 0};
    return (race >= 0 && race < 21) ? kT17[race] : -1;
}

// tSYSSCR-10 (docs/re/_wip_tSYSSCR10.md F1-F7): SYSTEM-VIEW HEADER OWNER
// EMBLEM (S2 CLOSED BY MEASUREMENT). Window proc fn 0x16420 msg-0x1c01 tail
// (0x165b8..0x16672, capstone + hexdump): owner loop over races 0..count
// (word[0x13b98]) skips absent races ([0x12e19+0x1ee*r]==-1) and ACCEPTS idx
// iff star owner-mask byte[star+0x14] == (1<<idx) (SOLE owner) OR
// (race-record ptr [0x12e1d+0x1ee*r] == star AND mask&(1<<idx)); NO owner ->
// NO EMBLEM (0x1663a je 0x16677). EMBLEM = call 0x53dd8(rect{474,7,632,37},
// X=0x8d=141, race, Y=3) -> record raceflag.shp (lib slot word[0x6fd84]) rec
// T17[race] (byte[0x12e17+494*race], the SAME table + lib as the row flags),
// TRANSLATED blit 0x5cf96 through TABLE[0x10..0x13] = (c-3,c-2,c-1,c) with
// c = 0x13+4*T18[race]; race 0 (T18=0, t9M census 622/622) c=0x13 ->
// IDENTITY on the glyph indices 16..19 -> RAW blit is race-0 exact. DEST =
// rect origin + (X,Y) = (474+141, 7+3) = (615,10) SCREEN (0x5d02b/0x5d034
// add [ebp+0x14]/[ebp+0x18] to the clip origin; flag records carry bbox
// L=T=0 so no bbox offset). WITNESS: dbg-tSYSSCR9gA-a1 79_crell_after.png
// raceflag rec19 identity fits (615,10) 375/375 non-transparent px EXACT,
// glyph bbox x615..629 y10..34 == 15x25 EXACT, sweep max (next 0.560 at
// +-1px) — scripts/tSYSSCR10_flagfit.py. Save check (same run 60.sav):
// Crell owner-mask 0x1 sole race 0 -> rec T17[0]=19 identity.
inline constexpr int kSysHeaderEmblemX = 474 + 141;  // 615 (0x8d offset)
inline constexpr int kSysHeaderEmblemY = 7 + 3;      // 10
// Emblem record = T17[owner] (same table as the row flags); owner < 0 (no
// owner -> no emblem) or a non-human T17 slot (255/254/205) -> -1, draw
// nothing (named seam, same rule as the row flag).
inline int sysHeaderEmblemRec(int owner) {
    if (owner < 0) return -1;
    const int r = sysShipT17(owner);
    return (r >= 0 && r < 21) ? r : -1;
}
// Header NAME ink (0x165b8 default 0xf3 WHITE, 0x16669 override
// 0x13+4*T18[owner] only when an owner was found): unowned -> 0xf3 white
// (THE NEW LAW this iteration: the port's old always-green was WRONG for
// unowned stars); owned -> game.pal[0x13 + 4*T18[owner]] (t9M ramp). T18 is
// RUN-RANDOM per t9M CLOSED-INELIGIBLE — only T18[race 0] = 0 is census-
// stable (622/622 default-scenario saves), so the port models the player-
// owned star as pal 0x13 GREEN (the tSYSSCR1-F12 fit, now DERIVED) and an
// AI-owned star's team ink is the named t9M seam (keep the census-default
// green; baking the per-race census vector is REFUTED by t9M).
inline int sysHeaderNameInk(int owner) {
    return owner < 0 ? 0xf3 : 0x13;  // 0xf3 white / 0x13 pal19 green
}


// SHIP ART RECORD = byte3 of [rec+0xa7] (0x14d7a mov + 0x14d84 sar 0x18 ->
// the 0x2fed0 recidx arg; F25 + tSYSSCR-9k F4). tSYSSCR-9k CLOSED the
// design->art question: byte3 IS the HULL SIZE CLASS, not an opaque design
// mapping (docs/re/_wip_tSYSSCR9k.md F4-F7): cap[rec+0x15a] ==
// u16_live(0x6842 + 2*byte3) holds 780/780 kind-4 rows across 5 banks and
// AI-ship names@rec+0x34 == hull-name table DAT_00078484 + hull*0x14
// ('Small','Medium','Large','Enormous') holds 360/360; every smship*.shp
// lib holds EXACTLY 4 records with monotonically growing dims (rec1 96x42,
// rec2 116x59, rec3 145x65 for smship19 — rec3 = the t9H witness blob), so
// the art domain == hull domain == 0..3. The port carries the class on
// ShipInTransit.hullClass (paint-side datum, default 3 = the witness ship
// rec33 'Escutcheon B' hull 3); out-of-domain -> -1 (never invent).
inline int sysShipArtRec(int hullClass) {
    return (hullClass >= 0 && hullClass <= 3) ? hullClass : -1;
}
// The witnessed hull class (rec33 byte3 == 3 == 'Enormous' hull-name table
// entry; cap 25 via u16@0x6842+2*3). Default ShipInTransit.hullClass.
inline constexpr int kSysShipArtRecIdx = 3;
// Ship-row art dest = the SAME centering law as the planet row (both arms
// call 0x2fed0(table, recidx=byte3[rec+0xa7], rect) — F25; witness: smship19
// rec3 content 145x65 at row 2 -> (525-54, 166+168-14) = (471,320), blob
// left edge x471 EXACT in dbg-tSYSSCR9gA-a1 79_crell_after.png (F53/F54).
inline Pt sysShipRowDest(int artW, int artH, int row) {
    return Pt{kSysRowRectX0 + sysRowCenterOff(artW),
              kSysRowRectY0 + kSysRowPitch * row + sysRowCenterOff(artH)};
}
// SHIP-COLUMN PIPS + OWNER FLAG (tSYSSCR-9j, docs/re/_wip_tSYSSCR9j.md
// F2/F5/F11/F12/F13 — R3 CLOSED BY MEASUREMENT). THE '0x11 rec' MYSTERY IS
// DEAD: 0x11 is the Y ARGUMENT of the helper 0x53e58, not a record id (the
// F20(5)/F23 'rec 0x11 not in the 12-record lib' seam was an arg-slot
// misread; byte-trace 0x53e58 prologue: arg1=[E+4]=Y, X=ecx, REC=ebx).
// LAW (all byte-verified + witness-fitted 1.000/0.824 vs
// dbg-tSYSSCR9gA-a1/79_crell_after.png):
//  OWNER FLAG (every row, ship AND planet): raceflag.shp REC = T17[race]
//    (the SAME stride-494 table as the team-block selector; race 0 -> rec
//    19, rect (0,0,14,24)), blitted RAW through helper 0x53dd8 whose ramp
//    template is IDENTITY for every race (the race arg is dead: callee
//    reads arg1's high half = a constant at both call sites, F5), at screen
//    (477, 147+84*row) — raceflag rec19 fits 375/375 = 1.000 at rows 0/1/2
//    (477,147/231/315), next candidate 0.699.
//  PIP COLUMN (ship rows only, own-row gate): shipicon.shp rec 0 (8x7,
//    indices {16,17,19} = the green-ramp glyph), pitch 5 (0x14fd5 add edi,5
//    AFTER the ecx=edi read), first pip content origin (492, 160+84*row)
//    (fit 0.824 row 2, pitch slot x=497 fit 0.000 -> COUNT 1 witnessed;
//    all other rows 0.000 = ship-row-only gate), count =
//    clamp((turn - birthTurn)/100, 0, 10) (0x4a96c idiv 0x64 clamp 0..10;
//    witnessed turn 1086 - birth 970 = 116 -> 1 pip).
//  PAINT ORDER: art -> flag -> name text -> pips (0x14f00/0x14f30/0x14f7c/
//    0x14fba ship arm; 0x14c70/0x14c97/0x14cf8 planet arm — flag BEFORE
//    text, pips LAST). Name text X CORRECTION: vendor first text column is
//    x494 (flag rect occupies 477..491; the t8 477 was band-start), y law
//    147+84*i unchanged (F13).
// Residuals (named, non-gating): the per-row desc-clip origin of the two
// helper descs [esp+0x78]/[esp+0x80] is witnessed row-invariant on ONE
// screenshot (3 rows of flags, 1 row of pips); non-race-0 flag recs use
// T17[race] (255/254/205 slots = non-human, draw nothing — out of domain).
inline constexpr int kSysShipFlagRecBase = 0;  // rec = sysShipT17(race)
inline constexpr int kSysShipFlagX = 477;      // F11 fit rows 0/1/2 exact
inline constexpr int kSysShipPipX0 = 492;      // F11 fit row 2 (ship row)
inline constexpr int kSysShipPipPitch = 5;     // 0x14fd5 add edi,5
inline constexpr int kSysShipPipCap = 10;      // 0x4a96c clamp + 0x14fdd
// count = clamp((turn - birth)/100, 0, 10) — 0x4a96c byte-verified:
// (turn[ds:0x12e10] - [rec+0x52]) idiv 100, negative -> 0, >10 -> 10.
inline int sysShipPipCount(int turn, int birthTurn) {
    const int age = turn - birthTurn;
    if (age < 0) return 0;
    const int c = age / 100;
    return c > kSysShipPipCap ? kSysShipPipCap : c;
}

// ---- tSYS2-ROTATE: the vendor HOLD law for the rotate/zoom buttons -------
// BatModeWnd msg 50/51/54/55 handlers 0x1b3ab (work/r331_disasm.txt; law
// docs/re/_wip_tSYS2ROTATE.md F2/F3/F3b). STATE DWORD wnd+0x4f2f (init 0 at
// window-init 0x1b05d): bit0 ROTATE-ACTIVE, bit1 ROTATE-DIR, bit2
// ZOOM-ACTIVE, bit3 ZOOM-DIR. THE MOTION RUNS WHILE THE BITS ARE SET: the
// interval-0 pump msg 58 (registered at window init 0x1b041 via 0x56374,
// fires every fire-loop pass) applies one step per pass at 0x1b513; the
// button release fires the one-shot msg 59 (armed by the press tail 0x1b4e6
// through the deferred queue 0x5669c) whose handler 0x1b578 CLEARS the axis
// pair unconditionally. A RIGHT-button press does NOT arm the release ->
// the latch runs continuously (help.txt batspin verbatim: "Use the right
// mouse button if you want to zoom or rotate continuously").
enum SysHold : unsigned {
    kSysHoldRotActive = 0x1,   // bit0: rotate axis active (0x1b3cc test ah,0x1)
    kSysHoldRotRight  = 0x2,   // bit1: direction (0x1b3d7 test ah,0x2)
    kSysHoldZoomActive = 0x4,  // bit2 (0x1b46c test bl,0x4)
    kSysHoldZoomIn     = 0x8,  // bit3 (0x1b474 test bl,0x8)
    kSysHoldRotMask  = 0x3,
    kSysHoldZoomMask = 0xc,
};
// Press transition table 0x1b3c7..0x1b4e1 VERBATIM: press-while-active in the
// SAME direction clears the active bit (STOP); press-while-active in the
// OPPOSITE direction flips the direction bit (motion CONTINUES); press while
// idle sets active + direction. (The old port used the cosmos dialLatch
// press/stop/flip toggle here — WRONG WINDOW: BatModeWnd is a hold, the
// cosmos dial 0x27d6f is the latch. Shared msg ids, different law.)
inline int sysHoldPress(int state, int msg) {
    switch (msg) {
        case 50:  // BATROTLEFT 0x1b3c7: act&R -> clear R; act&!R -> STOP;
                  // !act -> set act, clear R
            if (state & kSysHoldRotActive)
                return (state & kSysHoldRotRight) ? state & ~kSysHoldRotRight
                                                  : state & ~kSysHoldRotActive;
            return (state | kSysHoldRotActive) & ~kSysHoldRotRight;
        case 51:  // BATROTRIGHT 0x1b417: act&R -> STOP; act&!R -> set R;
                  // !act -> set act|R
            if (state & kSysHoldRotActive)
                return (state & kSysHoldRotRight) ? state & ~kSysHoldRotActive
                                                  : state | kSysHoldRotRight;
            return state | (kSysHoldRotActive | kSysHoldRotRight);
        case 54:  // BATZOOMIN 0x1b464: mirror of 50 on bits 2/3 (dir bit3)
            if (state & kSysHoldZoomActive)
                return (state & kSysHoldZoomIn) ? state & ~kSysHoldZoomIn
                                                : state & ~kSysHoldZoomActive;
            return (state | kSysHoldZoomActive) & ~kSysHoldZoomIn;
        case 55:  // BATZOOMOUT 0x1b4a7: mirror of 51 on bits 2/3
            if (state & kSysHoldZoomActive)
                return (state & kSysHoldZoomIn) ? state & ~kSysHoldZoomActive
                                                : state | kSysHoldZoomIn;
            return state | (kSysHoldZoomActive | kSysHoldZoomIn);
        default:
            return state;
    }
}
// Release handler 0x1b578: state &= ~mask UNCONDITIONALLY (mask 3 rotate /
// 0xc zoom — the axis value the press arm 0x1b4e6 queued with msg 0x3b).
inline int sysHoldRelease(int state, int mask) { return state & ~mask; }
// Pump step decoder 0x1b513: vendor edx = bit1 ? +2 : -2 iff bit0 set (fn
// 0x1ca00: fild edx; fmul ds:0x9f108 game-speed scalar -> yaw add 0x206a0).
// MAGNITUDE 2/pass is measured; the sign's mapping to screen rotation
// direction runs through the unmeasured systemCam camera convention (seam
// G2), so the port PRESERVES its established mapping (left held = +yaw,
// tSYSSCR-2) and takes only the magnitude from the measurement.
inline int sysHoldSpinDir(int state) {
    if (!(state & kSysHoldRotActive)) return 0;
    return (state & kSysHoldRotRight) ? -1 : +1;  // port sign (see above)
}
// Zoom step fn 0x1ce68: raw edx = bit3 ? +10 : -10 iff bit2 (0x1b536),
// clamped [-50,+50] (f32 ds:0x4e0=50.0 / 0x4e4=-50.0), then factor =
// 1 + edx*0.01 (ds:0x4e8) * speed (ds:0x9f108, init 1.0 at 0x3580f).
// tCOSPUMPSCALE-1 CLOSED THE SEAM: the speed scalar is the ONE global pump
// scale the '-'/'=' keys arm in three windows (BatModeWnd 0x1af85/0x1afb5,
// cosmos 0x275b0/0x275e4, reswin 0x479e1/0x47a1c), measured 1.0 EXACT in
// 40/40 saves with guards 0.1/10.0 and multipliers 0.8/1.25 identical in all
// three pools (scripts/tCOSPUMPSCALE_f4.py; docs/re/_wip_tCOSPUMPSCALE.md).
// Callers pass ui::pumpScale() (ui/pumpscale.h).
// The factor MULTIPLIES wnd+0x4f16 — the CAMERA-TO-PLANE DISTANCE scalar (the
// same field the tSYS2-LANES dropline plane law reads: plane = 0x4f16*0.125 +
// wnd+0x1d22), clamped to [wnd+0x4f1a .. wnd+0x4e6e] (0x1ced2..0x1cefc;
// bounds runtime-computed, named seam). BIGGER 0x4f16 = FARTHER = SMALLER
// on screen, so the port's screen-SCALE zs maps as zs *= 1/factor:
// BATZOOMIN (bit3 clear, edx=-10, factor 0.9) -> zs *= 1/0.9 (GROW);
// BATZOOMOUT (bit3 set, edx=+10, factor 1.1) -> zs *= 1/1.1. THE PER-PASS
// FACTOR IS 1+-0.1, NOT a focal factor at all (different camera, different
// law — the cosmos camera's zoom leg is an additive FOV accumulator, tCOSFOV-1;
// the old port wrongly reused its retired multiplicative kZoomStep 1.25 here).
inline double sysHoldZoomFactor(int state, double speed = 1.0) {
    if (!(state & kSysHoldZoomActive)) return 1.0;
    int edx = (state & kSysHoldZoomIn) ? +10 : -10;
    if (edx > 50) edx = 50;    // f32 ds:0x4e0 clamp (verbatim structure;
    if (edx < -50) edx = -50;  // ds:0x4e4 — inert for the +-10 step)
    return 1.0 + double(edx) * 0.01 * speed;
}

}  // namespace ascend::ui
