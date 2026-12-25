// SPDX-License-Identifier: GPL-3.0-or-later

// t402 PLANETS LIST row-assembly law — see statuslist.h for the citations.
// Pure data + string math (no SDL), compiled into run_tests directly
// (planetwin.cpp precedent). Working notes: docs/re/_wip_t402.md.
#include "ui/statuslist.h"

#include <algorithm>
#include <cstdio>

namespace ascend::ui {

// static.txt #41-45 and #46-56 verbatim; slot order verified == runtime
// table order by the content-anchor census (r402_sizetype_census.py PASS).
static const char* kSizeWords[5] = {"Tiny", "Small", "Medium", "Large",
                                    "Enormous"};
static const char* kTypeWords[11] = {"Husk",      "Primordial", "Congenial",
                                     "Eden",      "Mineral",    "Supermineral",
                                     "Chapel",    "Cathedral",  "Special",
                                     "Tycoon",    "Cornucopia"};

const char* statusSizeWord(int sizeIdx) {
    return (sizeIdx >= 0 && sizeIdx < 5) ? kSizeWords[sizeIdx] : nullptr;
}
const char* statusTypeWord(int typeIdx) {
    return (typeIdx >= 0 && typeIdx < 11) ? kTypeWords[typeIdx] : nullptr;
}

std::string statusLine1(const std::string& name, int sizeIdx, int typeIdx,
                        bool selfManaged) {
    // 0x5077f: name replaced by #137 when the self-managed word is -1.
    const std::string shown = selfManaged ? std::string("Self-Managed") : name;
    const char* sw = statusSizeWord(sizeIdx);
    const char* tw = statusTypeWord(typeIdx);
    if (!sw || !tw) return shown;  // refuse-not-crash; no fabricated word
    char buf[256];
    // #136 verbatim "(%s %s Planet)"; the witness shows name + " " + form.
    std::snprintf(buf, sizeof(buf), "%s (%s %s Planet)", shown.c_str(), sw,
                  tw);
    return std::string(buf);
}

std::string statusLine2(const std::string& itemName, int days,
                        bool skipProgress) {
    // Suffix per 0x50809..0x50876; skipProgress = item flags bit 2 (0x507fc).
    std::string suffix;
    if (!skipProgress) {
        if (days < 0) {  // 0xffff sentinel leg
            suffix = " - No Progress";  // #138 verbatim
        } else {
            // #139 " - %d day%s until completion", pair #28/#29 (CITED at
            // 0x5084e/0x50855: singular iff days == 1).
            char buf[64];
            std::snprintf(buf, sizeof(buf), " - %d day%s until completion",
                          days, days == 1 ? "" : "s");
            suffix = buf;
        }
    }
    char buf[256];  // #140 "Building %s%s"
    std::snprintf(buf, sizeof(buf), "Building %s%s", itemName.c_str(),
                  suffix.c_str());
    return std::string(buf);
}

std::string statusLine2NoProject(bool noFreePopulation) {
    // #141 "No Project"; #142 "   (No Free Population)" THREE leading
    // spaces byte-exact, appended iff pop == used (0x508da cmp).
    return noFreePopulation ? std::string("No Project   (No Free Population)")
                            : std::string("No Project");
}

int statusDays(int cost, int acc, int ind) {
    // FUN_0x47010 verbatim shape: ind <= 0 -> 0xffff sentinel; else
    // (cost-acc-1)/ind + 1. The Automation x3 leg (FUN_0x394d8 0x39545) is
    // NOT modelled (named seam: needs the +0x52 slot-word equality state).
    // tPROJ-ETA CLAMP FIX: 0x47029..0x4702e `cmp eax,1 / jge / mov eax,1`
    // clamps the RESULT TO >= 1 — the old "clamp at 0" was wrong (the vendor
    // can never render "0 days").
    if (ind <= 0) return -1;
    const int d = (cost - acc - 1) / ind + 1;
    return d < 1 ? 1 : d;
}

std::vector<StatusRowKey> statusPlanets(const ascend::game::Campaign& camp,
                                        int owner) {
    // t249 MEMBERSHIP LAW: exactly the planets whose owner == the player
    // race (vendor owner byte NAME+0x33, t248 PROOF 1/2 — the list holds
    // COLONISED worlds, never the bare names of a system). t406 FIX: the
    // rewrite models ONE PlanetState per star (campaign.h planets_ "per
    // star (only owned stars use it)"), so an owned star contributes
    // EXACTLY ONE row (the old loop over s.planets emitted a row per
    // star-record NAME — Amoroso II..N have no pop, no items, no queue:
    // the owner's D13 "displays planets I don't own"). The row's name is
    // the system's first planet name [documented default: the port has no
    // per-orbit ownership — which orbit is colonised is unmodelled, named
    // on the header].
    std::vector<StatusRowKey> out;
    const auto& g = camp.galaxy();
    for (const auto& s : g.stars) {
        if (camp.starOwner(s.id) != owner) continue;
        if (s.planets.empty()) continue;
        // tSYSSCR-16: the row names the star's COLONISED orbit record — the
        // drawn home orbit on the owner's home star (law 0x239af), else record 0
        // (colonised-orbit index for non-home stars is a NAMED non-port: the
        // vendor colonisation path never draws an orbit index).
        out.push_back({s.id, camp.colonisedOrbit(s.id)});
    }
    std::sort(out.begin(), out.end(), [](const StatusRowKey& a,
                                         const StatusRowKey& b) {
        return a.star != b.star ? a.star < b.star : a.planetIndex < b.planetIndex;
    });
    return out;
}

std::vector<StatusRowKey> statusWindow(const std::vector<StatusRowKey>& all,
                                       int scroll) {
    const int maxScroll =
        std::max(0, static_cast<int>(all.size()) - kStatusVisibleRows);
    const int s = std::clamp(scroll, 0, maxScroll);
    const int n = std::min<int>(kStatusVisibleRows,
                                static_cast<int>(all.size()) - s);
    return std::vector<StatusRowKey>(all.begin() + s, all.begin() + s + n);
}

namespace {
inline bool inR(const ascend::ui::Rect& r, ascend::ui::Pt p) {
    return p.x >= r.x0 && p.x <= r.x1 && p.y >= r.y0 && p.y <= r.y1;
}
}  // namespace

// t405 UNIFIED HIT-MAP. Precedence: arrow boxes (painted over the list in
// the vendor backdrop) -> scroll column (inert; a trough/thumb click must
// NOT scroll or select — the old port let the row band swallow x 566..632)
// -> row bands. Points outside the list interior hit nothing.
StatusHitResult statusHitFor(Pt p, int topY) {
    StatusHitResult h;
    if (inR(kStatusArrowUp, p)) { h.kind = StatusHit::ArrowUp; return h; }
    if (inR(kStatusArrowDown, p)) { h.kind = StatusHit::ArrowDown; return h; }
    if (inR(kStatusScrollCol, p)) return h;  // None: trough/thumb seam
    if (const auto i = statusRowAt(p, topY)) {
        // Rows live inside the table: left frame x 7, right of the scrollbar
        // column boundary x 619 (vendor table verticals end at 619/621).
        if (p.x >= kStatusInterior.x0 && p.x < kStatusScrollCol.x0) {
            h.kind = StatusHit::Row;
            h.row = *i;
        }
    }
    return h;
}

std::optional<int> statusRowAt(Pt p, int topY) {
    // t417b: with rowsTop 57 (F3) the divider strip y47..56 is ABOVE row 0's
    // top and hits nothing — matching the vendor's black margin below the
    // (code-drawn) divider at y46.
    if (p.y < topY) return std::nullopt;
    const int i = (p.y - topY) / kStatusRowPitch;
    if (i < 0 || i >= kStatusVisibleRows) return std::nullopt;
    return i;
}

// tP10-SYSROW-DCLICK-B HOVER GATE (vendor fn 0x33320 0x33344..0x33350: the
// press posts ONLY when the list's hover word [list+0x8cd]>>16 != -1; the
// posted param IS that hover row — 0x3337c/0x33386). The hover word is
// written by the list's mouse-move message (fn 0x32f6c), so for a human
// pointer it equals the row under the press point; the port resolves it from
// the press position (SDL re-reads the pointer for a press, so the two can
// never disagree here). In-rect test 0x32730..0x3274e + the scroll-column
// exclusion (the t405 art-rect law) bound it; a row index past the end of a
// short window has no row record (fn 0x32fa4 asserts, assert 0x68d) — the
// port returns nullopt (refuse-not-crash) so the press is inert.
std::optional<int> statusHoveredRow(Pt p, int topY, int visibleRows) {
    if (p.x < kStatusInterior.x0 || p.x >= kStatusScrollCol.x0)
        return std::nullopt;  // outside the table / on the scroll column
    const auto i = statusRowAt(p, topY);
    if (!i || *i >= visibleRows) return std::nullopt;  // no row record
    return i;
}

StatusHeader statusHeaderFor(const ascend::game::Campaign& camp, int owner) {
    // PLANETS: count owned planets at call time (the vendor freezes the
    // number per screen OPEN, t249; the port recomputes per frame — named
    // seam, same value at open). SYSTEMS: sole-owner stars (FUN_00051684
    // loop; the rewrite's owner_ is a single id, so sole == owned).
    StatusHeader h{0, 0};
    const auto& g = camp.galaxy();
    for (const auto& s : g.stars) {
        if (camp.starOwner(s.id) != owner) continue;
        ++h.systems;
        // t406: one COLONISED planet per owned star (same law as
        // statusPlanets — the port's PlanetState is per star; the old
        // s.planets.size() counted bare star-record names, the "displays
        // planets I don't own" defect in header form).
        if (!s.planets.empty()) ++h.planets;
    }
    return h;
}

}  // namespace ascend::ui
