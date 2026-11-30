# tPROJ-ETA working log (D38 item 2) — 2026-11-30

TASK (STATE.md NEXT ACTION, USER PLAYTEST 5 verbatim authority DECISIONS.md:1215):
"In the current project box in the upper right, when a project is selected, it
should display the time to completion (IE, '30 days until completion')".
RE-DERIVE the string AND the number. Strict-close: only the cited computation
closes anything.

## F1 — THE PHRASE EXISTS IN THE VENDOR BANK (assignment branch (a) is NOT an
## honest negative). [verified, extracted/ascend00/static.txt]
`grep -rn -i "until completion" extracted/` returns EXACTLY three slots:
  static.txt:147  slot #38  "%d day%s until completion"          (planwin.cpp region)
  static.txt:256  slot #87  "%d day%s until completion"          (psqwin.cpp region)
  static.txt:387  slot #139 " - %d day%s until completion"       (status.cpp region)
Slot numbering law: static.txt is a commented index ("// N" above each quoted
string) — banked precedent t402 (_wip_t402.md S3: getter args are
`mov EAX,imm32` + `call 0x21a20`, regparm, NOT push).
Neighbour slots in the planwin region (file lines 140-155):
  #36 "No Project" / #37 "Pick a Location" / #38 "%d day%s until completion" /
  #39 "No Progress" / #40 "(No Free Population)".
=> the planwin family is the current-project-box vocabulary (it carries BOTH the
ETA line and the no-project + no-free-pop lines, i.e. D38 items 2 AND 3).

## F2 — ONE CALL SITE PER SLOT, ALL INSIDE THE PLANET-WINDOW DISPATCHER
[verified scripts census over work/ascend_restored.bin code range
0x14bb0..0x82bb0, pattern `b8 <idx:3> 00` + `e8 rel32->0x21a20` within 16 B:]
  getter 36 "No Project"                  -> 0x3cf41   (1 site)
  getter 37 "Pick a Location"             -> 0x3cf65   (1 site)
  getter 38 "%d day%s until completion"   -> 0x3cff4   (1 site)
  getter 39 "No Progress"                 -> 0x3d00e   (1 site)
  getter 40 "(No Free Population)"        -> 0x3d152   (1 site)
  getter 84 "Automated "                  -> 0x3dfc8
  getter 85 " on %s Square"               -> 0x3e006
  getter 86 "No progress" (lowercase p!)  -> 0x3e0ab
  getter 87 "%d day%s until completion"   -> 0x3e0f1
  getter 89 "%s Square"                   -> 0x3e17c
Containment (work/functions_full.tsv, base-0 addr == file offset):
  0x3cf41 / 0x3d152 / 0x3e0f1 all sit inside fn 0x3aa0a (size 0x3938) — the
  SAME function tPF-6b identified as the planet-window msg dispatcher
  (PLANLIST fill 0x3b6f3, planets-ui.md S15). So both families are arms of one
  dispatcher; the #36-40 arm and the #84-89 arm are DIFFERENT messages.
NOT YET DERIVED: which arm paints the upper-right box, and the day count.


## F3 — THE UPPER-RIGHT BOX STRING IS static.txt #36-40, ONE PAINT BODY
## 0x3cbb1..0x3d18x [verified disasm work/ascend_restored.bin base-0]
The body opens 0x3cbb1 (`push ebx/ecx`, `sub esp,0x6c`) immediately after the
PLPOP pip painter (planets-ui.md S4 cites 0x3ce39..0x3cef8 as its tail — the
panels are painted in windows.txt order; ghp5 attributes the whole mega-range
to fn 0x3aa0a, boundary coarse — cite the BODY range, not the fn).
DAT_0043508 == the planet-record pointer PL (same register used by the t402
status law: +0x42 pop / +0x4c used / +0x44 IND / +0x50 acc / +0x52 pending
cell / +0x54 pending item; owner byte +0x57).

STRING LAW, instruction-exact (local buffer = string, [esp+0x68] = item byte):
  DEFAULT  0x3cf41 getter(36) "No Project" stored as the string,
           [esp+0x68] := 0xff.
  ARMED    0x3cf56 cl := BYTE[widget+0xab]; if cl != 0xff -> 0x3cf65
           getter(37) "Pick a Location", [esp+0x68] := cl, DONE (0x3cf91).
           (widget+0xab is the PLBUILD-arm byte; PLBUILD SENDPARAM1=1 clears
           word[widget+0xae] per tLISTLABEL, windows.txt ln1615.)
  ORDERED  0x3cf96 ch := BYTE[PL+0x54]; ch == cl(0xff) -> keep "No Project";
           else [esp+0x68] := ch (0x3cfcb) and build the ETA:
             days := call 0x39558 (ch as edx-path, see F4);
             FLAGS check 0x3cfb4..0x3cfd2: eax = ch*5; ax :=
               WORD[0x73e46 + ch*40] == planitem record FLAGS u16@+6 (OQ-014
               map; the COST read 0x73e48+idx*40 is the SAME stride) ;
               (FLAGS & 0x20) != 0 -> NO ETA line at all (0x3d036 tail).
             days == 0xffff -> 0x3d00e getter(39) "No Progress" (verbatim
               copy, capital N/P);
             else 0x3cfdc..0x3d004: plural pair getter(28)"" iff days==1 else
               getter(29)"s", then sprintf(call 0x76c79) with
               getter(38) "%d day%s until completion" — NO leading " - "
               (that dash belongs to the STATUS-LIST slot #139 only).
  NO-POP   0x3d143 (reached when [esp+0x68]==0xff): if WORD[PL+0x42] ==
           WORD[PL+0x4c] -> getter(40) "(No Free Population)" is appended to
           the buffer (0x3d152, buffer+4, then draw via 0x2fb38) — i.e. the
           vendor box reads "No Project(No Free Population)" on ONE draw call
           when the colony is at used==pop with nothing ordered. [The D38-3
           ask's TWO-LINE shape is tPROJ-NONE\'s question; the append site and
           predicate are now cited for it for free.]
  PEN      0x3cf01..0x3cf1b: pen 0xf2 (242); 0x96 (150, grey) when the draw
           arg is 0 AND BYTE[PL+0x57] == BYTE[0x7458e] (owner == the human
           race word). Text pos = widget+4 (0x3cf21/0x3cf32 call 0x5e940),
           frame via 0x1fc34/0x5caac like the popup family.

## F4 — THE NUMBER: FUN_00039558 -> FUN_000394d8 -> FUN_0x47010
[verified disasm; t402 banked the shape, this iteration re-read it verbatim
for the box leg and found TWO details t402 did not state:]
  0x39558: esi := WORD[PL+0x44] (IND); bl := BYTE[PL+0x54] (pending item);
           dx := WORD[PL+0x52] (pending CELL); cx := WORD[PL+0x50] (acc);
           call 0x394d8 (cost resolver) -> eax = cost; ebx := IND; edx := acc;
           call 0x47010 -> eax = days.
  0x394d8 (COST RESOLVER): edi := dx arg (cell). If cell != 0xffff, bl is
           RE-READ as the per-cell slot item BYTE[[PL+0x10] + cell*4 + 1]
           (tPLACE-1 slot law); bl == 0xff -> return 0xffff.
           bl == 0x17 (23) -> shipyard leg (cost from [PL+0x77] when the
             slot state byte == 2, else call 0x4a41c) — NOT modelled (named).
           else cost := WORD[0x73e48 + bl*40] (planitem COST u16@+8).
           bl == 0x23 (35) AND cell-word[PL+0x52] == si(arg) -> cost *= 3
             (the Automation x3 leg t402 named unmodelled — CONFIRMED present
             on THIS call path too).
  0x47010 (DAYS): IND <= 0 -> 0xffff; else eax := (cost-acc-1)/IND + 1
           == ceil((cost-acc)/IND) [sub ecx,edx; lea edx,[ecx-1]; sar 0x1f;
           idiv ebx; inc eax]. NEW THIS ITERATION [verified 0x47029..0x4702e]:
           `cmp eax,1 / jge / mov eax,1` — the result is CLAMPED TO >= 1
           (a completed-but-unresolved queue can never render "0 days").


## F5 — WHICH BOX + STATE MACHINE; TENSION WITH t428 WITNESS B
windows.txt: PLBUILD is the windows.txt RIGHTMOST top panel 463,8-632,106
(ln1604, HELPINDEX plbuild; kPlanetPanels[4] verbatim). planet.txt ln151-153
(vendor's own tutorial): "The rightmost panel at the top of this screen is the
Current Project area. It displays the current planetary project, or indicates
if no project is selected." — the body 0x3cbb1 composes EXACTLY that
vocabulary (#36 No Project / #37 Pick a Location / #38 ETA / #39 No Progress /
#40 No Free Population), so 0x3cbb1 IS the Current-Project box painter.
FLAG GATE [verified planitem.txt + economy.cpp packFlags]: the skipped-ETA
class FLAGS&0x20 = flag-bit POSITION 5 = exactly the special one-shot items
(Alien Hospitality / Interstellar Trucking / Endless Party / Scientist
Takeover carry "1 5"); Factory FLAG 1 (bit 0), Lab 1, Agriplot 1, Tractor Beam
bit 2, Shields bit 3, Outpost bit 6 — NO normal structure has bit 5, so every
human-orderable structure GETS the ETA line.
TENSION: t428 witness B (work/r1/screens/t254/02_planet_detail.png) recorded
PLBUILD as "name text top-centre + planitem thumbnail, NO days line". If the
t1086 planet had a pending project the code says an ETA line must exist.
RESOLUTION PENDING — vision re-read of the same capture (below).


## F6 — TENSION RESOLVED: t428 WITNESS B SAT ON THE FLAGS&0x20 SKIP ARM
[verified this iteration, vision re-read of the SAME capture t428 cited
(work/r1/screens/t254/02_planet_detail.png) + planitem.txt]: the t1086
PLBUILD box reads "Scientist Takeover" + thumbnail, NO days line. planitem.txt
"Scientist Takeover ... 32 1 5 255" = flag POSITIONS {0,5} -> FLAGS bits 0|5,
bit 5 == 0x20 == EXACTLY the gate at 0x3cfcb `and al,0x20 / jne 0x3d036` that
SKIPS the ETA line. So t428's "the vendor panel shows NO days line (witness
B)" was a TRUE observation of the EXCEPTION arm generalized to a law; the
vendor draws the ETA for every item WITHOUT bit 5 (no normal structure has
bit 5 — bit-5 rows are only Alien Hospitality / Interstellar Trucking /
Endless Party / Scientist Takeover). The user's D38-2 complaint is therefore
CONSISTENT with the vendor code AND with t428's pixels.
LAYOUT NOTE [unverified]: the box body copies widget+0x54+4 rect + template
0x6704 at 0x3cf21..0x3cf32 and draws via 0x2fb38; the exact y of the ETA line
relative to name/thumbnail is NOT derived — port placement labelled choice.


## F7 — BOX BODY TAIL 0x3d045..0x3d120 [verified disasm]
After the string build: 0x3d045 if [esp+0x68]==0xff -> the no-project leg
(F3 NO-POP); else bx := the cell word (0x3d041 `mov bx,[PL+0x52]`): cell
0xffff -> call 0x3c84c, else call 0x3c8b0 (icon/pen helpers); then
0x3d096..0x3d0c1 loads the ITEM NAME pointer = 0x73e40 + item*40 + 0xa
(planitem name30@+10, OQ-014 map) and 0x3d0d7..0x3d0e0 draws via 0x1fc34
(font/pos) + 0x2fed0. KEY STRUCTURAL FACT: the name draw is NOT gated by
FLAGS&0x20 — the 0x3cfcb skip jumps past the DAYS-line build only. So the
vendor box = NAME always (when ordered) + ETA line only when flags bit 5
clear. The days string is built into its own buffer at 0x3cfff BEFORE the
tail overwrites [esp+0x44] with the name pointer => two draw calls; the
relative y of the two lines is NOT statically resolved (the 0x2fb38/0x2fed0
pos args come from stack copies of widget+4) — port placement stays a
labelled choice; the STRING and NUMBER are cited.

## F8 — PORT (SHIPPED)
- NEW pure module rewrite/src/ui/projbox.{h,cpp}: projectBoxLines(camp, star,
  armed) -> vector<string> per F3/F7 (armed = the PLBUILD list-open state,
  the widget+0xab analog — port state, labelled); projectBoxDays = the cited
  FUN_0x47010 (clamp >= 1 per F4).
- statuslist.cpp statusDays: `return d < 0 ? 0 : d` -> `return d < 1 ? 1 : d`
  (the 0x47029 cmp/jge/mov 1 clamp; the old labelled clamp was WRONG).
- ui.cpp PLBUILD paint: name + "N day(s) until completion" line when ordered
  and !(flags&0x20); "No Project" + "(No Free Population)" append when idle &
  pop==used; "Pick a Location" when armed (the transient pick-hint block at
  0x3086 yields to the armed string so the box cannot show two states).
- PINS tests/test_projbox_tprojeta.cpp.
