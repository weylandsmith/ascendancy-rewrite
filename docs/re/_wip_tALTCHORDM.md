# tALTCHORD-M — the Alt-M music toggle's PERSISTENCE half (task per STATE.md 2026-12-29)

Scope: OQ-ALTCHORD leg (d) only — name what `[0x78863]` (AUDIO_OBJ 0x78638 + 0x22b)
persists TO, name what the reader 0x54cd9 gates, then port the Alt-M arm into
rewrite/src/ui/. Legs (a)(b)(c)(e)(f) OUT OF SCOPE.

Static image: `work/ascend_restored.bin` (payload-file-offset notation, 0x8cc83 bytes).
Disasm tool: capstone 5.0.7 via /home/hrethric/tools/revenv/bin/python.

## F1 — the save/restore pair named in OQ-ALTCHORD is a CONFIG-FILE pair, NOT a save-game member

The cited sites 0x597cc/0x597dd (save) and 0x59838/0x59849 (restore) sit in two
small sibling functions that open a NAMED FILE and stream three dwords:

WRITE fn `0x5979c` (sole caller `0x216c4`) — `work/ascend_restored.bin`:
```
0x597a0  sub esp,0x118 ; mov esi,eax            ; esi = core object
0x597aa  mov ebx,0x200                          ; mode 0x200 = WRITE
0x597af  mov edx,0x860e1                        ; "ascend.cfg"  (string verbatim
                                               ;  at image offset 0x860e1, preceded
                                               ;  by "..\winmgr.cpp" 0x860d3 and
                                               ;  followed by a 2nd "ascend.cfg"
                                               ;  0x860f2 + "WINEVENT.TXT")
0x597b4  call 0x20728                           ; init stream control block @esp
0x597bd  call 0x207ac                           ; OPEN (mode ebx=0x200)
0x597c2  test eax,eax / jne 0x597fa             ; open failed -> skip writes
0x597c6  mov ebx,4 ; mov edx,0x7884b ; call 0x20b44   ; DWORD 0 = AUDIO_OBJ+0x213 (Alt-N)
0x597dc  mov ebx,4 ; mov edx,0x78863 ; call 0x20b44   ; DWORD 1 = AUDIO_OBJ+0x22b (Alt-M MUSIC)
0x597ed  lea edx,[esi+0x24dac] ; call 0x20b44         ; DWORD 2 = core+0x24dac
0x597fe  call 0x20778                           ; CLOSE/flush
```
READ fn `0x59810` (sole caller `0x217e3`):
```
0x5981d  mov edx,0x353c ; call 0x20728          ; same cb init; filename operand
0x59829  call 0x20858                           ; = mov ebx,0x21 -> 0x207ac  READ mode
0x5982e  test eax,eax / jne 0x59866             ; open failed -> leave flags as-is
0x59837  mov edx,0x7884b ; ebx=4 ; call 0x20c48 ; DWORD 0 -> AUDIO_OBJ+0x213
0x59848  mov edx,0x78863 ; ebx=4 ; call 0x20c48 ; DWORD 1 -> AUDIO_OBJ+0x22b (MUSIC)
0x5985b  lea edx,[ecx+0x24dac] ; call 0x20c48   ; DWORD 2 -> core+0x24dac
0x5986a  call 0x20778                           ; CLOSE
```
So the answer to "a save-game member, a CFG/INI file, or a register blob" is:
**a CFG file — `ascend.cfg`, three little-endian dwords, no header, no key names,
no text.** `[0x78863]` is file DWORD index 1 (byte offset +4).

File-API roles (all inside the COB runtime module):
- `0x20728` init stream control block (eax=cb, edx=filename ptr — edx is only
  push/mov'd through, consumed by 0x207ac which copies it via 0x776f0 into cb+4).
- `0x207ac` open (mode in ebx; `0x2086c` decodes it: bit 0x2000 = create/truncate
  via 0x77752, `ah&3` selects read/write; `0x20858` is the READ-mode wrapper,
  ebx=0x21).
- `0x20b44` WRITE ebx bytes from edx (calls 0x779e6 position, 0x7a03 write).
- `0x20c48` READ ebx bytes into edx (calls 0x77b40; short read -> error 0x244 @0x833dd).
- `0x20778` close/flush.

## F2 — the shipped file corroborates the layout (measured on disk, read-only)

`game/ascend.cfg` is **exactly 12 bytes**: `00 00 00 00 | 00 00 00 00 | 00 00 80 3f`
  DWORD0 = 0            -> AUDIO_OBJ+0x213 (Alt-N flag) = 0 = NOT toggled
  DWORD1 = 0            -> AUDIO_OBJ+0x22b (Alt-M music) = 0 = MUSIC ON
  DWORD2 = 0x3f800000   -> IEEE-754 float 1.0 at core+0x24dac (a scale, not a flag)
Identical bytes in every scratch copy and in `work/r1/SAVINGS-backup-20261014/ascend.cfg`
(md5-identical; the game never rewrote it during captured sittings — see F3).
This independently confirms the three-dword layout AND that 0 = ON for the music
flag, matching the 20/20-save measurement "measured 0 (=on)" in OQ-ALTCHORD.
`game/cob.cfg` (42 B, ASCII "ASCEND00.COB\r\n...") is a DIFFERENT file — the COB
data-file list, not the audio config. Do not confuse them.

## F3 — DIRECTION CORRECTION: 0x5979c is the LOAD, 0x59810 is the SAVE

The two functions are NOT (save, restore) in the order OQ-ALTCHORD cited them.
The two stream primitives are one-directional and their DOS syscall numbers
decide it (both measured in the restored image):
  `0x20b44` (used by **0x5979c**) -> `0x779e6` lseek (int 21, AH=0x42, origin 1
      = current, offset 0 = query position) then `0x77a03` which at `0x77a46`
      executes `mov ah,0x3f / int 0x21` = **DOS READ** into edx.
  `0x20c48` (used by **0x59810**) -> `0x77b40` = `push 0x4000` then `0x77b1b`
      `mov eax,[esp+4] / int 0x21` -> AH = 0x40 = **DOS WRITE** from ebx.
Corroborated by the open modes at `0x2086c`: the mode word is masked
`and eax,0x83` at `0x7777e` before int 21 AH=0x3d, so mode `0x200` (used by
0x5979c) -> access 0 = READ-ONLY, and mode `0x21` (via the `0x20858` wrapper,
used by 0x59810) -> access 1 = WRITE-ONLY.

Therefore:
  LOAD  `0x5979c` (mode 0x200, READ)  ascend.cfg dword0 -> AUDIO_OBJ+0x213,
                                      dword1 -> AUDIO_OBJ+0x22b (MUSIC),
                                      dword2 -> core+0x24dac
  SAVE  `0x59810` (mode 0x21, WRITE)  the same three dwords back out

TRIGGER ROLE (EVIDENCE-ROLE LAW D46): both callers are in the SAME function,
`0x20fd4` (the vendor's boot/shutdown frame; `0x217d5 cmp [0x660c],-1 / je
0x2178f` is the main pump-loop guard test — `[0x660c]` is the same word Alt-X
clears at `0x54dc9` to exit). The LOAD at `0x216c4` runs on the INIT path; the
SAVE at `0x217e3` runs on the LOOP-EXIT path (`jne 0x217de` -> fallthrough to
`0x217de mov eax,0x7a35c; call 0x59810`). So the role chain is:
  TRIGGER    Alt-M, key scancode 0x32 in the ALT-held dispatcher 0x54d18
             (arm 0x54d51 -> 0x54e16 `not dword [0x78863]`)  [PREDICATE: Gate B
             `[0x484a4] == -1` i.e. ALT held, OQ-ALTCHORD F1]
  RESOLVER   `not [0x78863]` at 0x54e16 — an in-RAM toggle ONLY. No file write,
             no immediate audio call at the arm.
  PERSISTENCE  deferred to process exit (0x59810) and re-applied at boot
             (0x5979c). The toggle is NOT written when pressed.
  READER     the music pump 0x54cd9 (see F4).
So: **Alt-M persists across sessions, but only via ascend.cfg at exit — not at
press time.** A port that writes the file on every keypress is unfaithful.

## F4 — the reader 0x54cd9: the flag gates the WHOLE music pump, not a track class

`0x54cbb..0x54cf1` (the pump pass, AUDIO_OBJ = 0x78638):
```
0x54cbb mov edx,0x78638
0x54cbb mov ebx,-1
0x54cc5 mov edi,[0x7885b]      ; obj+0x223
0x54ccb cmp ebx,edi / jne 0x54cf1     ; gate 1: 0x223 must be -1
0x54ccf mov ebp,[0x7885f]      ; obj+0x227 (the armed/open word)
0x54cd5 cmp edi,ebp / jne 0x54cf1     ; gate 2: 0x223 == 0x227
0x54cd9 cmp ebp,[0x78863]             ; gate 3: 0x227 vs THE MUSIC FLAG
0x54cdf jne 0x54cea  -> call 0x4fa54  ; flag != 0x227 -> SERVICE/START music
             else     -> call 0x4f9bc ; flag == 0x227 -> STOP music
```
Measured gate state in banked saves (_wip_tP9MUSICCYCLE.md F-series, 1184/1304
saves): `(obj+0x223, obj+0x227, obj+0x22b) == (-1, -1, 0)` — so in normal play
gate 3 compares -1 vs 0 -> NOT equal -> `0x4fa54` (service). `not [0x78863]`
maps 0 <-> -1, so after one Alt-M press gate 3 reads -1 == -1 -> equal ->
`call 0x4f9bc` = **stop the tune**, and `0x4fa54`'s own first guard
`0x4fa5c cmp dword [eax+0x22b],-1 / je 0x4fb29` then **refuses every later
start** for as long as the flag stays -1.
ANSWER TO THE TASK'S QUESTION: the flag gates NO track class and NO state id —
it is a master mute for the campaign music pump (stop-now + refuse-to-start).
`0x4f9bc` is the stop (stores 0 at obj+0x227 at `0x4f9d2`, calls 0x686cf);
`0x4fa54` is the pick/service (its 0x22b guard is the FIRST instruction that can
return, before any track selection at `0x4fa76 mov edi,[eax+0x358]`).

## F5 — the vendor ships NO label for Alt-M (negative witness)

`extracted/ascend00/windows.txt` contains exactly THREE `Alt-` TEXTITEMs, at
lines 129 / 149 / 170 = `Alt-L`, `Alt-S`, `Alt-X`. There is NO `Alt-M`, no
`Alt-N`, no `Alt-G` label anywhere in the vendor's own key-label table
(`grep -ci 'alt-' windows.txt` == 3). So Alt-M is an UNLABELLED hotkey; the
port must not invent label text for it, and the port's help surface should not
claim the vendor documented it.

## F6 — the filename operand is the SAME string in both directions

The save side passes literal `0x860e1`, the load side passes DS-relative
`0x353c`; `0x82bb0 + 0x353c = 0x860ec`, and the string table at 0x860d3 runs
`"..\\winmgr.cpp"` (0x860d3) / `"ascend.cfg"` (0x860e1) / `"ascend.cfg"`
(0x860ec) / `"WINEVENT.TXT"` / `"WINEVENT.BIN"` — TWO copies of the same name,
one per direction, both in the winmgr.cpp string block. The name is a BARE
relative DOS path (no drive, no directory), so the vendor opens it relative to
the CWD — which is why the shipped `game/ascend.cfg` sits next to `ascend.exe`.

DIRECTION, established from the TRANSFER SYSCALLS (not from mode-bit decoding):
the fn that STORES into the three AUDIO_OBJ/core fields (0x5979c) transfers via
`0x20b44 -> 0x779e6` (lseek, int 21 AH=0x42) `-> 0x77a03`, whose innermost call
`0x7b1ad` returns a handle and then executes `mov ah,0x3f / int 0x21` at
`0x77a46` = DOS READ into the caller's buffer. The fn that takes the same three
fields OUT (0x59810) transfers via `0x20c48 -> 0x77b40 -> 0x77b1b`, which sets
up `int 0x21` with AH=0x40 = DOS WRITE from ebx. Read-vs-write is therefore
proven by the syscall numbers at the innermost transfer, independent of the
open-mode word.

OPEN PATH (measured, partially resolved): both directions reach `0x77776`,
which does DOS OPEN `mov ah,0x3d / int 0x21` at `0x777aa` with the access mode
masked `and eax,0x83` at `0x7778e`, and — when that open FAILS and a mode bit
is set (`0x77840 test byte [esp+0x28],0x20`) — falls through to DOS CREATE
`mov ah,0x3c / int 0x21` at `0x7787b` then re-opens. WHICH mode bit selects the
create path (the mode word reaches 0x77776 through 0x2086c/0x207ac, whose stack
plumbing this iteration did not fully resolve) is NOT settled here; it decides
only whether the vendor CREATES ascend.cfg when it is absent, which the shipped
12-byte file makes moot.

MEASURED, and the part that matters for the port: the LOAD direction
demonstrably branches AROUND its three reads when the open fails
(`0x597c2 test eax,eax / jne 0x597fa`), so a missing ascend.cfg on the load side
is a silent no-op that leaves the in-RAM defaults — and those defaults are
exactly the shipped file's bytes (F2), which is why the shipped 0/0/1.0f is
indistinguishable from a file that was never read.

## F7 — the flag is a GLOBAL music mute, not a campaign-pump-only mute

Three separate guards read `AUDIO_OBJ+0x22b`, all with the SAME polarity
(`== -1` means MUTED):
- `0x4f87a` inside the tune-play fn `0x4f86c`: `cmp dword [eax+0x22b],-1 / je
  0x4f88c -> xor eax,eax; ret` — **refuses to play ANY tune** while muted,
  before the tune-index bounds check at 0x4f89a.
- `0x4fa5c` inside the pump's service fn `0x4fa54` (sole caller `0x54cec`):
  same first-instruction refusal.
- `0x54bb5` in the pump's PICK leg: `mov ecx,[0x78863]; test ecx,ecx; jne
  0x54cbb` — while the flag is nonzero the pick leg is skipped ENTIRELY, and
  `0x54cd9` then routes the service block to the STOP fn `0x4f9bc`.
NOT gated (measured, negative witness): the subtitle-script music fn `0x67b85`
(the DIGITALMUSIC path) contains NO reference to +0x22b — it goes
`0x67b85 -> 0x74a34` with no audio-object guard. So in the vendor, Alt-M mutes
the CAMPAIGN music object but does NOT stop a tune the intro/subtitle script
just requested.

Pump state machine with the flag folded in (w223 = obj+0x223, w227 = obj+0x227):
```
PICK leg      runs iff w223 == -1  AND flag == 0  AND w227 == 0
SERVICE block runs iff w223 == -1  AND w227 == -1
  within it:   w227 == flag (i.e. flag == -1) -> STOP (0x4f9bc, stores 0 to
               w227 at 0x4f9d2 = re-arm) ; else -> SERVICE (0x4fa54)
```
Consequence, stated so the port does not over-stop: muting while ARMED (nothing
playing) does nothing on that pass — the service block needs w227 == -1. Muting
while a tune is OPEN stops it once and re-arms; un-muting lets the pick leg fire
on the next pass. This is the exact behaviour the port must reproduce.

## F8 — TOGGLE semantics confirmed against the vendor's own label table

Arm: `0x54d51 cmp ax,0x32 / je 0x54e16` and `0x54e16 not dword [0x78863]` —
bitwise NOT, so the word alternates 0 <-> -1 (0 -> ~0 = -1, -1 -> ~(-1) = 0).
Scancode 0x32 is AT-set-1 'M'. Gate B (`0x54939 cmp -1,[0x484a4]`, ALT-held) is
UPSTREAM of the whole tree at `0x54951 call 0x54d18`, so Alt-M is live in EVERY
game state, not only on the map screen. Label check: `windows.txt` carries
exactly three `Alt-` TEXTITEMs (L129 Alt-L, L149 Alt-S, L170 Alt-X) — there is
NO Alt-M label, so the port must not fabricate one.

## F9 — PORT (what ships)

Vendor law -> port shape:
- FLAG: `AudioEngine::musicMuted_` == "vendor obj+0x22b == -1". 0 on = muted.
- TRIGGER: Alt-M in BOTH ALT chains (the vendor's dispatcher is state-agnostic):
  `title.cpp` (before `bootHotkey`, which must NOT change state for 'm') and
  `ui.cpp`'s campaign ALT chain. Resolver = toggle, nothing else (the vendor's
  arm does `not [0x78863]` and returns 0 = claimed; it calls no audio fn).
- GATE: `playTuneOnce` (the port's 0x4f86c analogue) refuses while muted, at
  the top, like 0x4f87a. `pumpMusicCycle` gains the 0x54bb5 pick gate and the
  0x54cd9 stop leg via a PURE `musicPumpStep(w223,w227,flag)` law so the whole
  three-word machine is unit-testable headless. `playTune` (the 0x67b85
  DIGITALMUSIC analogue) is deliberately NOT gated — F7's negative witness.
- PERSISTENCE: `ascend.cfg`, 12 bytes, three little-endian dwords, no header:
  `[0]` = obj+0x213 (Alt-N flag, effect UNNAMED — OQ-ALTCHORD leg (b), out of
  scope), `[1]` = the music flag (0 = on, -1 = muted), `[2]` = core+0x24dac as
  an IEEE-754 float (shipped value 1.0f; semantics UNNAMED). The port writes
  back words [0] and [2] VERBATIM from what it read so it never invents
  semantics for fields it does not model; defaults when the file is absent are
  the shipped bytes 0, 0, 0x3f800000 (F6: a missing file IS the default state).
  TIMING is the vendor's: READ ONCE AT BOOT, WRITE ONCE AT EXIT, never on the
  keypress (F3).
- NAMED DELTA (location, not format): the vendor opens the bare name
  `ascend.cfg` relative to the CWD, which for the shipped game is the install
  dir. The port's standing law forbids writing into `game/` (gate P0 checksums
  it bidirectionally) and its only writable location is `--saves DIR`, so the
  port reads/writes `<savesDir>/ascend.cfg` and does NOTHING when no saves dir
  is supplied (in-session toggle only). The FORMAT and the read-at-boot /
  write-at-exit timing are faithful; the DIRECTORY is relocated and named.

## F10 — what this iteration does NOT close

Leg (b) Alt-N (`obj+0x213` = cfg dword 0) is now known to be *persisted*, but
its EFFECT still has no cited reader, so leg (b) stays open. The word
`core+0x24dac` (cfg dword 2, float 1.0) has no cited reader either — named, not
modelled. Leg (a) Alt-G, (e) RETURN/SPACE and (f) the '-'/=' gating delta are
untouched, per the task's scope note. Leg (c) Alt-X teardown was NOT this task's
target, but tracing the cfg SAVE caller pinned its ENTRY (see F12: teardown is
exactly two calls, `0x53fe8(0x9ea, edx=0)` then `0x20778(esp+0x418)`); their
EFFECTS remain unnamed, so leg (c) stays open.

## F11 — RUNTIME WITNESS: the round-trip works, and it exposed a real port bug

Measured on THIS machine (no sound card — the run prints
`audio: Mix_OpenAudio: ALSA: Couldn't open audio device ... (degraded: silent)`),
xvfb + `tools/xsend keyalt m m` on the title screen, exit via Escape. The port's
file is `<savesDir>/ascend.cfg`, 12 bytes.

| run | cfg before | keys | cfg after | log lines |
|---|---|---|---|---|
| 0 (pre-fix) | absent | Alt-M, Esc | NO FILE | no cfg lines at all |
| 1 | absent | Alt-M, Esc | `00*4 ff*4 00 00 80 3f` | `audio cfg: no ascend.cfg (vendor default: keep in-RAM values)` then `audio cfg: saved (written)` |
| 2 | `00*4 ff*4 ...` | Esc only | unchanged (`ff` still in dword 1) | `audio cfg: loaded /tmp/taltm/ascend.cfg music=OFF` then `saved (written)` |
| 3 | absent | Esc only | `00*4 00*4 00 00 80 3f` | `no ascend.cfg ...` then `saved (written)` |
| 4 | `00*4 ff*4 ...` | Alt-M, Esc | dword 1 back to `00*4` | `loaded ... music=OFF` then `saved (written)` |

That is the vendor's law end to end on the port: absent file -> defaults; read
once at boot; the toggle flips dword 1 ONLY (dwords 0 and 2 round-trip verbatim);
write once at exit; a muted session BOOTS muted (runs 2 and 4 log `music=OFF`
before any keypress).

### The port bug run 0 found (fixed in this commit)

`main.cpp` did `audio.reset()` when `AudioEngine::init()` failed, and the cfg
load/save sat on the SUCCESS branch. So on a machine with no sound card — this
machine, and the reported condition behind t395 — the Alt-M preference silently
never persisted and the load never ran. That is a PORT DEFECT, not a vendor
property: the vendor's load call `0x216c4` sits on fn `0x20fd4`'s boot path with
NO dependency on the sound device being up (`0x21690..0x216d8` is two `0x57464`
calls then the cfg load, unconditionally, before any audio init). ascend.cfg is a
settings file, not a device resource.

Fix: keep the engine alive when the device open fails (every mixer call in the
engine is already `inited_`-guarded, and `play()` finds an EMPTY chunk table
because a device-open failure returns before any sample loads — so a
live-but-uninited engine records requests and makes no mixer call), and hoist
`loadVendorCfg` out of the success branch. Runs 1-4 are WITH the fix.

### Second witness defect, NOTED NOT FIXED
`--intro 0` hangs before the title screen on this machine (process alive, 2 s
CPU, no `ui title art ok` line, unresponsive to synthetic Escape). Pre-existing
and unrelated to Alt-M — the witnesses above use the default intro. Named here so
it is not mistaken for a regression from this change.

## F12 — the loop-exit teardown, measured while tracing the cfg SAVE caller

Tracing what runs after the cfg SAVE at `0x217e3` (the same fn `0x20fd4` that
holds the load) to pin the save/exit TIMING, the tail came into view — this is
the ENTRY to OQ-ALTCHORD leg (c), which that row still calls UNTRACED:

```
  0217d0  call 0x599c8
  0217d5  cmp  dword [0x660c], -1      <- the loop guard Alt-X clears at 0x54dc7
  0217dc  je   0x2178f                  <- still looping: back to the pump
  0217de  mov  eax, 0x7a35c
  0217e3  call 0x59810                  <- THE cfg SAVE (F1), once, here
  0217e8  mov  eax, 0x9ea
  0217ed  xor  edx, edx
  0217ef  call 0x53fe8                  <- teardown call 1 (0x9ea, edx=0)
  0217f4  lea  eax, [esp + 0x418]
  0217fb  call 0x20778                  <- teardown call 2
  021800  add  esp, 0x558
  021806  pop  ebp / edi / esi / ecx / ebx
  02180b  ret
```

So the cfg save is the LAST state-persisting action before teardown begins, and
teardown is exactly TWO calls. Not yet named: what `0x53fe8(0x9ea, edx=0)` and
`0x20778(esp+0x418)` do. Left as the next task's step 1 — deliberately not
chased here, since leg (c) is out of this task's scope and the cfg law is
already complete without it (the save's TIMING is pinned by its position
relative to the guard, which is what leg (d) needed).
