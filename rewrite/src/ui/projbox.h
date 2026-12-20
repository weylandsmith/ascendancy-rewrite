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
//     IDLE    0x3cf41 getter(36) "No Project" at y-anchor 10; IF
//             WORD[PL+0x42] == WORD[PL+0x4c] (pop == used) a SECOND draw at
//             0x3d152..0x3d186 puts getter(40) "(No Free Population)" at
//             y-anchor 25 (ebx=0x19) and falls through into the "No Project"
//             draw at 0x3d18b (ebx=0xa). Two INDEPENDENT centred draws —
//             tPROJ-NONE F8/F9 REFUTE the earlier "appended into one draw
//             call at buffer+4" note (the movsd x5 at 0x3d181 copies the
//             RECT struct, not text). No wrap law and no embedded newline
//             are involved: getter(40)'s raw bytes carry no break char
//             (static.txt slot 40, F0) and the wrap bound x1-x0 = 169 px
//             (windows.txt 463,8..632,106) exceeds the widest string
//             ("(No Free Population)" = 99/109 px on the .fnt proxy faces,
//             smfont/bigfont measured) so the greedy wrap 0x2fc0e cannot
//             fire. jne 0x3d150 skips line 2 when free pop exists.
//     THE TWO-LINE PAIR LAW (tPROJ-NONE F9, full esp-accounted trace
//             0x3cbb1..0x3d1b7; 0x2fb38 ret 0x10 verified 0x2fdd9): the box
//             draws line 1 at y-anchor 0xa (draw2 0x3d18b, ecx = the ptr
//             stashed at frame+0x44: getter(36) idle, planitem name30 table
//             ptr 0x73e40+item*40+0xa stored 0x3d0c1 in BOTH armed and
//             ordered arms) and line 2 at y-anchor 0x50=80 (draw1 preamble
//             0x3d123, ebx=0x50, ecx = the S buffer holding the sprintf'd
//             ETA / "No Progress" / "Pick a Location") — EXCEPT the idle
//             no-pop arm, whose line 2 sits at y-anchor 0x19=25. ARMED
//             (widget BYTE[+0xab] != 0xff) ALSO draws the armed item's NAME
//             as line 1: the armed path falls through 0x3d045 (its
//             frame+0x68 byte holds the item id, not 0xff) into the shared
//             name-stash 0x3d096..0x3d0c1 with bx=0xffff -> helper 0x3c84c.
//             FLAGS&0x20 ordered rows skip the sprintf (0x3cfd2), leaving
//             buffer S stale — t428 witness B (Scientist Takeover) saw
//             nothing there; the port renders name-only (honest residual).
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

// The box's lines for one planet, top to bottom, vendor strings verbatim
// (tPROJ-NONE F9 arm table: line 1 at y-anchor 10 = name/"No Project",
// line 2 at y-anchor 80 (armed/ordered) or 25 (idle no-pop)):
//   armedItem >= 0       -> {armed-name, "Pick a Location"}
//   ordered, flags&0x20  -> {name}                    (no ETA — special item)
//   ordered, days == -1  -> {name, "No Progress"}
//   ordered, else        -> {name, "<n> day(s) until completion"}
//   idle, free pop       -> {"No Project"}
//   idle, pop == used    -> {"No Project", "(No Free Population)"}
// Out-of-domain star / unknown armed item: {"No Project"} (refuse-not-crash).
std::vector<std::string> projectBoxLines(const ascend::game::Campaign& camp,
                                         int star, int armedItem);

// Line-2 y-anchor within the PLBUILD panel: 25 for the idle no-pop pair
// (draw1 ebx=0x19 at 0x3d162), 80 for the armed/ordered line 2 (draw1
// ebx=0x50 at 0x3d133; 0x2fb38 adds it to the rect y0 via 0x2f8a0).
// Returns -1 when the arm has no second line (idle-with-free-pop, and the
// FLAGS&0x20 ordered arm whose line-2 buffer stays stale — t428 witness B).
int projectBoxLine2Y(const ascend::game::Campaign& camp, int star,
                     int armedItem);

// True iff the idle box must draw line 2 getter(40) "(No Free Population)"
// (0x3d148: WORD[PL+0x42] == WORD[PL+0x4c], pop == used; jne 0x3d150 skips).
bool projectBoxNoFreePop(const ascend::game::Campaign& camp, int star);

// tP9-SHOPART (playtest-9: the box shows the Orbital Missile Base icon when
// project = Ship — record 23 of planitem.shp is NOT ship art). THE ITEM-23
// SWAP LAW AT THE PROJECT-BOX DRAW SITE, read 2026-12-20 from the box body
// 0x3cbb1..0x3d120 (work/ascend_restored.bin base-0; walkthrough
// docs/re/_wip_t631SHIPLISTCAP3.md C10; the same swap+scale law witnessed
// LIVE at the row site by dbg-tSHIPLISTCAP3a1-20261220-112517 stop scr15#0:
// swapped lib 0x3be78c magic "1.10" count 4, rec 0, scale word 0x8000).
// EVIDENCE-ROLE: TRIGGER = the PLBUILD box paint pass (PRESENTATION path
// only — no state mutation).
// The ordered arm 0x3cfcb stores [esp+0x68] = pending item; 0x3d041 loads
// bx = WORD[PL+0x52] (the pending cell; item 35 skips the load at 0x3d03b);
// 0x3d055 dispatches cell == 0xffff -> helper 0x3c84c, else helper 0x3c8b0.
// BOTH helpers swap the shape lib WORD[ds:0x6fd80] (planitem) to
// WORD[ds:0x6fd60 + 2*owner] (the OWNER's hull lib, the tSYS2-SHIPART slot
// law) for item 0x17:
//   ITEM branch 0x3c888..0x3c8a6: owner = BYTE[PL+0x57] (the PLANET's
//     owner), record FORCED 0 (0x3c8a6 `mov word ptr [ecx], 0`).
//   CELL branch 0x3c91a..0x3c970: cell item byte == 0x17 resolves the
//     cell's ship record via 0x396cc; owner = [ship+0x54]>>16 (0x49c5e
//     asserts == planet owner), record = BYTE[ship+0xaa] hull class
//     (assert < 4 at 0x3c94e). The port's analog of the kind-1 record's
//     class is Campaign::pendingHullClassFor (tORBIT-CELL-B: the paint
//     reads the class the ORDER created, which the HULL button restamps).
// SCALE: 0x3d087 `mov edi,0x10000` / 0x3d08c `cmp bl,0x17` / 0x3d091
// `mov edi,0x8000` — edi is pushed twice at 0x3d0e7/0x3d0e8 into the
// 0x5d5a1 blit as the SX/SY 16.16 pair (shp.md S29): item 23 draws at 0.5,
// every other item at 1.0.
// Returns {hull=true, rec} for the hull-lib draw (owner = the star's owner
// at BOTH branches, per the citations above), {hull=false, item} for the
// planitem default draw, {hull=false, -1} when nothing draws (idle box:
// 0x3d045 [esp+0x68]==0xff jumps to the idle leg 0x3d143, no art).
// NAMED LAW (armed arm): the pick arm (0x3cf56 cl = widget+0xab != 0xff)
// stores [esp+0x68] = the ARMED item and jmps 0x3cf91 -> 0x3d045, skipping
// the 0x3d041 cell load; ebx was zeroed at 0x3cbb8 and bl set to 0xff at
// 0x3cf3c, so edx = 0xffff at 0x3d050/0x3d052 dispatches the ARMED item to
// the ITEM helper 0x3c84c — an armed Ship pick draws the hull lib at rec 0,
// scale 0.5 (edi is set at 0x3d087..0x3d091 AFTER the dispatch, keyed on
// [esp+0x68] alone). No seam: the armed arm is fully derived.
struct ProjectBoxArt {
    bool hull = false;  // true -> owner's hull lib; false -> planitem lib
    int rec = -1;       // record within that lib (-1 = draw nothing)
};
ProjectBoxArt projectBoxArt(const ascend::game::Campaign& camp, int star,
                            int armedItem = -1);

}  // namespace ascend::ui
