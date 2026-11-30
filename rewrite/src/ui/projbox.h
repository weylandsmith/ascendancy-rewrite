// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// tPROJ-ETA: THE CURRENT-PROJECT BOX LAW (D38 item 2, user PLAYTEST 5:
// "In the current project box in the upper right, when a project is selected,
// it should display the time to completion (IE, '30 days until completion')").
// PLBUILD is the windows.txt rightmost top panel 463,8-632,106 (ln1604);
// planet.txt ln151-153 verbatim: "The rightmost panel at the top of this
// screen is the Current Project area." Pure (no SDL); the planetwin/statuslist
// precedent. Full working notes: docs/re/_wip_tPROJETA.md F1-F8; law block
// docs/re/planets-ui.md S22.
//
//   THE STRING LAW [verified disasm work/ascend_restored.bin base-0, box body
// 0x3cbb1..0x3d120 (ghp5 boundary coarsely attributes the range to fn
// 0x3aa0a — cite the body), static.txt planwin slots #36..#40]:
//     ARMED   widget BYTE[+0xab] != 0xff  -> 0x3cf65 getter(37)
//             "Pick a Location" (a list pick awaits the tile click — the
//             port's planetPick state).
//     ORDERED BYTE[PL+0x54] != 0xff       -> NAME line ALWAYS (0x3d096..
//             0x3d0e0 loads 0x73e40 + item*40 + 0xa = planitem name30@+10,
//             OQ-014 map, and draws it ungated), PLUS the ETA line built at
//             0x3cfdc..0x3d004: sprintf getter(38) "%d day%s until completion"
//             with the plural pair getter(28)"" iff days==1 else getter(29)"s"
//             (static #28/#29) — NO leading " - " (that dash is the STATUS
//             -LIST slot #139 law only).
//             FLAGS GATE 0x3cfc0..0x3cfd2: WORD[0x73e46 + item*40] (planitem
//             FLAGS u16@+6) & 0x20 != 0 -> NO ETA line. Bit 5 == the special
//             one-shot items only (Alien Hospitality / Interstellar Trucking
//             / Endless Party / Scientist Takeover carry flag position 5 in
//             planitem.txt); NO normal structure has it. This resolves the
//             t428 "witness B shows no days line" tension: t1086's box held
//             Scientist Takeover — the exception arm, not the law.
//             days == 0xffff -> 0x3d00e getter(39) "No Progress" (capital P).
//     IDLE    0x3cf41 getter(36) "No Project"; the no-project tail 0x3d143
//             APPENDS getter(40) "(No Free Population)" at buffer+4 iff
//             WORD[PL+0x42] == WORD[PL+0x4c] (pop == used). The append SITE
//             is cited here; whether/how it renders on a SECOND line is
//             tPROJ-NONE's wrap question — noFreePopSuffix() exposes it, the
//             paint site keeps drawing "No Project" alone until that lands.
//
//   THE NUMBER [verified 0x39558 -> 0x394d8 -> 0x47010, re-read verbatim for
// this leg]: IND := WORD[PL+0x44] (port channelWordsFor().ind), acc :=
// WORD[PL+0x50] (buildAccFor); cost := WORD[0x73e48 + item*40] (planitem
// COST u16@+8) with two named unmodelled legs (the 0x394d8 0x17 shipyard
// cost and the 0x39545 Automation x3, both inherited from t402's seam);
// FUN_0x47010: IND <= 0 -> 0xffff sentinel, else
// days = (cost-acc-1)/IND + 1 == ceil((cost-acc)/IND), and — NEW this
// iteration, 0x47029..0x4702e `cmp eax,1 / jge / mov eax,1` — the result is
// CLAMPED TO >= 1 (the old port clamp at 0 was wrong; fixed in
// statusDays() too, with its pin).

#include <string>
#include <vector>

namespace ascend::game { class Campaign; }

namespace ascend::ui {

// The cited FUN_0x47010: ind <= 0 -> -1 (the 0xffff sentinel); else
// ceil((cost-acc)/ind) clamped >= 1 (0x47029).
int projectBoxDays(int cost, int acc, int ind);

// The box's lines for one planet, top to bottom, vendor strings verbatim:
//   pickArmed            -> {"Pick a Location"}
//   ordered, flags&0x20  -> {name}                    (no ETA — special item)
//   ordered, days == -1  -> {name, "No Progress"}
//   ordered, else        -> {name, "<n> day(s) until completion"}
//   idle                 -> {"No Project"}  (suffix see below)
// Out-of-domain star: {"No Project"} (refuse-not-crash).
std::vector<std::string> projectBoxLines(const ascend::game::Campaign& camp,
                                         int star, bool pickArmed);

// True iff the idle box must append getter(40) "(No Free Population)"
// (0x3d143/0x3d152: WORD[PL+0x42] == WORD[PL+0x4c]). Exposed for
// tPROJ-NONE; NOT drawn until that row's wrap law lands.
bool projectBoxNoFreePop(const ascend::game::Campaign& camp, int star);

}  // namespace ascend::ui
