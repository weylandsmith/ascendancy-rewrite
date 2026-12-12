// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// t407: THE SHIPS (FLEET) LIST SCREEN LAW (D13 "ships screen is EMPTY").
// State 18 = FLEETWND (windows.txt TYPE 17, rect 7,7-632,472) + child
// STATSHIPLST (rect 7,46-632,472; ui-runtime.md §6c). Pure module (no SDL),
// the ui/statuslist.h precedent. Full working log: docs/re/_wip_t407.md F5-F8.
//
//   HEADER LAW [verified static.txt #152 "%s  (%d Ship%s, %d more allowed)",
//   byte-cited this session; the t253 vision read "Chamachies (25 Ships, 12
//   more allowed)" is the witness]. The template + plural pair are ALREADY
//   pinned byte-exact by planetwin (kFmtShips, formatShipHeader, t276) —
//   reuse, never duplicate.
//
//   ROW MEMBERSHIP LAW [port census, labelled]: rows == the campaign's live
//   ship records for the owner. The VENDOR census is every owned ship record
//   (ships.md item 3: 14 named owner-0 records == the FLEET header count
//   exactly; orbiting ships included). The rewrite's entire ship state is
//   ShipInTransit{owner,from,target} (campaign.h:120, the t256c GAP-ROW-16
//   boundary) and expansionPhase() clears arrivals (campaign.cpp:1511) — the
//   model has NO idle-fleet state, so the honest port census is the transit
//   set and an empty list on a quiet turn is the HONEST ZERO, not a stub.
//   NAMED SEAM: vendor orbit rows (#143 "Orbiting %s" leg, fn 0x50d12 case
//   kind-1) cannot be emitted without per-ship orbit state.
//
//   LOCATION LAW [verified fn 0x50d12 disasm, work/r331_disasm.txt; the
//   static #143 getter site 0x50dc5 pins the function identity]:
//     orderKind 1 (orbit): #143 "Orbiting %s" (planet name [rec+0x24]).
//     orderKind 2 (lane):  #146 "In Starlane to %s System\nETA - %d Day%s"
//       with the destination SYSTEM name visibility-gated at [star+0x17]
//       (0x51010..0x5102d, the OQ-026 twin byte) and the plural pair
//       getter(28)""/getter(29)"s" by cmp n,1 (0x51030..0x51041 — the SAME
//       pair t402 cited for the #139 days line).
//     The vendor ETA = round(remaining/speed)+1 (0x50fd4..0x51007, speed =
//     dist/const clamped >=1.0, 0x50e6d..0x50fac) — needs per-ship pos/speed
//     the port does NOT carry (t256c). PORT DEFAULT: ETA 1 day, labelled;
//     the port's transit resolves at the next boundary.
//
//   ROW NAME: the vendor shows the DESIGN name (design screen
//   `Chamachies "Sparrowhawk"`, ui-runtime.md §6c). rec+0x34 is the HULL
//   CLASS word (t379 death witness: 'Medium' at +0x34), NOT the row name —
//   the STATE queue row's "(word 26 law)" is WRONG (#26 == "Selected
//   System", measured). The port has no design model: name = the planitem
//   hull row the campaign actually spends ("Ship", itemId law) [labelled
//   PORT DEFAULT; seam: designRec name ptr, ships.md:191].
//
//   GEOMETRY [MEASURED this session on work/screens/t253/fleet_open_game.png,
//   640x480 NATIVE — numpy colour-band census + native-vision read (D13
//   policy); corroborates the t253 dossier "pages 4 rows for 25 ships via the
//   right-rail scroll pair", arrow glyph CENTRES (620,63)/(620,453)]:
//     rows top y 52, PITCH 106 +- 1 (blue-sphere column bands (52,148)
//     (159,254)(264,360)(370,466)), FOUR visible rows; columns: ship render
//     x~10..150 | NAME green x159 | chevrons x270..323 | spheres x358..382 |
//     LOCATION x389..~500 | arrow boxes x606..635. Arrow BOX extents around
//     the cited centres are [measured-approximate] and named as such.
//     Hit precedence mirrors t405: arrows -> scroll column (inert) -> rows
//     (rows own x 7..605 only).
//   CHROME: honestly-vector is DECISIVE — t391 proved NO 18*.shp exists among
//   the 165 data .shp files and no SHAPEFILE names one (ui-runtime.md t391).

#include <string>
#include <vector>

#include "game/campaign.h"
#include "ui/layout.h"

namespace ascend::ui {

// One row = one ship record. tSHIP-ORBIT: the vendor's census (fn 0x40ec0,
// 0x40f0c..0x40f2a) walks EVERY ship record and gates ONLY on
// owner != 0xffff — NO kind filter — so ORBITING ships (kind 3) are rows
// too, and the LOCATION law fn 0x50d12 kind-1 leg (0x50dc5, static #143)
// renders them "Orbiting %s". Port: transit rows index Campaign::fleet()
// (kind-4/5 analogs) and orbit rows index Campaign::orbiters().
struct FleetRowKey {
    int fleetIndex = -1;
    // >= 0: index into Campaign::orbiters() (kind-3 analog, kind-1 LOCATION
    // leg). -1: index into Campaign::fleet() (transit, kind-2 LOCATION leg).
    int orbitIndex = -1;
};

// Membership law: every live ship of `owner`, array order (the vendor sort
// law is UNKNOWN — ships.md correction 2 — so array order is the labelled
// port default, same posture as the t402 planets order seam). tSHIP-ORBIT:
// transit records FIRST then orbiting records, both owner-filtered — the
// census is kind-agnostic (0x40f0c owner gate only), so dropping the
// orbiters undercounted the header and hid built ships from the screen.
std::vector<FleetRowKey> fleetRows(const ascend::game::Campaign& camp,
                                   int owner);

// The 4-row scroll window (kFleetVisibleRows) over `all` given scroll step
// (clamped 0..max(0, size-4); empty list -> empty).
std::vector<FleetRowKey> fleetWindow(const std::vector<FleetRowKey>& all,
                                     int scroll);

// The vendor #152 header, joined through planetwin's pinned formatShipHeader.
// ships == all.size() (the census), moreAllowed == fleetAllowedFor().
std::string fleetHeaderText(const ascend::game::Campaign& camp, int owner,
                            const std::string& ownerName, int ships);

// Allowance [inferred DEFAULT, n=2 witnesses — _wip_t407 F7: (25,12)@36
// sole-systems and (14,13)@26 both fit total == systems + 1; help shipdes
// states proportionality, not the coefficient]. max(0, systems+1 - ships).
// Strict-close: this is a labelled default, it CLOSES nothing.
int fleetAllowedFor(const ascend::game::Campaign& camp, int owner, int ships);

// The row name (labelled port default: the planitem hull row "Ship"; seam
// named in the header block). Never empty: falls back to "Ship".
std::string fleetShipName(const ascend::game::Campaign& camp);

// The LOCATION string for one transit row: #146 shape with the destination
// star name and the port ETA default (1). Multi-line: the returned string
// carries the REAL newlines the vendor file spells "\n" (loader-interprets
// law, planets-ui.md #149/#150 note). `starName` is passed in (not looked up)
// so the module stays testable without a galaxy.
std::string fleetLaneLocation(const std::string& starName, int etaDays);
// The #143 orbit shape (emitted only if some future model has orbit state;
// pinned as a law for the seam).
std::string fleetOrbitLocation(const std::string& planetName);

// ---- geometry (measured; see header block) --------------------------------
inline constexpr int kFleetVisibleRows = 4;   // t253 dossier + sphere bands
inline constexpr int kFleetRowPitch = 106;    // MEASURED 106 +- 1
inline constexpr int kFleetRowsTop = 52;      // MEASURED (interior 46 + 6)
// Arrow boxes: x-extent MEASURED (blue-pixel bands x 606..635); y-extents
// [approx] around the t253-measured glyph centres (620,63)/(620,453).
inline constexpr Rect kFleetArrowUp{606, 48, 635, 80};
inline constexpr Rect kFleetArrowDown{606, 438, 635, 470};
// Scroll column between the boxes: inert (t405 law shape).
inline constexpr Rect kFleetScrollCol{606, 48, 635, 470};
// Rows own the table left of the scroll column.
inline constexpr int kFleetRowsRight = 605;

// ---- t434 SELECTION/INK LAW [verified fn 0x50d12 pushes] -----------------
// The vendor paints the row NAME (and its ship render, 0x50d28..0x50d86)
// with game.pal[raceColourByte*4 + 0x13] UNSELECTED, and OVERRIDES the
// colour to 0xf3 == pal[243] (white) when the row is selected:
//   0x50d50..0x50d77  eax = BYTE_HI(race row 0x12e18+2 + spec*494);
//                     idx = eax*4 + 0x13 -> [esp+0x154] (the blit colour)
//   0x50d7e..0x50d8d  test edi,edi; je keep;  mov [esp+0x154], 0xf3
// The same law governs the planets-list row text (t427 F6: WHITE selected,
// GREEN unselected) — MEASURED a second time here on
// work/screens/t253/fleet_open_game.png: row 1 name band 48 px
// (255,255,255), rows 0/2/3 (0,170,82) = pal[0*4+0x13] through the DOSBox
// conversion (kIntroRaceBytes[19]==0; t253's Chamachies witness).
// There is NO marker glyph and NO row frame in the vendor shot (the t407
// navy frame + green bar were port inventions; deleted t434).
inline constexpr int fleetRowPalIndex(bool selected, int raceColourByte) {
    return selected ? 0xf3 : ((raceColourByte & 0xff) * 4 + 0x13);
}

// ---- t434b ROW-ART LAW [MEASURED live 2026-11-20, blit stop 0x50d49,
// run work/r1/dbg-t434b2-a1-20261120-034958; full log docs/re/_wip_t434b.md]
// The vendor blits the per-ship render: FUN_0001fc34(cache 0x9f10c, slot
// WORD ds:0x895c2 == 14) -> payload BYTE-IDENTICAL (16 KB dump vs all 208
// libs, unique match) to DATA\SMSHIP<race>.SHP — the PLAYER race's ship lib
// (t434 F3 slot-name witness and the content match AGREE; identity is now
// MEASURED, not inferred). Selector = BYTE_HI([ship+0xa7]) (ship class);
// live witness value 1 -> dir entry p2+8+8*1 -> record @+0x49f, dims (49,15)
// @rec+0x10, hotspot i32x2 (-46,-26) @rec+8/+0xc.
// ORIGIN LAW (E6, work/combat_decomp/5caac.c:58-64, live numbers):
//   x = arg_x(0x41=65) + dest_struct[+4](8) + s32[rec+8]   (the record's L)
//   y = arg_y(0x32=50) + dest_struct[+8](47) + s32[rec+0xc] (the record's T)
// The two terms the caller supplies are therefore a FIXED ANCHOR
// (65+8, 50+47) and the PER-RECORD signed bbox corner. tFLEETROW-1
// (docs/re/_wip_tFLEETROW1.md F2) makes that split explicit, because the
// constants t434b banked were the ANCHOR PLUS THE CLASS-1 L/T folded
// together: 65+8+(-46) = 27 and 50+47+(-26) = 71 = rowTop+19. Those are the
// MEASURED class-1 origin (t253 witness: rows 0/1/2 ink x27..121,
// y rowTop+19..+60 == the class-1 record's bbox-diff extent 96x42 at the
// class-1 origin), NOT a law for every class — the per-record L/T differ by
// hull class in EVERY smship lib (scripts/tFLEETROW1_dims.py, all 21 libs:
// L -25..-78, T -6..-55), so a per-class record index drawn at the folded
// 27/19 origin puts every non-class-1 hull at the class-1 top-left.
inline constexpr int kFleetArtAnchorX = 73;  // 0x41 + dest_struct[+4] (8)
inline constexpr int kFleetArtAnchorDy = 45;  // 0x32 + dest_struct[+8] (47)
                                              // - kFleetRowsTop (52)
// The MEASURED class-1 origin, kept as the derivation witness (anchor +
// smship19 rec1 L/T): 73 + (-46) = 27, rowTop + 45 + (-26) = rowTop + 19.
inline constexpr int kFleetArtX = 27;
inline constexpr int kFleetArtDy = 19;

// tFLEETROW-1 ROW-ART RECORD INDEX LAW [MEASURED — the residue R1 of
// tORBIT-CELL-C is CLOSED by re-reading the drawer t434/t434b had already
// located; the STATE.md note "the fleet-window drawer has NOT been located"
// was stale]. fn 0x50d12 (the FLEET row painter; identity pinned by static
// #143's only arg-0x8f site at 0x50dc5), art arm 0x50d39..0x50d49:
//   push 0x32 (y) ; edx = [esi+0xa7] ; push 0x41 (x) ; sar edx,0x18 ;
//   push edx (RECORD INDEX) ; push payload ; push struct ; call 0x5caac
// so the record index pushed into the player-race smship lib IS BYTE3 of the
// ship record's design pointer == the HULL CLASS. (t434 F5's "record 0x41=65
// cannot exist in a 4-record lib" was an X-coordinate misread, corrected by
// t434b F4; 0x5caac's decompile confirms param_3 indexes the payload
// direction table, not a record count.) The same quantity tORBIT-CELL-C C1
// measured as BYTE[rec+0xaa]: +0xaa == byte3(u32[rec+0xa7]) on 21626/21626
// live records (docs/re/_wip_tORBITCELLC.md C1), whose observed domain is
// {1,2,3} with AI records 9811/9811 class 1 and human records spanning
// 1/2/3 (5643/627/5445). The lib is the VIEWER's own race lib for every row
// (slot global WORD ds:0x895c2, no owner index — the fleet window is a
// per-race list, census fn 0x40ec0 takes the race byte; payload content
// byte-identical to smship19.shp, t434b F6), so unlike the orbital arm
// (0x3c936 WORD[ds:0x6fd60+2*OWNER], tSYS2-SHIPART) there is NO owner keying
// here. Every smship lib holds EXACTLY 4 records, so the class domain 0..3 IS
// the record domain; the clamp is defensive (class 0 is unwitnessed on live
// records, tORBIT-CELL-C R3, but it is a real record in all 21 libs).
inline int fleetRowArtRecord(int hullClass) {
    return hullClass < 0 ? 0 : (hullClass > 3 ? 3 : hullClass);
}

// tFLEETROW-2-CLIP ROW-ART CLIP RECT [MEASURED + user-witnessed; law
// docs/re/_wip_tFLEETROW2.md F1/F2/F3]. The t434b live stop dumped the blit's
// dest struct verbatim (work/r1/dbg-t434b2-a1-20261120-034958/
// MEM_ARTSSHIPS#1_002E8974.BIN, 6 int32s:
// [pixptr, 8, 47, 603, 152, 625]); FUN_0005caac's prologue
// (work/combat_decomp/5caac.c:33-49) reads params [1]/[2] as CLIP x0/y0
// (clamped >=0) and [3]/[4] as x1/y1 (clamped to the surface dims), and the
// row walk stops at `clipY1 < rowY` (5caac.c:105) — INCLUSIVE bounds, so the
// band is 8..603 x 47..152 == 596x106 px, height EXACTLY the t253-measured
// row pitch kFleetRowPitch (bands tile with no seam). Row i therefore clips
// to y [47+106i, 152+106i] (per-row shift INFERRED from pitch == height; the
// one live witness is row 0). Independently CONFIRMED by user screenshots of
// the original game (Large + Enormous hulls flush at guest x 8.2 with a
// straight vertical cut at the frame's inner edge x=7.5; zero art pixels
// left of the frame) — F2. The composed origin (anchor 73 + record L/T) puts
// class-2 art at x 7 and class-3 at x -4 (race 19), so the vendor TRIMS the
// overhang at x=8; the port must do the same (do NOT clamp/shift the origin —
// that mis-positions every class). Bite census over all 21 smship libs:
// scripts/tFLEETROW2_clipbite.py (class 0 clipped in 0/21, class 1 in 3/21,
// class 2 in 9/21, class 3 in 20/21; top edge clipped down to y 41 < 47 in
// the worst class-3 libs).
inline constexpr int kFleetArtClipX0 = 8;     // dest_struct[+4]
inline constexpr int kFleetArtClipY0 = 47;    // dest_struct[+8]
inline constexpr int kFleetArtClipX1 = 603;   // dest_struct[+12]
inline constexpr int kFleetArtClipY1 = 152;   // dest_struct[+16] (row 0)
// Inclusive-rect helper; SDL takes (x,y,w,h) with an inclusive extent, so
// w = X1-X0+1 = 596, h = Y1-Y0+1 = 106 == kFleetRowPitch.
inline Rect fleetRowArtClip(int row) {
    const int dy = row * kFleetRowPitch;
    return Rect{kFleetArtClipX0, kFleetArtClipY0 + dy, kFleetArtClipX1,
                kFleetArtClipY1 + dy};
}

enum class FleetHit { None, ArrowUp, ArrowDown, Row };
struct FleetHitResult {
    FleetHit kind = FleetHit::None;
    int row = -1;  // visible-row index (0..kFleetVisibleRows-1) for Row
};
FleetHitResult fleetHitFor(Pt p, int topY);

}  // namespace ascend::ui
