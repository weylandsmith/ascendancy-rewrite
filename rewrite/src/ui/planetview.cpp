// SPDX-License-Identifier: GPL-3.0-or-later

// t406 PLANET VIEW + PROJECT-SET law — see planetview.h for the citations.
// Pure data + gate math (no SDL), compiled into run_tests (statuslist.cpp
// precedent). Working notes: docs/re/_wip_t406.md.
#include "ui/planetview.h"

#include <cstdlib>  // std::abs (t418b tile hit-test)

#include "game/economy.h"  // requiresAvailable (OQ-014 CLOSED)
#include "ui/planetwin.h"  // planetGaugesFor (t276 gauge wiring)
#include "ui/statuslist.h"  // statusLine1 / statusDays (shared assembly)

namespace ascend::ui {

namespace {
// The 0x388ec domain gate: cmd0 rejects item >= 39 (cmp 0x27; jae reject).
inline bool inOrderDomain(int item) { return item >= 0 && item < 39; }
// planitem.txt row 22 (economy.md S4 base list; RAM item table 0x73e40 +
// 22*0x28 read this iteration): the Shipyards item the 0x39a9c leg scans for.
constexpr int kShipyardItem = 22;
}  // namespace

PlanetView planetViewFor(const ascend::game::Campaign& camp, int star,
                         const std::string& name) {
    PlanetView v;
    const auto& g = camp.galaxy();
    if (star < 0 || star >= int(g.stars.size())) return v;
    const auto& ps = camp.planetAt(star);
    const int sizeIdx = ascend::game::Campaign::sizeClassFor(ps.surfaceCells);
    v.title = statusLine1(name, sizeIdx, ps.terrainRow);
    v.pop = int(ps.pop);                       // +0x42 analog
    v.used = camp.usedPopFor(star);            // +0x4c analog
    v.cap = camp.popCapAt(star);               // +0x4a analog
    const PlanetGauges gsg = planetGaugesFor(camp, star);
    v.res = gsg.res; v.ind = gsg.ind; v.pros = gsg.pros;
    v.pendingItem = camp.pendingItemFor(star);
    v.noProject = v.pendingItem < 0;
    v.noFreePopulation = (v.pop == v.used);    // the 0x508da predicate
    if (v.pendingItem >= 0) {
        // tSYSSCR-14: vendor days path FUN_0x39558 -> FUN_0x394d8 (the
        // x3 Automation leg rides the cost, 0x39545..0x39550).
        // t631-SHIPINPROG-A2: the display uses THE SAME picker as the tick
        // gate (0x39558 calls 0x394d8 for the days estimate too), so it goes
        // through pendingCostFor — the Ship leg there is 0x394fd -> 0x4a41c
        // (hull table + module industry on the bound design record), not the
        // planitem table word. The old buildCostWord(pi->cost, ...) stand-in
        // priced a Ship queue at the planitem's 20, desyncing the days
        // estimate from the accumulator the tick actually fills.
        v.days = statusDays(camp.pendingCostFor(star),
                            camp.buildAccFor(star),
                            camp.channelWordsFor(star).ind);
    }
    return v;
}

bool vendorShipLegAllowed(const ascend::game::Campaign& camp, int star) {
    // 0x39a9c legs (docs/re/_wip_tPF6ship.md P9): (1)+(2) the ACTIVE
    // Shipyards cell, (3) the 0x402d8 census. Port state analogs per the
    // header citation: Campaign::fleet() is the complete ship state (idle
    // ships leave fleet_ — campaign.cpp warp/return sites), homeStarFor(r)
    // is the DWORD[row+7] home-record pointer, starOwner(s) is the +0x14
    // owner byte.
    const auto& ps = camp.planetAt(star);
    bool activeYard = false;
    for (size_t i = 0; i < ps.items.size(); ++i)
        if (ps.items[i] == kShipyardItem) activeYard = true;
    if (!activeYard) return false;  // 0x39ac8..0x39ae0: no yard cell -> 0
    const int race = camp.starOwner(star);
    if (race < 0) return false;     // unowned world: no row-7 to read
    int soleStars = 0;
    for (const auto& s : camp.galaxy().stars)
        if (camp.starOwner(s.id) == race) soleStars++;  // sole-owner analog
    int ships = 0;
    // tSHIP-ORBIT: the 0x40ec0 census gates ONLY on owner != 0xffff
    // (0x40f0c/0x40f16) — NO kind filter — so ORBITING (kind-3) records
    // count too. The port keeps them in orbiters(); both vectors count.
    for (const auto& sh : camp.fleet())
        if (sh.owner == race) ships++;                  // 0x40ec0 analog
    for (const auto& sh : camp.orbiters())
        if (sh.owner == race) ships++;                  // kind-3 records
    int homeBit = 0;
    const int home = camp.homeStarFor(race);
    if (home >= 0 && camp.starOwner(home) == race) homeBit = 1;
    // 0x402d8 = 1 + SOLE_STARS - SHIPS + HOME_BIT; caller gate jle (0x39b16).
    return 1 + soleStars - ships + homeBit > 0;
}

std::vector<ProjectOption> projectOptionsFor(
    const ascend::game::Campaign& camp, int star, int armedCell) {
    // LIST MEMBERSHIP LAW (tPF-6b, cited): the vendor PLANLIST fill is the
    // msg-0x33 handler 0x3b6f3 inside fn 0x3aa0a (PLANLIST widget, t428e
    // E3): loop ecx 0..0x26, UNCONDITIONAL skip of item 5 (0x3b76a je),
    // append iff checker 0x3830c(item, cell) is nonzero. The checker is the
    // FULL orderability predicate, not placement-only: LEG-A REQUIRES
    // (0x3835d), LEG-B FREE-POP (0x383b3: pop - used [+0x42 - +0x4c, incl.
    // the pending item's UPOP addback 0x383dd] >= UPOP(item); the 0x38422
    // item-23 replacement runs ONLY on a pop PASS (0x38420 jne skips it —
    // tPF-6a F6: 0x39a9c REVOKES a passing ship row, it never exempts a
    // pop-short one; the revocation itself stays seam TPF6-SHIP), LEG-C
    // cell geometry (0x3843a: cell >= cell-count jumps straight to the
    // final AND, so cell -1 runs ONLY legs A+B). PLBUILD's SENDPARAM1 == 1
    // (windows.txt ln1615) forces word[widget+0xae] := 0xffff BEFORE the
    // loop (0x3b70d) — every human list open is cell -1. The banked
    // "free-pop is an ORDER gate, not a list filter" reading is REFUTED
    // (R-tPF6b): leg B is inside the per-row checker.
    std::vector<ProjectOption> out;
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return out;
    const int n = camp.planItemCount();
    // LEG-B free-pop budget: vendor acc = pop - used(+0x4c incl. pending)
    // + UPOP(pending) == pop - ACTIVE-used; usedPopFor stores ACTIVE items
    // only, so the port's expression needs no pending term.
    // tPLN2-6 ADD-BACK (0x383dd): the vendor's headroom test is
    // pop - [0x4c] + UPOP(queued item); usedPopFor now carries the 0x38e16
    // queued-35 charge, so the checker call sites add it back.
    const int freePop = int(camp.planetAt(star).pop) - camp.usedPopFor(star) +
                        (camp.pendingItemFor(star) == 35 ? 1 : 0);
    for (int id = 0; id < n && id < 39; ++id) {
        if (id == 5) continue;  // 0x3b76a: Colony Base is never a list row
        const auto* pi = camp.planetItem(id);
        if (!pi) continue;
        if (!ascend::game::requiresAvailable(pi->reqByte, camp.techCountTotal(),
                                             camp.playerTechs()))
            continue;
        if (freePop < pi->upop)
            continue;  // 0x38416 jl — EVERY in-domain item takes the pop
                       // leg, item 23 included (tPF-6a F6: 0x38420 jne
                       // 0x38430 skips the 0x39a9c replacement on pop-FAIL;
                       // the tPF-6b "23 exempt" reading was the direction
                       // reversed. The vendor ADDITIONALLY gates a pop-
                       // passing 23 through 0x39a9c — seam TPF6-SHIP,
                       // CLOSED below)
        if (id == kShipItem && !vendorShipLegAllowed(camp, star))
            continue;  // 0x38422..0x3842e: 0x39a9c verdict replaces the pop
                       // PASS for item 23 ONLY (no ACTIVE Shipyards cell or
                       // fleet >= 1 + sole systems + home slack -> revoked)
        if (armedCell >= 0 &&
            placementBlock(camp, star, id, armedCell) != PlacementBlock::None)
            continue;  // PORT flow (tPF-6): guards the tile-first path — the
                       // vendor popup D6 law says no Build button appears for
                       // a refused (item, cell), so the row can't be used
        out.push_back(ProjectOption{id, pi->name, pi->cost});
    }
    return out;
}

bool projectOrderable(const ascend::game::Campaign& camp, int star, int item) {
    // cmd0 gates (1)(2)(3) — verbatim order of the fn 0x38840 legs.
    if (!inOrderDomain(item)) return false;                       // 0x388ec
    if (camp.pendingItemFor(star) >= 0) return false;             // 0x388e2
    const auto* pi = camp.planetItem(item);
    if (!pi) return false;
    // 0x388f7: WORD[+0x42] - WORD[+0x4c] >= UPOP  (free population)
    const int freePop = int(camp.planetAt(star).pop) - camp.usedPopFor(star);
    if (freePop < pi->upop) return false;
    return true;
}

std::optional<int> projectRowFor(Pt p, int first) {
    if (!inRect(kProjectListRect, p)) return std::nullopt;
    // tPF-2b: the arrow column owns its x-range (rows never extend under it
    // — refcap rows end left of the framed arrows).
    if (p.x >= kProjectArrowUpRect.x0) return std::nullopt;
    const int rel = p.y - (kProjectListRect.y0 + 2);  // 2 px inner padding
    if (rel < 0) return std::nullopt;
    const int i = rel / kProjectRowPitch;
    if (i < 0 || i >= kProjectVisibleRows) return std::nullopt;
    return first + i;
}

// ---- t418b SURFACE TILE GRID ----------------------------------------------
// Citations: header block + docs/re/_wip_t418.md F1/F2/F3.

int gridCellFor(const ascend::game::TerrainTables& tt, int size, int row,
                int col) {
    // 0x395dc..0x39647: row in [0,15), col >= 0, B <= col < B+C, else 0xffff
    // (here -1). cumWidth = SUM GridC[size][0..row-1] (0x395f5..0x39612).
    if (size < 0 || size >= 5 || row < 0 || row >= 15 || col < 0) return -1;
    const int B = tt.rowOffset[size][row];
    const int C = tt.rowWidth[size][row];
    if (col < B || col >= B + C) return -1;  // 0x3962b jl / 0x3963b jge
    int cum = 0;
    for (int r = 0; r < row; ++r) cum += tt.rowWidth[size][r];
    return cum + col - B;  // 0x3963f..0x39647
}

bool gridRowCol(const ascend::game::TerrainTables& tt, int size,
                int surfaceCells, int cell, int* row, int* col) {
    // FUN_0003965c VERBATIM (work/r331_disasm.txt 0x39691..0x396bd): entry
    // gate cell < WORD[rec+0x18] else 0xffffffff; per row: col candidate
    // edi = cell + B[row] - cum (0x3969a..0x396a6), then cum += C[row] and
    // BREAK at the first row where cum + C > cell (0x396b0 add eax,esi /
    // 0x396b2 cmp ax,bx / 0x396b5 ja). THE LOOP TEST IS cum+C, NOT cum+B+C
    // (B enters only the col formula) — the t418 WIP F1 shorthand "cum+B+C"
    // was a misparse; with B>0 it can land invalid cols (size-2 cell 14:
    // the buggy walk breaks at row5 and lands col 8, OUTSIDE row 5's valid
    // cols 3..7; the vendor lands row6 col4). Minimality gives
    // cum <= cell < cum+C at the break, so col = cell-cum+B is always in
    // [B, B+C).
    if (size < 0 || size >= 5 || cell < 0 || cell >= surfaceCells)
        return false;
    int cum = 0, r = 0;
    for (; r < 15; ++r) {
        const int C = tt.rowWidth[size][r];
        if (cum + C > cell) break;
        cum += C;
    }
    if (r >= 15) return false;  // unreachable for cell < surfaceCells on a
                                // well-formed grid; refuse-not-crash
    *row = r;
    *col = cell - cum + tt.rowOffset[size][r];
    return true;
}

Pt tileCenter(int size, int row, int col) {
    // tPL-V1 F1/F3 (supersedes the t418 F2 shorthand, which TRANSPOSED the
    // two cursors). Vendor record 0x3c211..0x3c274: the field carrying the
    // SYMMETRIC +-0x22 offsets is X (68-wide diamond), the field carrying
    // 0/+0x11/+0x22 is Y (34 tall):
    //   X = 410 + 34*col - 34*row ; Y(anchor top vertex) = 110 + 17*col +
    //   17*row ; centre = anchor + (0,17). col step (34,17), row step
    //   (-34,17): |det| = 1156 == diamond area (68*34/2) => EXACT edge-to-
    //   edge tiling, NO gaps (the old law's |det| = 1445 gave 80% coverage
    //   = the D26 "rows have gaps" complaint). Witness on the VENDOR
    //   capture t254/02_planet_detail.png: 100.0% edge support for THIS law
    //   vs 26.0% for the old one (scripts/tplv1_lattice_witness.py).
    (void)size;  // the lattice is size-independent; size kept for call-site
                 // symmetry (the painter clamps validity via gridCellFor)
    return Pt{410 + col * 34 - row * 34, 127 + col * 17 + row * 17};
}

int tileEdgePaletteIndex(int cellClass) {
    // tPL-V1 F2 EDGE-COLOUR selector, paint body 0x3bbd6..0x3bc52: EXACT
    // compares on the slot class byte (BYTE[rec+0x10]+0): 0 -> 0 (black,
    // 0x3bc00), 2 -> 117 red (0x3bc16), 3 -> 146 green (0x3bc2e), 4 -> 255
    // blue (0x3bc46), default 12 white (0x3bbdc). game.pal converted
    // (t398 law): 12 -> (203,203,203), 117 -> (190,44,16), 146 -> (44,195,
    // 12), 255 -> (0,0,255) — the D26 list white/red/green/blue + black.
    // Exact-equality is the law: a rock-flagged byte (1|8 = 9) takes the
    // WHITE default, and so does 0xff (empty item) — the compares run on
    // the raw byte. The companion grey-ramp FILL selector (7/8/8/9/10/13)
    // is gated by widget byte 0x18b bit0 (0x3bbcb) and drew ZERO pixels in
    // the witness — seam TPLV1-A; the fill stays the cited uniform 0x96.
    switch (cellClass) {
        case 0: return 0;
        case 2: return 117;
        case 3: return 146;
        case 4: return 255;
        default: return 12;
    }
}

int tileHitFor(const ascend::game::TerrainTables& tt, int size,
               int surfaceCells, Pt p) {
    // F2 hit-test |dx|/34 + |dy|/17 <= 1 (integer form 17|dx|+34|dy| <= 578)
    // over the VALID cells only. Diamonds touch edge-to-edge, so a strict
    // hit is unique; boundary ties resolve to the nearest centre [port law].
    int best = -1, bestD2 = 1 << 30;
    for (int row = 0; row < 15; ++row) {
        const int B = tt.rowOffset[size][row];
        const int C = tt.rowWidth[size][row];
        for (int col = B; col < B + C; ++col) {
            const Pt c = tileCenter(size, row, col);
            const int dx = p.x - c.x, dy = p.y - c.y;
            if (17 * std::abs(dx) + 34 * std::abs(dy) > 578) continue;
            const int d2 = dx * dx + dy * dy;
            if (d2 < bestD2) { bestD2 = d2; best = gridCellFor(tt, size, row, col); }
        }
    }
    (void)surfaceCells;  // valid cells ARE [0,surfaceCells) for well-formed
                         // grids (grid C row sums == +0x18, OQ-014 census);
                         // kept in the signature for the caller's guard
    return best;
}

// ---- tPL-B1b PLACEMENT BLOCK (was t418b orderCellBlock, INVERTED) ---------
// Chain order verbatim from checker FUN_0003830c (citations in the header
// F3 block + docs/re/_wip_tPLB1.md F7/F9). EDI semantics: 0x38444 resets
// EDI=0 for the placement region; return 0x38706 yields -1 (legal) iff
// EDI != 0 — the zeroing arms are the vetoes.

namespace {
// ds:0x73e3c == 22 surface-item rows [verified RAM census 4/4, OQ-014
// ledger + income-law.md S4 XOR law verbatim].
constexpr int kSurfaceItemCount = 22;
constexpr int kRingSlots = 10;  // slot-array cap +0x1a == cells+10 (OQ-014)
}  // namespace

PlacementBlock placementBlock(const ascend::game::Campaign& camp, int star,
                              int item, int cell) {
    if (star < 0 || star >= int(camp.galaxy().stars.size()))
        return PlacementBlock::None;
    const auto& ps = camp.planetAt(star);
    const int surf = ps.surfaceCells;
    if (item == 0xff) return PlacementBlock::None;  // demolish exempt (S4)
    if (cell < 0 || cell >= surf + kRingSlots)
        return PlacementBlock::None;  // 0x3843a slot-cap early exit
    const auto* pi = camp.planetItem(item);
    const bool bit2 = pi && (pi->flags & 0x4);  // build-on-top class (S4)
    // Occupancy + active census (slot byte0 / word+2 bit0 analogs; the port
    // stores ACTIVE items only, parallel itemCells).
    bool own = false;
    std::vector<char> active(size_t(surf > 0 ? surf : 0), 0);
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i) {
        const int c = ps.itemCells[i];
        if (c == cell) own = true;
        if (c >= 0 && c < surf) active[size_t(c)] = 1;
    }
    // F10 GRANT ACCUMULATOR: 0x38444 `xor edi,edi` resets EDI=0 at the
    // placement-region entry; the region's `mov edi,-1` legs (A 0x38446
    // bit0/race-state, B 0x38493 byte0!=0/demolish/bit2) GRANT and the
    // `xor edi,edi` legs VETO. Rule B is ALWAYS granted for observed play
    // (t43 barren-build census 263/892 == terrain rate; the picker filters
    // by this checker) — so the port implements only the vetoes. THERE IS
    // NO OCCUPIED VETO: occupancy lives in word+2 bit0, read by own-active
    // 0x385ee (a skip) and rules E/F — never as a refuse (F10 consequence
    // 1; t43's empty-cell law is a PICKER law, the port's completion
    // re-picks the cell).
    (void)own; (void)bit2;
    // XOR 0x384db, ONLY item < 31 (0x384e0 cmp dl,0x1e ja): booleans EQUAL
    // pass (0x38515 je skips the veto), DIFFER zero EDI -> refuse.
    if (item < 31) {
        const bool cellSurface = cell < surf;         // 0x384e5 setb
        const bool itemSurface = item < kSurfaceItemCount;  // 0x384f5 setl
        if (cellSurface != itemSurface) return PlacementBlock::SurfaceVsRing;
    }
    // ROCK/RUINS RULE D 0x38519: veto iff (slot byte0 & 8) != (item == 38)
    // — Xeno Dig is legal ONLY on a RUINS cell, every other item refuses on
    // one. RUNS ON RING SLOTS TOO (tPLN2-4): the checker's slot-cap exit
    // 0x3843a bounds the rule block at WORD[rec+0x1a] == surf+10, and the
    // byte read is the SAME stride-4 slot array for ring slots. MEASURED
    // (scripts/tPLN24_dig_offer.py, 48 saves / 5790 ring slots): ring byte0
    // == class 1 (bit3 CLEAR) in EVERY slot of EVERY save, so rule D VETOES
    // dig on every orbital slot (bit3-clear != item==38) and is a no-op for
    // every other item there (bit3 clear == item!=38 -> equal -> pass). The
    // old `cell < surf` guard ("T36 forces class 1 == dig-equal") inverted
    // that: it let dig be offered/ghosted on ring slots — the D43-4 defect.
    // Corpus witness: the only 3 item-38 records (t340-shieldc slot 62 of a
    // 73-cell planet) sit on byte0 == 9 (class 1 + ruins bit) SURFACE.
    if (cell < int(ps.cellClasses.size())) {
        const bool ruins = ps.cellClasses[size_t(cell)] & 8;
        if (ruins != (item == 38)) return PlacementBlock::RockMismatch;
    }
    // 0x38554 item 36 Terraforming: requires byte0==0 (barren) AND
    // byte1==0xff (empty) AND a surface cell (ring class 1 vetoes).
    if (item == 36) {
        const bool barren = cell < surf && cell < int(ps.cellClasses.size()) &&
                            ps.cellClasses[size_t(cell)] == 0;
        if (!barren || own) return PlacementBlock::TerraformSite;
    }
    // RULE F 0x38576 (tPLN2-6, docs/re/_wip_tPLN26.md A5 — THE ITEM-35
    // AUTOMATE RULE; the T2 note in _wip_tPLN2-4.md mislabelled 35 as the
    // Lush Growth Bomb, planitem.txt row 35 IS Automation): applies to item
    // 35 ONLY (0x38576 cmp dl,0x23 / jne 0x385b7 falls to rule G). VETOES
    // (0x385b5 xor edi,edi): cell NOT ACTIVE (0x3859c word+2 bit0 clear),
    // cell item == Ship (0x385a0), cell ALREADY AUTOMATED (0x385a6 bit1).
    // A cell that PASSES rule F falls through to rule G, whose own-ACTIVE
    // test 0x385e0 (`test word+2,#1 / jne 0x386fe`) EXITS LEGAL — so an
    // active non-ship un-automated cell never reaches the 0x385f6/0x385ff
    // item-5/35 adjacency skips. THE ITEM-35 ADJACENCY SKIP IS THEREFORE
    // DEAD CODE (its only reachable input — item 35 on an inactive cell —
    // was vetoed two instructions earlier); the t418b pin "35 exempt on a
    // bare planet" read the rule-G skip without rule F — corrected there.
    if (item == 35) {
        if (!own) return PlacementBlock::NotAutomatable;  // 0x3859e je 0x385b5
        if (camp.cellItemAt(star, cell) == kShipItem)
            return PlacementBlock::NotAutomatable;        // 0x385a4 je 0x385b5
        if (camp.cellIsAutomated(star, cell))
            return PlacementBlock::NotAutomatable;        // 0x385b5
        return PlacementBlock::None;  // 0x385b3 -> rule G -> 0x385e0 legal
    }
    // ADJACENCY 0x385b7..0x386fc. Ring cells skip (0x385b7 jae).
    if (cell >= surf) return PlacementBlock::None;
    if (own) return PlacementBlock::None;  // 0x385ee own-ACTIVE jne-exit
    if (item == 5 || item == 35) return PlacementBlock::None;  // 0x385f6/ff
    const int size = ascend::game::Campaign::sizeClassFor(surf);
    if (size < 0) return PlacementBlock::None;  // unknown geometry
    int row = 0, col = 0;
    if (!gridRowCol(camp.terrainTables(), size, surf, cell, &row, &col))
        return PlacementBlock::None;
    const auto& tt = camp.terrainTables();
    // FOUR probes (0x38624..0x38661 call order: row+1, row-1, col-1, col+1).
    // An existing ACTIVE neighbour exits via `jne 0x386fe` WITHOUT running
    // 0x386fc `xor edi,edi` => ACTIVE neighbour is LEGAL. All four
    // inactive/absent => 0x386fc zeroes EDI => REFUSE. (The t418b port had
    // this inverted — tPL-B1 F5; flipped here per the raw bytes.)
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; ++d) {
        const int n = gridCellFor(tt, size, row + dr[d], col + dc[d]);
        if (n >= 0 && n < surf && active[size_t(n)])
            return PlacementBlock::None;  // active neighbour: jne-exit, legal
    }
    return PlacementBlock::NoActiveNeighbour;  // 0x386fc xor edi,edi
}

bool ordersWithoutCell(const ascend::game::Campaign& camp, int item) {
    // FLAG bit1 (0x3b3f5 `and al,0x2` + 0x38a5a cmd2 skip): the cell-less
    // items {31,32,33,34,37} order with edx=0xffff (tPL-B1 F2 census).
    const auto* pi = camp.planetItem(item);
    return pi && (pi->flags & 0x2);
}

// ---- tPL-V2 ORBITAL SLOT LAW ------------------------------------------------
// Citations: docs/re/_wip_tPLV2.md F1..F5 (paint body FUN_0003b96c loop 2
// 0x3c33a..0x3c4d9 immediates; hover leg 0x3c546..0x3c5d7; hit law
// FUN_0003a880 verbatim; witness pixel census on the t254 capture).

Pt orbitalSlotOrigin(int k) {
    if (k < 0 || k >= kOrbitalSlots) return Pt{-1, -1};
    return Pt{13 + 70 * (k / 5), 119 + 70 * (k % 5)};
}

int orbitalSlotHitFor(int surfaceCells, Pt p) {
    // FUN_0003a880 orbital leg verbatim: the field test is
    // !(x < 0xe || x > 0x98 || y < 0x78 || y > 0x1d4), then
    // cell = surface + ((x-0xd)/0x46)*5 + (y-0x77)/0x46 (integer divs).
    if (p.x < 0xe || p.x > 0x98 || p.y < 0x78 || p.y > 0x1d4) return -1;
    const int k = ((p.x - 0xd) / 0x46) * 5 + (p.y - 0x77) / 0x46;
    if (k < 0 || k >= kOrbitalSlots) return -1;
    return surfaceCells + k;
}

bool tileOverlayInset(const ascend::game::Campaign& camp, int star, int cell) {
    // Item-0xff reduction of checker FUN_0003830c (see the header law block).
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;
    const auto& ps = camp.planetAt(star);
    const int surf = ps.surfaceCells;
    if (cell < 0 || cell >= surf) return false;  // the painter only overlays
                                                 // surface slots
    // rule D 0x38519 with item != 38: rock vetoes.
    if (cell < int(ps.cellClasses.size()) && (ps.cellClasses[size_t(cell)] & 8))
        return false;
    // active census (word+2 bit0 analog: the port stores ACTIVE items only).
    std::vector<char> active(size_t(surf > 0 ? surf : 0), 0);
    for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i) {
        const int c = ps.itemCells[i];
        if (c >= 0 && c < surf) active[size_t(c)] = 1;
    }
    if (active[size_t(cell)]) return true;  // 0x385ee own-active SKIPS adjacency
    // rule G: the four probes (row+-1, col+-1); ANY active neighbour exits
    // without the 0x386fc veto => legal.
    const auto& tt = camp.terrainTables();
    const int size = ascend::game::Campaign::sizeClassFor(ps.surfaceCells);
    if (size < 0) return false;
    int row = 0, col = 0;
    if (!gridRowCol(tt, size, surf, cell, &row, &col)) return false;
    for (int d = 0; d < 4; ++d) {
        const int r2 = row + (d == 0 ? 1 : d == 1 ? -1 : 0);
        const int c2 = col + (d == 2 ? -1 : d == 3 ? 1 : 0);
        const int nb = gridCellFor(tt, size, r2, c2);
        if (nb >= 0 && nb < surf && active[size_t(nb)]) return true;
    }
    return false;  // 0x386fc xor edi,edi
}

TileHalfExtents tileOverlayHalfExtents(bool inset) {
    // Deltas cited in the header; the full diamond is {34,17,34,17}.
    return inset ? TileHalfExtents{32, 16, 32, 16} : TileHalfExtents{6, 3, 6, 3};
}

int tileOverlayFillIndex(int cellClass) {
    // Ladder 0x3bbd6..0x3bc4b verbatim (header law block; input WORD[esp+0x374]
    // == the cell class byte, writer 0x3c2cc — F17). Default 13 (0x3bbea);
    // EXACT-equality compares (no ranges): 0->7 (0x3bbf5), 2->8 (0x3bc1b),
    // 3->9 (0x3bc33), 4->10 (0x3bc4b). Rock-flagged bytes (class|8) and any
    // other value match no compare and keep 13. NEVER returns 0, so the
    // vendor's fill-skip tests (0x3bd31/0x3be2a, reading THIS value) never
    // fire in the overlay pass — class 0 fills through TABLE7.
    switch (cellClass) {
        case 0: return 7;
        case 2: return 8;
        case 3: return 9;
        case 4: return 10;
        default: return 13;
    }
}

Pt structureBlitPos(Pt centre, int recLeft, int recTop) {
    // Vendor anchor = diamond TOP VERTEX (centre - (0,17)); blitter adds the
    // record signed bbox. Verbatim composition, no centring arithmetic.
    return Pt{centre.x + recLeft, centre.y - 17 + recTop};
}

int surfaceArtRecord(int occupiedItem, int cellClass) {
    // FUN_0003c8b0 VERBATIM (0x3c8f6..0x3c910), with the caller's paint gate
    // 0x3bed1/0x3beeb folded in (docs/re/_wip_t631RUINART.md F1/F5):
    //   byte1 != 0xff            -> record = byte1          (0x3c903)
    //   byte1 == 0xff, byte0&8   -> record 39 (0x27)        (0x3c910)
    //   byte1 == 0xff, !bit3     -> the caller skips the art (0x3beeb->0x3c148)
    // The vendor's `and eax,ebx` at 0x3c90c is a no-op on this path (ebx is
    // 0xff exactly when the ruins leg is reachable), so bit3 alone decides.
    if (occupiedItem >= 0) return occupiedItem;
    if (cellClass & 8) return kRuinsRecord;
    return -1;  // empty non-ruins cell: NO structure art (0x3beeb je 0x3c148)
}

int orbitalSlotItem(const ascend::game::Campaign& camp, int star, int k) {
    // tORBIT-CELL-B: BYTE1 OCCUPANCY VIEW (0x38b1b order-time write). The
    // paint arm 0x3c8f6 reads the slot's ITEM BYTE and nothing else — never
    // word2 bit0 — so a QUEUED build (pendingItem/pendingCell in the port)
    // PAINTS in its cell for the whole construction window, and the ghost /
    // outline arms' "cell EMPTY" gates mean byte1 == 0xff (docs/re/
    // _wip_tORBITCELL.md F3/F6b; the D44-8 residue "the port shows NOTHING
    // during construction" is exactly this view being ACTIVE-only before).
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return -1;
    if (k < 0 || k >= kOrbitalSlots) return -1;
    const int cell = camp.planetAt(star).surfaceCells + k;
    return camp.cellItemOccupied(star, cell);
}

bool orbitalPendingShip(const ascend::game::Campaign& camp, int star, int k) {
    // The mid-build SHIP arm (tORBIT-CELL-B): the vendor's paint arm resolves
    // the cell's marker through 0x396cc and draws BYTE[ship+0xaa] of the
    // KIND-1 record (0x3c91a..0x3c968) — the record exists from ORDER time
    // (0x3f87b stamps the marker at allocation, F2: 440/440 kind-1 records
    // carry it). The port creates the ShipInTransit at COMPLETION (named seam
    // W2(a)), so mid-build there is no record to resolve: this predicate says
    // "the cell's occupant is a queued Ship" and the paint arm draws the
    // owner's hull record at the DEFAULT class (the design screen binds to
    // the orbiter, which does not exist yet — named residue).
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;
    if (k < 0 || k >= kOrbitalSlots) return false;
    const auto& ps = camp.planetAt(star);
    return ps.pendingItem == kShipItem &&
           ps.pendingCell == ps.surfaceCells + k;
}

int orbitalBuildProgressPx(const ascend::game::Campaign& camp, int star,
                           int k) {
    // 0x3c649: `mov 0x52(%eax),%dx; cmp %ebx,%edx; jne 0x3c723` — the build
    // arm runs ONLY on the queue cell (WORD[PL+0x52] == this slot). Port
    // analog: pendingCell == surfaceCells+k AND a pending item (the vendor's
    // +0x52 is 0xffff when idle, so no idle cell ever matches; a completed
    // build resets the queue at 0x39290, so an ACTIVE cell is never the
    // build cell). p = WORD[PL+0x50]*70/cost: 0x3c653 imul 0x46, 0x3c67a
    // idiv ebx (signed, truncates toward zero — acc >= 0 so floor == trunc),
    // cost = the 0x394d8 picker == Campaign::pendingCostFor (tPLN2-6 A12:
    // prices the QUEUE CELL's item byte; for the ship arm 0x394d8 routes
    // item 0x17 to 0x4a41c's design sum, S10 — the port's pendingCostFor
    // stands as the ship-cost analog, S12's citation).
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return -1;
    if (k < 0 || k >= kOrbitalSlots) return -1;
    const auto& ps = camp.planetAt(star);
    if (ps.pendingItem < 0 || ps.pendingCell != ps.surfaceCells + k) return -1;
    const int cost = camp.pendingCostFor(star);
    if (cost <= 0) return kOrbitalPitch;  // idiv-by-zero guard: a 0-cost
                                          // queue is complete (acc >= cost)
    int p = int((long(ps.buildAcc) * kOrbitalPitch) / cost);
    if (p < 0) p = 0;
    if (p > kOrbitalPitch) p = kOrbitalPitch;  // S14: p>=70 shows the whole
                                               // sprite (+ ghost under it)
    return p;
}

int orbitalShipForCell(const ascend::game::Campaign& camp, int star, int k) {
    // tPLN2-3 (0x396cc cell->ship-record resolution; port analog =
    // orbitCell stamped at build completion, campaign.cpp Ship-completion
    // tail). Multiple orbiters share orbitStar; the CELL disambiguates —
    // exactly the vendor's WORD[cell+2] ship-index indirection.
    if (star < 0 || k < 0 || k >= kOrbitalSlots) return -1;
    if (star >= int(camp.galaxy().stars.size())) return -1;
    const int cell = camp.planetAt(star).surfaceCells + k;
    const auto& orbs = camp.orbiters();
    for (size_t i = 0; i < orbs.size(); ++i)
        if (orbs[i].orbitStar == star && orbs[i].orbitCell == cell)
            return int(i);
    return -1;
}

bool orbitalGhostVisible(const ascend::game::Campaign& camp, int star,
                         int slot, Pt p, int pendingItem) {
    // Ghost arm 0x3c3c3 gates on the SAME prologue word +0x36c the surface
    // ghost uses (tPLN2-2 T7: pending +0xab != 0xff, cell EMPTY, checker
    // 0x3830c pass), and the hover write 0x3ac02 kills +0xac on a FOREIGN
    // planet unless Create-Colony mode (param 0xc -> +0xab == 5). The
    // outline arm additionally requires NO pending pick — the two arms are
    // mutually exclusive on +0xab (tPLN2-2 law, loop-2 twin at 0x3c56a).
    if (pendingItem < 0) return false;
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;
    if (slot < 0 || slot >= kOrbitalSlots) return false;
    const int surf = camp.planetAt(star).surfaceCells;
    if (orbitalSlotHitFor(surf, p) != surf + slot) return false;
    if (orbitalSlotItem(camp, star, slot) >= 0) return false;  // EMPTY gate
    if (camp.starOwner(star) != ascend::game::kPlayer && pendingItem != 5)
        return false;  // 0x3ac02 foreign-planet guard (tPLN2-2 T5 twin)
    return placementBlock(camp, star, pendingItem, surf + slot) ==
           PlacementBlock::None;
}

SurfaceHover planetSurfaceHover(const ascend::game::Campaign& camp, int star,
                                Pt p, int pendingItem) {
    // tPLN2-2 (docs/re/_wip_tPLN2-2.md T3..T7). Hover WRITE law 0x3ac02 +
    // paint GATES 0x3c2f3/0x3be53/0x3ba72 reduce to: a cell is reported iff
    // the mouse hits it, the cell is EMPTY (all three paint gates test the
    // cell item byte == 0xff), and the foreign-planet guard passes.
    SurfaceHover out;
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return out;
    const auto& ps = camp.planetAt(star);
    const int size = ascend::game::Campaign::sizeClassFor(ps.surfaceCells);
    if (size < 0) return out;
    // Hit-test: the vendor 0x3a880 tests the ORBITAL RECT first (x in
    // (13,152] y in (119,469]), then the surface ellipse-map 0x3a820 ->
    // 0x395c4. The port's surface hit is the diamond lattice test
    // tileHitFor (edge-to-edge diamonds, unique strict hit).
    const int cell = tileHitFor(camp.terrainTables(), size, ps.surfaceCells, p);
    if (cell < 0 || cell >= ps.surfaceCells) return out;
    // Cell EMPTY gate (paint gates 0x3baa8 / 0x3c303 / 0x3be71: cell item
    // byte == 0xff; occupied cells draw NOTHING for hover — seam TPLN2-2a).
    for (int oc : ps.itemCells)
        if (oc == cell) return out;
    // FOREIGN-PLANET GUARD (0x3ac02): hover survives on a foreign planet
    // only in Create-Colony mode (+0xab == 5) or on a player-OWNED ship cell
    // (item 0x17). Port: PlanetState items carry no per-item owner (SEAM
    // TPLN2-2d), and ship cells are occupied so the empty-gate already
    // rejects them -> the Create-Colony exemption is the only live leg.
    if (camp.starOwner(star) != ascend::game::kPlayer && pendingItem != 5)
        return out;
    out.cell = cell;
    // GHOST GATE (prologue 0x3ba72): pending item (+0xab != 0xff) AND the
    // placement checker 0x3830c(world, cell, item) returns != 0 (its -1 =
    // legal; port polarity: placementBlock None == 0x3830c -1).
    if (pendingItem >= 0 &&
        placementBlock(camp, star, pendingItem, cell) == PlacementBlock::None)
        out.ghost = true;
    return out;
}

int shipShapeFileNum(int item, int owner, const ascend::game::Campaign* camp) {
    // 0x3c888 `cmp byte,0x17` -> 0x3c88e swaps the shape word for the Ship
    // item; every other item falls through with the planitem default (the
    // caller's WORD[ds:0x6fd80] == 30 == planitem.shp, measured 60/60).
    // tSYS2-SHIPART: THE INDEX IS THE OWNER, NOT THE SPECIES. Measured on 642
    // banked saves across TWO game lineages
    // (scripts/tSYS2SHIPART_owner_arbiter.py): the WORD[ds:0x6fd60] slot table's
    // CONTENT follows the game's roster — lineage A (owner->spec
    // 19,2,11,0,9) holds smship19/02/11/00/09, lineage B (20,4,18,0,9) holds
    // smship20/04/18/00/09. So slot i = smship{species of owner i} and the
    // vendor's index operand is the owner index (the tPF-4 "r = specnum"
    // reading, and kShipShapeFile-as-permutation, are REFUTED — that constant is
    // lineage A's roster baked in, which is why a single-lineage witness could
    // not tell the two laws apart). Indexing the port's kShipShapeFile-shaped
    // array by SPECNUM is a double indirection: for the corpus's own roster the
    // player is owner 0 with species 19, so the lookup runs off the end of a
    // 7-element array and the draw falls through to planitem record 23 = the
    // Orbital Missile Base icon (D44 item 8).
    if (item != kShipItem) return -1;
    if (camp && owner >= 0) {
        const auto& roster = camp->speciesRoster();
        if (owner < int(roster.size()) && roster[size_t(owner)] >= 0 &&
            roster[size_t(owner)] < 21)
            return roster[size_t(owner)];  // the measured law
    }
    // No campaign handle: fall back to the banked corpus's roster.
    if (owner < 0 ||
        owner >= int(sizeof(kShipShapeFile) / sizeof(kShipShapeFile[0])))
        return -1;
    return kShipShapeFile[owner];
}

bool orbitalHoverOutline(const ascend::game::Campaign& camp, int star,
                         int slot, Pt p, bool pickPending) {
    // 0x3c546..0x3c574: outline iff hovered cell == +0xac AND the cell's
    // item byte == 0xff (empty) AND no pick pending (+0xab == 0xff). The
    // vendor's flag334 leg is the tutorial "ghost structure" mode
    // (0x3c383 sets it from FUN_0003958c) — not modelled; false.
    // NOTE the == +0xac compare is PER SLOT DRAWN (the paint loop tests
    // each k against the mousemove-stored hovered cell) — an outline for
    // every empty slot at once is the bug this parameter exists to kill.
    if (pickPending) return false;
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;
    const int surf = camp.planetAt(star).surfaceCells;
    const int cell = orbitalSlotHitFor(surf, p);
    if (cell != surf + slot) return false;
    return orbitalSlotItem(camp, star, slot) < 0;
}

int surfaceBuildProgressPx(const ascend::game::Campaign& camp, int star,
                           int cell) {
    // 0x3bf34: `mov ax,WORD [ds:0x43508+0x52]; cmp eax,edx; jne 0x3c0cf` —
    // the build arm runs ONLY on the queue cell (the port's pendingCell; the
    // vendor's +0x52 is 0xffff for a cell-less queue, so such an order never
    // paints a ghost — the lawful half of t631 Planet note #2).
    // p = WORD[PL+0x50]*0x22/cost (0x3bf67 imul 34, 0x3bf89 signed idiv ->
    // truncation toward zero; acc >= 0 so floor == trunc), cost from the
    // 0x394d8 picker on THE CELL'S byte1 == Campaign::pendingCostFor
    // (tPLN2-6 A12). Clamp [0,34]: past 34 the clip top walks above the cell
    // and the completion reset 0x39290 clears the queue cell in the same tick
    // the ratio reaches 1, so >34 is transient at worst.
    if (star < 0 || star >= int(camp.galaxy().stars.size())) return -1;
    const auto& ps = camp.planetAt(star);
    if (ps.pendingItem < 0 || ps.pendingCell != cell) return -1;
    const int cost = camp.pendingCostFor(star);
    if (cost <= 0) return 34;  // idiv-by-zero guard: a 0-cost queue is complete
    int p = int((long(ps.buildAcc) * 34) / cost);
    if (p < 0) p = 0;
    if (p > 34) p = 34;
    return p;
}

}  // namespace ascend::ui
