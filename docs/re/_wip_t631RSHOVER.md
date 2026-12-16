# t631-RSHOVER — THE TRIGGER THAT WRITES word[win+0x9db] (user note Research-1)

Assigned by docs/STATE.md NEXT ACTION 2026-12-16. Scope: the D46 TRIGGER half
of "hovering over a circle shows that tech's info in the right pane without
selecting it" — the RSART LANDED block banked the PRESENTATION half
(_wip_t631RSART.md F2/F9) and left "TRIGGER: UNKNOWN".

All disassembly below is from LIVE save bytes (work/r1/playcap/save/46.sav,
base B=0x1bf4d8) via scripts/t631RSHOVER_disasm.py; the restored image differs
from live at 186 bytes in 0x47614..0x47e00 and 13 bytes in 0x56a00..0x56d40,
so the RSART F11 pitfall applies to this region too — do NOT re-read it from
work/ascend_restored.bin. Disassembly dumps banked:
work/t631RSHOVER_handler.asm (0x47614..0x47e00), work/t631RSHOVER_router.asm
(0x56890..), work/t631RSHOVER_wm.asm (0x56a00..0x56d40).

## F1 RESWIN'S FULL MSG-DISPATCH MAP (measured this iteration, live bytes)

Handler 0x47614 (eax=window, edx=msg id, ebx/ecx=args; the vtable slot
[win+0xa7]+8 calling convention, t337 S2). Dispatch bytes 0x47624..0x4765c +
the 0x47d66/0x47d7f/0x47e44 tails, walked as a jump graph (a linear capstone
sweep desyncs in this region — the graph walk is the method):

    msg 0      -> 0x47662 default (parent chain 0x336b4; NO hover re-hit)
    msg 1      -> 0x47679 window INIT: clears word[win+0x9db]=0xffff (0x476f2,
                   the tRSV1 law) + self-registers the interval-0 pump msg
                   0x3a (0x47713, tPF-7 P5)
    msg 2      -> 0x47721 (the WINDOW-HIDE msg, tSYSSCR-12)
    msg 3      -> 0x47aa1 sub-dispatch on ECX (3rd arg); arms 0x47892/0x4791b/
                   0x47997/0x479d3/0x47a0e/0x47a45/0x47a6c/0x47a93/0x47ac7/
                   0x47aeb/0x47b1a and its default 0x47b33 ALL call 0x47478
    msg 4,5    -> 0x47d99 the STUDY-COMMIT arm: gate [win+0x35]!=0, THEN
                   call 0x47478 (0x47da5), THEN read word[win+0x9db] (0x47daa),
                   0xffff -> bail (0x47db7), owned-bit test (0x47dd3..0x47de5),
                   legality 0x46d3c, then commit: SFX 0x4fb30 on the audio
                   object 0x2ba638 (0x47e02..0x47e09) and the studied-row
                   store word[0x2b8492 + race*2] = word[win+0x9db] (0x47e34).
                   THE COMMIT READS THE HOVER WORD — it is not a click latch;
                   tPF-10's reading stands, now with the full arm.
    msg 6      -> 0x477e4 LEAVE arm: cancels the pending msg 8 one-shot
                   (0x56730 filter ebx=8), calls 0x47478 (0x477f8), repaints
                   via vtable [win+0xa7]+0xc when [win+0x39]&[win+0x35]&
                   [win+0x3d] all nonzero.
    msg 7      -> 0x47797 HOVER arm: QUEUES a msg-8 one-shot to itself
                   (0x5669c, ecx=8 param 4), calls 0x47478 (0x477b4), repaints
                   via [win+0xa7]+0x10 when the same three flags hold.
    msg 8      -> 0x47b33 -> call 0x47478 (the deferred hover re-check)
    msg 0x32..0x35 -> 0x47b41 latch block (rot/move pair bits 0x2b84c4; NO
                   hover re-hit)
    msg 0x38,0x39 -> 0x47d3b release leg (latch-bit clear; NO hover re-hit)
    msg 0x3a   -> 0x47c88 pump (camera latches; repaint at 0x47d2f; NO hover
                   re-hit — see the tPF-10 correction below)
    0x36,0x37, >0x3a -> 0x47662 default

CORRECTION to tPF-10 P1 ("the sub is called from EVERY arm of the message
switch ... and the fire-loop pump msg 0x3a drives that switch"): the arm list
is the above set {3(arms),4,5,6,7,8}, NOT every arm — the pump arm 0x47c88
ends at 0x47d3a `ret` and never calls 0x47478 (0x47b33 is the DEFAULT of the
msg-3 ECX sub-dispatch, not of the main switch; the main switch's default
0x47662 goes to the parent chain 0x336b4 without a re-hit). tPF-10's
behavioural conclusion (the word tracks the cursor continuously and is not a
click latch) stands — the continuous delivery is F1b's, not the pump's.

## F1b WHO DELIVERS THE HOVER MSGS — THE WM MOUSE ROUTER, PER ROUTING PASS

Router fn 0x56890 (t337 S2; re-read LIVE, work/t631RSHOVER_router.asm):
reads the mouse globals ds:0x28a4ec/0x28a4f0 (x,y), focused handle
[winmgr+0x3002]:
- point INSIDE the focused window's rect AND one of its items
  ([win+0x67]/count [win+0x69], rect containment 0x56932..0x56949):
  POSTS MSG 8 to the current focus (0x5694b mov ebx,8 -> 0x56ca4),
  MSG 6 to the current focus (0x56962), MSG 7 to the hit item's owning
  window [item+0x41] (0x5697c), then focus := [item+0x41] (0x56994).
- point inside the window but on NO item (0x569a4): msg 8 + msg 6 to the old
  focus, then focus := -1 (0x569cf).
- point outside / no focus (0x56aa4..0x56ac2): msg 7 to the old focus, focus
  := new handle.
The router's callers are ONLY 0x547f3 and 0x57014 (byte-level e8 census —
the capstone linear sweep reports ZERO callers here, a scan artifact, NOT a
refutation). 0x547f3 sits inside the MAIN-LOOP MOUSE DISPATCHER 0x54650
(t319 S5's fn: mouse-active flag ds:0x28a4ac, tracked state [core+0x24da4],
corner-detection 0x5474f..0x54783), reached on the no-button-held pass
(0x547ab cmp [0x28a4e8],-1); the same dispatcher's quiet-edge block posts
msg 6 THEN msg 7 to the focused handle (0x546db..0x54709) and the
button/corner blocks enqueue click msgs (0x547dd 0x59bf4). The broadcast fn
0x56b5c (state-wide, 9 callers) carries msgs 0xc/4/5 (0x54aa9 edx=0xc,
0x54ab2 edx=4, 0x54b23 edx=5) — the msg-4/5 broadcast is GATED at 0x54a70 on
a window flag ([winmgr-window +0x39] nonzero), so it is NOT the per-pass
hover carrier; the hover carrier is the ROUTER's msg 7 per routing pass.
(tPLN2's independent window-family reading agrees: "msg 7 hover writes ...
msg 6 (leave) -> CLEAR", docs OPEN-QUESTIONS OQ-PLNSCR item 2.)

THE CHAIN, D46-TAGGED:
  TRIGGER     per mouse-routing pass: router 0x56890 posts msg 7 to the
              window under the cursor (0x5697c), msg 6 to the focus it left
              (0x56962), msg 8 item-level (0x5694b); reswin arms msg 7 ->
              0x47797 (self-queues a msg-8 re-check), msg 6 -> 0x477e4,
              msg 8 -> 0x47b33 — all three call 0x47478. Button msgs 4/5 ->
              0x47d99 re-hit first, then commit.
  PREDICATE   0x47478's hit-test (tPF-10 P1 verbatim): reads the SAME mouse
              globals ds:0x28a4ec/f0 (live; 0x484ec/f0 restored-image alias),
              legality gate 0x46d3c, +-0x19 disc box (0x474fd..0x4752d);
              miss on every row leaves 0xffff.
  RESOLVER    0x47548 `mov word [edx+0x9db],ax` ONLY on change (0x4753a
              cmp/je), + repaint flags 0x2b84bc/0x2b84c0 cleared on change
              (0x4754f/0x47555); miss leg stores 0xffff; init clear 0x476f2.
  PRESENTATION 0x4862b..0x4865f pane row = hover ?? studied, header/days
              gated 0x486ab (t631-RSART F2).

CLEAR-ON-LEAVE IS STRUCTURAL, NOT A SPECIAL CASE: leaving the tree routes
msg 6/7 (router 0x569a4/0x56aa4), the arm re-hits with the cursor off every
legal disc, and the miss leg 0x474b5/0x474c2 -> 0x47533 stores 0xffff. There
is NO separate mouse-leave writer. The pump msg 0x3a does NOT re-hit (F1
correction), so a still cursor over SLIDING discs keeps the stale word until
the next routing pass — the port's camera-pump re-hit is a superset of the
vendor, never a divergence (same pure function of mouse pos + projection).

## F2 PORT WIRING AUDIT (what the port does per edge)

- motion: ui.cpp:1327..1341 — on every mouse-motion event while
  kScreenResearch, researchHit + resHoverWord(resSel,h), logs
  "ui research hover N" on change. researchHit (researchview.cpp:369) returns
  kind != Node off-disc -> resHoverWord maps to -1 == the 0xffff miss leg.
  Vendor analog: msg 7 per routing pass (0x47797) — SDL motion events are the
  strictly-sparser schedule with identical inputs; the VALUE is a pure
  function of (mouse pos, projection), so no observable divergence.
- click: ui.cpp:1955..1962 Node arm re-hits via resHoverWord BEFORE setStudy —
  exactly the 0x47d99 arm's order (call 0x47478 at 0x47da5, then READ the
  word at 0x47daa).
- camera pump: ui.cpp:7221..7232 re-hits every kPumpMs while resCam.moving() —
  superset of the vendor (see above; the vendor's re-hit rides msg 7/8, not
  the 0x3a pump).
- leave: the port clears resSel to -1 on screen re-entry (ui.cpp:7194 — the
  0x476f2 init-clear analog) AND via the motion miss leg when the cursor
  leaves the tree while staying on the screen (the msg-6/7 leave analog).
  WITNESSED on the port 2026-12-16 (_wip_t631RSART F9): warp-off the tree ->
  pane reverts to the studied row.
- WRITER CENSUS (the vendor's single-store law 0x47548+0x476f2, ported
  shape): ui.cpp assigns resSel at exactly FIVE sites — the declaration init
  (:349), the motion leg (:1336), the click re-hit (:1962), the screen-exit
  clear (:7194), the camera pump (:7229). Pinned by
  tests/test_hoverpane_t631rshover.cpp (writer census + pane-row precedence +
  header/days gating). No latch writer exists; adding one fails the pin —
  the exact regression tPF-10 fixed.

## F4 THE PIN (tests/test_hoverpane_t631rshover.cpp, 5 tests, suite 998/0)

RSART shipped its presentation half with NO pin, so the guard this task owes
is a WRITER CENSUS plus the precedence law, not another pixel witness.

  hoverpane_row_precedence_t631rshover — the pane row is
    `resSel >= 0 ? resSel : queued` (ui.cpp:7208, vendor 0x4862b..0x4865f):
    hover wins while set, falls back to the studied/queued row when clear.
  hoverpane_header_gate_t631rshover — the 'Current Project:' header and the
    days line are gated on `paneRow == queued` (vendor cmp/jne 0x486ab), while
    the ART leg sits OUTSIDE that gate (vendor draws art in both arms) — so a
    hover preview must show art and must NOT show the header.
  hoverpane_writer_census_t631rshover — enumerates every `resSel =` store in
    ui.cpp and requires each to be one of the five vendor-mapped edges:
    init (-1), hover set (from researchHit), click re-hit, screen-exit clear,
    pump clear. A sixth writer of any other shape FAILS. This is the D46
    guard: it is what makes a future "latch the hover on click" regression a
    build failure instead of a behaviour change nobody noticed.
  hoverpane_click_order_t631rshover — setStudy() is reachable only from the
    click arm, never from the hover arm (vendor: commit arm 0x47d99 re-hits
    0x47478 and READS the word; hover-then-commit, never hover-AS-commit).
  hoverpane_no_latch_t631rshover — asserts no latch variable exists, the
    exact regression class tPF-10 fixed.

MUTATION-CAUGHT 3/3 (scripts run against a copy, ui.cpp md5-verified restored
after each: acc4cc70b1815e1ed937fb174f8797fa):
  M1 click arm latches the hover (`resSel = queued` at the click arm, the real
     tPF-10 regression shape) -> 3 checks FAIL.
  M2 precedence inverted (`queued >= 0 ? queued : resSel`) -> 2 checks FAIL.
  M3 art leg gated on studied-only (move the art leg inside the header gate,
     killing the hover preview) -> FAIL.
Two earlier mutants were WEAK and are recorded as such rather than counted:
`resSelLatch = resSel;` is not matched by the `resSel =` census pattern at all,
and the first census implementation mis-classified EVERY plain assignment as a
comparison because the search needle `"resSel ="` already ends in `=`, so
`src[pos+7]=='='` was true for `resSel = x` too — the `==` test must look at
pos+8, and matches inside `//` comments must be skipped (ui.cpp:18659 is prose
"resSel = the HOVER row", which the first version reported as a writer). Census
after the fix: 5 assignments, 1 init, 2 hover legs, 1 click re-hit, 1 clear.

## F3 CLOSE STATE

Research-1 (scratchpad/t631-build-notes.txt Research screen item 1) CLOSES:
- presentation half: _wip_t631RSART F2/F7/F9 (port pane follows hover row,
  header/days suppressed on hover, witnessed on the port 2026-12-16).
- trigger half: F1/F1b above — TRIGGER (router msg 7/6/8 per routing pass +
  button msg 4/5 + msg-3 arms; pump EXCLUDED) -> PREDICATE (0x47478
  hit-test, legality gate 0x46d3c, +-25 px disc box) -> RESOLVER (0x47548
  on-change store, 0xffff miss leg, 0x476f2 init clear). The commit arm
  0x47d99 READS the hover word after re-hitting it — hover-then-commit, never
  hover-AS-commit — which is the user-visible "without selecting it" half at
  the state level, and the port's setStudy-on-click-only matches.
  NO port change is warranted (F2: every vendor edge has a port edge with
  equal-or-superset delivery and identical inputs), so nothing ships and the
  close rests on the cited chain + the F9 witness, not on a default.
NAMED RESIDUES (kept honest; neither can change a hover VALUE):
  R1 the msg-3 ECX sub-dispatch (0x47aa1) arms that also re-hit were not
     individually attributed (12 sites; ECX = the handler's 3rd arg, role
     un-banked) — they are refresh/invalidate paths, all calling the same
     0x47478 with the same inputs.
  R2 the router's msg-8 item-level target semantics (item handle vs owning
     window at [item+0x41]) are read from the router body only; the reswin
     has no item array ([win+0x69]==0 path 0x568f2 -> the window-level
     paths), so this cannot alter the reswin hover law.
