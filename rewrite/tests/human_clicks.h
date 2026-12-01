// SPDX-License-Identifier: GPL-3.0-or-later
// tHUMANBUILD-1 (D37 item 1, 2026-11-29): the human queue NEVER arms itself
// (campaign.cpp selector: `if (!aiPick) continue;` — vendor law FUN_0003ea54
// gates the selector on planet-record +0x5a != 0 for the LOCAL race, all
// owned human planets read 0, docs/re/income-law.md S-T341/S-T342; user law
// "it shouldn't auto-build for the human player"). Fixtures that need a
// player ECONOMY therefore must PLAY THE CLICKS the user plays: queue via
// Campaign::orderProject (the UI build rows), the only legal human arming
// path. HumanClicks replays the user's own early-game report ("I queue up a
// structure and a technology on the first turn ... Then I manually select
// the next project"): Factory, then Laboratory, re-ordered whenever the
// queue empties and the gates admit it (0x388e2 one-pending, 0x388f7 free
// pop). This is a TEST-SIDE policy standing in for a live player; it is not
// engine law and lives nowhere in src/.
#pragma once

#include <string>
#include <vector>

#include "game/campaign.h"

namespace ascend::test {

class HumanClicks {
  public:
    explicit HumanClicks(ascend::game::Campaign& c,
                         std::vector<std::string> want = {"Factory", "Laboratory"})
        : c_(c), want_(std::move(want)) {}

    // Call once per campaign turn AFTER advance() (and once before the first
    // advance to model the day-1 click). Arms the home queue with the next
    // wanted row the vendor order gates admit; a rejected order is retried
    // next turn (free-pop lock dissolves at the growth step, tbl1 law).
    void click() {
        if (home_ < 0) {
            for (const auto& s : c_.galaxy().stars)
                if (c_.starOwner(s.id) == ascend::game::kPlayer) { home_ = int(s.id); break; }
        }
        if (home_ >= 0 && c_.pendingItemFor(home_) < 0 &&
            next_ < int(want_.size())) {
            const int id = c_.itemByName(want_[next_]);
            if (id >= 0 && c_.orderProject(home_, id)) ++next_;
        }
        // tRESEARCH-EVENT research click: the vendor NEVER auto-picks for the
        // human (DAT_0x764ae self-managed default, campaign.cpp researchPhase
        // law) — a fixture that needs a research ECONOMY must play the disk
        // click the user plays (the persona above already queues "a technology
        // on the first turn"). Policy: while the queue is idle (target word
        // 0xffff analog), pick the LOWEST legal available row (a human picks
        // an empty disk; legality = researchview setStudy law: unowned + all
        // prereqs owned). Test-side policy, not engine law.
        if (researchOn_ && c_.queuedTechFor(ascend::game::kPlayer) < 0) {
            const auto* tree = c_.researchTree();
            if (tree) {
                for (int r = 0; r < tree->mainCount(); ++r) {
                    if (c_.techRowOwnedFor(ascend::game::kPlayer, r)) continue;
                    bool ok = true;
                    for (int p : tree->all()[r].prereqs)
                        if (!c_.techRowOwnedFor(ascend::game::kPlayer, p)) { ok = false; break; }
                    if (ok) { c_.setQueuedTechFor(ascend::game::kPlayer, r); break; }
                }
            }
        }
    }

    // Fixtures that deliberately test the IDLE law (no research clicks) call
    // this; the default models the user who does queue research (tRESEARCH-
    // EVENT fixture law above).
    void setResearchClicks(bool on) { researchOn_ = on; }

  private:
    ascend::game::Campaign& c_;
    std::vector<std::string> want_;
    int next_ = 0;
    int home_ = -1;
    bool researchOn_ = true;
};

}  // namespace ascend::test
