// SPDX-License-Identifier: GPL-3.0-or-later
// t407 FLEET LIST law implementation — see ui/fleetlist.h for the citations.
#include "ui/fleetlist.h"

#include <algorithm>

#include "ui/planetwin.h"  // formatShipHeader (#152, pinned byte-exact t276)

namespace ascend::ui {

std::vector<FleetRowKey> fleetRows(const ascend::game::Campaign& camp,
                                   int owner) {
    // Membership: every live ship record of the owner, array order (the
    // vendor sort law is UNKNOWN — ships.md correction 2 — labelled default,
    // same posture as the t402 planets order seam). tSHIP-ORBIT: the census
    // fn 0x40ec0 gates ONLY on owner (0x40f0c mov edi,[rec+0x54];
    // 0x40f16 cmp -1 je skip) — NO kind filter — so kind-3 orbiters are
    // rows too (the kind-1 LOCATION leg 0x50dc5 draws them "Orbiting %s").
    // The port keeps the two vendor kinds in separate vectors (fleet_ =
    // kind-4/5, orbiters_ = kind-3); transit rows first, then orbit rows,
    // each in array order [named order default — the vendor interleaves by
    // record index, which the split vector cannot reproduce].
    std::vector<FleetRowKey> out;
    const auto& f = camp.fleet();
    for (size_t i = 0; i < f.size(); i++)
        if (f[i].owner == owner) out.push_back({int(i), -1});
    const auto& orb = camp.orbiters();
    for (size_t i = 0; i < orb.size(); i++)
        if (orb[i].owner == owner) out.push_back({-1, int(i)});
    return out;
}

std::vector<FleetRowKey> fleetWindow(const std::vector<FleetRowKey>& all,
                                     int scroll) {
    const int maxScroll =
        std::max(0, int(all.size()) - kFleetVisibleRows);
    const int s = std::clamp(scroll, 0, maxScroll);
    std::vector<FleetRowKey> out;
    for (int i = s; i < int(all.size()) && i < s + kFleetVisibleRows; i++)
        out.push_back(all[i]);
    return out;
}

std::string fleetHeaderText(const ascend::game::Campaign& camp, int owner,
                            const std::string& ownerName, int ships) {
    return formatShipHeader(ownerName, ships, fleetAllowedFor(camp, owner, ships));
}

int fleetAllowedFor(const ascend::game::Campaign& camp, int owner, int ships) {
    // [inferred DEFAULT — _wip_t407 F7]. help shipdes: "the number of ships
    // you can maintain ... is proportional to the number of star systems you
    // control". The two banked witnesses ((25 ships, 12 more) at the t249
    // sole-owner count 36; (14, 13) at the t1086 header's 26 systems) both
    // fit total == systems + 1. The rewrite's owner_ is a single id, so
    // controlled == owned (same equivalence statusHeaderFor uses).
    int systems = 0;
    for (const auto& s : camp.galaxy().stars)
        if (camp.starOwner(s.id) == owner) ++systems;
    return std::max(0, systems + 1 - ships);
}

std::string fleetShipName(const ascend::game::Campaign& camp) {
    // Labelled PORT DEFAULT (header block): the campaign's expansion launch
    // spends the planitem "Ship" row (campaign.cpp shipCost law); with no
    // design model that hull row IS the display name. Lookup through the
    // PUBLIC read-only table accessors (itemId is private). Falls back to
    // "Ship" when the table is absent (never crashes, never lies with a
    // design name the model does not have).
    for (int i = 0; i < camp.planItemCount(); i++) {
        const ascend::game::PlanetItem* it = camp.planetItem(i);
        if (it && it->name == "Ship") return it->name;
    }
    return "Ship";
}

std::string fleetLaneLocation(const std::string& starName, int etaDays) {
    // #146 "In Starlane to %s System\nETA - %d Day%s" (fn 0x50d12 kind-2;
    // plural pair getter(28)""/getter(29)"s" == planetwin pluralSuffix, the
    // law cited for #139 in t402 and re-cited for #146 in _wip_t407 F5).
    // Real newline (loader-interprets law, planets-ui.md note).
    return "In Starlane to " + starName + " System\nETA - " +
           std::to_string(etaDays) + " Day" + pluralSuffix(etaDays);
}

std::string fleetOrbitLocation(const std::string& planetName) {
    return "Orbiting " + planetName;  // #143 (fn 0x50d12 kind-1, 0x50dc5)
}

FleetHitResult fleetHitFor(Pt p, int topY) {
    // tFLEETLIST-R8 GUTTER LAW (fleetlist.h header block; vendor fn_0x33320
    // 0x33331..0x333da): the press road splits the STATSHIPLST interior
    // (rect 7,46..632,472 — windows.txt) on TWO axes only:
    //   x < [w+0x10]-[w+0xbf] = 604  -> the row table (0x3333e `jbe 0x333b4`
    //                                   sends x >= 604 to the gutter arm)
    //   x >= 604                     -> the gutter, split at the trough
    //                                   MIDPOINT 259: y >= 259 steps DOWN
    //                                   (0x333da `cmp mid,Y; jbe 0x333fb`),
    //                                   y <= 258 steps UP.
    // There are NO arrow hit boxes — the glyphs at x 606..635 are the
    // scrollbar painter's decoration (fn_0x32af8 0x32b86/0x32bb5). The old
    // "two boxes + inert trough" shape came from pixel-reading the art.
    FleetHitResult h;
    if (p.x < 7 || p.x > 632) return h;   // outside the window rect
    if (p.y < 46 || p.y > 472) return h;  // (0x32730..0x3274e inclusive gate)
    if (p.x >= kFleetGutterX0) {
        h.kind = p.y < kFleetGutterMidY ? FleetHit::ArrowUp
                                        : FleetHit::ArrowDown;
        return h;
    }
    if (p.y < topY) return h;
    const int row = (p.y - topY) / kFleetRowPitch;
    if (row >= kFleetVisibleRows) return h;
    h.kind = FleetHit::Row;
    h.row = row;
    return h;
}

FleetRowAction fleetRowKindAction(const ascend::game::ShipInTransit& ship) {
    // The vendor kind byte [item+0x58] mapped onto the port's record split
    // (law + citations: the fleetlist.h block). kind 3 (orbiting) is the
    // orbiters_ vector; a fleet_ record is kind 4 (in system) while it holds
    // no order and kind 5 (in transit) while it marches to an orderTarget —
    // the same mapping the march loop and shipLeaveOrbit already use
    // (campaign.cpp: leave-orbit clears orbitStar and sets target = from with
    // orderTarget left < 0 = HOLD in system; the march sets orderTarget and
    // the landing pass moves the record back into orbiters_, kind 3).
    if (ship.orbitStar >= 0) return FleetRowAction::PlanetView;   // kind 3
    if (ship.orderTarget >= 0) return FleetRowAction::PopScreen;  // kind 5
    return FleetRowAction::SystemView;                            // kind 4
}

}  // namespace ascend::ui
