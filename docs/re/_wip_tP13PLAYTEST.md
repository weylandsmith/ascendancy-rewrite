# tP13-PLAYTEST — PLAYTEST-13: the loaded-save acceptance pass for the tP10 ship-command leg (2026-12-26)

ASSIGNMENT (STATE.md NEXT, queued by tP10-SHIPL6-FIRE): five consecutive
measurement iterations shipped ship-command UI (L1 select, L2 systems pane,
L3 lane order, L4 two-click point order, L6 weapon-target attack) with ZERO
live human witness. Build ONE ruling page with screenshots + radio buttons
covering items (1)..(5); a NO answer becomes the next measure task with the
witness attached.

## F0 RIG + PUBLIC-TIP FACTS (measured this iteration)
- Vendor rig health was G:DEATH (TL expiry 2026-12-24 01:25, feed stale
  239804 s). Revived per the standing D42 runbook: ring banked to
  work/r1/save-bank-20261226 (20 slots, cp -a), `r1_playcap_vnc.sh start`,
  health HEALTHY new expiry 2026-12-28 20:53:55, one dosbox-x, no human VNC
  client on :5910. No new sitting exists (newest ring slot == banked slot),
  so r1_t85g_sitting.py re-run is a no-op and the NEXT ACTION stands.
- PUBLIC TIP MOVED OUT-OF-BAND: `git ls-remote` = 7d36a095 "Revise game
  acquisition note in README" (2026-12-26 08:57, author weylandsmith
  <wsmith@[ISP-DOMAIN].com> — the user's own hand edit of the README
  acquisition anecdote, on top of the tPUSH11 tip 5535b4c). The tip is NOT an
  ancestor of local main (export twin vs working repo). ADOPTED the user's
  README edit into local main by cherry-pick (commit 69ceefbe) so the next
  export fast-forwards from the user's tip and their edit is not clobbered.
  The public tip therefore does NOT yet contain the tP10 ship-command leg —
  the playtest page must tell the user to PULL/CLONE main (a push was NOT the
  assigned task this iteration; the page is served from the local :8613
  ruling server which the user reads between pushes anyway).
- Ruling-page precedent: tPUSH11_ruling_page.py (radio rows, NOTHING
  pre-checked, POST -> USER: lines via d1page/server.py /ruling; POST
  round-trip verified only against a SCRATCH DECISIONS on a scratch port).
  Images: d1page/img/ subdir is served (index-d11.html used img src=d11/...).

## F1 THE WITNESS SCENARIO (what the screenshots need)
Items (1)-(5) all need a system view with MY ship selectable, a WEAPON row in
its systems pane, and an ENEMY ship in the SAME star system. No such state
exists in any build path: fleet_ starts empty (no build-out path to a ship in
transit), no enemy ship can stand in the player's home star, and the loaded
repro save's ship has no fitted gizmo. The established instrument for exactly
this is the --dbg witness hook (precedents: --dbg-fleet-home tSYSSCR-9h,
--dbg-pending-build tP9SYSWITE-1, --dbg-seen-tech tSYSSCR-12; all re-applied
by the applyDbgHooks lambda on BOTH boot paths — 5dd6aabf lesson).
Hook added this iteration: --dbg-attack-demo
  - player ship at home star (as --dbg-fleet-home) WITH designSlots[0] = 0
    (gizmos.txt row 0 Mass^Barrage^Gun: cat 0 weapon, power 1, RANGE 25,
    flags {0,1,2} -> GZ_TARGETSHIP bit0 set) + designFilled 1 — the L2 pane
    needs a weapon row and the L6 validator needs a TARGETSHIP gizmo;
  - enemy ship owner 1, SAME star, hullClass 1, at a world triple passed via
    --dbg-attack-demo-pos X Y Z (default 0 0 0) so the witness script can
    compute its screen pixel with the port's own affine.
requestAttack (campaign.h:1069) gates: attacker owner==kPlayer, both kind-4
(orbitStar<0 && orderTarget<0), SAME star (.target), self excluded, gizmo
flags&1, range dist <= range<<5 (25*32=800 world units). Enemy owner 1 needs
NO star ownership — the validator never checks target owner (the vendor's
owner gate 0x1b9f6 is on the SELECTED attacker only, pinned by
test_attackreq_tp10l6.cpp).

## F2 SCREENSHOT DRIVE (planned, script scripts/tP13_playtest13_witness.sh)
Loaded-save route per the assignment: title LOAD -> 03.sav (the playtest-12
repro save, Crell, day 391 — same save tP10SHIPCMD_witness.sh drives, known
pixels: ship 236,239; lane 34,393; pane row0 ~553,200; kBatListWnd
{474,142,632,394} pitch 84). Steps + expected port log lines:
  1 ship click -> "ui system select ship 0"            (L1)
  2 systems pane + W tab click -> "ui sysview gizmo filter 0" (L2)
  3 weapon row click -> "ui sysview gizmo row 0 -> giz 0 ..." armed (L2/L6)
  4 enemy ship click -> "ui sysview attack: ship 0 fires giz 0 at ship 1" (L6)
  5 re-arm then EMPTY click -> "ui sysview target mode: empty click,
    crosshair stays armed" (F2 refuse-path)
  6 ship click, empty click, MOVE, second empty click -> "ui sysview point
    order ship 0 -> ..." (L4); lane click -> "ui sysview lane order ship 0 ->
    Terpsichore" (L3, pixel known-good from tP10SHIPCMD_witness.sh).
Screenshots per step -> work/r1/d1page/img/p13/*.png.

## F3 THE xsend MOTION FACT (measured)
tools/xsend is a prebuilt ELF. r287_title_nav.py records the measured SDL law:
"SDL rejects synthetic MotionNotify" — MOTION-ONLY EVENTS DO NOT REACH THE
GAME. A click carries coordinates, so L4's rubber-band step (arm at click 1,
Z rides the MOUSE MOVE 0x1bd80, commit at click 2) cannot be exercised by
motion-only moves: the second click itself carries the position. The page
must ask L4 in the form the harness can show (arm + commit at two points)
and note honestly that the drag-follow feel is the user's part of the
witness, not the screenshot's.

## F4 RUN LOG — REWRITE-SIDE ACCEPTANCE (measured, this iteration)
- Witness hook shipped: `--dbg-attack-demo` (main.cpp, both boot paths via
  the applyDbgHooks lambda + the fresh-campaign site). Injects fleet0 =
  player ship WITH designSlots[0]=gizmo 0 (Mass^Barrage^Gun: cat 0, range 25,
  GZ_TARGETSHIP) and fleet1 = enemy owner-1 Medium ship at posZ +640 in the
  SAME star. posZ +640 chosen arithmetically: fieldProject at yaw 0 zs 1 puts
  it at y = 239 - 18.5 = 220.5 (czm = sinTilt*881.5 + cosTilt*640 + 7051.6),
  18.5 px from the player ship at (236,239) — outside the 9 px sysShipHit
  radius, so the two ships are separately clickable. Build MAKE_EXIT=0, zero
  warnings.
- scripts/tP13_playtest13_witness.sh (NEW, committed) drives the loaded
  playtest-12 repro save (03.sav, Crell day 391) through ALL FIVE legs and
  PASSED 9/9 assertions (run /tmp/p13a, log a.log):
    A L1  field click 236,239 -> "ui system select ship 0" + marker pixels
        (79/100 white rect px at the ship point; 0/100 before the click)
    B L2  rail row click 553,190 -> "ui sysview row 0 select ship" (pane
        repaints black + gizmo sprite; row-0 band 3705 px selection-bar fill
        (16,69,77) after the weapon-row click vs 0 before)
    C L2  gizmo row click -> "ui sysview gizmo row 0 -> giz 0 Mass Barrage Gun"
    D L6  enemy click 236,220 -> "ui sysview attack: ship 0 fires giz 0 at
        ship 1 (request block 0x15c63 accepted by 0x4b8e4...)" — THE FIRST
        END-TO-END LIVE WITNESS OF THE L6 ATTACK LEG (pins existed; no
        human-visible run did).
    E F2  re-arm -> EMPTY click -> "crosshair stays armed (0x1b160)", then a
        SECOND enemy click ACCEPTS without re-arming the weapon row — the
        F2 refuse-path law, live.
    F L4  ship click -> warp (motion, xsend tPL-V2 warp mode — SDL accepts
        warp, rejects synthetic MotionNotify) -> empty click ARM -> warp ->
        second empty click COMMIT: "point arm ship 0 (1775,1349,557)" then
        "point order ship 0 -> (1775,1525,557)" — x/z froze at the first
        click, y moved with the cursor row, exactly the 0x1bd80 y-slot-only
        law.
    G L3  ship click -> lane click 34,393 -> "lane order ship 0 ->
        Terpsichore".
  Screenshots /tmp/p13a/01..09-*.png + montage montage_abcd.png.
- HONEST LIMIT of witness D/E: the attack request is ORDERED (request block
  written, march cancelled); the FIRE itself is the per-turn aggregate pass
  (tP10-SHIPL6-FIRE: spend is per-issued-order, cadence-equivalent in
  shipsim.cpp) — the page must not promise an explosion on click.
- RIG STATUS: revived per D42 (banked save-bank-20261226, HEALTHY, new TL
  expiry 2026-12-28 20:53). No new user sitting since 2026-12-24 (newest ring
  slot == banked copy), so the sitting re-check was a no-op and the NEXT
  ACTION stood.
- README adoption: the public tip had MOVED out-of-band to 7d36a095 (user's
  own README acquisition-anecdote edit, 2026-12-26 08:57, author
  weylandsmith). Cherry-picked into local main as 69ceefbe so the next export
  carries it (publish_public.sh rewrites history from local main; without the
  cherry-pick the user's edit would VANISH from the next push).

## F5 THE RULING PAGE (the user-facing artifact, live at :8613)
scripts/tP13_ruling_page.py (NEW, committed) regenerated
work/r1/d1page/index.html (previous sheet preserved as index-d20r.html).
Five radio rows + free text, NOTHING pre-checked: Q1 PUSH ASK (the build is
local-only — the loop pushes only when told; publish_public.sh's own tail
line says "Next (USER-gated)"), Q2 select+pane (imgs l1-select/l2-pane),
Q3 attack incl. the F2 refuse-path (imgs l2-armed/l6-after; page states
honestly the shot resolves at the turn tick, not on click), Q4 lane +
two-click point order + right-click (img l4-armed), Q5 faithfulness vs the
original incl. the honest gap statement (planet/lane weapon targets are
NOT armed — validators 0x4c794/0x4ca50 unread), Q6 free feedback.
Screenshots copied to work/r1/d1page/img/p13/ (server serves /img/).
GET-verified over LAN with --noproxy (page 200, both imgs 200). POST
round-trip verified against a SCRATCH DECISIONS (/tmp/p13_decisions.md) on
port 8619 (D11_* env), scratch server killed BY PID 1749807, port verified
closed (HTTP 000), real docs/DECISIONS.md git-clean throughout, real page
still 200 after.
A NO answer on Q2/Q3/Q4 becomes the next measure task with the user's
witness attached (the queued flat-queue rows are the fallback either way).


