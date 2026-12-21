# tP9MUSICCYCLE-3 (2026-12-21) — witness the music RE-ARM edge + cadence

Task: STATE.md NEXT ACTION tP9-MUSICCYCLE-3. Settles the two open items of
OQ-P9MUSICCYCLE: (a) who stores obj+0x227 = 0 during play (D46 TRIGGER), (b) the
real cadence of the mod-5 order law. Prior state: docs/re/audio.md S8 (S8.5 names
the seam; the candidate set was CLOSED to 0x4f9d2 / 0x4ee65 / the six stop-helper
callers).

## F1 STATIC RE-DERIVATION FROM RUNTIME BYTES (done BEFORE the capture, 2026-12-21)
Decoded from the LIVE save's runtime code (work/r1/playcap/save/46.sav, H=0x88,
P0=0x1bf450 — the deterministic base), NOT the restored image (notation law S8.1).
All addresses below are FILE offsets; linear = P0 + off. Tool: capstone 5 over
mem[P0+H+0x14bb0 : P0+H+0x82bb0] (copied to /tmp/code_runtime.bin).

F1.1 THE RE-ARM CHAIN IS STATIC-COMPLETE AND SINGLE-PATH.
Writers of [obj+0x227] (obj linear 0x2ba638, field linear 0x2ba85f) — exhaustive
linear sweep of the runtime code for `[reg+0x227]` AND every absolute notation
of DS 0x7885f finds EXACTLY FOUR refs, no computed-address writer:
  0x4f99b  mov dword [esi+0x227], -1      (play fn 0x4f86c tail: tune OPEN)
  0x4f9c2  cmp dword [eax+0x227], -1      (stop helper guard)
  0x4f9d2  mov dword [eax+0x227], 0       (THE re-arm store, stop helper)
  0x4ee65  mov dword [ecx+0x227], 0       (audio-object RESET, fn 0x4ee14;
             sole caller 0x4ee05, which itself has ZERO rel32 callers -> dead)
rel32 callers of the stop helper 0x4f9bc (complete): 0x2ee61, 0x2f342, 0x2f3ee
(subtitle/movie teardowns), 0x4f8ea (inside the play fn — see F1.3), 0x4fafd
(stream-service EOF), 0x54ce3 (pump all-equal leg).

F1.2 THE EOF EDGE IS REAL CODE, NOT AN ASSUMPTION. Stream service 0x4fa54
(sole caller: the pump at 0x54cec) decoded verbatim:
  0x4fa5c cmp [eax+0x22b],-1 -> je ret   (passes: field == 0 in 1304/1304 S8.4)
  0x4fa69 cmp [eax+0x20b],0  -> je ret   (passes: == -1 in 1304/1304)
  0x4fa76 edi = [eax+0x358] (stream handle); call 0x69065 (status)
  0x4fa9c ebx = [esi+0x22f]len - [esi+0x233]pos ; clamp 0x1400 ; je ret if 0
  0x4fad9 call 0x20b44 (stream read) -> eax = bytes read
  0x4fae6 [esi+0x233] += eax
  0x4faec test eax,eax / 0x4faee jne 0x4fb04 (more data -> position update 0x6914a)
  EOF PATH: 0x4faf0 eax=stream obj, ebx=0, edx=0, call 0x20a7c (CLOSE),
            0x4fafb eax=esi, 0x4fafd call 0x4f9bc  -> 0x4f9d2 stores 0.
So: read returns 0 bytes -> close handle -> stop helper -> obj+0x227 = 0 ->
pump gate 0x54bc3 re-arms. The re-arm TRIGGER is STREAM EOF, not player input
(D46: TRIGGER = EOF edge at 0x4faee/0x4fafd, PREDICATE 0x54bc3, RESOLVER 0x4f9d2).

F1.3 THE PLAY FN CALLS THE STOP HELPER TOO (0x4f8ea). Inside 0x4f86c:
  0x4f87a cmp [eax+0x22b],-1 -> return 0 ; 0x4f883 cmp [eax+0x20b],0 -> return 0
  0x4f8bd eax = [esi+0x6fa]>>16 (current handle); cmp -1; je 0x4f8e8 -> call
  0x4f9bc. So a play() with no open handle passes through the stop helper.
  CONSEQUENCE FOR THE CAPTURE: a code BP on 0x4f9bc entry fires on play() calls
  too; attribute by the return address at [esp] (0x4fb02 = EOF leg, 0x4f8ef =
  play-leg, 0x54ce8 = pump all-equal leg, 0x2ee66/0x2f347/0x2f3f3 = movie).
  CONSEQUENCE FOR A BROKEN-AUDIO SESSION: if 0x20b==0 or 0x22b==-1 the play fn
  returns 0 WITHOUT storing -1 -> the pump would re-call play every pass (flood
  + no real tune). SOUND MUST BE ENABLED in the capture session (r299's conf has
  nosound=true — do NOT copy that line blindly).

F1.4 THE PUMP TAIL IS A 3-TICK SERVICING LOOP (new; refines S8.4's cadence).
  0x54cc0 ebx=-1; 0x54cc5 edi=[obj+0x223]; cmp -1 jne 0x54cf1
  0x54ccf ebp=[obj+0x227]; cmp edi,ebp jne 0x54cf1
  0x54cd9 cmp ebp,[obj+0x22b]; jne 0x54cea -> call 0x4fa54 (service);
            equal-all-three -> 0x54ce3 call 0x4f9bc (stop)
  0x54cf1 esi=[DS 0xa2044 tick]; esi -= [DS 0xa2020]; cmp esi,3; jb 0x54cc5
  0x54d02 [DS 0xa2020] = [DS 0xa2044]
So per pump pass the stream is serviced until 3 ticks elapse; the service runs
(~0x1400 = 5120 B per read — matches the measured pos==len==51200 plateau) and
the EOF check runs every ~3 ticks. Measured tick rate 29.25 main-loop passes/s
(t631-ADVSPD) bounds the re-arm->re-play latency at well under a second.

F1.5 CADENCE LAW RESTATED FROM RUNTIME BYTES (auto-pick leg 0x54c33..0x54c72,
verbatim decode; matches S8.4's law, adds the request-leg shape):
  esi = -1 initially (0x54bf9); the request leg (0x54bf4, [DS 0x6a52]>>16)
  loads si = [DS 0x6a54] ONLY when request != -1 AND guard [idx*28+DS 0x789ca]
  != 0 (guard == 0 in 1144/1304 saves -> leg inert).
  0x54c2b si==-1 -> auto-pick:
    if ([DS 0x6a52]>>16 == -1) -> tune 0 (0x54c40 xor esi,esi)
    else candidate = (u32[DS 0xa2044] + u32[DS 0x484ec]) mod 5   (div ecx=5)
         if candidate != last -> play candidate
         else -> (last+1) sdiv 5 remainder (0x54c67..0x54c72) -> play that
  0x54c7c call 0x4f86c play(si); 0x54c81 mov [DS 0x6a54], si.
  SAMPLE-POINTS for the cadence witness: at a stop on 0x4f86c (play entry)
  read edx = tune id, [lin 0x2e4044] tick, [lin 0x28a4ec] mouseX,
  [lin 0x248a54] last-tune BEFORE the store. The law predicts
  edx == (tick+mouseX) mod 5 unless that equals last, then (last+1) mod 5.

F1.6 ABSOLUTE-REF SWEEP (runtime bytes, absolute notation) confirms S8.2:
  DS 0x6a54 (pump last-tune, lin 0x248a54): reads 0x54c1e, 0x54c5a; STORE 0x54c81
  only. DS 0x7885f: reads 0x54bc3, 0x54ccf; no absolute store. DS 0x78863:
  reads 0x54bb5, 0x54cd9 + `not dword [0x2ba863]` at 0x54e16 (a key-handler leg
  toggling +0x22b — new, noted, not this task).

## F2 DECISION POINT (taken 2026-12-21 ~14:10 EST)
The live rig (pid 832745) is the dfsg /usr/bin/dosbox-x: `strings` counts ZERO
BPLM/mcp_server in it (re-measured this session) — attaching is IMPOSSIBLE.
Per the NEXT ACTION's decision point: bank the ring, end the Dec-19 sitting
(idle at turn 1086 since Dec 19, TL expiry ~19:06 EST regardless), and run ONE
debugger session on the scratch copy (work/r1/game-wp, own ring dir, display
:97, dosbox-x-dbg with mcp_server out-dial) — never two concurrent captures.

## F3 SAVE-CORPUS RE-READ WITH CORRECT LINEARS (2026-12-21, 100 saves, no debugger)
Measured from the live ring (20) + save-bank-20261219 (20) + older banks (60),
linear = 0x242000 + DS off + H (the FIRST pass of this iteration mis-read the
tick/mouseX words by omitting +0x242000 and got zeros everywhere — the S8.1
notation trap in a new costume; corrected here):
  obj+0x227 == -1 in 100/100 (re-confirms S8.5: the stop window is invisible to
  a 10 s sampler); obj+0x223 == -1, +0x22b == 0, +0x20b == -1 in 100/100 (the
  pump's three pass-gates hold in every captured state).
  DS 0x6a54 (last-tune) == obj+0x6fc (current tune) in 100/100 (S8.2 re-confirmed).
  DS 0xa2044 tick is LIVE and monotonic (~954 ticks per 10 s save);
  DS 0xa2020 anchor == tick-2/3 in every save (the pump's 3-tick anchor, F1.4);
  DS 0x484ec mouseX == 320 in 100/100 (idle game, mouse parked).
  TUNE TRANSITIONS in the live ring (mtime order, turn 1086, IDLE game):
  ...2(x10) -> 4 (41..58) -> 2 (59,60); tune counts over the 100-save corpus
  {2:30, 3:35, 4:31, 0:4}. cand=(tick+mouseX)%5 at SAVE time matches the tune in
  only 20/100 — expected (tick sampled long after the play), NOT evidence
  against the law. The cadence question therefore needs the tick AT PLAY TIME:
  a stop at the pump's play call 0x54c7c reads tick/mouseX/last BEFORE the
  0x54c81 store — that is the cadence witness.
  pos/len: pos==len==51200 in 98/100 (2 mid-fill) — the stream service consumes
  the 51200-byte window repeatedly; EOF->stop->re-arm->re-play completes inside
  one 10 s save gap, exactly the S8.5 invisibility argument, now quantified.

## F4 DECISION: scratch debugger session (NOT touching the production rig)
The production rig (pid 832745) is dfsg dosbox-x — strings: ZERO BPLM/BPLIST/
mcp_server (re-measured) — attaching is impossible; it dies to its own TL
(~19:06 EST) and is idle at turn 1086, so nothing is lost by leaving it alone.
The instrument: work/r1/bin/dosbox-x-dbg (C_HEAVY_DEBUG + MCP out-dial) on a
SCRATCH copy (work/r1/game-wp) with OWN ring dir on display :97 — the standard
t283..t322 pattern, NOT a second production capture (two-writer ring law is
about the SAME ring dir; own dir + own display + -time-limit + kill-by-PID).
LEG SET (code BPs, CS:P0+off, armed AFTER campaign load per t299 arm-time law):
  rearm_store 0x4f9d2  mov dword [eax+0x227],0  (THE re-arm store; ret0 names
                       which of the 6 callers reached it — settles D46 item (a))
  eof_call    0x4fafd  call 0x4f9bc from the stream-EOF leg (the predicted path)
  play_call   0x4f86c  play-fn entry (ret0 = 0x54c81 pump vs other callers)
  pump_play   0x54c7c  call 0x4f86c from the pump auto-pick leg — at this stop
                       esi = chosen tune, [0x248a54] = last BEFORE the store,
                       [0x2e4044] tick, [0x28a4ec] mouseX: THE cadence witness.
Low fire rate by construction (once per tune cycle ~1-2 min per the ring), so
the t302 hot-leg freeze law is not in play; BPDEL-fired -> RUN -> liveness ->
BREAK -> re-arm per t299 protocol. Audio: nosound=false (production parity; the
pump's stream service runs regardless — prior nosound=true scratch saves show
pos==len==51200, the service consuming the window).

## F5 LIVE WITNESS, attempt log (session work/r1/tP9M3-*)
- attempt 1 tP9M3-20261221-155349: BREAK lottery LOST at the title (pty shows
  the known lethal 'corrupted double-linked list' variant). relaunch loop =
  scripts/tP9M3_relaunch.sh (t286 law 2 SOP).
- attempt 2 tP9M3-20261221-155910: BREAK won, campaign entered (ring loaded
  t=1086 ships=30), base B=0x1bf4d8 == EXPECT_BASE, both legs armed
  (rearm_store 0160:0020EE22 = P0+0x4f9d2, pump_play 0160:002140CC =
  P0+0x54c7c), census control MATCH=True. THE rearm_store LEG FIRED at
  16:05:32: pty DrawCode line '0EE22 C78027020 mov dword [eax+00000227],0'
  with the data view EAX=002BA638 (the audio object) — THE RE-ARM STORE WAS
  CAUGHT LIVE ~4.5 min into the armed window on an IDLE game. The session then
  crashed in MY bank code (tune field is at obj+0x6fc, outside the 0x60-byte
  head window — struct.error, fixed); the stop's EV eip=0x20ee22 + ESP dump
  survived in the pty log.
- Ring witness during attempt 2 (own scratch ring, 45 s cadence): tune=0
  handle=32612 pos=51200/51200 constant while tick advanced 8958 -> 34945;
  t227=-1 in every poll — the stop->re-arm window invisible to a 10 s sampler,
  exactly the S8.5 claim, now witnessed in a scratch run too.

## F6 THE RE-ARM EDGE IS WITNESSED (attempt 2, work/r1/tP9M3-20261221-155910)
The code BP at P0+0x4f9d2 (`mov dword [eax+0x227],0`, the re-arm store inside
stop helper 0x4f9bc) FIRED LIVE at 16:05:32 (~4.5 min into the armed window,
IDLE game, scratch session, campaign t=1086). Banked state (MEM dump files
MEM_MW#7_ESP_002E9110.BIN / MEM_MW#7_OBJ_002BA858.BIN in that run dir; the
session's own JSON bank died on a script bug fixed after — the memory dumps
and the pty DrawCode line '0EE22 C78027020 mov dword [eax+00000227],0' with
EAX=002BA638 are the evidence):
  ESP dump at the BP (helper has pushed ebx,ecx,edx,esi + handle):
    [esp+0x14] RETADDR = 0x20ef52 = P0 + 0x4FB02 exactly (recomputed:
    0x20ef52-0x1bf450 = 0x4fb02, call site 0x4fafd) -> THE STREAM-SERVICE EOF
    LEG (0x4fa54: read returned 0 -> 0x20a7c close -> stop helper 0x4f9bc).
    NOT the movie teardowns (0x2ee66/0x2f347/0x2f3f3), NOT the play-fn
    pre-stop (0x4f8ef), NOT the pump all-equal leg (0x54ce8).
    [esp+0]  = 0x33dafc   handle [obj+0x358]
    [esp+8]  = 0x12f      edx_old     [esp+0xc] = 0x2ba878 (obj+0x240 stream obj)
    [esp+0x10] = 6        ebx_old
  obj BEFORE the store: +0x227 = -1 (guard passes), +0x223 = -1, +0x22b = 0,
    +0x22f len = 51200, +0x233 pos = 45799 (< len: the read returned 0 = EOF,
    pos did not advance — the EOF condition is read()==0, not pos==len).
D46 VERDICT (a): TRIGGER = STREAM EOF (edge 0x4faee jne-not-taken -> 0x4fafd),
PREDICATE = pump gate 0x54bc3 (obj+0x227==0), RESOLVER = 0x4f9d2. The vendor's
music cycle needs NO player input: the tune plays to EOF, the service closes
the stream and re-arms, and the pump's auto-pick leg re-plays on its own.

## F7 ATTEMPT 3 (work/r1/tP9M3-20261221-162202) — TWO rearm stops banked + pump_play caught in pty
Cold scratch session (dosbox-x-dbg, own ring, :97, campaign t=1086, sound ON).
Banks rearm_store (0x4f9d2) TWICE with full field dumps (music_events.json):
  mw#0 16:28:41: eax=0x2ba638 (audio obj), ESP+0x14 ret = 0x20ef52 = P0+0x4fb02
       -> caller 0x4fafd = STREAM-SERVICE EOF LEG (2nd independent witness);
       obj BEFORE store: +0x227=-1 (guard passes) +0x22f len=51200 +0x233 pos=45799;
       pumpw last6a54=0; tick=36866; mouseX=320; tune=0.
  mw#1 16:31:21: same caller 0x4fb02->0x4fafd (EOF leg AGAIN); obj pos=10392;
       last6a54=3; tick=52216; mouseX=320; tune=3.
  => RE-ARM TRIGGER WITNESSED 3x (attempt 2 + these two): always the EOF leg
     0x4fafd, never the movie teardowns / play-fn pre-stop / all-equal leg.
RING NOTES (scratch, 45 s cadence, own ring): tune 0 (16:23-16:28) -> 3
(16:29-16:31) -> 4 (16:32+); last6a54 tracks tune every poll. So the cycle ran
unattended in the scratch session too — no player input, sound ON.
pump_play (0x54c7c) FIRED (pty DrawCode renders '140CC E8EBABFFFF call
0020ECBC' x2; the render's inline data view shows ds:[00248A54]=0000 then
=0003 BEFORE the 0x54c81 store — last-tune 0 then 3, matching the ring's
0->3->4 sequence). NOT banked with registers: the r299 resume_and_rearm chain
resumed the CPU before EV reads (EV answered live EIPs 0x20eea9/0x2284f7 —
FALSE STOPS, t302-style race; the MCP poll is a tick handler that answers
while running). FIX APPLIED (cold-leg protocol in tP9M3_music_session.py):
at a fire, read regs WHILE STOPPED, BPDEL*, re-arm from the stopped state,
then RUN once. Attempt 4 runs with the fix to bank pump_play's tick/mouseX/last
BEFORE the 0x54c81 store — the cadence witness.
CADENCE DATA FROM THE BANKED REARM STOPS (partial): mw#1 rearm at tick 52216
with last=3; ring shows the NEXT tune played was 4 = (last+1) mod 5. The play
itself happened at an unknown tick between 52216 and 58078 (next ring note) —
consistent with BOTH law branches (cand==3 forcing +1, or cand==4 by chance);
pump_play banked registers will DISCRIMINATE: law predicts the played id ==
(tick_at_play + mouseX) mod 5 unless that == last, then (last+1) mod 5.
NOTE the law is (tick+mouseX) MOD 5 (div ecx=5 leaves remainder in edx;
0x54c44..0x54c62), and mouseX is parked at 320 (=0 mod 5) in an idle game, so
IDLE-GAME cand == tick mod 5.

## F8 ATTEMPT 4 (work/r1/tP9M3-20261221-172031) — BOTH QUESTIONS WITNESSED
Cold-leg protocol (read registers WHILE stopped at the fire, then BPDEL* ->
re-arm -> RUN) fixed the attempt-3 race. Banked stops (music_events.json +
MEM_*.BIN dumps in that run dir):

WITNESS 1 — RE-ARM EDGE (question (a)), stop leg rearm_store 0x4f9d2:
  mw#0 tick=36872 pos=45799 last=0 tune=0; mw#2 tick=51295 pos=1875.
  BOTH have [esp+0x14] RETADDR = 0x20ef52 = P0+0x4FB02 -> call site 0x4FAFD:
  THE STREAM-SERVICE EOF LEG (0x4fa54: read 0 bytes -> 0x20a7c close ->
  0x4f9bc stop helper -> 0x4f9d2 store). Third independent witness counting
  attempt 2's dump. The other five legal callers (movie teardowns 0x2ee61/
  0x2f342/0x2f3ee, play-fn pre-stop 0x4f8ea, all-equal leg 0x54ce3) NEVER fire
  in idle campaign play. obj+0x227 == -1 immediately BEFORE the store in all
  three (guard 0x4f9c2 passes; the store is the transition -1 -> 0).

WITNESS 2 — CADENCE (question (b)), stop leg pump_play 0x54c7c (call 0x4f86c;
  pty render '140CC E8EBABFFFF call 0020ECBC' = P0-relative play fn):
    mw#1: tick=36874 mouseX=320 last=0 edx(played)=4; cand=(36874+320)%5=4
          != last -> law predicts 4. MATCH. obj+0x227=0 at the stop — the
          re-arm predicate 0x54bc3 holds AT the play, 2 ticks after mw#0's
          re-arm (36872): the EOF->re-arm->re-play chain witnessed end-to-end.
    mw#3: tick=51298 mouseX=320 last=4 edx(played)=3; cand=(51298+320)%5=3
          != last(4) -> law predicts 3. MATCH.
  Ring notes corroborate the sequence 0 -> 4 -> 3 in the scratch session
  (tune field follows last6a54 every poll). The repeat branch
  ((last+1) mod 5 when cand==last) was NOT directly witnessed (idle mouseX=320
  == 0 mod 5, so cand==last has ~1/5 chance per play); the law's primary
  branch is now MEASURED 2/2 at the play edge with the law's own operands.
  pty inline data-view at the pump_play renders shows ds:[00248A54]=0000 then
  =0003 BEFORE the 0x54c81 store — last-tune updates confirmed at the store.

CADENCE SHAPE OBSERVED: re-arm-to-re-arm = 51295-36872 = 14423 ticks in the
scratch run; the ring poll rate there was ~4370 ticks per 45 s wall (~97
ticks/s) so ~150 s wall per tune change — and the PRODUCTION ring's tune
changes (2->4->2 across saves 41..60, tick deltas ~954 per 10 s save = ~95
ticks/s) sit in the same ~14400-tick spacing. HONEST RESIDUE: the EOF is the
read()==0 edge at 0x4faee, NOT pos==len — pos AT the re-arms was 45799 and
1875, both < len 51200, and theme00.raw is 8.19 MB, so the stream ends long
before the file's byte count is consumed at a 51200-byte window; why the
reader returns 0 so early (mixer consumption vs a shorter effective stream)
is NOT established by this session and is NOT needed for the trigger/cadence
verdicts. The mod-5 pick is uniform over theme00..04 by tick phase (mouseX
parked = 0 mod 5 at idle).

D46 DISPOSITION (for audio.md S9 + ledger): TRIGGER = stream EOF (edge 0x4faee
-> 0x4fafd), PREDICATE = pump gate 0x54bc3 obj+0x227==0, RESOLVER = 0x4f9d2
(store 0) + pump auto-pick 0x54c33..0x54c81 (mod-5 law, play 0x4f86c + store
last 0x54c81). The cycle needs NO player input. Port implication: the rewrite
may now port the cycle (auto-restart at EOF + mod-5 pick), since the trigger
chain is witnessed end-to-end — but the rewrite's audio is a different engine
(plays whole files); whether to port the CADENCE or keep one-loop-per-tune is
a DESIGN decision, not an evidence gap. OQ-P9MUSICCYCLE can CLOSE with:
re-arm = EOF leg (3 witnesses), cadence = mod-5 law measured 2/2 at the play
edge with law operands, repeat branch inferred-not-witnessed (honest residue).
