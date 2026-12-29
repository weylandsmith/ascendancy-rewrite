# tALTCHORD-F — Alt+'-' / Alt+'=' on the three pump-speed screens

Task: OQ-ALTCHORD leg (f) — the port gates its '-'/=' pump-scale keys on
`!KMOD_ALT` while the vendor's road for those scancodes is NOT ALT-gated.
Measurement half was done by tALTCHORD-G; THIS iteration re-verified it from
save bytes and did the code half.

Notation (tNOTATION-1): all addresses below are PAYLOAD offsets as printed by
the decode helper; runtime = payload + 0x1aa928 for save 51.sav
(H=0x88, P0=0x1bf450, DS segment runtime 0x242000 == payload 0x82bb0). Data
immediates read at member index `DS_OFFSET + H` (self-test re-run this
iteration: DS+0x1ca1 reads `abres%02d` — PASS).

## F1 THE ALT DISPATCHER DOES NOT CLAIM 0x0c / 0x0d  (TRIGGER side)
Re-measured this iteration from 51.sav runtime code bytes.

`0x54d18` (dispatcher, sole caller 0x54951) reads the scancode word `[0x28a4c4]`:
```
0x54d1f  mov  ax, word [0x28a4c4]
0x54d25  cmp  ax, 0x20 / jb 0x54faf          <- 0x0c and 0x0d take this branch
0x54faf  cmp  ax, 0x12 / jb 0x54ff1          <- and this one
0x54ff1  cmp  ax, 1    / jb 0x54ead          <- 0x0c,0x0d > 1: not taken
0x54ffb  jbe  0x54e96                        <- not taken
0x55001  cmp  ax, 0x11 / je  0x54df2         <- not taken
0x5500b  mov  eax, 0xffffffff ; ret          <- UNCLAIMED
```
So the 13-arm ALT table (OQ-ALTCHORD, CLOSED) has NO arm for '-' (0x0c) or
'=' (0x0d): the chord returns -1 = "nobody claimed this key".

## F2 AN UNCLAIMED CHORD TAKES THE SAME ROAD AS A BARE KEY  (the whole law)
```
0x54939  cmp  eax, [0x28a4a4] / je 0x5494f   <- Gate B: ALT held
0x54941  xor  edx,edx ; mov dx,[0x28a4c4] ; cmp edx,1 / jne 0x54956
0x5494f  mov eax,esi ; call 0x54d18          <- ALT-held path: the chord table
0x54956  cmp  eax,-1  / jne 0x5497b          <- -1 => DO NOT JUMP
0x5495b  push 0 ; mov edx,3 ; mov eax,esi ; xor ecx,ecx ; xor ebx,ebx
         mov cx, word [0x28a4c4]             <- msg 3 broadcast, ecx=scancode
```
ALT held + unclaimed falls through 0x54956 into the SAME msg-3 broadcast the
non-ALT path reaches at 0x5494d. The scancode handed to the windows is the
make code, unchanged by ALT. That the chord table itself dispatches letters off
the same word (0x1f 'S', 0x26 'L', 0x2d 'X', 0x32 'M' — all only reachable with
ALT held) is the proof that `[0x28a4c4]` carries the scancode while ALT is down.

## F3 THE THREE PUMP ARMS READ ONLY THE GLOBAL — NO ALT TEST INSIDE  (RESOLVER)
All three arms mutate the SAME f32 `DS+0x9f108` (runtime 0x2e1108, live value
1.0 in save 51.sav) and touch nothing else. Guard is evaluated BEFORE the
multiply, in every one of them.

| window | '-' arm | '=' arm | HI | MULT_UP | LO | MULT_DOWN |
|---|---|---|---|---|---|---|
| BatModeWnd (system view) | 0x1af85 | 0x1afb5 | f32 DS+0x432 = 10.0 | f64 DS+0x436 = 1.25 | f64 DS+0x43e = 0.1 | f64 DS+0x446 = 0.8 |
| COSMOSWnd (map)          | 0x275b0 | 0x275e4 | f32 DS+0xf29 = 10.0 | f64 DS+0xf2d = 1.25 | f64 DS+0xf35 = 0.1 | f64 DS+0xf3d = 0.8 |
| research window          | 0x479e1 | 0x47a1c | f32 DS+0x24f0 = 10.0 | f64 DS+0x24f4 = 1.25 | f64 DS+0x24fc = 0.1 | f64 DS+0x2504 = 0.8 |

All twelve constants re-read this iteration from 51.sav with the pointer law
(self-test passing), unanimous with tCOSPUMPSCALE-1's 40-save census.
Dispatch to them is by scancode alone: BatModeWnd tree head 0x1afe1
`cmp ecx,0xd / jb 0x1b005`, `0x1b005 cmp ecx,0xc / je 0x1af85`, and
`0x1afe6 jbe 0x1afb5` for 0x0d. No ALT/shift-state operand appears in any arm
body — the arms read `[0x2e1108]` and the four constants, nothing else.

RESEARCH-ARM NOTE (re-measured): the two research arms 0x479e1/0x47a1c each end
with `mov eax,esi / call 0x47478` (the hover re-hit) before returning — the
port mirrors that only on the scroll arms, and the pump arms print; that shape
is tRESWINKEY-1's, unchanged here.

## F4 VERDICT — LEG (f) IS A PORT-ONLY STRICTNESS BUG, NOT A VENDOR BEHAVIOUR
TRIGGER (key make code, ALT held or not) -> PREDICATE (none: the chord table
declines, the arms have no guard beyond the value bounds) -> RESOLVER
(the shared global DS+0x9f108). The chain terminates in the mutation, so D46
licenses the port. The vendor scales the pump with ALT HELD exactly as it does
without ALT; the port's `!KMOD_ALT` was an invention.

## F5 THE PORT CHANGE (code half)
Three sites in rewrite/src/ui/ui.cpp, condition removal only — the arithmetic
was already the vendor's (pumpScaleStep, tCOSPUMPSCALE-1):
  - the research screen's `finer` / `coarser` bools (tRESWINKEY-1 arms)
  - the map / system-view pump-scale arm (tCOSPUMPSCALE-1)
NOT touched: the ALT-letter chain further down the same handler (the vendor's
CLAIMED 13-arm table — '-'/'=' are provably not in it, which is exactly what
F1's fall-through to 0x5500b proves), and the title screen's ALT chain (the
title has no pump).
Pin: rewrite/tests/test_altchordf_taltchordf.cpp — a SOURCE-LEVEL pin that
greps the three arms out of ui.cpp and fails if a `!KMOD_ALT` guard returns on
any of them, plus a positive pin that the ALT-letter chain still keeps its
guard (so a blanket "delete every KMOD_ALT" mutation dies too).

## F6 WITNESS + MUTATION KILL (2026-12-29, this iteration)
Runtime witness `scripts/tALTCHORDF_witness.sh` (Xvfb + tools/xsend, the
tALTCHORDG skeleton): RESUME click 318,335, then `key minus`, `keyalt minus`,
`keyalt equal` on the campaign rail. The port prints
`ui pump scale finer|coarser <value>` on every step, so the witness is a
SEQUENCE grep (not a membership grep — a press that did nothing must not be
"proven" by an earlier line):
    bare '-'   1.0 -> 0.8000     (control: the bare key scales, as before)
    Alt+'-'    0.8000 -> 0.6400  (the chord reaches the SAME arm — the claim)
    Alt+'='    0.6400 -> 0.8000  (and scales back)
PASS. A4 asserts exactly 3 pump lines and no ALT-letter side-effect line
("ui alt-g shot" / "ui quit cause=" / "ui save refuse"), so a chord swallowed
by the letter chain would leave only 2 pump lines and fail.
MUTATION KILL (the witness is discriminating, not vacuous): re-adding the
`!KMOD_ALT` guard to the map/system-view arm and rebuilding gives
`FAIL: pump sequence is [0.8000], want [0.8000 0.6400 0.8000]` — with the guard
back, Alt+'-' and Alt+'=' are dead and only the bare '-' fires. Restoring the
fix returns it to PASS.
Test-side mutation kills (test_altchordf_taltchordf.cpp, source pins): (1) guard
re-added to the research `finer` bool -> altchordf_pump_arms_have_no_alt_guard
FAILS; (2) guard re-added to the map/system-view arm -> same pin FAILS on the
condition-window check; (3) the ALT-letter gate widened to drop KMOD_ALT ->
altchordf_letter_chain_still_requires_alt FAILS (the four shipped chords m/x/l/s
are no longer reached from an ALT gate); (4) the research arm's pump step
deleted -> altchordf_arms_still_step_the_shared_global FAILS (and the existing
test_pumpscale_tcospumpscale count pin FAILS in lockstep, n==2 -> n==1).
Full altchord/pumpscale/reswinkey subset: 15 tests, 0 failed.
