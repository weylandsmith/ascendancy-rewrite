// SPDX-License-Identifier: GPL-3.0-or-later
#include "ui/speciesmenu.h"

#include <cmath>

namespace ascend::ui {

namespace ag = ascend::game;

std::vector<int> speciesSpecnumOfOwner(
    const ag::Campaign& camp, const std::vector<ag::SpeciesInfo>* roster) {
    // tSYSSCR-21: owner -> specnum IS the campaign's roster draw (vendor
    // rejection law, fn 0x22ce4 tail 0x22f6c, docs/re/income-law.md
    // S-TSYSSCR21). The campaign ctor built the dip files/abilities in that
    // order (main.cpp), so the UI MUST read the campaign's map — the old
    // ascending mirror here desynced flags/names from the actual owner's
    // spec the moment the roster stopped being ascending. `roster` stays
    // for signature stability (null-roster callers get the campaign map
    // unchanged; the name lookup below is its only remaining use).
    return camp.speciesRoster();
}

Pt speciesPortraitSlot(const Rect& fld, int k, int nslots) {
    // [measured t441 T6, t252 pair] four 109x109 repaints at r=170 about the
    // cosmos centre (234.2,238.0 ~ kCosmosWnd centre (236,239)), angles
    // 89.7/180.3/269.9/0.0 for rows 0..3. Screen y is down -> sin negated.
    // nslots<2 falls back to 4 (the measured case).
    const int n = nslots >= 2 ? nslots : 4;
    const double a = (90.0 + 360.0 / n * k) * M_PI / 180.0;
    const int cx = (fld.x0 + fld.x1) / 2, cy = (fld.y0 + fld.y1) / 2;
    return Pt{cx + int(std::lround(kSpeciesRingRadius * std::cos(a))),
              cy - int(std::lround(kSpeciesRingRadius * std::sin(a)))};
}

std::vector<SpeciesRow> speciesMenuRows(const ag::Campaign& camp,
                                        const std::vector<ag::SpeciesInfo>* roster) {
    std::vector<SpeciesRow> rows;
    const std::vector<int> specnumOfOwner = speciesSpecnumOfOwner(camp, roster);
    for (int o = 1; o < camp.ownerCount(); ++o) {
        if (!camp.playerKnows(o)) continue;  // static #11 "known" gate
        SpeciesRow r;
        r.owner = o;
        r.extinct = camp.starsOwned(o) == 0;  // static #12 "Extinct"
        if (roster && o < int(specnumOfOwner.size())) {
            r.flagSpecnum = specnumOfOwner[size_t(o)];
            for (const auto& si : *roster)
                if (si.specnum == r.flagSpecnum) { r.name = si.dipName; break; }
        }
        if (r.name.empty()) r.name = camp.ownerName(o);
        rows.push_back(std::move(r));
    }
    return rows;
}

std::string speciesMenuHeader(const ag::Campaign& camp) {
    int known = 0;
    const int total = camp.ownerCount() - 1;  // AI owners
    for (int o = 1; o < camp.ownerCount(); ++o)
        if (camp.playerKnows(o)) ++known;
    // static.txt #11 template verbatim.
    return std::to_string(known) + " of " + std::to_string(total) +
           " Species Known";
}

}  // namespace ascend::ui
