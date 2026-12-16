// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// t406: THE PLANET VIEW (state 17 PLANETALLOC) + PROJECT-SET LAW. The owner's
// D13 complaints "can't click a planet" and "can't set a project on my home
// planet". Pure (no SDL), the statuslist.h/planetwin.h precedent; pins
// tests/test_planetview_t406.cpp; working notes docs/re/_wip_t406.md.
//
//   OPEN PATH [verified, extracted/ascend00/planet.txt vendor tutorial]:
//   info00 "There are two ways to access a planet. The first is by entering
//   the System Display, and then selecting the planet by clicking on it";
//   info05 (the Planets screen): "the ability to click on either the planet
//   or the star to go directly to them". So a STATUS LIST row click opens
//   state 17 for that planet — the route implemented here (the System-Display
//   route is queue row t410). No rail button targets 17 (windows.txt STATE
//   census, t405 F1): the ONLY openers are these clicks.
//
//   WINDOW COMPOSITION [verified verbatim windows.txt, tabled t276 in
//   ui/planetwin.h]: PLANETALLOC TYPE 7 ln1486 0,0-639,479 msg 3 HELPINDEX
//   planal; children STATE "1 17": PLANLIST TYPE 10 ln1504 120,120-520,420
//   SHAPEFRAME 7 msg 0 (the PROJECT LIST — opened by the PLBUILD panel per
//   planet.txt info04); PLSQUARE TYPE 14 ln1520 152,120-487,375 msg 1 (the
//   SURFACE GRID: "A planet's surface is divided into individual squares on
//   which structures may be built", planet.txt info02 — NOT painted here,
//   NAMED SEAM); five TYPE-29 panels PLRES/PLIND/PLPRO/PLPOP/PLBUILD (the
//   gauge strip, t276). help.txt: PLBUILD == "Project Display" (ln1622-8),
//   PLANETALLOC == "Planet Display" (ln1501-7).
//
//   PROJECT-SET LAW [verified fn 0x38840 cmd0 leg, work/r331_disasm.txt
//   verbatim; the t341 writer census pins this fn as the SOLE store of the
//   queue pair +0x52/+0x54; UI callers 0x3b349/0x3b411/0x3b482/0x3c9fc/
//   0x3ca44/0x3daa9 inside planet-window command fn 0x3aa0a (t342 S2.7)]:
//     reject (silent: recalc + return, 0x38b92) unless ALL of
//       (1) queue empty:  BYTE [rec+0x54] == 0xff            (0x388e2)
//       (2) item < 39:    cmp BYTE item, 0x27; jae reject    (0x388ec)
//       (3) free pop:     WORD[+0x42] - WORD[+0x4c] >= UPOP  (0x388f7..0x38922)
//     then: +0x54 := item (0x38b26); +0x52 := cell unless flags&2 item
//     (0x38af5/0x38b0c, t341 S1 class); the ACC word +0x50 is NOT touched
//     (resets live at 0x39290 completion / 0x37f8d worldgen / 0x3a153
//     demolish). The CELL word the UI passes feeds the checker leg only —
//     COMPLETION always routes through the picker (t43 law, campaign.cpp
//     buildPhase comment), so the port's order sets the ITEM and the picker
//     keeps assigning the cell at completion. planet.txt info04 describes
//     the vendor two-step ("choose it from the list, and then click on the
//     colored square"): the rewrite has no surface-grid painter, so the
//     click-a-cell step is a NAMED SEAM and the order lands item-only.
//     [honest negative] A fourth leg at 0x3892a compares
//     (item >= WORD ds:0x73e3c) against (cell >= WORD[rec+0x18]); its
//     semantics are UNRESOLVED (ds:0x73e3c sits immediately below the
//     item-table base 0x73e40). The port passes no cell, so the leg is
//     never exercised here — recorded, not modelled.
//
//   PROJECT LIST MEMBERSHIP: the vendor list is "a list of structures that
//   can be built ... As your scientists make discoveries, new structures
//   will become available" (planet.txt info04) — i.e. the REQUIRES-gated
//   partition of the planitem table (income-law.md S4 requiresAvailable,
//   CLOSED OQ-014). The item<39 gate (2) is the table-domain leg (planitem
//   has 40 rows, shp.md S23.3 domain; item 39 excluded by 0x388ec).
//
//   UPOP GATE (3) is the SAME predicate the status row's "   (No Free
//   Population)" suffix reports (0x508da cmp +0x42/+0x4c, statuslist.h) —
//   the row tells the player why ordering would fail before they click.

#include <optional>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "ui/layout.h"

namespace ascend::ui {

// ---- the state-17 detail readout for one planet ---------------------------
struct PlanetView {
    std::string title;      // statusLine1(name, size, type) — the SAME
                            // assembly the list row uses (0x50647 law)
    int pop = 0;            // +0x42 analog (int, the stored counter)
    int used = 0;           // +0x4c analog
    int cap = 0;            // +0x4a analog (storedCapFor)
    int res = 0, ind = 0, pros = 0;  // gauge SELECTORS (t276 wiring)
    int pendingItem = -1;   // +0x54 analog (-1 == 0xff "no project")
    int days = -1;          // statusDays(cost, acc, ind); -1 == 0xffff
    bool noProject = true;
    bool noFreePopulation = false;  // pop == used (the 0x508da predicate)
};
// The readout for one owned planet; `name` is the planet-name string the
// caller resolved (the list keys rows by (star, planetIndex)). Out-of-domain
// star: all-zero view.
PlanetView planetViewFor(const ascend::game::Campaign& camp, int star,
                         const std::string& name);

// ---- the PROJECT LIST (PLBUILD -> PLANLIST) --------------------------------
struct ProjectOption { int item; std::string name; int cost; };
// Buildable options for one planet, planitem TABLE ORDER — the vendor fill
// law 0x3b6f3 (tPF-6b, docs/re/_wip_tPF6b.md P4-P7): item < 39 (0x388ec),
// item != 5 (0x3b76a unconditional skip), requiresAvailable(reqByte)
// (checker LEG-A 0x3835d = income-law S4), the FREE-POP leg (checker
// LEG-B 0x383b3: pop - used >= UPOP(item), item 23 included per tPF-6a F6),
// and for item 23 the 0x39a9c SHIP leg (vendorShipLegAllowed, TPF6-SHIP
// CLOSED — docs/re/_wip_tPF6ship.md). The old "list shows pop-short rows,
// the ORDER rejects" reading is REFUTED (R-tPF6b) — leg B sits inside the
// per-row checker the fill calls.
// tPF-6 ARMED-CELL FILTER (D28 item 11): when the list opens from a square
// popup's Build button on cell `armedCell`, additionally drop every item the
// placement checker refuses on THAT cell (placementBlock != None). NOTE the
// vendor's own PLBUILD always opens cell -1 (SENDPARAM1 1 forces +0xae
// 0xffff before the loop, windows.txt ln1615 + 0x3b70d) — this filter is
// PORT-flow (tile-first), corroborated by the popup D6 law (no Build button
// appears for a refused (item, cell)), not by the fill law.
// tPF-6a F6 REVOCATION LAW + tPF6-SHIP SEAM CLOSURE: item 23 ('Ship') takes
// the free-pop leg like every other row, AND ADDITIONALLY must pass the
// 0x38429 -> 0x39a9c leg (below) at LIST/POPUP time. The ORDER path (fn
// 0x38840, sole call 0x38ba4) has NO ship gate — projectOrderable stays
// unchanged.
std::vector<ProjectOption> projectOptionsFor(
    const ascend::game::Campaign& camp, int star, int armedCell = -1);

// THE 0x39a9c SHIP LEG (TPF6-SHIP CLOSED, docs/re/_wip_tPF6ship.md P1-P9):
// checker 0x3830c replaces the verdict for item 23 via 0x39a9c(planet),
// which passes iff ALL of:
//   (1) the planet has a cell whose BUILT-ITEM byte == 22 (Shipyards)
//       (0x3958c(planet, 0x16) != 0xffff);
//   (2) that cell's word+2 flag bit0 is set (0x39af3) — the ACTIVE flag; the
//       port stores ACTIVE items only (campaign.h PlanetState::items), so
//       scanning items for 22 IS the active-yard scan;
//   (3) 0x402d8(0x12e16 + race*0x1ee) > 0 (0x39b11 jle), where [verified
//       body 0x402d8..0x40347]
//       0x402d8(row) = 1 + SOLE_STARS(r) - SHIPS(r) + HOME_BIT(r)
//       SOLE_STARS: count of star records (0x13bc5 stride 0x60, t248 law)
//         with owner byte EXACTLY (1<<r) — sole ownership (0x40305..0x40312);
//       SHIPS: 0x40ec0 census — slots of the ship array whose owner handle
//         +0x54>>16 == r (pership-spec A1; port analog: Campaign::fleet(),
//         the model's complete ship state — no idle fleets, campaign.cpp
//         warp/return comments);
//       HOME_BIT: byte[DWORD[row+7] + 0x14] & (1<<r) (0x40325..0x40340);
//         DWORD[row+7] == DWORD[0x12e1d + r*0x1ee] is the race's HOME STAR
//         record pointer — the t246 PLANETALLOC exclusion pointer, MEASURED
//         live (scripts/r1_t246_header_law.py); port analog: homeStarFor(r)
//         with owner bit held (starOwner analog of the bitmask test).
// So a race keeps being OFFERED Ships only while its fleet stays below
// 1 + sole systems (+1 home slack); the gate is cell-independent.
bool vendorShipLegAllowed(const ascend::game::Campaign& camp, int star);

// The cmd0 gate predicate (1)+(2)+(3) above, evaluated against campaign
// state. Pure; the caller's orderProject applies the SAME law — exposed so
// the CLICK legs can refuse identically to the vendor. It is NOT a row-label
// input: see projectRowLabel.
bool projectOrderable(const ascend::game::Campaign& camp, int star, int item);

// ---- tLISTLABEL-1 ROW LABEL LAW (docs/re/_wip_tLISTLABEL.md L0) -----------
// A PLANLIST row's text is the item name and NOTHING else. The vendor fill
// 0x3b6f3 (msg 0x33 in fn 0x3aa0a) writes per accepted row ONLY
//   byte[edi+0xb2] := item;  dword[edi+0xb3] := 0;   (stride 5)
// — an item index plus a zero u32, with no string-building path anywhere in
// the loop, so no gate class has a reason suffix to render. Corroborated on
// the pre-existing vendor capture scratchpad/original-planet-screen-build-list
// .png: rows read bare "Factory"/"Agridlot"/"Laboratory"/"Outpost" in a
// UNIFORM text colour, the selected row differing only by the teal band.
// Every gate expresses itself as MEMBERSHIP (projectOptionsFor), never as
// annotation:
//   REQUIRES-fail -> ABSENT (checker LEG-A 0x3835d)
//   FREE-POP-fail -> ABSENT (checker LEG-B 0x383b3)
//   placement     -> inert at list time (PLBUILD SENDPARAM1=1 forces cell -1,
//                    0x3843a jae bypass); refused at the tile-click leg
//   QUEUE-BUSY    -> rows unchanged: the queue-empty gate 0x388e2 is in the
//                    ORDER command fn 0x38840, NOT in checker 0x3830c, and the
//                    reject is SILENT (planets-ui.md:355-357 "reject stores
//                    NOTHING, SOUNDCHANNEL 0").
// The tLISTLABEL-1 defect this pins: the paint site fed projectOrderable (the
// ORDER gate) into the row text. For a row that had ALREADY passed membership,
// the only reachable failure was the queue leg 0x388e2, while the only string
// said "(no free population)" — so a queued planet labelled every row as a pop
// shortage (D36: free pop at day 50, every row locked, indicator still
// "Factory"). Kept as a function so the paint site cannot reintroduce a
// reason string.
inline std::string projectRowLabel(const std::string& itemName) {
    return itemName;
}

// Row TEXT colour law (same witness): the vendor does not dim a row for any
// gate — text colour is uniform and only the band marks the selected row. The
// paint site must therefore NOT key the colour on orderability.

// ---- the project-list window (PLANLIST rect, verbatim ln1504) --------------
inline constexpr Rect kProjectListRect{120, 120, 520, 420};
// tPF-2b ROW GEOMETRY (refcap scratchpad/original-planet-screen-build-list.png
// MEASURED): capture scale 0.825 (window 90..419 x 100..352 px == the 400x300
// logical rect); rows = isometric ART thumb left + name right, NO cost column;
// selected/hovered row = full-width TEAL band (measured band y110..170 ==
// 60px == one row pitch); row pitch 60/0.825 ~= 72 logical; 4 rows visible.
// The t406 "24 px PORT default" is SUPERSEDED by this refcap measurement.
inline constexpr int kProjectRowPitch = 72;
inline constexpr int kProjectVisibleRows = 4;  // (300-4)/72
// tPF-2b SCROLL ARROWS (refcap: small framed up/down triangles at the RIGHT
// edge, up at the list top, down at the bottom; measured x388..417 -> logical
// ~482..517, up y~104..130 -> ~125..157, down y~325..350 -> ~394..424).
// PORT vector chrome (t407 fleet-arrow precedent: honest vectors, no art).
inline constexpr Rect kProjectArrowUpRect{482, 125, 517, 157};
inline constexpr Rect kProjectArrowDownRect{482, 388, 517, 420};
// Which option row owns point p within the list (0-based over the visible
// window starting at `first`); nullopt outside the rect/rows.
std::optional<int> projectRowFor(Pt p, int first);

// ---- t418b SURFACE TILE GRID (laws docs/re/_wip_t418.md F1/F2/F3) ---------
//
//   F1 GRID LAW [verified verbatim FUN_000395c4 + FUN_0003965c]: 15 row-
//   slots per size class; valid cols B[size][row] <= col < B+C (B = grid B
//   rowOffset @0x7445c, C = grid C rowWidth @0x744a8, planitem.txt tokens
//   45..194 via TerrainTables); cell = cumWidth(size,row) + col - B.
//   Inverse (0x396af..0x396c2): cell < surfaceCells required, walks rows
//   while cum+B+C <= target; col = target - cum + B[size][row].
//
//   F2 ISOMETRIC LAW [verified immediates, paint body 0x3b96c]: center =
//   origin + col*(34,17) + row*(17,-34); x-cursor 110 +17/row, y 410 -34/row
//   => origin at (row,col)=(0,0) is (110,410). Tile diamond 68x34 (x±0x22,
//   y..y+0x22 mid y+0x11); hit-test |dx|/34 + |dy|/17 <= 1. The lattice
//   steps ARE the diamond-tiling half-steps, so the four probe neighbours
//   (row±1,col),(row,col±1) are the four visual edge-neighbours.
//
//   F3 PLACEMENT LAW [verified raw asm 0x38444..0x386fc, VETO chain: EDI is
//   reset to 0 at 0x38444 for the placement region and the return 0x38706
//   hands back -1 (legal) only when EDI != 0 — the region's zeroing arms are
//   the vetoes; the two `mov edi,-1` legs (0x3848e bit0/race-state, 0x384d6
//   occupied/demolish/bit2) are RE-GRANT arms whose literal polarity is
//   AMBIGUOUS and NOT modelled. The veto reading is the one corroborated by
//   MEASUREMENT: r1_built_cell_law.py 0/362 active Factories without an
//   active neighbour (rule G must be able to refuse) and t341 S1 item 0
//   RESERVED on an empty cell (a fresh empty surface placement must be
//   legal) — docs/re/_wip_tPLB1.md F7.
//     - 0x3843a cell >= +0x1a (slot-array cap) exits early; 0x385b7 cell >=
//       +0x18 (surfaceCells) skips adjacency — the orbital ring is NOT
//       asked (the port has no ring model: ring cells return None).
//     - F10 CORRECTION (docs/re/_wip_tPLB1.md): 0x38444 `xor edi,edi`
//       resets EDI at the placement-region entry — the region is a GRANT
//       ACCUMULATOR (mov edi,-1 legs grant, xor legs veto). Rule B
//       (0x38493) reads the CELL-CLASS byte (byte0 != 0 grants), NOT
//       occupancy; it is always granted for observed play (t43 barren-build
//       census 263/892 == terrain rate; the picker filters by this
//       checker). THERE IS NO OCCUPIED VETO — occupancy (word+2 bit0) is
//       read only by own-active 0x385ee (a skip of adjacency) and rules
//       E/F. t43's "built items land on EMPTY cells" is a PICKER law; the
//       port's completion re-picks the cell, so an occupied click cannot
//       overwrite.
//     - 0x38554 item 36 Terraforming vetoes unless byte0==0 (barren) &&
//       byte1==0xff (empty) && surface (ring class 1 vetoes).
//     - XOR law 0x384db, ONLY for item < 31 (0x384e0 cmp 0x1e ja):
//       (cell < +0x18) != (item < ds:0x73e3c == 22) REFUSES — surface items
//       need a surface cell, orbital items (22..30) need the ring; 31..38
//       exempt. Raw 0x38513/0x38515: `cmp eax,ecx; je` SKIPS the veto, so
//       EQUAL booleans pass and DIFFERING booleans zero EDI.
//     - ROCK leg 0x38519: veto iff (byte0 bit3) != (item == 38) — Xeno Dig
//       legal ONLY ON ROCK (dig arm 0x38546 sete), normal items refuse on
//       rock (income-law.md S4 agrees).
//     - ADJACENCY 0x385b7..0x386fc: SKIPPED when the cell's own slot is
//       ACTIVE (0x385ee jne), item == 5 Colony Base (0x385f6) or item == 35
//       Automation (0x385ff cmp dl,0x23 — NOT 38; the t418b header had this
//       wrong). Else FOUR probes via 0x395c4 — (row+1,col),(row-1,col),
//       (row,col-1),(row,col+1): an existing neighbour with word+2 bit0 set
//       exits the block via `jne 0x386fe` WITHOUT executing 0x386fc
//       `xor edi,edi` => ACTIVE neighbour = LEGAL; ALL FOUR inactive/absent
//       => 0x386fc zeroes EDI => REFUSE. t43 static law
//       (r1_built_cell_law.py header "BUILT ITEMS MUST ADJOIN AN ACTIVE
//       ITEM") + vendor help planet.txt info02 ln54-56 corroborate. The
//       t418b port had this INVERTED (tPL-B1 F5); tPL-B1b flips it.

// Cell index for (row, col) on a size-class grid; -1 outside the valid cols
// (0x395dc..0x39647 verbatim: row in [0,15), col >= B and col < B+C).
int gridCellFor(const ascend::game::TerrainTables& tt, int size, int row,
                int col);

// Inverse (FUN_0003965c): (row,col) for a terrain cell; false when the cell
// is not a surface cell (cell < 0 || cell >= surfaceCells — the vendor's
// 0xffffffff leg).
bool gridRowCol(const ascend::game::TerrainTables& tt, int size,
                int surfaceCells, int cell, int* row, int* col);

// F2 screen position of a tile centre on the planet-view field (col
// ABSOLUTE incl. B). Pure arithmetic; the ui painter uses it verbatim.
// tPL-V1: centre = (410 + 34*(col-row), 127 + 17*(col+row)) — an EXACT
// edge-to-edge diamond tiling (witness 100% vs the old transposed law 26%).
Pt tileCenter(int size, int row, int col);

// tPL-V1 F2: the vendor tile-EDGE game.pal index for a slot class byte
// (0->0 black, 2->117 red, 3->146 green, 4->255 blue, else 12 white —
// EXACT-equality compares 0x3bbd6..0x3bc52; a rock-flagged byte takes the
// white default). Converted colours per the t398 palette law.
int tileEdgePaletteIndex(int cellClass);

// F2 hit-test: the tile whose diamond contains p, or -1. Diamonds tile
// edge-to-edge (touching at vertices), so at most one strict hit; boundary
// ties resolve to the nearest centre [port tie law, named seam].
int tileHitFor(const ascend::game::TerrainTables& tt, int size,
               int surfaceCells, Pt p);

// Why a tile-click order would NOT land (the checker chain above; the
// projectOrderable gates are the queue law). None == legal (including every
// skip leg). tPL-B1b: renamed from t418b's OrderCellBlock{None,
// ActiveNeighbour}, which encoded the INVERTED polarity (F5).
enum class PlacementBlock { None, SurfaceVsRing, RockMismatch,
                            TerraformSite, NoActiveNeighbour, NotAutomatable };
PlacementBlock placementBlock(const ascend::game::Campaign& camp, int star,
                              int item, int cell);

// The FLAG-bit1 leg of the no-cell click path (0x3b3f5/0x3b402 + cmd2 skip
// 0x38a5a): true iff the item orders WITHOUT a cell.
bool ordersWithoutCell(const ascend::game::Campaign& camp, int item);

// ---- tPL-V2 ORBITAL SLOT LAW (docs/re/_wip_tPLV2.md F1..F5) ---------------
// The paint body FUN_0003b96c's SECOND loop (0x3c33a..0x3c4d9) paints the
// ORBITAL slots — the ten ring cells [surfaceCells, +10) — as a flat
// two-column x five-row grid LEFT of the sphere (NOT isometric, D26):
//   seed 0x3c33a/0x3c33f: X0 = 13, Y0 = 119; Y += 70 per slot (0x3c47e);
//   on (idx - surface)%5 == 4 (0x3c470 idiv 5): Y := 119, X += 70.
// => slot k (k = cell - surfaceCells, 0..9) origin (top-left):
//      X = 13 + 70*(k/5),  Y = 119 + 70*(k%5)      [exact immediates]
// Witness (work/r1/screens/t254/02_planet_detail.png, origin (80,100) per
// t428 F9): the two occupied art blobs measure screen x83..151 y127..183
// (col1 row0 box (83,119)) and x14..80 y404..468 (col0 row4 box (13,399))
// — both land exactly inside the predicted 70x70 boxes; the eight empty
// slots are starfield (vendor paints NOTHING for an empty slot at rest).
constexpr int kOrbitalSlots = 10;  // +0x1a == +0x18 + 10 (OQ-014 census)
constexpr int kOrbitalPitch = 70;  // 0x46: the slot pitch immediates
Pt orbitalSlotOrigin(int k);

// Hover/click cell for a field point (FUN_0003a880 orbital leg, verbatim):
//   if (x < 0xe || x > 0x98 || y < 0x78 || y > 0x1d4) -> NOT orbital;
//   else cell = surface + ((x-0xd)/0x46)*5 + ((y-0x77)/0x46).
// Returns the ring cell index (surfaceCells + k) or -1.
int orbitalSlotHitFor(int surfaceCells, Pt p);

// The HOVER OUTLINE law (0x3c546..0x3c5d7): the vendor paints a 69x69 box
// outline (call 0x2fe04, rect (X,Y)..(X+0x46), colour immediate 0x96 ==
// pal 150) on the hovered slot iff the slot is EMPTY (cell item byte
// 0xff), the hover word +0xac names it, and NO pick is pending (+0xab ==
// 0xff). That is D26's "thin greyish box outline should appear".
// `slot` is the k the paint loop is drawing: the vendor tests EACH slot
// against +0xac (per-slot compare), so only the hovered box outlines.
bool orbitalHoverOutline(const ascend::game::Campaign& camp, int star,
                         int slot, Pt p, bool pickPending);

// The active item occupying ring cell (surfaceCells + k), or -1.
int orbitalSlotItem(const ascend::game::Campaign& camp, int star, int k);

// tPLN2-3 ORBITAL SHIP ART LAW (D43 item 3; 0x3c8b0 ship branch
// 0x3c91a..0x3c970, docs/re/_wip_tPLN2-3.md T1/T2). The vendor resolves the
// orbital slot's SHIP through the cell: 0x396cc reads the ship-record index
// out of the cell's WORD+2 (>>8 & 0x7f) and 0x3c936 swaps the shape lib to
// WORD[ds:0x6fd60 + 2*specnum] (specnum = [ship+0x54]>>16), record =
// BYTE[ship+0xaa] = hull class (asserted < 4 at 0x3c94e; smship*.shp hold
// exactly 4 records). The port's analog of the cell's ship index is
// ShipInTransit::orbitCell (stamped at build completion): returns the
// index into camp.orbiters() whose orbitStar == star AND orbitCell ==
// surfaceCells + k, or -1 (no record -> planitem fallback, seam T6(b): the
// vendor has an order-time record, the port creates at completion).
int orbitalShipForCell(const ascend::game::Campaign& camp, int star, int k);

// tORBIT-CELL-B: true when slot k holds the QUEUED ship (pendingItem==23 &&
// pendingCell == surfaceCells+k) — the mid-build cell the paint arm must draw
// as a hull (vendor 0x3c91a resolves the cell marker to the KIND-1 record and
// draws BYTE[ship+0xaa]; the port has no record until completion, so the
// paint arm uses the default hull class). See docs/re/_wip_tORBITCELL.md F3/
// F6b.
bool orbitalPendingShip(const ascend::game::Campaign& camp, int star, int k);

// ---- t631-SHIPINPROG-B2 BUILD-CELL PAINT LAW (docs/re/_wip_t631SHIPINPROG.md
// S12/S14/S15; law docs from FUN_0003b96c loop 2 blit sites 0x3c6c5/0x3c73b) --
// THE ANCHOR LAW: both orbital blits pass the SLOT CENTRE as the blitter
// anchor — x = the slot accumulator + 0x23 (0x3c3ad seeds X+0x23 at the loop
// head, +0x46 per column at 0x3c4a5; blit #1 0x3c6d7 / blit #2 0x3c77c both
// `add 0x23`), y likewise. FUN_0005d5a1 then composes dest = anchor +
// scale*(L,T) (its corner map scales the signed bbox WITH the picture), so
// blitShapeScaleF's (x,y) IS the vendor anchor and NO extra centring
// arithmetic belongs at the call site (the pre-B2 o+(70-w*0.5)/2 double-centred
// and pushed the sprite centre to the slot's LEFT EDGE — S14's defect).
inline Pt orbitalBlitAnchor(int k) {
    const Pt o = orbitalSlotOrigin(k);
    return Pt{o.x + 35, o.y + 35};  // 0x23 immediates
}

// THE BUILD-CELL GATE + PROGRESS (0x3c649 gate `WORD[PL+0x52]==cell`, i.e.
// the QUEUE CELL equals this slot; p = WORD[PL+0x50]*70/cost, 0x3c653 imul
// 0x46 / 0x3c67a idiv — signed idiv truncation toward zero, cost from the
// 0x394d8 picker == Campaign::pendingCostFor). Returns -1 when slot k is NOT
// the build cell (no ghost, no clip), else p clamped to [0,70] (the vendor's
// p>70 just widens the clip past the slot bottom — S14: "p>=70 -> whole
// sprite + ghost"; the completion reset 0x39290 clears the build cell anyway,
// and clamping keeps the clip rect well-formed).
int orbitalBuildProgressPx(const ascend::game::Campaign& camp, int star,
                           int k);

// THE GHOST PEN (0x3c687..0x3c694: al = 0xf2 = 242, or 0x96 = 150 when the
// widget's hovered-cell word +0xac names this slot). The ghost is the FULL
// sprite through the flat pen table; the hover-grey of the REAL sprite
// through table 21 (0x3c756 install) is the NAMED SEAM, not ported.
inline int orbitalBuildPen(bool hovered) { return hovered ? 150 : 242; }

// THE BUILD-CELL CLIP (S15 CORRECTION 1): the vendor patches ONLY the clip
// TOP of a COPY of the widget's descriptor (0x3c71c writes copy+4 =
// Y_slot + 0x46 - p; the widget is PLANETALLOC TYPE 7 full-screen, so the
// clip is a TOP-ONLY HALF-PLANE rows >= Y_slot+70-p, x unclipped — NOT a
// 70-px slot box). Returns the clip rect {0, o.y+70-p, 640, 480-(o.y+70-p)}
// in logical display coords for SDL_RenderSetClipRect.
inline Rect orbitalBuildClip(int slotOriginY, int p) {
    const int top = slotOriginY + kOrbitalPitch - p;
    return Rect{0, top, kDisplayW - 1, kDisplayH - 1};
}

// ---- t631-GHOSTOUTLINE SURFACE BUILD-CELL ARM (docs/re/
// _wip_t631GHOSTOUTLINE.md F1/F3b) ---------------------------------------
// The SURFACE tile loop (FUN_0003b96c loop 1) has its OWN build arm, the twin
// of the orbital one: gate 0x3bf34 `mov ax,WORD [ds:0x43508+0x52]; cmp
// eax,edx` — the QUEUE CELL is the only cell that gets it. Inside the gate:
//   0x3bf67/0x3bf89  p = WORD[PL+0x50] * 0x22 / cost  (0x22 = 34 = THE SURFACE
//                    CELL HEIGHT, not the orbital pitch 0x46; cost = the
//                    0x394d8 picker on THE CELL'S byte1 == pendingCostFor),
//                    signed idiv truncation, cell extent 34 px;
//   0x3bf9b..0x3bfba pen 0xf2 (242) / 0x96 (150) when widget+0xac == this cell,
//                    0x76e30 flat pen table + 0x5cf77 install;
//   0x3bff7          BLIT #1 the GHOST through that table at the cell's TOP
//                    VERTEX ([esp+0x260]/[esp+0x264], the same anchor the
//                    placed-art blit 0x3c13e uses == structureBlitPos);
//   0x3c019/0x3c023  BLIT #2's surface-copy clip TOP := y_top + 0x22 - p, so
//                    only rows >= cellBottom - p survive: the structure FILLS
//                    UPWARD FROM THE CELL BOTTOM while the ghost shows the rest
//                    (the same anchor cancellation S14/S15 proved for the
//                    orbital arm — the y-param pushed at 0x3c09e is y_top -
//                    clipTop = p - 34).
// Returns -1 when `cell` is NOT the queue cell (no ghost, no clip), else p
// clamped to [0,34]. A CELL-LESS queue (pendingCell < 0 — every item whose
// table FLAG bit2 is set, 0x38af5/0x38b0c) matches no cell, so the vendor
// paints no ghost for it: that is the "isn't ALWAYS displayed" half of the
// user's report and it is lawful, not a bug.
int surfaceBuildProgressPx(const ascend::game::Campaign& camp, int star,
                           int cell);

// The build arm's clip (0x3c019/0x3c023 patch copy+8 = the descriptor's clip
// TOP): a TOP-ONLY half-plane rows >= cellTop + 34 - p, x unclipped — the
// surface twin of orbitalBuildClip. NAMED SEAM: the arm also calls 0x61770
// (0x3bf5b) with the cell's 4-corner diamond; whether that constrains the
// SHAPE blits (they read only the descriptor's rect clip, 0x5cf96
// param_1[1..4]) is UNMEASURED, so the port clips the progress half-plane
// only — the same treatment the placed-art blit already gets (vendor
// structure art visibly bleeds across cells, and the port matches it).
inline Rect surfaceBuildClip(int cellTopY, int p) {
    const int top = cellTopY + 34 - p;
    return Rect{0, top, kDisplayW - 1, kDisplayH - 1};
}

// tPLN2-3 ORBITAL GHOST GATE (paint prologue 0x3ba72 + loop-2 ghost arm
// 0x3c3c3..0x3c451): an EMPTY ring cell shows the PICKED item's ghost iff a
// pick is pending (+0xab != 0xff) and the placement checker 0x3830c admits
// it on that cell. The hovered-cell gate is the SAME +0xac word the hover
// write fills (hit-test 0x3a880 tests the orbital rect FIRST). True iff the
// ghost paints in ring slot k for pending item `pendingItem`.
bool orbitalGhostVisible(const ascend::game::Campaign& camp, int star,
                         int slot, Pt p, int pendingItem);

// ---- tPLN2-2 SURFACE HOVER LAW (docs/re/_wip_tPLN2-2.md T3..T7) ----------
// The vendor PLANETALLOC window tracks the mouse (msg 7 -> handler 0x3ac02)
// into widget +0xac (hovered cell) and +0xab (pending build item, 0xff =
// none); the paint fn 0x3b96c then draws, per cell:
//  * HOVER FILL (0x3c2f3): hovered==cell AND +0xab==0xff AND cell EMPTY AND
//    checker 0x3830c(cell, 0xff) == -1 (buildable-empty) -> solid pal-150
//    diamond at the FULL cell corners (fill BEFORE outline, 0x3c335->0x3be53).
//  * HOVER OUTLINE (0x3be53): hovered==cell AND +0xab==0xff AND cell EMPTY
//    -> four lines colour 0x96 (pal 150) at the FULL corners (no
//    buildability gate on the outline, only on the fill).
//  * PICK GHOST (0x3c148, prologue 0x3ba72): iff +0xab != 0xff AND cell
//    EMPTY AND 0x3830c(cell, pending item) != 0 -> the PENDING ITEM'S OWN
//    planitem sprite (lib WORD ds:0x6fd80 = planitem; Ship 0x17 -> race lib
//    0x6fd60[race] rec 0) blitted plain (no tint, 0x3c176..0x3c1ab) at the
//    cell-top anchor. The fill/outline and the ghost are MUTUALLY EXCLUSIVE
//    (gates +0xab==0xff vs !=0xff). THE USER'S "greyed-out outline of the
//    structure" IS THE planitem GLYPH ART (outline-style art) over the tile.
// HOVER GUARDS (0x3ac02): on a FOREIGN planet (world+0x57 owner != player
// ds:0x7458e) the hover survives ONLY when +0xab == 5 (Create-Colony mode)
// or the hovered cell holds item 0x17 Ship owned by the player (SEAM
// TPLN2-2d: PlanetState items carry no per-item owner, so the port exempts
// only Create-Colony mode). Hover on an OCCUPIED cell paints nothing
// (every paint gate requires the cell item byte 0xff; the vendor's
// occupied-hover surface swap 0x3c033 is SEAM TPLN2-2a, unported).
struct SurfaceHover {
    int cell = -1;    // hovered EMPTY surface cell (guarded), -1 = none
    bool ghost = false;  // pending pick legal on this cell (0x3ba72 gate)
};
SurfaceHover planetSurfaceHover(const ascend::game::Campaign& camp, int star,
                                Pt p, int pendingItem);

// ---- tPF-3b TILE-OVERLAY LAW (docs/re/_wip_tPF3.md F8..F11) --------------
// The surface painter's overlay pass calls the placement checker 0x3830c with
// ITEM ARG 0xff (mov edx,0xff @0x3c2c7) and picks the diamond SIZE from the
// return: -1 (legal) -> INSET half-extents (32,16) = 64x32 about the cell
// centre (0x3bc5b: V0 y+1, V1 x-2, V2 y-1, V3 x+2); 0 -> TINY half-extents
// (6,3) = 12x6 (0x3bd4d: y+14, x-28, y-14, x+28). With item 0xff the legs
// reduce AT BYTES: rule B 0x38493 grants UNCONDITIONALLY (class==0 falls to
// 0x384af `cmp dl,0xff` / 0x384b2 `je 0x384d6` GRANT), rule C 0x384db is
// skipped (item >= 31), rule D 0x38519 vetoes ROCK, rule G 0x385b7..0x386fc
// vets ALL-INACTIVE and skips the probe when the cell's own slot is ACTIVE.
// => inset iff NOT rock AND (own slot active OR any ACTIVE 4-neighbour).
// NOTE F5's "class==0 -> TINY always" is REFUTED by the 0x384af leg: barren
// non-rock adjacent cells take the INSET branch too, drawn in black lines
// (the pen EDI is 0 for class 0, F9).
bool tileOverlayInset(const ascend::game::Campaign& camp, int star, int cell);

// The overlay diamond's half-extents about the CELL CENTRE, read off the two
// branch bodies as deltas from the full vertex table (esp+0x260..0x2a8, whose
// vertices are centre +-{34} x, centre +-{17} y):
//   INSET 0x3bc5b: V0 y+1, V1 x-2, V2 y-1, V3 x+2  -> {32,16,32,16}
//   TINY  0x3bd4d: V0 y+14, V1 x-28, V2 y-14, V3 x+28 -> {6,3,6,3}
// Both are strictly INSIDE the full (34,17) diamond on every side, which is
// what "coloured squares ... SMALLER when not" (D28 P2) looks like on screen.
struct TileHalfExtents { int left, top, right, bottom; };
TileHalfExtents tileOverlayHalfExtents(bool inset);

// tPF-3c/3d/3e FILL LAW (docs/re/_wip_tPF3.md F13..F17; supersedes the
// tPF-3c "tiny solid class colour / class-0 never filled" reading). The
// vendor filler 0x62d15 does dst[i] := TABLE[idx][dst[i]] (interior
// 0x63015..0x63026) with MAP = [ds:0x48c33]+idx*0x100 pushed as arg4
// (0x3be31..0x3be4b); the seven 256-byte tables are byte-stable across the
// whole banked save corpus (F16, 60/60) and ride in the port as law data in
// ui/rampfill_law.h (scripts/tPF3e_gen_tables.py regenerates + re-verifies).
// THE INDEX IS THE LADDER, NOT THE CLASS COLOUR (F15(2)/F17): the overlay
// pass sets [esp+0x364] from WORD[esp+0x374] == the cell class BYTE (writer
// 0x3c2cc `mov al,[edx]`/`mov [esp+0x374],eax`, EDX the cell record):
//   0 -> 7, 2 -> 8, 3 -> 9, 4 -> 10, anything else -> 13 (default 0x3bbea;
//   rock-flagged bytes match none of {0,2,3,4} -> 13). The fill-skip tests
//   0x3bd31/0x3be2a read the INDEX, and this ladder never yields 0, so BOTH
//   branches always fill, class 0 included (its interior stays dark because
//   TABLE7 maps dark->dark: T7[0]==0, T7[150]==151). The line pen EDI is a
//   SEPARATE product of the same ladder (F9: 0/117/146/255/12) — unchanged.
// The whole pass is gated on widget byte +0x18b bit0 (0x3bbc3; ctor 0x3a7cf
// sets it at construction, TPF3-A CLOSED) — the port default is always-on.
int tileOverlayFillIndex(int cellClass);

// tPF-3b STRUCTURE-ART ANCHOR LAW (F4/F5 + tRSV1d research.md S8(h)). The
// vendor blits tile structure art with the diamond's TOP VERTEX as the anchor
// (0x3c13e/0x3c110 push esp+0x264 == the V0 y; the centre is V0 y+17) and the
// blitter composes dest = anchor + record signed bbox (FUN_0005caac). Port
// tileCenter() returns the CENTRE, so:
//     dest = (c.x + recLeft, c.y - 17 + recTop)
// Measured planitem.shp (extracted/ascend01/data, bbox-diff law shp.cpp:159):
// surface items 0..21 are ALL left=-34 with top in {-1..-18} (rec0 Colony Base
// -34,-9 H=43) -- the port's previous (c.x-w/2, c.y-h/2) centring was 5 px LOW
// for the CB and wrong per-record for every tall item (D28 P7).
Pt structureBlitPos(Pt centre, int recLeft, int recTop);

// ---- t631-RUINART SURFACE ART SELECTOR (docs/re/_wip_t631RUINART.md F1/F5) --
// The vendor's SURFACE tile loop (FUN_0003b96c 0x3bed1..0x3bef1) decides per
// cell whether the cell gets structure art at all, then asks selector
// FUN_0003c8b0 for the record. At bytes:
//   0x3bed1  cmp BYTE[esp+0x37c],0xff ; 0x3bed9 jne 0x3bef1   (byte1 = item)
//   0x3bedb  eax = DWORD[esp+0x374]   ; 0x3bee4 and al,0x8    (byte0 = class)
//   0x3beeb  je  0x3c148      ; EMPTY and no ruins bit -> NO ART (hover arm)
//   0x3bef1  call 0x3c8b0     ; 0x3c8fb/0x3c903 record = byte1;
//                              ; 0x3c90a/0x3c910 ruins -> record 0x27 == 39
// So an EMPTY cell whose class byte carries bit 3 (the RUINS bit world-gen sets
// at 0x37f4d, the same bit rule D 0x38519 refuses builds on and the popup
// getter 88 titles "Xenoarcheological Ruins") paints planitem record 39 EVERY
// FRAME with no order, no item and no research: TRIGGER = the per-frame
// repaint loop 0x3bb85, PREDICATE = byte0 & 8, RESOLVER = none (pure terrain
// state), PRESENTATION = the 0x3c11d blit at the cell-top anchor.
// Record 39 is RUINS ART, not an "empty tile" marker: planitem.shp record 39
// spans the full 68 px diamond width (signed bbox L=-34 T=-16 R=33 B=33 ->
// extent 68x50, 1675 written palette px in the terrain band — measured F2). Record 38 is the Xeno Dig STRUCTURE (planitem.txt item 38, REQ 6) and
// takes the byte1 leg, so a built dig REPLACES the ruins sprite; the dig's
// completion clears bit 3 (0x39156), after which the cell paints nothing extra.
// Returns the planitem record to paint for surface `cell`, or -1 for no art.
// `occupiedItem` is the cell's byte1 OCCUPANCY view (Campaign::
// cellItemOccupied: ACTIVE items UNION the pending pair, Automation 35
// excluded — 0x38b1b writes byte1 at ORDER time, 0x38b16 skips it for 35).
// The ORBITAL ring shares selector 0x3c8b0 (call 0x3c614) but can never reach
// the ruins leg: ring classes are forced to 1, bit3 CLEAR, at world-gen
// (campaign.cpp cls.assign(cells+10, 1); tPLN2-6 census 5790/5790 ring bytes
// bit3-clear), so this helper is surface-only by construction.
int surfaceArtRecord(int occupiedItem, int cellClass);

// The vendor's ruins record (selector 0x3c910 `mov WORD PTR [ecx],0x27`).
constexpr int kRuinsRecord = 39;

// tPF-4 ROW/SHAPE ART-SOURCE LAW (docs/re/_wip_tPF4.md P4/P6, cited). The
// vendor shape-id producers 0x3c84c (tile/tile-click legs) and 0x3c8b0
// (orbital leg) BOTH default to WORD[ds:0x6fd80], and the ONLY exception is
// the Ship item: `cmp dl,0x17 / je` swaps in WORD[ds:0x6fd60 + 2*race] with
// selector forced to 0 (0x3c888..0x3c8a6; race = byte[planet rec +0x57]).
// MEASURED 60/60 banked saves (scripts/tPF4_rowart_runtime.py) x the shape-
// cache registry join (ctx ds:0x9f10c + 0x7d0 + id*0x32, shp.md S2):
//   WORD[ds:0x6fd80] = 30 = 'data\planitem.shp'  (the port's planitemLib;
//     selector == item index — the tPF-2b 1:1 premise now VERIFIED at bytes)
//   WORD[ds:0x6fd60 + 2r]: ids 14..34 sequential; registry names r0..6 =
//     SMSHIP19, SMSHIP02, SMSHIP11, SMSHIP00, SMSHIP09, smship05, smship06.
// tSYS2-SHIPART CORRECTION (2026-12-09, scripts/tSYS2SHIPART_owner_arbiter.py,
// 642 banked saves / 2 game lineages): the tPF-4 reading "r = specnum" and its
// "PERMUTATION" description are REFUTED. The table's CONTENT follows the game's
// ROSTER: lineage A (roster owner->spec 19,2,11,0,9) has slots
// smship19/02/11/00/09 and lineage B (roster 20,4,18,0,9) has slots
// smship20/04/18/00/09 — the loader loads each race's ship lib in OWNER order,
// so slot i holds smship{roster[i]}.shp. Index = the OWNER index, never the
// species id (a species-indexed table would hold smship{s} at slot s in EVERY
// game; measured yes 0 / no 10). kShipShapeFile is therefore THIS CORPUS'S
// ROSTER baked in as a constant, not a vendor permutation — keep it only as
// the no-roster fallback and index it by OWNER.
// Returns the smship FILE NUMBER for item 23 belonging to OWNER `owner`, via
// the campaign's measured owner->specnum roster (Campaign::speciesRoster,
// speciesRosterDraw / income-law S-TSYSSCR21); falls back to kShipShapeFile
// when no roster is available. -1 = no lib (planitem fallback).
constexpr int kShipItem = 23;  // dl==0x17 leg, 0x3c888
constexpr int kShipShapeFile[7] = {19, 2, 11, 0, 9, 5, 6};
int shipShapeFileNum(int item, int owner, const ascend::game::Campaign* camp);

}  // namespace ascend::ui
