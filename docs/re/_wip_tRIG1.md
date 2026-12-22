# tRIG-1 RUNBOOK — the standing debug-capable dosbox-x rig (2026-12-22)

Two binaries, two jobs. NEVER conflate them:

| binary | debugger | savestate load | job |
|---|---|---|---|
| `/usr/bin/dosbox-x` (2025.02.01+dfsg) | NO (t272, REFUTED-ROUTES) | YES (t260 GUI menu) | production playcap rig + save-ring RESTORE |
| `work/r1/bin/dosbox-x-dbg` (2026.10.01 master, --enable-debug=heavy) | YES (MCP out-dial + BPLM/BP, t282) | NO (t288: abort mid-restore of dfsg ZIPs) | watchpoints, cold-leg register reads, MEMDUMPBIN |

The mid-game state reaches the DEBUG rig through the GAME's own
RESUME.GAM ("Return to Current Game" at the title, click (318,333)), NOT
through a savestate ZIP. The dfsg restore route serves the production ring.

## A. DEBUG RIG BRING-UP + COLD-LEG BP WITNESS
Instrument: `scripts/tRIG1_session.py --phase A` (clone of the proven
scripts/tP9M3_music_session.py; per-iteration dirs work/r1/tRIG1-A-<ts>/).

    /home/hrethric/tools/revenv/bin/python scripts/tRIG1_session.py \
        --phase A --disp 98 --port 55991 --tl 900 --stops 3

What it does (each step is a law, do not reorder):
1. Scratch game dir ONLY (work/r1/game-wp; RESUME.GAM re-seeded from
   work/r1/game/RESUME.GAM.user-oct29, md5 5b382afb verified at import).
   NEVER mount game/ (gate-enforced).
2. Launch dosbox-x-dbg `-conf <run>/session.conf -nogui -savedir <own dir>
   -time-limit <tl>` on a PRIVATE Xvfb (never :9 — that is production), MCP
   out-dial `[dosbox] mcp_server=<port>`; the session binds the listening
   socket BEFORE launch (dosbox connects OUT). core=normal (watchpoint
   fidelity, VOGONS Qbix law).
3. PING/PONG, settle ~45 s, BREAK lottery (`do_break` — a per-attempt coin;
   the lethal variant prints 'corrupted double-linked list' on the pty:
   relaunch on loss, docs/re/dosbox-debugger.md t286 law 2).
4. RUN, wait title (orange-frac > 0.20 twice), click Return-to-Current-Game
   (318,333), drain popups (Escape), then the ring base check B == 0x1BF4D8
   — if it mismatches, ABORT: every armed address would be wrong.
5. ARM AFTER LOAD ONLY (t299 law 2: BP location is computed AT ARM TIME;
   arming under the real-mode title bakes a wrong base). `arm_census` BREAKs
   again, verifies CS/EIP are in the pmode image, arms `BP CS:<P0+off>`,
   confirms BPLIST count.
6. COLD-LEG PROTOCOL (the whole point; tP9MUSICCYCLE-3 F7): on a pty fire
   pattern, read registers with `EXEC EV <reg>` WHILE STOPPED, then
   `EXEC BPDEL *` -> re-arm -> `EXEC RUN`. The r299 hot-leg chain
   (resume_and_rearm) RESUMES FIRST and races the CPU — its EV reads answer
   live-EIP garbage. Never bank registers after RUN.
   Witness = register bank at the fire + MEMDUMPBIN 16 B at EIP == payload
   bytes at file offset (pointer law OQ-011: linear = P0 + file_off).
7. Teardown: BPDEL * , SIGKILL recorded dosbox PID then Xvfb PID. Never
   pattern-kill (pkill -f footgun, BLOCKED.md).

Leg menu (r299 LEGS dict; file offsets, linear = P0+off): cos_hdlr 0x26b34
(COSMOSWnd msg handler — fires ~1/s from the 0x3b pump with NO clicks, the
reliable canary), router 0x30d08 (every class dispatch), cos_entry 0x26818,
btn_entry 0x30ad8, plus music legs 0x4f9d2/0x54c7c (tP9M3).

## B. SAVE-RING RESTORE (dfsg GUI route, t260 laws)
Instrument: `scripts/tRIG1_session.py --phase B`.

    /home/hrethric/tools/revenv/bin/python scripts/tRIG1_session.py \
        --phase B --disp-b 95

1. Source = COPY of the banked slot (work/r1/playcap/save-bank-<date>/60.sav
   -> <run>/save/60.sav). The production ring is never a savedir (two-writer
   law, t260).
2. GUI mode: NO -nogui (menu bar only exists in GUI), `-savedir <run>/save`,
   conf autosave=10 41-60 so the watcher has a channel the instant the state
   lands, saveslot=60.
3. TL-BOUNCE: NEVER pass -time-limit to a process you loadstate INTO (the
   deadline belongs to the loading process and expels the loaded state within
   seconds). Bound externally: `timeout -s KILL 20m`.
4. Wait title (orange frac), then xsend clicks: Escape, Capture menu (315,8),
   Load state (350,197). Keys can't do F12+L (xsend state=0, no modifiers).
5. VERIFY STRUCTURALLY: 'Loaded. (Slot 60)' in dosbox.log AND a post-click
   autosave slot decoding turn==1086 in_game via r1_slot (vision is not
   evidence).
6. Teardown: kill recorded PIDs only.

## C. PRODUCTION PLAYCAP RIG (the one the user plays on)
Runbook unchanged: docs/BLOCKED.md "Production capture rig is UP" (D42
standing order — restart WITHOUT a fresh ask): bank ring -> confirm no human
VNC client (`ss -tn state established` over :59xx) -> TERM the recorded pid
(basename census) -> `bash scripts/r1_playcap_vnc.sh start` ->
`python3 scripts/r1_game_health.py` MUST print HEALTHY with a NEW expiry.
TL expiry (48 h) is the recurring cause of death — never a crash
investigation.

## FACTS ESTABLISHED BEFORE THE RUN (all cited)
- F1 The debug-capable binary EXISTS and ATTACHES: work/r1/bin/dosbox-x-dbg
  (upstream master 2026.10.01, --enable-debug=heavy; --version printed
  2026-12-22). It accepted BPLM/BP over the MCP out-dial and MEASURED FIRED
  (docs/re/dosbox-debugger.md LIVE VERIFICATION, t282) and fired 8/8 cold-leg
  stops on 2026-12-21 17:13-17:35 (work/r1/tP9M3/attempt-1-console.log rc=0:
  "STOP mw#7 leg=pump_play eip=0x54c7c eax=0x2ba638 edx=0x3"). The STATE.md
  premise "debugger attach impossible" applies to the DFSG /usr/bin/dosbox-x
  ONLY (t272 REFUTED-ROUTES; R4 ptrace DEAD). The named alternative ALREADY
  EXISTS: dosbox-x-dbg + MCP is the rig.
- F2 The rig that DIED 2026-12-21 ~19:22 was the PRODUCTION playcap rig
  (dfsg on :9, 48 h TL expiry; health G:DEATH 2026-12-22 00:10). Revival =
  section C runbook, not this task.
- F3 The dbg build CANNOT load dfsg-made savestate ZIPs (REFUTED-ROUTES
  t288: 'corrupted size vs. prev_size' abort mid-restore). The mid-game route
  INTO the debug rig is the game's own RESUME.GAM (Return-to-Current-Game,
  t292 law); the ZIP restore rides the dfsg GUI (t260).
- F4 No loadstate CLI flag exists in EITHER binary (dfsg --help verbatim,
  t260; dbg strings 2026-12-22: no '-loadstate'; master source
  src/misc/savestates.cpp:321 registers loadstate only as a MAPPER handler).
- F5 cos_hdlr 0x26b34 fires ~1/s pump-driven with zero clicks (t304 witness
  mode); payload bytes at file 0x26b34 = 56 57 55 83 ec 3c 89 c6 66 89 54 24
  (the MEMDUMPBIN cross-check expectation).
- F6 Bank save-bank-20261221: all 20 slots 41-60 decode turn=1086
  in_game=True owner-0 ships=11 (r1_slot decode, 2026-12-22) — any slot is a
  valid mid-game restore source.

## MEASURED WITNESSES (2026-12-22, this iteration)

WITNESS A LANDED (cold-leg register read at a KNOWN BP fire on a scratch
copy) — run work/r1/tRIG1-A-20261222-011308 (coldleg.json), instrument
scripts/tRIG1_session.py --phase A (clone of tP9M3's proven cold-leg path),
relaunch loop scripts/tRIG1_relaunch.sh (BREAK lottery is a per-attempt coin;
this run won attempt 1):
- dosbox-x-dbg (2026.10.01 --enable-debug=heavy) on work/r1/game-wp (scratch;
  RESUME.GAM re-seeded from the Oct-29 backup), private Xvfb :98, MCP
  out-dial port 55991, core=normal, TL 900. Campaign entered via
  Return-to-Current-Game; ring base B=0x1bf4d8 verified == EXPECT_BASE
  BEFORE arming (arm-after-load law).
- AT-FIRE BANK (read WHILE STOPPED, cold-leg protocol): leg cos_hdlr,
  eip=0x1e5f84 (= P0 0x1bf450 + file 0x26b34), eax=0xfd2310 (window record),
  ebx=0 ecx=0, edx=0x3b + edi=0x3b (the pump message id), esi=0x247a4c (the
  COSMOSWnd class table phys — the handler's own class record), esp=0x2e9108.
  MEMDUMPBIN 16 B at EIP while stopped = 56 57 55 83 ec 3c 89 c6 66 89 54 24
  38 89 5c 24 == payload bytes at file 0x26b34 EXACT (pointer law OQ-011
  cross-check true at the fire itself).
- HONEST NOTE: the t304 "~1 fires/s" cadence did NOT hold this session — one
  fire in the 240 s armed window (idle campaign at title-entered map, no
  clicks; the 0x3b pump cadence was measured with the t304 census click
  pulse). Re-arm after the fire worked (BPLIST 1 entry, RUN OK). Size future
  armed windows accordingly or pulse-click.
- The STATE.md premise "debugger attach impossible" was about the DFSG
  binary ONLY (t272); the named alternative is measured working: the dbg
  binary + MCP out-dial IS the standing debug rig. No REFUTED-ROUTES entry
  needed — nothing refuted this iteration; the runbook is the deliverable.

WITNESS B LANDED (save-ring restore reaching a mid-game turn) — run
work/r1/tRIG1-B-20261222-011204, instrument scripts/tRIG1_session.py
--phase B, witness run/restore_witness.json attribution=true:
- Source: COPY of save-bank-20261221/60.sav into a private savedir; the game
  dir mounted is a scratch COPY of work/r1/game with RESUME.GAM HELD OUT.
- dfsg /usr/bin/dosbox-x GUI (no -nogui), external `timeout -s KILL 20m`
  (TL-BOUNCE law t260), xsend clicks Capture(315,8) -> Load state(350,197).
- LOG: 'Loading state from slot: 60' then '[01:12:16]: Saved. (Slot 41)' +
  'Loading state from slot: 60' + 'Loaded. (Slot 60)' (dosbox.log).
- STRUCTURAL ATTRIBUTION (the new law this iteration established): with
  RESUME.GAM held out, the autosave banked BEFORE the load click (slot 41,
  mtime click-7s) decodes turn=0 in_game=False (title-screen RAM), and the
  autosave AFTER the click (slot 42, mtime click+9s) decodes turn=1086
  in_game=True — the ZIP load is the ONLY source of the campaign state.
  Attempt 2 (tRIG1-B-20261222-010900) measured the failure mode this guards:
  mount WITH RESUME.GAM -> slot 41 turn=0 then slot 42 turn=1086 at
  click+3s, and an unfiltered pre-window miscounts slot 42 as pre-load.
  ATTRIBUTION LAW: the pre-window filter is mtime < load-click ts, and the
  mount dir must hold out RESUME.GAM or the witness is void.
- The bank's Dec-21 17:31 slot 60 (turn 1086, 11 owner-0 ships) is
  RESTORABLE and mid-game. Q10/Q11/Q12 capture legs can ride this route for
  GAME STATE; the DEBUGGER legs ride the dbg rig (witness A).

## CORRECTION (tP9-RSHOVERETA-Q12, 2026-12-22): WITNESS B's last bullet is
## WRONG for a UI capture — the ZIP route restores RAM but NOT the UI loop.
Measured run work/r1/tP9RSHOVERETA-Q12-20261222-025235: the phase-B route
loaded save-bank-20261221/60.sav exactly as WITNESS B recorded ('Loaded.
(Slot 60)', post-load autosave decodes turn=1086 in_game=True) and the
screenshot 10 s later is STILL THE TITLE MENU (orange frac 0.30, menu rows
visible). The ZIP restores CPU+RAM as they were when it was WRITTEN, and the
production ring's autosave ZIPs are written while the game sits IDLE AT ITS
TITLE — so resuming execution resumes the TITLE loop, not a campaign. t260's
mid-campaign resume worked because ITS zip was captured inside a campaign
(selfplay.md t260). => For any mid-game UI capture the route is the GAME'S OWN
Return-to-Current-Game on a mount that INCLUDES work/r1/game/RESUME.GAM
(md5 453c75f0 = the live campaign, NOT the Oct-29 5b382afb backup that
work/r1/game-wp holds); the ZIP route serves RAM-only probes. Working
instrument: scripts/tP9RSHOVERETA_Q12_session.py (Return-to-Current-Game at
GAME coords (318,333) = window (318,350): the dfsg GUI adds a 17 px menubar,
canvas origin root (80,117) vs window (80,100) — t250's constants are GAME
coords, tRIG-1's menu clicks are WINDOW coords, mixing them clicks the wrong
widget). Escape AFTER Resume OPENS THE GAME MENU (no popup to drain) — the
rail click at x>=474 is outside the popup column and dismisses it by landing.

WITNESS A (dbg rig cold-leg register read at a known BP fire):
(see LANDED tRIG-1 block + work/r1/tRIG1-A-* dirs; console
work/r1/tRIG1-A/attempt-*.log)
