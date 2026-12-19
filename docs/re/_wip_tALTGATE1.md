# tALTGATE1 — THE GLOBAL HOTKEY TREE IS AN ALT-CHORD TABLE: 13 ARMS NAMED, THREE OF THEM THE VENDOR's OWN Alt-S / Alt-L / Alt-X

Task (docs/STATE.md NEXT ACTION 2026-12-18): enumerate the global hotkey arms
behind Gate B of `FUN_00054d18`, name each effect, and diff against the port's
key branches in `rewrite/src/ui/ui.cpp`.

All addresses payload-relative in `work/ascend_restored.bin` (base-0: file
offset == address), disassembled with capstone 5.0.7 via
`scripts/t399_disasm.py START END` under `/home/hrethric/tools/revenv/bin/python`.
Xrefs via `scripts/tEVQESCAPE_xref3.py` (anchored scanner). State membership
from `extracted/ascend00/windows.txt` (124 window records parsed; the STATE
line's FIRST integer is a COUNT, then the state ids — 0 count violations).

## F1 — GATE B IS "ALT IS HELD": THE DISPATCHER ONLY RUNS ITS ARMS UNDER ALT [verified, three independent ways]

**This CORRECTS an inversion I introduced mid-iteration and re-confirms the
`[inferred]` note in `_wip_tEVQESCAPE.md` P4, which was RIGHT.** The
derivation is at `0x2a658..0x2a66f` inside the INT 16h AH=02 shift-state reader
`FUN_0002a5f0` (prologue `0x2a5f4 mov ah,2 / 0x2a5f6 mov dh,ah / 0x2a5f8 int
0x16`, so DH is a pre-call copy of AH and `xor dh,ah` ZEROES DH):

```
2a658  mov  edx, eax        ; EDX = INT16h return: AL = BIOS shift byte, AH = 2
2a65a  xor  dh, ah          ; DH = 0  (DH was set == AH at 0x2a5f6)
2a65c  and  dl, 8           ; DL = AL & 8  (BIOS shift bit 3 = ALT)
2a65f  and  edx, 0xffff     ; ZF is set by THIS 32-bit AND: ZF = (AL&8 == 0)
2a665  sete dl              ; dl = 1 when ALT is CLEAR, 0 when ALT is SET
2a668  and  edx, 0xff
2a66e  dec  edx             ; ALT CLEAR -> 1-1 = 0   |   ALT SET -> 0-1 = -1
2a66f  mov  [0x484a4], edx
```

**[0x484a4] == -1 ⟺ ALT HELD.** Three independent confirmations:
1. BYTE TRACE (above, emulated instruction-exactly): AL=0x08 -> -1, AL=0x00 -> 0.
2. MEASURED 20/20 banked saves (`scripts/r319_gate_read.py` addressing law,
   `work/r1/playcap/save/*.sav`, 20 saves read, 0 failures):
   `ds484a4 = 0x0` in **20/20** — an idle save holds no modifier, so 0 ==
   "ALT released". Same census: `ds484ac = 0x0` in 20/20, which agrees with
   tMSG45GESTURE's measured "0x484ac == -1 ⟺ SHIFT held" (docs/REFUTED-ROUTES.md
   tMSG45GESTURE (1)) — the SHIFT word uses a DIFFERENT idiom (`0x2a611 and bl,1
   / jne -> store -1`) so it is -1-when-held while the ALT word is -1-when-held
   too; both read 0 at idle. (My mid-iteration emulation that produced the
   opposite answer zeroed DH *before* `mov edx,eax` and so destroyed the
   DH==AH relation; the corrected trace is above.)
3. THE VENDOR'S OWN BUTTON LABELS — `extracted/ascend00/windows.txt` title
   screen (state 0) TEXTITEMs, the second item of each pair rendered small
   (TEXTITEM param 18) as a shortcut hint:
   - `NAME LOAD`  (line 113) `SENDPARAM1 4` + `TEXTITEM 0 Alt-L 2 0 18` (line 129)
   - `NAME SAVE`  (line 133) `SENDPARAM1 2` + `TEXTITEM 0 Alt-S 2 0 18` (line 149)
   - `NAME EXITTODOS` (line 154) `SENDPARAM1 0` + `TEXTITEM 0 Alt-X 2 0 18` (line 170)
   The dispatcher's arms are scan codes **0x1f = 'S'**, **0x26 = 'L'**,
   **0x2d = 'X'** (AT set-1), and the two SET-STATE arms pass `edx = 2` (S) and
   `edx = 4` (L) — EXACTLY the SAVE button's `SENDPARAM1 2` and the LOAD
   button's `SENDPARAM1 4`. The key chords and the buttons drive the SAME
   state ids. A hotkey table that only fires while ALT is held is the only
   reading under which the vendor's own "Alt-L"/"Alt-S"/"Alt-X" labels make
   sense.

Gate B verbatim (`0x54934..0x54951`, the sole caller of the dispatcher):
```
54934  mov  eax, 0xffffffff
54939  cmp  [0x484a4], eax      ; ALT held?
5493f  je   0x5494f             ; held -> dispatch the hotkey tree
54941  xor  edx, edx
54943  mov  dx, [0x484c4]
5494a  cmp  edx, 1              ; ESC is the ONE exempted key
5494d  jne  0x54956             ; ALT released + not ESC -> eax stays -1
5494f  mov  eax, esi
54951  call 0x54d18             ; SOLE CALL SITE
54956  cmp  eax, -1
54959  jne  0x5497b             ; claimed -> no broadcast
5495b  ...  broadcast MSG 3 (edx=3, ecx=scancode, ebx=char)
```
**LAW: without ALT, ONLY Escape reaches the hotkey dispatcher; every other key
falls straight through to the msg-3 window broadcast. With ALT held, all
thirteen arms are eligible and a CLAIMED key (return 0) suppresses the msg-3
broadcast; an unclaimed one (return -1 at 0x54ead) still broadcasts.**
Gate A 0x54823 (`[0x484a0] == -1`, key pending) gates the whole block.

## F2 — THE COMPLETE TREE, all 13 leaves walked (0x54d18..0x5501d) [verified]

Head `0x54d1f mov ax,[0x484c4]` = AT-set-1 scan code. The `jb/jbe` bounds make
the arm set EXACT: {1, 0x11, 0x12, 0x13, 0x19, 0x1f, 0x20, 0x21, 0x22, 0x26,
0x2d, 0x31, 0x32} — nothing in between (0x14..0x18, 0x1a..0x1e, 0x23..0x25,
0x27..0x2c, 0x2e..0x30, and everything >= 0x33 fall to `0x54ead` = return -1 =
unclaimed -> msg-3 broadcast). This closes the `_wip_tEVQESCAPE` P4 "0x26..0x2d?"
question: **0x26 and 0x2d only.** Epilogues: 0x55016 = claimed (return 0),
0x54ead = unclaimed (return -1).

## F3 — PER-ARM EFFECTS WITH D46 ROLES (13 rows)

Debug gate: `[0x10ba0] == -1` ⟺ the file `nougat.lf` opened at boot (single
writer 0x21309, `docs/re/debugflags.md` S8) — MEASURED 0 in 266/277 ordinary
saves (`docs/re/research.md:856`). Arms behind it are DEAD IN SHIPPED PLAY.

| sc | key | arm | gate | EFFECT (verified body) | verdict |
|---|---|---|---|---|---|
| 0x01 | Esc | 0x54e96 | exempt from Gate B | disarm 0x54ecb/0x54ed5, else POP-STATE 0x57020 | CLOSED tEVQ-ESCAPE EP-6 |
| 0x11 | W | 0x54df2 | nougat.lf | `call 0x5526c(core, [core+0x21d92], ebx=0)` — the modal runner | DEBUG, do not port |
| 0x12 | E | 0x54dd7 | nougat.lf | `not dword [core+0x24da0]` | DEBUG, do not port |
| 0x13 | R | 0x54ee7 | nougat.lf + `[core+0x48aa]==0` | `[core+0x48a6]==0` -> `call 0x78273` + `[core+0x24dac]=1.0f` + `0x5987c` (record start, sets `[+0x48a6]=-1`); else `0x598a8` (record stop). `docs/re/debugflags.md` names this arm's body as the `WINEVENT.BIN` audio-record path via 0x598fc | DEBUG, do not port |
| 0x19 | P | 0x54f41 | nougat.lf + `[core+0x48a6]==0` | `0x598fc(core, edx=0x2cce)` = macro PLAYBACK of buffer 0x2cce | DEBUG, do not port |
| 0x1f | **S** | 0x54d74 | **none** | `if (([core+0x4226]>>16) != 8) SET-STATE 0x56e10(core, edx=2, ebx=-1)` | **Alt-S = SAVE SCREEN** |
| 0x20 | D | 0x54d5c | nougat.lf | `not dword [0xa2048]` (only other reader 0x550ca) | DEBUG, do not port |
| 0x21 | F | 0x54e32 | nougat.lf | toggle `[core+0x24d98]` between 0 and -1 | DEBUG, do not port |
| 0x22 | G | 0x54e69 | **none** | `lea ebx,[core+0x24db0]; call 0x20080` (which calls 0x20048 then `[ebx+0x2eec]=0`); `edx=[core+0x27c98], eax=[core+0x27c94], call 0x35ea8`; `call 0x1f898` (`[ebx+0x2eec]=-1`). A stop/play pair on the sound object at core+0x24db0 (`+0x2eec` reader 0x1fc43). Player-facing effect UNNAMED | effect UNNAMED, not portable |
| 0x26 | **L** | 0x54d9c | **none** | `if (([core+0x4226]>>16) != 8) SET-STATE 0x56e10(core, edx=4, ebx=-1)` | **Alt-L = LOAD SCREEN** |
| 0x2d | **X** | 0x54dc7 | **none** | `mov [0x660c], 0` — clears the pump loop guard | **Alt-X = EXIT** (see F4) |
| 0x31 | N | 0x54e24 | **none** | `not dword [0x7884b]` = audio-object field `+0x213` (base 0x78638). Whole-image anchored census: refs at 0x54e26 (this toggle) + 0x597cc/0x59838 (the save/restore pair) and NOTHING else in 0x14bb0..0x82bb0 — a persisted user option with no in-payload reader | effect UNNAMED, not portable |
| 0x32 | **M** | 0x54e16 | **none** | `not dword [0x78863]` = audio-object field `+0x22b` | **Alt-M = MUSIC ON/OFF** (see F5) |

So the SHIPPED (non-debug) global hotkey set is exactly **Esc, Alt-S, Alt-G,
Alt-L, Alt-X, Alt-N, Alt-M** — seven, of which three are named by the vendor's
own button labels and one (M) by its reader, and three (G, N, and the X
mechanism's player-visible shape) are not fully named.

## F4 — THE STATE-JUMP AND EXIT ARMS, CONFIRMED AGAINST windows.txt [verified]

`0x56e10` is SET-STATE(core, edx = new state) — `docs/re/ships.md` S56 (t337),
live-witnessed with `edx=0x10` in `docs/re/_wip_t338.md:57`. Its E8 call sites
are exactly five: 0x21733 (the boot/main-menu loop, `xor edx,edx` = state 0),
0x54d92 (the S arm, edx=2), 0x54dba (the L arm, edx=4), 0x55ea3 (the modal
result switch, `movsx edx,cx` = the dialog's PARAM — which is the path the
title buttons' `SENDMESSAGE 1` + `SENDPARAM1` takes), and 0x57089.

State membership from `windows.txt` (the STATE line is `count id id ...`):
- **state 2** members: `LOADLIST, LOADSCREEN` (LOADSCREEN's own line is
  `STATE 3 2 4 15`)
- **state 4** members: `LOADLIST, LOADSCREEN` (same two windows)
- **state 8** members: `SHIPDESSCREEN, GIZLIST, WEAPONS, HULL, DEFENSES,
  ENGINES, SENSORS, ENERGY, SPECIAL` (9)

Both SET-STATE arms share the guard `[core+0x4226]>>16 != 8` — so **Alt-S and
Alt-L are suppressed while the ship-design screen is up**. That is the arms'
only predicate, and it is player-visible.

The button/hotkey identity: the title LOAD button routes `SENDPARAM1 4` and the
SAVE button `SENDPARAM1 2`, and the modal result switch 0x55ea3 forwards that
param to SET-STATE — identical targets to the Alt-L (edx=4) and Alt-S (edx=2)
arms. States 2 and 4 hold the same two windows, so they are the two MODES of the
one LOADSCREEN/LOADLIST pair, and the labels pin which is which:
**2 = SAVE, 4 = LOAD.**

Alt-X: `0x54dc7 mov [0x660c],0`. `[0x660c]` is the main-loop/pump loop guard —
readers `0x217d5 cmp [0x660c],-1 / je 0x2178f` (the boot/main-menu loop) and
`0x5561b` (nested-pump loop guard C); `docs/re/_wip_t309.md:117-120` already
records that storing 0 there "CLEARS the pump gate (0 != -1 -> pump stops)".
Clearing it unwinds the pump, which is what "Exit to DOS" must do — and the
EXITTODOS title button carries the `Alt-X` label. **Alt-X = EXIT.** The exact
teardown path past the loop exit is NOT traced this iteration (named residue).

## F5 — Alt-M IS THE MUSIC TOGGLE [verified to the reader]

`0x78638` is the audio object (audio.md §6.3a: `FUN_0004f86c` plays a tune on
`eax=0x78638`). The two toggled words are fields of it:
`0x78863 - 0x78638 = 0x22b`, `0x7884b - 0x78638 = 0x213`, and the pump's music
selector reads the cluster at `0x54ba8..0x54cea`:
```
54ba8  cmp  [0x7885b], -1 ; jne 0x54cbb          ; obj+0x223 gate
54bb5  mov  ecx, [0x78863]                       ; obj+0x22b  <- the Alt-M word
54bbd  test ecx, ecx ; jne 0x54cbb               ; nonzero -> skip the pick
...  (0x54c7c call 0x4f86c = play tune, eax=0x78638)
54cd9  cmp  ebp, [0x78863]
54cdf  jne  0x54cea  -> call 0x4fa54             ; START  (0x4fa5c: if obj+0x22b == -1 -> return)
               else  -> call 0x4f9bc             ; STOP   (0x4f9c2: if obj+0x227 == -1 ... store 0, call 0x686cf)
```
So the start path `0x4fa54` REFUSES (`0x4fa5c cmp [obj+0x22b],-1 / je return`)
once the word is -1, and the pump picks STOP instead of START. MEASURED
20/20 banked saves: `[0x78863] = 0` (music enabled), `[0x7885b] = -1`,
`[0x7885f] = -1`. **Alt-M flips music off; the vendor ships a music toggle on
Alt-M and the port has no key for it.**
`[0x7884b]` (obj+0x213, the Alt-N toggle) has NO reader in the payload — only
the toggle and the save/restore pair 0x597cc/0x59838 — so its effect stays
UNNAMED; the natural guess (sound-effects toggle) is NOT cited and is NOT
ported.

## F6 — THE PORT DIFF (rewrite/src/ui/ui.cpp), per port hotkey [verified against source]

| port hotkey | site | vendor basis | verdict |
|---|---|---|---|
| ESC (notice modal) | 1306-1311 | YES — sc 1 arm 0x54e96 disarm leg | KEEP, correct |
| ESC (general) | 1375 `doEscape` | YES — same arm, POP-STATE leg 0x57020 | KEEP |
| RETURN / SPACE -> next turn | 1372 | **NOT in the global tree** (sc 0x1c/0x39 fall through 0x55001 -> 0x54ead = unclaimed). The ONLY vendor ENTER/SPACE arm is the BatModeWnd msg-3 tree 0x1afe1 -> 0x1af65 `cmp byte [ebp+0xb7],4 / jne ret; [ebp+0x5036] = -1` — an UNNAMED state store, already logged unnamed in flowmap K5 | **DIVERGENCE, named, no change** — the port's next-turn key has no cited vendor law |
| HOME/PGUP/Kp7/Kp9, END/PGDN/Kp1/Kp3 (research scroll) | 1394-1397 | YES, on the msg-3 window tree 0x47aa1 (below Gate B) | KEEP |
| '-'/=' research + map/system pump scale | 1398-1401, 1433-1435, each gated `!(mod & KMOD_ALT)` | YES on the msg-3 trees (tRESWINKEY-1 / tCOSPUMPSCALE-1), and those trees are NOT ALT-gated: with ALT held the dispatcher is skipped, eax stays -1, and 0x5495b still broadcasts msg 3 — so the vendor scales the pump with OR WITHOUT ALT | **DIVERGENCE (port is stricter), named, no change** — cosmetic, and dropping the guard would let Alt-chords leak into pump-scale; recorded for a future ruling |
| ALT+L -> load screen | 1460-1476 | **YES — VENDOR LAW, not the "convenience, not vendor law" the code comment at ui.cpp:1462-1467 claims.** sc 0x26 + Gate B(ALT held) -> SET-STATE 4 = the LOAD screen group, matching the LOAD button's own `SENDPARAM1 4` and its `Alt-L` label | **CORRECTION TO THE COMMENT; the chord is faithful.** No code change (comment-only edits would force a CHANGELOG line for something that did not ship) |
| ALT+S -> "save seam" print | 1477-1480 | YES on the modifier and the letter (sc 0x1f -> state 2 = SAVE) | letter/modifier faithful; the ACTION is unimplemented because the port has no campaign writer (t382) — unchanged, correctly labelled |
| ALT+X | — | **VENDOR HAS IT, PORT DOES NOT** — sc 0x2d clears the pump loop guard `[0x660c]`; EXITTODOS is labelled Alt-X | **MISSING HOTKEY**, candidate (the port's exit is `quitCause`, so the port analogue is trivial — but the vendor's teardown path past the loop exit is untraced, so shipping it needs its own measurement) |
| ALT+M | — | **VENDOR HAS IT, PORT DOES NOT** — music on/off, F5 | **MISSING HOTKEY**, candidate |
| ALT+G / ALT+N | — | arms exist, effects UNNAMED (F3) | NOT portable without naming the effect |

NO PORT CHANGE SHIPPED THIS ITERATION. The gate discovery corrects the record
(the port's Alt-L is vendor law, not convenience) and names two missing vendor
hotkeys plus two divergences; none of the three is cheap-and-certain enough to
ship without its own measurement, and strict-close forbids shipping a
plausible default.

Addendum on the RETURN/SPACE row, from the F1 census: the msg-3 consumer census
(`flowmap-keyboard.md` F1, 31 tables / 5 consumers) finds ENTER/SPACE arms on
**K5 BatModeWnd only** (state 16 = the system/battle view), and its effect
`[ebp+0x5036] = -1` is still UNNAMED. COSMOSWnd (state 1, the galaxy map) has
NO ENTER/SPACE arm — the vendor's next-turn on the map is the NEXTTURN *button*
(windows.txt state 1 member, `SENDMESSAGE`-driven), not a key. So the port's
RETURN/SPACE-at-map-screen hotkey is a genuine port addition, and the vendor's
one ENTER/SPACE arm lives on a different screen with an unnamed effect. Named
as a divergence; removing a shipped convenience key is a USER call, not a
silent edit.

Alt-M is the one missing chord that is cheap to port: `audio.h` already has
`playMusic()`/the TUNEID -1 stop path, so an Alt-M toggle needs no new
subsystem — but the vendor's word `[0x78863]` is a PERSISTED option (it is in
the save/restore pair 0x597dd/0x59849), so a faithful port must persist it too;
that is the remaining measurement, hence tALTGATE-2 rather than a same-day
ship.

## F7 — WHAT CHANGED IN THE RECORD

1. `_wip_tEVQESCAPE.md` P4/P8's `[inferred]` ALT polarity was CORRECT; my own
   first draft of this file inverted it. The corrected derivation is F1.
2. `docs/re/flowmap-keyboard.md` F0 corrected: the earlier line "every key goes
   to the dispatcher" is FALSE — without ALT only ESC reaches it.
3. The arm set is 13, not the 11 the assignment assumed, and the ESC-exempt
   framing is right for a different reason than "Escape always works": the
   dispatcher is an ALT-CHORD TABLE, and Escape is exempted so that it works
   WITHOUT the chord.
