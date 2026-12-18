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

#include <algorithm>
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
// tFLEETLIST-R9 F5: the vendor's ROW BAND (what hover/hit-testing walks)
// starts at [w+0x8d9] = [w+0xc]+1 = 47 (fn_0x33058 0x3319c/0x331ad/0x331b0),
// NOT at the text-ink top. Bands tile contiguously [47,152][153,258]
// [259,364][365,470] (0x3321a bottom = top+pitch-1, 0x33242/0x3324e walk);
// pixel-confirmed on work/screens/t253/fleet_open_game.png: the black row
// field is exactly y[47,471] (x 8..603) and NAME ink tops 52/158/264/370 =
// bandTop+5. HIT/HOVER tests must use this constant (the old kFleetRowsTop=52
// made y 47..51 dead and shifted every row boundary by 5: vendor y=153 is
// row 1, the old port said row 0).
inline constexpr int kFleetRowBandTop = 47;   // MEASURED (0x331b0 + t253 px)
inline constexpr int kFleetRowsTop = 52;      // MEASURED text-ink top (t407
                                              // dossier; bandTop+5) — the
                                              // PAINT origin only, never the
                                              // hit top (tFLEETLIST-R9 F5)
// ---- tFLEETLIST-R8 THE GUTTER IS ONE SPLIT STEP COLUMN (no arrow boxes) ---
// docs/re/_wip_tFLEETLISTR8.md F1/F2. The old "two arrow boxes with an inert
// trough between them" shape is REFUTED: the art at x 606..635 is the
// scrollbar painter's decoration (fn_0x32af8 shapes 0x96/0x98 at
// 0x32b86/0x32bb5), and the PRESS road splits the whole gutter on the trough
// MIDPOINT, not on glyph boxes:
//   fn_0x33320 0x33331/0x3333e  edx = [w+0x10] - [w+0xbf];  cmp edx, X;
//                                jbe 0x333b4            -> gutter is X >= 604
//     ([w+0xbf] = 28 MEASURED live on STATSHIPLST, ships.md S43; the window
//      interior right edge [w+0x10] = 632)
//   0x333c1..0x333d2             mid = [w+0xc] + ([w+0x14]-[w+0xc])/2 = 46+426/2 = 259
//   0x333da                      cmp mid, Y; jbe 0x333fb -> Y >= 259 steps DOWN
//                                                          Y <= 258 steps UP
// Rows therefore own the table up to 603 (agrees with the row band's own right
// edge [w+0x8dd] = [w+0x10]-1-[w+0xbf] = 603, 0x32cd4/0x32cdf).
inline constexpr int kFleetGutterX0 = 604;   // 0x3333e: 632 - [w+0xbf](28)
inline constexpr int kFleetGutterMidY = 259; // 0x332c9: 46 + (472-46)/2
// Rows own the table left of the gutter (0x32cd4/0x32cdf).
inline constexpr int kFleetRowsRight = 603;
// The STATSHIPLST interior rect (windows.txt 7,46..632,472) — the msg-6
// mouse-LEAVE gate 0x32730..0x3274e and the msg 4/5 in-rect gate.
inline constexpr int kFleetListX0 = 7, kFleetListX1 = 632;
inline constexpr int kFleetListY0 = 46, kFleetListY1 = 472;
// PRESENTATION ONLY (tFLEETLIST-R8): the scrollbar's arrow GLYPH bands drawn
// by fn_0x32af8 shapes 0x96/0x98 (0x32b86/0x32bb5). They are decoration — the
// press road never tests them (0x3333e/0x333da split on x>=604 and y>=259).
inline constexpr Rect kFleetArrowGlyphUp{606, 48, 635, 80};
inline constexpr Rect kFleetArrowGlyphDown{606, 438, 635, 470};

// ---- tFLEETLIST-R8 GUTTER HOLD-REPEAT STATE MACHINE ----------------------
// docs/re/_wip_tFLEETLISTR8.md F2/F3/F7/F8. The vendor arms a REPEATING timer
// at press and tears it down on release:
//   TRIGGER  fn_0x33320 0x333b4 (gutter arm, gate [w+0xb3]==-1 — MEASURED -1
//            on the live STATSHIPLST, ships.md S43) -> self-send msg 0x191
//            (upper half, 0x333de) / 0x192 (lower half, 0x333fb), plus
//   PREDICATE/ARM fn_0x56374(core,[w+0x41],0x1e) at 0x333f2 (up) and 0x3340f
//            (down) — BOTH push 0x1e, so the start period is 30 ticks for
//            EITHER button. The `cmp eax,5 / mov ebx,2` at 0x3342f..0x33434
//            feeds the OTHER call (fn_0x5669c at 0x3344a, the msg-0x193
//            input-change subscription: ebx -> [entry+0x4614], tested by pump
//            fn_0x56798 at 0x56826 against the button-change flags), so the
//            button picks WHICH RELEASE CANCELS — never the rate. The flow
//            map's "repeat rate differs by button" reading is REFUTED.
//   RESOLVER each fire re-reads its own slot (fn_0x5649c at 0x327be) and
//            stores back max(floor(2p/3)-1, 0): 0x327ca `lea edx,[eax*2]`,
//            `mov ebx,3`, `idiv ebx`, 0x327dd `lea edx,[eax-1]`, sign clamp
//            0x327e0/0x327e4, store via fn_0x564d8 at 0x327f5.
//   PUMP     fn_0x5669c's pump fn_0x56798 re-arms by ADDING THE CURRENT period
//            (0x56638/0x5663b `add [e+0x12],[e+0xe]`), so the shortening lands
//            on the NEXT gap: 30, 19, 11, 6, 3, 1, 0, 0... ticks. A period of
//            0 NEVER stops (0x5666c `cmp tick,[e+0x12]; jb skip` is never
//            taken), so it fires every pump pass until release.
//   STOP     msg 0x193 arm 0x32786 clears the subscription (fn_0x56730 at
//            0x56768) AND the window's timer slots (fn_0x56434, cx=-1 = any
//            msg, 0x5646c); MOUSE LEAVE (msg 6 arm 0x326d6, 0x32705/0x3270b)
//            does the same teardown and clears the latch [w+0x8e5].
// TICK RATE 94.7 +-0.3 ticks/s is banked (docs/re/research.md TICK LAW), so
// period 30 = ~317 ms. The installer's period gate 0x563a5 zeroes the period
// only when [core+0x48a6] == -1 or [core+0x48aa] == -1; MEASURED 0/0 in 20/20
// banked saves (work/r1/playcap/save/41..60.sav, core object at guest linear
// 0x242000+0x7a35c, mapping validated by the init canary [core+0x4736] = the
// -1 ring fill written at 0x544d8) — normal play keeps the 30-tick period.
// PORT SHAPE: one slot (the vendor's per-button subscription would run two
// timers if BOTH buttons were held; a single press/release pair is 1:1) on the
// port's own ~16 ms paint cadence. The ramp SHAPE is the cited law; the floor
// is this loop's rate — named, not hidden. periodTicks == -1 is the DISARMED
// sentinel, deliberately distinct from the vendor's firing period of 0.
struct FleetRepeat {
    bool armed = false;
    int dir = 0;         // -1 up (msg 0x191), +1 down (msg 0x192)
    int button = 0;      // 1 left, 2 right — the fn_0x5669c ebx mask
    int periodTicks = -1;  // -1 = DISARMED (distinct from the firing period 0)
    unsigned long long dueMs = 0;
};

// The installed start period: `push 0x1e` at BOTH 0x333f2 (up) and 0x3340f
// (down) — button-independent (refutes the flow-map R7 rate claim).
inline constexpr int kFleetRepeatStartTicks = 30;

// The vendor's ramp: max(floor(2p/3)-1, 0) (0x327ca..0x327e4).
inline int fleetNextRepeatTicks(int p) {
    const int n = p * 2 / 3 - 1;
    return n < 0 ? 0 : n;
}

// ticks -> ms at 94.7 ticks/s (docs/re/research.md TICK LAW): 30 -> 316,
// 19 -> 200, 11 -> 116, 6 -> 63, 3 -> 31, 1 -> 10, 0 -> 0.
inline unsigned long long fleetRepeatPeriodMs(int ticks) {
    return (static_cast<unsigned long long>(ticks) * 10000ULL) / 947ULL;
}

inline void fleetRepeatArm(FleetRepeat& r, int dir, int button,
                           unsigned long long nowMs) {
    r.armed = true;
    r.dir = dir;
    r.button = button;
    r.periodTicks = kFleetRepeatStartTicks;
    r.dueMs = nowMs + fleetRepeatPeriodMs(r.periodTicks);
}

// button == 0 means "any" (the mouse-leave teardown 0x326d6).
inline void fleetRepeatCancel(FleetRepeat& r, int button) {
    if (r.armed && (button == 0 || button == r.button)) {
        r.armed = false;
        r.dir = 0;
        r.button = 0;
        r.periodTicks = -1;
        r.dueMs = 0;
    }
}

// True when a step is due; advances the slot the way the pump does — the
// period is rewritten FIRST, then the due time advances by the NEW period
// (0x5663b `add [e+0x12],[e+0xe]`). A period of 0 leaves dueMs put, so every
// pass fires (0x5666c is never taken).
inline bool fleetRepeatFire(FleetRepeat& r, unsigned long long nowMs) {
    if (!r.armed) return false;
    if (nowMs < r.dueMs) return false;
    r.periodTicks = fleetNextRepeatTicks(r.periodTicks);
    r.dueMs += fleetRepeatPeriodMs(r.periodTicks);
    return true;
}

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

// ---- tFLEETMAP THE WHITE ROW IS THE HOVER ROW, NOT A SELECTION ------------
// [MEASURED; docs/re/flowmap-fleetlist.md F1]. The vendor's list record has
// TWO words where the port kept one: the dword at +0x8cd is scroll offset
// (LOW word) + HOVER ROW (HIGH word). Evidence:
//   [w+0x8cf] (hover) is written ONLY by the msg-8 MOUSE-MOVE road —
//     0x3326a `mov word [esi+0x8cf],di` (di = the row under the cursor,
//     computed by the band walk 0x3319c..0x33254) and 0x33132 := 0xffff
//     (cursor outside the row band), plus 0xffff clears at init 0x325d5, on
//     MOUSE LEAVE msg 6 (0x326fa) and by the scroll setter (0x32f8f).
//   the PAINT loop reads both: 0x32a48 `di = word [w+0x8cd]` is the FIRST
//     VISIBLE ROW (the loop runs di .. [w+0x8c7]-1) and 0x32a81..0x32a9c
//     passes the painter `ecx = (di == word [w+0x8cf]) ? -1 : 0` — the
//     FLEET painter 0x50d10 turns that flag into white ink
//     (0x50d7e `test edi,edi; je 0x50d91; mov [esp+0x154],0xf3`, the t434
//     0xf3 law). So the highlighted row FOLLOWS THE MOUSE.
//   the CLICK roads forward the HOVER word, not a selection: fn_0x33320
//     0x3337c `mov ecx,[esi+0x8cd]; sar ecx,0x10` with the 0x3334d
//     `cmp ecx,-1; je 0x3344f` gate — "post nothing when the cursor is not
//     over a row", NOT "nothing is selected".
// The port's persistent `fleetSel` therefore drives PAINT on the wrong word;
// the hover value below is the vendor's [w+0x8cf]. A click implies a hover
// over the same row (msg 8 moves arrive from the pump before the click,
// fn_0x56890 is gated on the moved flag [ds:0x484e8]), so the click paths
// agree in practice; they diverge when the cursor rests on a DIFFERENT row
// than the last click (flowmap R5).
inline int fleetHoverRow(Pt p, int topY, int scroll, int rowCount) {
    const auto h = fleetHitFor(p, topY);
    if (h.kind != FleetHit::Row) return -1;  // 0x33132 / 0x326fa clear
    const int maxScroll = std::max(0, rowCount - kFleetVisibleRows);
    const int absolute = std::clamp(scroll, 0, maxScroll) + h.row;
    // 0x331b6/0x331d8 bound the hover row by the row count [w+0x8c7].
    return absolute < rowCount ? absolute : -1;
}

// ---- tFLEETROWCLICK ROW-CLICK KIND DISPATCH [MEASURED] --------------------
// docs/re/_wip_tFLEETROWCLICK.md F1..F6. The vendor's FLEETWND msg-0x1c01
// handler (fn 0x51cc4, 0x51f3b..0x5207e) resolves the clicked row's SHIP
// RECORD through the STATSHIPLST row array ([FLEETWND_rec+0xab] ->
// fn_0x32fa4 -> [rec + idx*8 + 0xc7]) and dispatches on the record's KIND
// BYTE [item+0x58] (0x52059 `dec al; cmp al,4; ja ret` -> domain 1..5, jump
// table at static 0x3d100 / runtime 0x211100 in save 41 of
// work/r1/t299-leg-20261104-195933, MEASURED {P0+0x51fb5 x3, P0+0x51ff6,
// P0+0x52037}):
//   kind 1/2/3 -> 0x51fb5 DAT_00043508 := [item+0x59] (the PARENT PLANET
//                 record) + ring-A code 1 param 17 = SET-STATE 17 (planet)
//   kind 4     -> 0x51ff6 DAT_00043504 := [item+0x59] (the STAR record)
//                 + ring-A code 1 param 16 = SET-STATE 16 (system view)
//   kind 5     -> 0x52037 ring-A CODE 3 with param 0 and NO datum
// The ring-A consumer is the shadow-copy resolver fn_0x55df4; its code table
// is RELOCATED (the file bytes at 0x41220 are garbage; the runtime operand at
// 0x55e86 is a guest-linear disp32 — 0x215220 in that same save, so a blob
// offset = operand - P0 + B). Resolved from the save by
// scripts/tFLEETROWCLICK_ring3.py: code 1 -> 0x55e8e SET-STATE(param), code 3
// -> 0x55ead `mov edx,-1; call 0x57020` = POP-STATE (fn_0x57020 pops the
// 16-deep history ring at core+0x4736 and SET-STATEs the POPPED id; depth 0
// returns 0 at 0x5702f WITHOUT touching state). SO KIND 5 OPENS NO SCREEN —
// it backs out one level. Ring code 2 (0x55ebe) is a DAT_000660c clear, not a
// screen either.
// Port mapping of the kind byte onto the port's ship record (the same
// orbitStar/orderTarget split tSHIP-ORBIT banked): orbiters_ entry = kind-3
// analog; a fleet_ record with orderTarget < 0 is IN SYSTEM (the HOLD-law
// state, kind-4 analog — shipLeaveOrbit sets target = from); a fleet_ record
// with orderTarget >= 0 is IN TRANSIT (kind-5 analog, the fn_0x22243 store).
enum class FleetRowAction { PlanetView, SystemView, PopScreen };
FleetRowAction fleetRowKindAction(const ascend::game::ShipInTransit& ship);

// The DATUM the resolver stores alongside the state push: 0x51fb5 stores
// DAT_00043508 := [item+0x59] (the parent PLANET record) and 0x51ff6 stores
// DAT_00043504 := [item+0x59] (the STAR record) — the SAME offset +0x59, whose
// CONTENT is kind-dependent (tGATEOWNER F2: kind-3 datums hold planet names at
// datum+0x18, kind-4 datums are star records per ships.md S76 W1.3). The port's
// analogue of [item+0x59]: for an orbiting record the parent is the star whose
// colonised world it orbits (orbitStar — the port models one colonised world
// per star, t406), for an in-system record the star it sits in (`target`, which
// shipLeaveOrbit sets to `from`). Kind 5 stores NO datum (0x52037 posts code 3
// with ebx=0/ecx=0), so this returns -1 for it.
inline int fleetRowDatumStar(const ascend::game::ShipInTransit& ship) {
    switch (fleetRowKindAction(ship)) {
    case FleetRowAction::PlanetView: return ship.orbitStar;
    case FleetRowAction::SystemView: return ship.target;
    case FleetRowAction::PopScreen:  return -1;  // 0x52037: no datum
    }
    return -1;
}

// ---- tMSG45GESTURE THE msg-5 GESTURE IS THE RIGHT-BUTTON PRESS EDGE -------
// [MEASURED offline; docs/re/_wip_tMSG45GESTURE.md F1..F6]. The frame pump
// fn_0x54650 posts msg 5 at 0x54b23 gated on [ds:0x484e0]==-1 AND
// [ds:0x484d4]!=0 AND [core+0x24da4]==-1. Those words are now NAMED:
// fn_0x650ec (0x65128..0x65198) samples the button byte at guest 0x4f0 —
// bit0 -> [0xa20f8] -> [ds:0x484d0] LEFT state, bit1 -> [0xa2120] ->
// [ds:0x484d4] RIGHT state; fn_0x2a744 0x2a7db/0x2a7e1 and the event arm
// fn_0x2a838 0x2a8ee/0x2a8f3 set the -1 changed-flags [0x484dc]/[0x484e0]
// when a state word CHANGES. So msg 5 fires ONCE per right-button PRESS EDGE
// (changed AND new state down; a release fails the 0x54af9 state test), and
// msg 4 is the LEFT-HELD repeat (state test only, 0x549d1). The port's input
// layer produces SDL_MOUSEBUTTONDOWN+SDL_BUTTON_RIGHT, so the gesture is
// reproducible and the msg-5 leg 0x51f5d ports (D46 chain TRIGGER 0x54b23 ->
// fn_0x32664 0x328e0 joint 4/5 arm -> in-rect 0x32730 -> fn_0x33320 ->
// PREDICATE 0x51f54 cmp ecx,5 -> RESOLVER 0x51f5d open SHIPDESSCREEN bound
// to the SELECTED row's record + SET-STATE 8).
// WHAT THE msg-4/5 JOINT ARM DOES PER HIT-ZONE (fn_0x33320, msg-family
// independent per tFLEETROWCLICK F4):
//   row body (X < [w+0x10]-[w+0xbf] = 604; port rows 7..kFleetRowsRight):
//     0x3334d requires a row SELECTED ([rec+0x8cd]>>16 != -1). Selected +
//     msg 5 -> 0x51f5d OPEN DESIGN on the SELECTED row (not the clicked row:
//     fn_0x33320 forwards [rec+0x8cd], the selection). Selected + msg 4 ->
//     the kind dispatch (already ported). NO selection -> NOTHING (0x3334d
//     returns; 0x3344f).
//   gutter (X >= 604, [rec+0xb3]==-1): 0x333b4 pager self-send 0x191/0x192 by
//     the click's vertical midpoint — the SAME pager the left press drives,
//     so a RIGHT press on the arrows pages too.
//   outside the STATSHIPLST rect: the generic button handler fn_0x336b4
//     (no DAT stores per t321 F1) — the port keeps its testimony-backed
//     DESELECT fallback there (t407; the witness was the system view, a
//     different window, so the in-rect measured law does not contradict it).
enum class FleetRightPress { None, PageUp, PageDown, OpenDesign, Deselect };
inline FleetRightPress fleetRightPressAction(FleetHitResult h,
                                             bool hasHover) {
    if (h.kind == FleetHit::ArrowUp) return FleetRightPress::PageUp;
    if (h.kind == FleetHit::ArrowDown) return FleetRightPress::PageDown;
    if (h.kind == FleetHit::Row)
        // tFLEETMAP F1/F5 CORRECTION: fn_0x33320 forwards [w+0x8cd]>>16 —
        // the HOVER word, not a persistent selection — and the 0x3334d gate
        // `cmp ecx,-1; je 0x3344f` is "cursor not over a row -> post
        // nothing". A right press therefore opens the design of the row
        // UNDER THE CURSOR; with the cursor off any row it does NOTHING.
        return hasHover ? FleetRightPress::OpenDesign
                        : FleetRightPress::None;
    return FleetRightPress::Deselect;  // outside the list rect (fallback)
}

// The star anchor for the design SUBJECT when the msg-5 leg binds a row's
// ship record (0x51f5d fn_0x4da1c stores the record at [win+0xab]). The
// vendor binds the RECORD; the port's design screen binds by star
// (designShipStar -> designOrbiterIdx, the tPLN2-5 named seam), so the
// port's analogue of the bind is the row's star: orbitStar for a kind-3
// orbiting record, `target` for a kind-4 in-system record (leave-orbit sets
// target = from), and the destination star for a kind-5 in-transit record —
// the same [item+0x59]-adjacent star the kind dispatch already uses. Records
// the star binding cannot resolve (in-transit, no pending design at that
// star) open the screen with no subject — the OQ-019 no-design-model seam,
// same shape as the t631-SHIPINPROG pending fallback.
inline int fleetRowDesignStar(const ascend::game::ShipInTransit& ship) {
    return ship.orbitStar >= 0 ? ship.orbitStar : ship.target;
}

}  // namespace ascend::ui
