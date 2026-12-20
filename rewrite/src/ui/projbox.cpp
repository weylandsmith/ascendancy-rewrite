// SPDX-License-Identifier: GPL-3.0-or-later

// tPROJ-ETA: Current-project box law (PLBUILD, state 17). Citations in
// projbox.h; working notes docs/re/_wip_tPROJETA.md.
#include "ui/projbox.h"

#include "game/campaign.h"

namespace ascend::ui {

// kShipItem lives in ui/planetview.h (which pulls the orbital-slot law);
// re-declared here identically rather than pulling that header into the
// pure projbox module. 0x3c888 `cmp byte ptr [esp],0x17`.
constexpr int kShipItemBox = 23;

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
                                         int star, int armedItem) {
    // ARMED leg 0x3cf56..0x3cf91 + the F9 fallthrough: widget BYTE[+0xab] !=
    // 0xff draws the ARMED ITEM'S NAME as line 1 (name stash 0x3d096..0x3d0c1
    // runs with byte[S+0x68]=armed item) and "Pick a Location" as line 2.
    if (armedItem >= 0) {
        const auto* ai = camp.planetItem(armedItem);
        if (!ai) return {"No Project"};  // refuse-not-crash
        return {ai->name, "Pick a Location"};
    }
    const int item = camp.pendingItemFor(star);
    if (item < 0) {
        // IDLE arm 0x3d143: line 1 "No Project" (getter 36); line 2 getter(40)
        // iff WORD[PL+0x42]==WORD[PL+0x4c] (pop==used, 0x3d148; jne 0x3d150
        // skips it). THE D38-3 TWO-LINE SHAPE.
        if (projectBoxNoFreePop(camp, star))
            return {"No Project", "(No Free Population)"};
        return {"No Project"};  // default leg 0x3cf41
    }
    const auto* it = camp.planetItem(item);
    if (!it) return {"No Project"};       // refuse-not-crash
    std::vector<std::string> lines{it->name};  // name draw is UNGATED (F7)
    // FLAGS gate 0x3cfc0..0x3cfd2: WORD[0x73e46 + item*40] & 0x20 skips the
    // ETA leg entirely (special one-shot items; no normal structure). The
    // vendor's line-2 stack buffer stays STALE there (t428 witness B saw
    // nothing); the port renders name-only — honest residual.
    if ((it->flags & 0x20) != 0) return lines;
    const auto cw = camp.channelWordsFor(star);
    // tSYSSCR-14: the vendor days helper FUN_0x39558 calls FUN_0x394d8 at
    // 0x39573 with edx=[PL+0x52] (the PENDING slot), so the Automation x3
    // leg (0x39545 cmp bl,0x23 / 0x39550 imul eax,3) rides EVERY days
    // readout — this box included (call site 0x3cfa6). The old "two named
    // unmodelled legs" note is CLOSED for the x3 half (the 0x17 ship-design
    // leg stays out of scope: the port never queues item 23 as a project).
    const int days = projectBoxDays(
        ascend::game::buildCostWord(it->cost, item),
        camp.buildAccFor(star), cw.ind);
    if (days < 0) lines.push_back("No Progress");  // 0x3d00e getter(39)
    else
        lines.push_back(std::to_string(days) + " day" +
                        (days == 1 ? "" : "s") + " until completion");
                        // getter(38) + plural pair getter(28)/getter(29)
                        // at 0x3cfdc..0x3d004
    return lines;
}

int projectBoxLine2Y(const ascend::game::Campaign& camp, int star,
                     int armedItem) {
    // Draw1 ebx anchors, cited: 0x3d133 mov ebx,0x50 (armed/ordered line 2,
    // joined via jmp 0x3d17f) and 0x3d162 mov ebx,0x19 (idle no-pop line 2);
    // 0x2f8a0 adds ebx to the rect y0 (0x2f935..0x2f94f rect copy).
    if (armedItem >= 0) return 80;
    const int item = camp.pendingItemFor(star);
    if (item < 0)
        return projectBoxNoFreePop(camp, star) ? 25 : -1;
    const auto* it = camp.planetItem(item);
    if (!it || (it->flags & 0x20) != 0) return -1;  // stale-buffer arm
    return 80;
}

bool projectBoxNoFreePop(const ascend::game::Campaign& camp, int star) {
    // 0x3d143: cmp WORD[PL+0x42], WORD[PL+0x4c] (pop == used).
    return static_cast<int>(camp.planetAt(star).pop) ==
           camp.usedPopFor(star);
}

// tP9-SHOPART: the item-23 hull-lib swap at the PROJECT-BOX draw site.
// Full law + citations in projbox.h (box body 0x3cbb1..0x3d120, helpers
// 0x3c84c/0x3c8b0, scale pair 0x3d087..0x3d091; live witness
// dbg-tSHIPLISTCAP3a1-20261220-112517 stop scr15#0 at the row site).
ProjectBoxArt projectBoxArt(const ascend::game::Campaign& camp, int star,
                            int armedItem) {
    ProjectBoxArt a;
    // [esp+0x68] item byte: armed item (0x3cf73) else pending (0x3cfcb);
    // 0xff = idle -> 0x3d045 je 0x3d143, NO art.
    const int item = armedItem >= 0 ? armedItem : camp.pendingItemFor(star);
    if (item < 0) return a;
    // Default selector: rec := item byte (item helper 0x3c885 / cell helper
    // 0x3c903), lib stays planitem WORD[ds:0x6fd80]. Item 35 (Automation)
    // takes the ITEM helper via 0x3d03b's skip of the cell load, so its rec
    // is 35 either way — no special case needed beyond this default.
    if (item != kShipItemBox) {
        a.rec = item;
        return a;
    }
    // ITEM 23: swap to the owner's hull lib (WORD[ds:0x6fd60 + 2*owner]).
    a.hull = true;
    if (armedItem >= 0) {
        // ARMED pick: 0x3cf51 `mov ebx,0xffff` (bx = 0xffff; bl=0xff set at
        // 0x3cf3c is the hi-zeroed pair) -> 0x3d055 dispatches the ITEM
        // helper, which FORCES rec 0 (0x3c8a6 `mov word ptr [ecx], 0`).
        a.rec = 0;
        return a;
    }
    // ORDERED: the cell helper 0x3c8b0 runs (Ship has planitem flag bit1
    // clear, so 0x38b1b stored the ordered cell into pendingCell/+0x52; a
    // missing cell 0xffff falls back to the item helper -> rec 0).
    const int cell = camp.pendingCellFor(star);
    if (cell < 0) {
        a.rec = 0;  // 0x3d055 je 0x3d05d -> 0x3c84c rec-forced-0
        return a;
    }
    // The cell's byte1 is the ORDERED item (0x38b1b wrote it at order time),
    // so the ship branch 0x3c91a fires: 0x396cc resolves the cell's kind-1
    // record (created at order time 0x3f84b -> 0x40de0) and rec :=
    // BYTE[ship+0xaa] — the hull class the ORDER created, restamped by the
    // HULL button (0x4953a) = the port's pendingHullClassFor. Assert < 4
    // (0x3c94e); the port setter already refuses >= 4 (0x49540).
    const int hc = camp.pendingHullClassFor(star);
    a.rec = (hc >= 0 && hc < 4) ? hc : 0;
    return a;
}

}  // namespace ascend::ui
