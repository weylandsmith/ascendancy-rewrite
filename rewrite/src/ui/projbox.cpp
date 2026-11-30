// SPDX-License-Identifier: GPL-3.0-or-later

// tPROJ-ETA: Current-project box law (PLBUILD, state 17). Citations in
// projbox.h; working notes docs/re/_wip_tPROJETA.md.
#include "ui/projbox.h"

#include "game/campaign.h"

namespace ascend::ui {

int projectBoxDays(int cost, int acc, int ind) {
    // FUN_0x47010 verbatim: ind <= 0 -> 0xffff sentinel (-1 here); else
    // (cost-acc-1)/ind + 1 [sub ecx,edx; lea edx,[ecx-1]; sar 0x1f; idiv
    // ebx; inc eax], then 0x47029 `cmp eax,1 / jge / mov eax,1` clamps to
    // >= 1. The vendor's idiv truncates toward zero, matching C++11.
    if (ind <= 0) return -1;
    const int d = (cost - acc - 1) / ind + 1;
    return d < 1 ? 1 : d;
}

std::vector<std::string> projectBoxLines(const ascend::game::Campaign& camp,
                                         int star, bool pickArmed) {
    // ARMED leg 0x3cf56..0x3cf91: a list pick awaits the tile click.
    if (pickArmed) return {"Pick a Location"};
    const int item = camp.pendingItemFor(star);
    if (item < 0) return {"No Project"};  // default leg 0x3cf41
    const auto* it = camp.planetItem(item);
    if (!it) return {"No Project"};       // refuse-not-crash
    std::vector<std::string> lines{it->name};  // name draw is UNGATED (F7)
    // FLAGS gate 0x3cfc0..0x3cfd2: WORD[0x73e46 + item*40] & 0x20 skips the
    // ETA leg entirely (special one-shot items; no normal structure).
    if ((it->flags & 0x20) != 0) return lines;
    const auto cw = camp.channelWordsFor(star);
    const int days = projectBoxDays(it->cost, camp.buildAccFor(star), cw.ind);
    if (days < 0) lines.push_back("No Progress");  // 0x3d00e getter(39)
    else
        lines.push_back(std::to_string(days) + " day" +
                        (days == 1 ? "" : "s") + " until completion");
                        // getter(38) + plural pair getter(28)/getter(29)
                        // at 0x3cfdc..0x3d004
    return lines;
}

bool projectBoxNoFreePop(const ascend::game::Campaign& camp, int star) {
    // 0x3d143: cmp WORD[PL+0x42], WORD[PL+0x4c] (pop == used).
    return static_cast<int>(camp.planetAt(star).pop) ==
           camp.usedPopFor(star);
}

}  // namespace ascend::ui
