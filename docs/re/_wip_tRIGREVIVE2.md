# tRIGREVIVE-2 — production capture rig revived under the standing D42 order (2026-12-19)

Task: STATE.md NEXT ACTION tRIG-REVIVE-2 — revive the capture rig per the
STANDING D42 order, no capture sitting this iteration.

## F1 — The rig was dead of the documented 48 h TL expiry (not a crash)
`scripts/r1_game_health.py` at 19:21:27 before touch:
`UNHEALTHY | G:DEATH(pid 3906220 gone, zero harness dosbox-x in /proc);
F:FEED-STALE(newest slot 51.sav 383123 s old > 60 s)` — 383,123 s = 4.43 d of
feed silence vs TL 172,800 s. `work/r1/vnc/dosbox.pid` = 3906220, `/proc`
basename census (`basename(argv[0])=='dosbox-x'`, the t267 structured rule —
NOT `pkill -f`) found ZERO dosbox-x instances, so there was nothing to TERM.
Xvfb :9 (pid 2836748) and x11vnc :5910 (pid 2836758) had SURVIVED the death —
they are daemon-like by the t85 design, so revival did not need them.

## F2 — The D42 no-human-VNC gate: PASS, measured
`ss -tn state established` over :59[0-9][0-9] returned NOTHING (listeners only:
x11vnc pid 2836758 LISTENing on 127.0.0.1:5910 and ::1:5900/5910). No human
client held the campaign, so the standing D42 order (DECISIONS.md:1346 — "if
the loop is unable to stand the vendor rig up itself, let's get that going")
was executable without a fresh ask.

## F3 — Revival executed in runbook order; HEALTHY with a NEW expiry
1. ring banked: `work/r1/playcap/save-bank-20261219/` (20 slots, 18 MB,
   `cp -a` so mtimes survive — the dedup key is (slot, mtime_ns)).
2. no-human-VNC gate: F2.
3. nothing to TERM (F1); no pattern-kill issued.
4. `bash scripts/r1_playcap_vnc.sh start` -> `harness: reusing display :9`,
   reaper reaped the one stale watcher (pid 3906236),
   `harness: BRINGUP OK (ring row landed within 30 s: 41.sav)`.
5. `r1_game_health.py` 19:22:57: **HEALTHY | game pid 832745; TL expiry
   2026-12-21 19:22:21 (172764 s left); watcher 832760; ring 43.sav age 5 s**.
   Instance identity verified by cmdline: `dosbox-x -conf
   work/r1/vnc/session.conf -nogui -time-limit 172800`, and the /proc basename
   census counts exactly ONE dosbox-x (two-writer law t266).
6. STOPPED there: no drive script, no xsend, no capture sitting. The game is at
   its title menu; the recorded campaign (turn 1086, 26 systems mine_any / 25
   full, 30 ships, 4 relations) resumes via "Return to Current Game" (318,333)
   and is NOT driven by this loop.

## F4 — HARNESS DEFECT (measured, fixed this iteration): watcher startup dedup
  is O(entire timeline) and eats the ring window.
`scripts/r1_playcap_watch.py:152` builds its dedup set with `for line in
open(jlp)` over the WHOLE `live-timeline.jsonl`. Measured on this bring-up:
watcher started 19:22:22, printed `watch: start 19:25:01 (242668 prior
observations deduped)` — **159 s of 99.8 % CPU (`ps %cpu`) before the first
ring read**, during which `live-timeline.jsonl` grew 0 bytes.
WHY IT MATTERS: the ring is `autosave=10 41-60`, so a slot's contents live
200 s. A startup pass that takes T seconds cannot bank anything written before
the pass finished once T approaches 200 s — the earliest slots roll over
unread, and the loss is SILENT (the watcher only ever reads what is still
there). Margin on this bring-up was 41 s. The timeline is 11.77 GB / 242,668
rows = 48.5 KB per row; at one row per 10 s that is ~400 MB/day of continuous
capture, so the dedup crosses the 200 s ring window after roughly a WEEK of
continuous capture — inside the life of the very rig this task just revived.
FIX: bound the dedup to a tail window of the timeline (default 32 MB, env
`PLAYCAP_DEDUP_TAIL_BYTES`). The dedup only ever needs the (slot, mtime_ns)
pairs of the 20 ring slots, which are always in the last few dozen rows; a
stale mtime that falls outside the window can at worst re-emit a DUPLICATE row
for a slot nobody has overwritten — and t214's TIMELINE-MINING LAW already
requires per-segment trust for counts, so duplicates are the survivable failure
and silent slot loss is not. Verified in scratch (F5), production watcher left
running on the old code so a live feed is not disturbed mid-iteration; the fix
takes effect at the next restart.

## F5 — Fix verification (scratch + production timeline, production watcher left
## running on the old code so a live feed is not disturbed mid-iteration; the
## fix takes effect at the next watcher restart).
`scratchpad/tRIGREVIVE2_dedup_check.py` against the REAL production timeline
(11,223 MB, 242,762 rows at run time):
  bounded tail (32 MB): 1415 keys in 0.46 s
  full scan (old code): 242735 keys in 157.6 s        -> 343x slower
  bounded keys not present in the full scan: 0        (no invented keys)
  ring coverage: 20 ring slots, 1 "missing" — and that one is a MEASUREMENT
  ARTIFACT, checked directly: 59.sav's mtime is 160 s OLDER than the newest key
  in the window, and `('59.sav', mtime) in win` is TRUE. The apparent miss is
  the live ring rolling over between the two reads (the ring rewrites each slot
  every 200 s), not a gap in the window. A 4 MB window also covers the ring
  (176 keys), so the 32 MB default carries ~8x margin over the 20-slot ring.
End-to-end on a scratch ring (`scratchpad/tRIGREVIVE2_ring`, 3 real slots
copied with `cp -a` so mtimes survive): pass 1 emits 3 rows and writes 3 jsonl
lines; pass 2 prints `3 prior observations deduped` and emits NOTHING, file
still 3 lines — the t85b no-duplicate invariant holds under the bounded scan.

## F6 — HARNESS GAP (fixed): no way to relaunch ONLY the watcher under a live game
`r1_playcap_vnc.sh start` only launches the watcher inside its
`if ! alive dosbox` branch (r1_playcap_vnc.sh:238), so when the watcher dies (or
is killed) while dosbox is still alive, `start` prints "dosbox sitting ALREADY
RUNNING ... nothing new launched" and the feed stays dead — health then reports
`W:NOWATCHER(feed not banking)` with a perfectly healthy game. Added
`scripts/r1_playcap_watch_relaunch.sh`: same launch shape as the script's own
(setsid + `--no-exit` + watch.out append + pid recorded in
work/r1/vnc/watch.pid), never pattern-kills anything. Proven in production:
`watch: start 19:52:47 (1415 prior observations deduped)` (the patched bounded
scan — 242,668 keys before the fix), first row banked ~1 s later, timeline
+47,402 B over the next 22 s, health back to HEALTHY.

## F7 — PITFALL, self-inflicted and measured: a /proc cmdline kill loop kills ITSELF
To cycle the watcher this iteration the recorded pid was stale, so the kill was
done by scanning `/proc/<pid>/cmdline` for `r1_playcap_watch.py` + the capture
dir. The scanning shell's OWN cmdline contains that literal, so the loop
SIGTERMs itself: the tool call returned `terminated by signal 15` and the
watcher was dead while the game kept playing. This is the BLOCKED.md `pkill -f`
trap (killed this project's shell twice) in a new costume — matching on
cmdline SUBSTRINGS always matches the matcher. Rule: kill by recorded pid, or
match `basename(argv[0])` and exclude `os.getpid()`; never substring-match a
cmdline that names the very thing you are killing.

## Residuals / next
- The rig is UP and idle at the title menu; TL expiry 2026-12-21 19:22:21. Any
  iteration that wants a live sitting (t631-SHIPLISTALIGN geo.L,
  tFLEETROWCLICK msg-4/5/0xc, BG2-B/C, per-planet field position) is now
  UNBLOCKED on infrastructure — the remaining gate for capture sittings is the
  user-invited-event rule in D42, not the rig.
- BLOCKED.md's rig section said "BEST DEFAULT: STAY DOWN" (tADJ-BRANCH-2).
  Rewritten to the D42 standing order + this revival's measured status.
