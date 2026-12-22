# tP9-MUSICCYCLE-PORT (2026-12-21) — port the witnessed music cycle

Task: STATE.md NEXT ACTION tP9-MUSICCYCLE-PORT. Evidence base: docs/re/audio.md
S9.1-S9.5 (witness run work/r1/tP9M3-20261221-172031). This file is the port's
own trail: the formula arbitration, the port shape, and the honest residues.

## F0 SITTING CHECK (before starting, per the loop contract)
work/r1/playcap/live-timeline.jsonl grew after the last commit (mtime 17:58:58,
last commit 17:53:48) so scripts/r1_t85g_sitting.py was re-run over
work/r1/playcap first: 45227 trusted turn-change rows, relation first-row
snapshots t>=1250 show ONE state change (t=1254 Ungooma 1->2, the t1253/1254
boundary already adjudicated in t188/t189b) and NOTHING new after t=1335; the
tail is the same idle t=1086 game the previous iteration adjudicated (wall
17:18:13 -> 17:59:45, planets 26, T_known 50, zero relation diffs across the
whole tail). NO NEW SITTING -> the assigned NEXT ACTION stands.

## F1 THE CONTROL PLANS DISAGREED ON THE FORMULA; THE INSTRUCTION STREAM SETTLES IT
docs/re/audio.md S9.2 states the cadence law as `(tick + mouseX) mod 5`.
docs/STATE.md's NEXT ACTION states it as `((tick + mouseX)/5) mod 5` — a factor
of five apart. Neither doc is the authority; the runtime code bytes are.

scripts/tP9MUSICPORT_decode.py decodes the pump auto-pick leg from the SAVE's
runtime code (H=0x88, P0=0x1bf450 from save 47.sav by the canonical BDA scan +
window-class vtable anchor, per scripts/tNOTATION1_field.py — NOT the restored
image, per notation law tNOTATION-1):

    0x54c44  mov   eax, [DS 0xa2044]      ; tick
    0x54c49  mov   edx, [DS 0x484ec]      ; mouseX
    0x54c4f  mov   ecx, 5
    0x54c54  add   eax, edx               ; eax = tick + mouseX
    0x54c56  xor   edx, edx               ; clear high half -> unsigned DIV
    0x54c58  div   ecx                    ; eax = QUOTIENT (discarded),
                                         ; edx = REMAINDER = (tick+mouseX) mod 5
    0x54c5a  mov   ax, [DS 0x6a54]        ; last played tune
    0x54c60  mov   esi, edx               ; candidate = the REMAINDER
    0x54c62  cmp   dx, ax
    0x54c65  jne   0x54c74                ; candidate != last -> play candidate
    0x54c67  movsx edx, ax                ; else repeat branch:
    0x54c6a  inc   edx                    ;   edx = last + 1
    0x54c6b  mov   eax, edx
    0x54c6d  sar   edx, 0x1f              ; sign-extension for signed idiv
    0x54c70  idiv  ecx                    ;   edx = (last+1) mod 5
    0x54c72  mov   esi, edx

VERDICT: THE LAW IS `cand = (tick + mouseX) MOD 5` — x86 `div ecx` leaves the
REMAINDER in edx and the quotient in eax, and eax is dead (overwritten at
0x54c5a before any read). The STATE.md phrasing "/5 mod 5" is a mis-transcription
of this instruction pair and is WRONG. The four banked witnesses agree:
mod-5 predicts 4/4 of the plays, div-5-then-mod-5 predicts 3/4 (it misses
tick=51298/mouseX=320/last=4 -> played 3; mod-5 gives 3, div-5 gives 4).
audio.md S9.2 was right; STATE.md's phrasing is corrected in this iteration.

## F2 THE FULL PICK PREDICATE CHAIN (decoded 0x54b30..0x54c90, runtime bytes)
The gate that must hold before ANY pick, and one suppression leg the port must
know about:
    0x54ba8  cmp dword [DS 0x7885b], -1 ; jne 0x54cbb   ; audio-object state gate
    0x54bb5  mov  ecx, [DS 0x78863]     ; test/jne 0x54cbb ; the +0x22b ready flag
                                              (the key-toggle S9.4 flips lives here)
    0x54bc3  cmp  dword [DS 0x7885f], 0 ; jne 0x54c88   ; THE RE-ARM PREDICATE
                                              (obj+0x227 == 0, set by 0x4f9d2 at EOF)
    0x54bd0  mov  eax, [esi+0x4226] >> 16   ; the UI window state
             cmp 7 -> skip pick ; cmp 0xd -> skip pick ; cmp 6 -> skip pick
    0x54bf4  eax = [DS 0x6a52] >> 16        ; the REQUEST word (hi half)
    0x54bf9  esi = -1                        ; "no tune chosen yet"
    0x54c03  request == -1 -> 0x54c2b        ; (no request: esi stays -1)
    0x54c0f  cmp dword [req*28 + obj+0x392], 0 ; per-tune guard table
             guard == 0 -> 0x54c2b            ; request inert
    0x54c19  ebx = -1 ; si = [DS 0x6a54] (LAST) ; [DS 0x6a58] = ecx
    0x54c2b  movsx eax, si ; cmp -1 ; jne 0x54c74  ; a live request replays LAST
    0x54c33  request == -1 -> esi = 0 (tune 0) ; else fall through to ->
    0x54c44  THE MOD-5 LAW (F1)
    0x54c7c  call 0x4f86c play(esi)
    0x54c81  mov   [DS 0x6a54], esi          ; store last-played
So the mod-5 leg runs when the request word is SET (hi != -1) and that tune's
guard byte is 0 — the state the witnessed idle campaign was in (F1.5 of
_wip_tP9MUSICCYCLE3.md measured guard == 0 in 1144/1304 saves). A request word
of -1 with no live request picks tune 0; a LIVE request replays the last tune.
PORT SCOPE: the port has no per-tune request API in campaign play (only the
intro subtitle script requests tunes, and that is a separate law — audio.md
S6.1/S6.3a), so the port implements the mod-5 leg plus the EOF re-arm, and
names the request leg as residue.

## F3 WHAT THE PORT HAD vs WHAT THE WITNESS REQUIRES  (pre-port state)
rewrite/src/ui/audio.h:77  `void playMusic() { playTune(0); }` — theme00,
Mix_PlayMusic(..., -1) INFINITE LOOP, and playMusic() had NO CALLER anywhere in
rewrite/src (grep: only the declaration + one comment in test_audio.cpp:131).
So in-campaign the port has played tune 0 on loop since the title screen since
t395 and NEVER changes tune. trackNames() loaded only 3 tunes
{theme00, intro00, intro01}, so theme01..04 (the other four members of the
vendor's mod-5 range) were not even loaded — files present on disk:
extracted/ascend02/data/theme01.raw 3504175 B, theme02 2867227, theme03
3445912, theme04 3232595 (measured ls, 2026-12-21).
The port therefore cannot express the witnessed behaviour at all: no cycle, no
EOF edge, no tune table covering 0..4.

## F4 THE PICK CHAIN HAS THREE ARMS, NOT TWO (decoded 0x54c03..0x54c74, runtime bytes)
The witnesses all took the mod-5 arm, so the docs only describe it. The full
predicate chain (scripts/tP9MUSICPORT_decode.py, save 47.sav, H=0x88,
P0=0x1bf450) is:
    request = [DS 0x6a52] >> 16
    esi = -1                                   (0x54bf9 "no pick yet")
    request == -1            -> 0x54c2b with esi == -1     (ARM C)
    guard[request*28 + obj+0x392] == 0 -> 0x54c2b esi == -1 (ARM B, guard inert)
    else                     -> 0x54c1e: esi = [DS 6a54] = LAST  (ARM A replay)
    0x54c2b esi != -1 -> play esi  (ARM A: replay the last tune)
    0x54c33 request == -1 -> esi = 0 (ARM C: tune 0)
    else                    -> 0x54c44 THE MOD-5 LAW (ARM B)
MEASURED over 120 saves (live ring + all save-banks, scripts run inline this
iteration): [DS 0x6a52]>>16 == [DS 0x6a54] in 120/120 (the request word MIRRORS
last-played) and the guard field is 0x0 for ALL 29 tune records (theme00..
race20, table read from the save at obj+0x37a stride 28, names decode in
music.txt order — the 29-entry table t440 measured). So in campaign play the
vendor is ALWAYS on ARM B: request set, guard 0, mod-5 law. The port's cycle
must implement ARM B; ARMS A and C stay unported (named residue).

## F5 THE VENDOR PLAYS A TUNE ONCE — IT DOES NOT LOOP
S9.3 measured the re-arm interval == the tune's own byte length at 22050 B/s
(theme04 3232595 B / 22050 = 146.6 s vs 14423 ticks measured; theme03
3445912/22050 = 156.3 s vs 15353 ticks -> implied tick rate 98.3 +-0.1 ticks/s
on BOTH tunes, two independent samples). An EOF at exactly the tune's duration
is only possible if the tune plays ONCE. The port currently loops
(Mix_PlayMusic(m, -1), audio.cpp:243), which is why it can never produce an EOF
and therefore can never reproduce the cycle. VERIFIED locally: SDL2_mixer
2.8.1 under the dummy driver, Mix_PlayMusic(m, 0) plays once and
Mix_PlayingMusic() drops to 0 at the end; Mix_PlayMusic(m, -1) is still
playing past the end (probe /tmp/dummytest3.c). So the port's EOF edge ==
`Mix_PlayingMusic() == 0` after a loops=0 play.

## F6 PORT DESIGN (what ships, what stays residue)
- trackNames() becomes the VENDOR-INDEX-ALIGNED 8-entry subset
  {theme00..theme04, victory, intro00, intro01} so playTune()'s index space IS
  the vendor TUNEID space (t440 measured law: vendor 6 = intro00, 7 = intro01 —
  the intro cue table now uses the vendor's own 6/7 instead of the port's old
  1/2 translation). victory (vendor id 5) is loaded for index alignment only;
  no port code requests it (named seam). All 29 .raw files exist on disk
  (measured ls, extracted/ascend02/data).
- Pure law fn musicCyclePick(tick, mouseX, last) in ui/audio.h:
  cand = (tick+mouseX) % 5; return cand != last ? cand : (last+1) % 5.
  (ARM B + the static-cited repeat branch 0x54c67..0x54c72.)
- AudioEngine::armMusicCycle() stops the current tune and arms the cycle
  (vendor analogue: obj+0x227 == 0 after init/reset -> the first pump pass in
  state 1 picks immediately); AudioEngine::pumpMusicCycle(tick, mouseX) is the
  EOF edge: if armed and !Mix_PlayingMusic() -> pick -> play ONCE (loops=0).
  Called from the campaign UI loop only — the vendor gates the PICK off states
  6/7/13 (0x54bd0/0x54bdc/0x54be2/0x54bee) and the campaign is the only state
  the port maps; the title/intro keep their existing (looping, uncited)
  behaviour.
- Tick analogue: SDL_GetTicks() ms * 98 / 1000 (kVendorTickHz = 98, derived in
  F5). The scale only sets the phase of the mod-5 pick, which is unobservable
  per-pick; the law's shape (wall-clock phase + mouseX, uniform over 0..4,
  never repeats) is preserved. mouseX = SDL_GetMouseState logical x, the same
  0..639 space the vendor's 320-parked value lives in (ui.cpp:8213 confirms
  SDL gives logical coords under SetLogicalSize).
- RESIDUES (named, not stubbed): ARM A (guard!=0 replay) and ARM C (request==-1
  -> tune 0) unported; the vendor's 3-tick service cadence (F1.4) is not
  modelled (the port polls Mix_PlayingMusic every UI pass, ~60 Hz vs the
  vendor's ~32 Hz check rate — EOF detection latency < 1 vendor tick); the
  repeat branch (last+1)%5 is static-cited, 0/4 direct witnesses; vendor states
  6/7/13 are unmapped to port screens.
