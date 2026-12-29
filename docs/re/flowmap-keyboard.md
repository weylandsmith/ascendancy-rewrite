# flowmap-keyboard — the vendor keyboard surface: pump -> dispatcher -> every
# msg-3 consumer window (tMSG3CENSUS, 2026-12-18)

Scope: the ONE key road in the vendor. A keypress either dies in the game key
dispatcher fn_0x54d18 or is BROADCAST to the whole window tree as MSG 3; a
window does something with a key ONLY if its [w+0xa7] handler consumes msg 3.
This census enumerates all 31 handler vtables and adjudicates each. Method:
scripts/tMSG3CENSUS_sweep.py (insn index), _tables.py (vtable census),
_walk.py (deterministic msg-id walk with spill-slot lineage + jump tables).
Raw per-table walk output is REGENERABLE (work/ is git-ignored):
`/home/hrethric/tools/revenv/bin/python3 scripts/tMSG3CENSUS_walk.py`
(needs scratchpad/msg3_insn_index.pkl from scripts/tMSG3CENSUS_sweep.py).
Derivation log: _wip_tMSG3CENSUS.md.

## F0 MECHANISM (all addresses image-base, work/ascend_restored.bin)
- INT 16h reader 0x2a6e3..0x2a730: AH=1 probe, AH=0 read; [0x484c6]=CHAR
  (0x2a70e after `xor dh,ah` kills the scancode byte), [0x484c4]=SCANCODE
  (0x2a72a `sar eax,8`). Ctrl+letter arrives as CHAR 1..26 (BIOS).
- Pump fn_0x53d46 0x54934..0x54976: the dispatcher call 0x54951 sits behind TWO
  gates — Gate A 0x54823 `[0x484a0]==-1` (a key is pending) and Gate B 0x54939
  `cmp -1,[0x484a4] / je 0x5494f`, whose equal-road is escaped by
  0x54943/0x5494a `mov dx,[0x484c4]; cmp edx,1; jne 0x54956` — so **ESC is the
  ONLY key that reaches fn_0x54d18 while Gate B is shut**. CORRECTED
  tALTGATE-1 2026-12-18: the earlier wording here ("every key goes to the
  dispatcher") was WRONG. Gate B is an **ALT-HELD GATE**: `[0x484a4]` is -1
  WHILE ALT IS HELD and 0 when released (derivation 0x2a658..0x2a66f inside the
  INT 16h AH=02 reader — `mov edx,eax` then `xor dh,ah` ZEROES DH because
  0x2a5f6 pre-set DH=AH, `and dl,8` isolates BIOS shift bit 3 = ALT, ZF comes
  from the `and edx,0xffff`, so `sete dl; dec edx` gives HELD -> -1, RELEASED
  -> 0; MEASURED 0x0 in 20/20 idle banked saves, and the vendor's own title
  buttons are labelled `Alt-L`/`Alt-S`/`Alt-X` in windows.txt 129/149/170 while
  the dispatcher's arms are sc 0x26/0x1f/0x2d). So fn_0x54d18 IS THE ALT-CHORD
  TABLE: thirteen arms, all reachable only with ALT held (Esc exempt), and a
  claimed chord SUPPRESSES the msg-3 broadcast (0x54956 `cmp eax,-1`). Without
  ALT every other key falls straight through to msg 3. Full derivation + the
  13-arm table: _wip_tALTGATE1.md F1..F3.
  If the dispatcher returns -1 (unclaimed — ESC included when no window closes)
  the pump BROADCASTS MSG 3: `push 0; mov edx,3; mov eax,esi; xor ecx,ecx;
  mov cx,[0x484c4]; mov bx,[0x484c6]; call 0x56b5c`. *** REGISTER LAW:
  ebx = ASCII CHAR, ecx = SCANCODE. (tFLEETLIST-R9 F3 had these TRANSPOSED —
  corrected here; fn_0x56b5c passes ebx->[esp] arg1, ecx->[esp+4] arg2, so a
  handler receives ebx=char, ecx=scancode, edx=3.)
- Broadcast fn_0x56b5c: 0x56c6b `mov ebp,[eax+0xa7]`, 0x56c74 `call [ebp+8]`
  per window; the generic handler fn_0x336b4 DROPS msg 3 (0x30f55 `cmp dx,2
  /jb`; 0x30f9f `cmp dx,1 /je`; else 0x30fa9 `xor eax,eax; ret`).
- VTABLE SPELLING: the imm stored at [w+0xa7] appears obj1-RELATIVE in some
  installers (`mov [eax+0xa7],0x58e8` @0x1ac21) and payload-ABSOLUTE in others
  (`0x88498` @0x1abe6); obj1 base 0x82bb0 (pointer law OQ-011). Normalise
  before dedupe: 34 raw installs -> 31 distinct tables.
- CENSUS METHOD TRAP (banked): the linear sweep misaligns at function entries
  swallowed by a longer preceding insn (0x51cc4, 0x320f8). Any per-handler walk
  MUST decode from each handler's own entry (walk.py does).

## F1 THE 31 TABLES AND THEIR msg-3 VERDICT (walk output banked)
DROPS msg 3 at the generic handler (26 tables incl. every gameplay window
previously examined): FLEETWND 0x88b58/0x51cc4, STATSHIPLST 0x88820/0x32664
(confirms tFLEETLIST-R9), 0x88400/0x156d4 (BatControlWnd, ships.md S29),
0x885e4/0x88868/0x88c0c/0x88c24 (slot-2 IS fn_0x336b4 — type-0 buttons etc.),
0x887d8/0x336b0, 0x886b8+0x8889c/0x33ff8, 0x88688/0x2bee0, 0x886a0/0x2b414,
0x88808/0x33708, 0x88850/0x31760, 0x888d0/0x354f8, 0x88934/0x37b6c (tail-
forwards to 0x33ff8 -> drop), 0x8894c/0x37894, 0x88964/0x36348, 0x88a00/0x3d2fc,
0x88ac4/0x4dd50, 0x88b40/0x528ec, 0x88b70/0x51834, 0x88bf4/0x5a580 (msg 3
falls to a ret with no key read), 0x885cc/0x2a290 (msg-id jump table 0x2a25c,
id 3 = default slot -> ret), 0x88838/0x320f8 (jump table 0x1d524 slot id-1=2
-> call 0x32000 = LIST RE-LAYOUT (rewrites row offsets from the 0x1ee-stride
table at 0x12e16) then generic — a REFRESH on any key, reads NO key register),
0x889b4/0x3cb00 (no msg-3 arm; generic).

CONSUMERS (5):
K1 TEXT FIELD 0x887f0/0x33940 — THE TYPING SURFACE. msg 3 arm 0x3394a
  `cmp di,3 /jne`; accept predicate 0x33964..0x3398a on BL=CHAR: '0'-'9',
  'A'-'Z', 'a'-'z', 0x20, '-' (reject -> 0x33af2); caret bookkeeping [w+0xbd]
  clear, length gate 0x339bb [w+0xb1](u16 len) < [w+0xaf](capacity); accept ->
  0x339c4 call 0x2f784 append char to buffer [w+0xab], then sound 0x33b88 +
  ink-count [w+0xb3]++ (skipped when 0x2f784 returns >=0x5f) + refresh via
  [w+0xa7]+0xc. THE PROOF OF THE REGISTER LAW: the charset test is on BL, so
  EBX=CHAR, ECX=SCANCODE — verified against the INT 16h reader byte-for-byte
  (0x2a70e stores AL-the-char to [0x484c6], 0x2a721-0x2a72a `sar eax,8` stores
  AH-the-scancode to [0x484c4]; pump 0x54968 `mov cx,[0x484c4]`, 0x5496f
  `mov bx,[0x484c6]`). STATE.md's R9 assignment line had these TRANSPOSED —
  corrected here. This is where SAVE/LOAD/new-name typing lands.
K2 CLASS 0x889cc/0x3aa08 (identity UNNAMED — window ids 0x1e90/0x1e99 have no
  windows.txt grep hit; installed against object 0x7a35c which is data, not a
  name string). msg-3 arm 0x3b95d `cmp dx,3 je 0x3aea0`; switch 0x3aea0 on
  [ebp-0x1c] = ECX = SCANCODE (single writer 0x3aa1d, verified):
  SC 0x1 (ESC, when unclaimed by the dispatcher) -> 0x3ad05 posts MSG 2 via
  fn_0x56ca4 to the child window [w+0x35]->[w+0x41] — an ESC-closes-child
  dialog, the ONE ungated consumer arm besides K1/K3-refresh.
  SC 0x13(R)/0x14(T)/0x17(I)/0x18(O)/0x1f(S)/0x32(M) -> EVERY arm opens
  `cmp dword [0x10ba0],0 je default` — DEBUG CHEATS on the selected-object
  record [0x43508] (e.g. 0x3ad62 adds 200 to [obj+0x50]; 0x3ad8d incs
  [obj+0x55]; 0x3adfc reads [obj+0x57]); 0x30/0x31 arms 0x3adbf/0x3aeb5 also
  debug-gated. Default 0x3aef1 = refresh via [w+0xa7]+0xc.
K3 RESEARCH WINDOW 0x88a60/0x47614 (identity: OQ-RSHOVER cites 0x47614..0x47e00
  as the live research-window handler; the 0x2e arm walks the known-tech mask
  0x7478e+0x4b*i — the OQ-016 t326 field — corroborating; installed twice,
  0x48f5f and 0x57873). msg-2+3 arm 0x47d8f `cmp dx,3 /jbe 0x47aa1`; switch
  0x47aa1 on ECX = SCANCODE (prologue 0x4761e `mov ebp,ebx` keeps the char in
  EBP but the switch reads ecx; msg 2 arrives ecx=0 -> default):
    SC 0x47 (Kp7/HOME) and 0x49 (Kp9/PGUP) -> 0x47a53 sets [w+0xe3]=
      -100.0f (0xc2c80000) + refresh [w+0xa7]+0xc + hover re-hit 0x47478.
      UNGATED. [w+0xe3] IS CAMERA POSITION Y (tRS-SC P3) clamped per paint
      to the frontier Y-extent (0x47ef1..0x47fbd) = SCROLL TO TOP.
      tRESWINKEY-1 CORRECTION: the bottom arm is SC 0x4f (Kp1/END) + 0x51
      (Kp3/PGDN) ONLY (tree 0x47ab5 `cmp 0x4f / jb 0x47b31` sends 0x4a..0x4e
      = Kp4/Kp5/Kp6/Kp+/Kp- to the DEFAULT arm; the old "0x4a..0x4f" range
      was wrong), and the value is +1.0e6 (0x49742400 = 1000000.0f, not
      994684.0 — decode slip) = SCROLL TO BOTTOM through the same clamp.
    SC 0x32..0x35 (M/J/K/L) -> 0x479a5 `not dword [0x764ae]` + call 0x5a294 +
      clears 0x764b8/0x764c0. UNGATED toggle, meaning unnamed ([0x764c0]=-1
      is the pump's both-pairs-dead word, 0x47d18 gate — a pump/latch reset;
      still BLOCKED for porting, effect unnamed).
    SC 0x0c (MINUS '-')/0x0d (EQUALS '=') -> 0x479e1/0x47a1c scale the PUMP
      DELTA SCALE float [0x9f108] (NOT Z/X — AT set-1 Z=0x2c/X=0x2d fall to
      the 0x20..0x2d DEBUG arm; the old labels were a BIOS set-3 mislabel).
      MEASURED tRESWINKEY-1 (scripts/tRESWINKEY_f4.py + f4b.py, 40/40 saves;
      the immediates are FIXUP-PATCHED to the ds pool — the restored image
      shows garbage there, which is why the old "x2.0/x0.5 (qword 0x850b4/
      0x24f4)" numbers were wrong): '-' v*=0.8 while v>0.1, '=' v*=1.25
      while v<10.0; [0x9f108]=1.0 in 40/40 saves. The scale multiplies BOTH
      pump legs (0x47cac rot +-3.0, 0x47cf4 scroll +-1.0).
    SC 0x20..0x2d -> 0x47828 DEBUG-GATED ([0x10ba0]) tech-mask grant loop
      (0x7478e+0x4b*i); SC 0x2e -> 0x478a0 DEBUG-GATED tech-set read
      [0x76492+2*race].
    default -> 0x47478 hover re-hit (OQ-RSHOVER law — its R1 residue "12
    msg-3 sites, ECX role un-banked" is CLOSED by this attribution).
K4 COSMOSWnd 0x885fc/0x26b34 (identity banked ships.md S29). msg-2+3 arm
  0x27e11 `cmp dx,3 /jbe 0x27614`, switch on ECX=SCANCODE: SC 0x1f (S) ->
  0x27401 DEBUG-GATED ([0x10ba0]) record-table loop over [0x16145]; SC 0x0c
  ('-')/0x0d ('=') -> 0x275b0/0x275e4 scale [0x9f108] x0.8/x1.25 (guards
  0.1/10.0; same float as K3 — a shared pump-speed variable; tCOSPUMPSCALE-1
  MEASURED the multipliers/guards identical to K3's, scripts/
  tCOSPUMPSCALE_f4.py 40/40 — the old "x2.0/x0.5" was the fixup-garbage read
  tRESWINKEY F1 documents; and the old "Z/X" label was wrong: sc 0x1f is the
  S-debug arm, 0x0c/0x0d are MINUS/EQUALS, tRESWINKEY F0's BIOS set-1 law);
  rest ret. Non-debug msg 3 = silent ret 0x2763d.
K5 BATMODE 0x88498/0x1aef8 (identity ships.md S29). CORRECTED tCOSPUMPSCALE-1
  (the old row conflated msg 3 with msg 4): 0x1b889 `cmp dx,3` -> jb 0x1b8c2,
  jbe 0x1afe1; `cmp dx,4` -> jbe 0x1b070. So msg 3 (KEYDOWN) goes to the KEY
  TREE 0x1afe1, and the char-as-x/scancode-as-y mouse hit-test at
  0x1b085..0x1b0a3 is the MSG-4 (mouse move) body — the quirk stands for msg
  4 only. KEY TREE 0x1afe1 (ECX=scancode, set-1): 0x0c '-' -> 0x1af85 scale
  [0x9f108] x0.8 while v>0.1; 0x0d '=' -> 0x1afb5 x1.25 while v<10.0
  (constants MEASURED identical to K3/K4, ds 0x432/0x436/0x43e/0x446,
  scripts/tCOSPUMPSCALE_f4.py 40/40); 0x1c ENTER / 0x39 SPACE -> 0x1af65:
  `cmp byte [ebp+0xb7],4 / jne ret; [ebp+0x5036] = -1` (an unnamed state
  store — D46: TRIGGER known, effect UNNAMED, not ported); rest ret.

## F2 THE VENDOR KEYBOARD SURFACE, END TO END (one row per player action)
| action | TRIGGER | dispatcher arm | consumer | effect |
| ESC | sc 1 -> fn_0x54d18 0x54e96 | close-top-window fn_0x57020 | — | claimed unless no window closes (then broadcasts msg 3 sc=1) |
| **Alt-S** | sc 0x1f -> 0x54d74 | SET-STATE `0x56e10(core, edx=2)` behind predicate `([core+0x4226]>>16)!=8` | — | **STATE 2 = the SAVE screen** (windows.txt state-2 members LOADLIST+LOADSCREEN; the title SAVE button routes the SAME param 2 and is labelled `Alt-S`, windows.txt 133/149). tALTGATE-1 F4 — the old "msg 2 broadcast / window-tree refresh" reading for sc 0x1f/0x26 was WRONG: SET-STATE does broadcast msg 2/1 on the way, but its EFFECT is the state switch |
| **Alt-L** | sc 0x26 -> 0x54d9c | SET-STATE `0x56e10(core, edx=4)`, same predicate | — | **STATE 4 = the LOAD screen** (title LOAD button `SENDPARAM1 4`, labelled `Alt-L`, windows.txt 113/129) |
| **Alt-X** | sc 0x2d -> 0x54dc7 | `mov [0x660c],0` | — | clears the pump loop guard (0x217d5 and 0x5561b both `cmp [0x660c],-1`) = EXIT; the title EXITTODOS button is labelled `Alt-X` (windows.txt 154/170). **TEARDOWN NOW TRACED (tALTCHORD-X, docs/re/_wip_tALTCHORDX.md F1-F5): SAVE-THEN-TERMINATE.** Guard cleared -> the pump FALLS THROUGH 0x217de..0x2180b: ascend.cfg save `0x59810@0x217e3`, **resume.gam write `0x53fe8@0x217ef`** (filename imm `0x2429ea` == "resume.gam", its ONLY reference in the code; fn 0x53fe8 serialises the turn counter [0x254e10] + per-race arrays + the player's race index via the int-21 AH=40 writer 0x20c48), file-blob close `0x20778@0x217fb`, `ret` -> caller 0x7b817 -> 0x780ba -> fn-ptr table DS+0x9724/+0x9728 -> tail-jump 0x785d8 -> **`mov ah,0x4c / int 0x21` @0x785eb**, the ONLY DOS terminate in the code span (census: 74 int-21 sites, exactly 1 with a 0x4C AX/AH loader). NO PREDICATE inside the arm; the six arms gating `[0x252ba0]==-1` (0x54d5c/0x54dd7/0x54df2/0x54e32/0x54ef4/0x54f4f, whole-span disp census) are the DEBUG set == DS+0x10ba0 `nougat.lf` (dead in shipped play), while shipped Alt-M/N/G carry no predicate and Alt-S/L carry only a screen predicate — so Alt-X is live on EVERY screen unconditionally. PORTED tALTCHORD-X: campaign-rail Alt-X = process exit (`quitCause="alt-x-quit"`, `toTitle` stays FALSE), Escape stays the eject-to-title leg; witness scripts/tALTCHORDX_witness.sh A1-A5 |
| **Alt-M** | sc 0x32 -> 0x54e16 | `not [0x78863]` = AUDIO_OBJ(0x78638)+0x22b | — | **MUSIC ON/OFF**: the pump 0x54cd9 picks start 0x4fa54 vs stop 0x4f9bc on this word, and 0x4fa54's own 0x4fa5c refuses once it is -1; measured 0 (=on) in 20/20 saves. tALTGATE-1 F5 |
| Alt-N | sc 0x31 -> 0x54e24 | `not [0x7884b]` = AUDIO_OBJ+0x213 | — | a persisted option word with NO in-payload reader (refs = the toggle + the save/restore pair 0x597cc/0x59838) — EFFECT UNNAMED, not portable |
| **Alt-G** | sc 0x22 -> 0x54e69 (2nd-level 0x54f90 `cmp ax,0x22 / je 0x2142b9`) | 3 calls on ebx = ecx+0x24db0 = object 0x2e110c: `call 0x1df4d0` (payload 0x20080, clears the gizmo list + sets obj+0x2eec=0), `call 0x1f52f8` (payload 0x35ea8, **THE EFFECT**), `call 0x1dece8` (payload 0x1f898, one instr: `mov [eax+0x2eec],-1`) | — | **SCREENSHOT KEY (tALTCHORD-G 2026-12-29, docs/re/_wip_tALTCHORDG.md F1-F12)**: fn 0x35ea8 writes `scr%03d.gif` (template DS+0x1b8f measured byte-for-byte; counter DS+0x2b21e0 read at 0x36048 BEFORE and incremented at 0x360cd AFTER, so the first press is scr000.gif) — a GIF87a 640x480 dump of the video surface at obj+0x2ee4, GCT built by scaling the VGA DAC `imul 0xff / idiv 0x3f`, written through the DOS int-21 file API (0x236fb6 seek AH=0x42 / 0x236c16 close AH=0x3E). PREDICATE `cmp [obj+0x2ee8],0x9a6e8 / jl skip` (surface alloc size; measured 0xc2f2c0 in save 51.sav so it PASSES live). NO predicate inside the arm (like Alt-M/X). fn 0x35ea8 has exactly ONE caller in the code span (0x54e82, this arm) and its GIF-header writer 0x1f51e8 has ZERO — Alt-G is the vendor's ONLY screenshot facility. The `+0x2eec` 0/-1 pair the old row named as the effect is NOT it: exhaustive census (0x2eec > 0x7fff so no disp8/16 can encode it; whole-span byte scan finds exactly THREE instruction starts carrying it — 0x1f898 the -1 store, 0x1fc43 the reader, 0x20088 the 0 store; a naive back-decode adds a PHANTOM at 0x1fc44, the cmp re-decoded one byte late) leaves ONE reader, 0x1fc43, and that reader is an ASSERT (`cmp [eax+0x2eec],0 / jne` past `mov ebx,0xa2 / mov edx,"..\shipgiz.cpp" / call 0x1e9878` — the reporter that prints file+line when eax==0); both legs converge on 0x1fc5d, so the flag selects which assert fires and gates NO behaviour. PORT **SHIPPED** tALTCHORDG-PORT 2026-12-29: Alt-G writes `scrNNN.gif` beside the saves dir (`rewrite/src/ui/ui.cpp` Alt-G arm + the post-paint grab; writer `formats/gif.cpp gifEncodeFrame`). The writer reproduces the vendor's byte layout AND its LZW CODE-WIDTH LAW (F13: emit-then-grow, `cmp eax,edx / jle` at 0x35d30 — a textbook giflib "early change" encoder is one code EARLY and desyncs this project's own decoder, pinned by tests/test_gifport_taltchordg.cpp::gifport_early_change_encoder_would_desync). NAMED DELTA (F9/F11): the palette CONTENT is the port's own cube+grey-ramp, not the vendor's DAC-scaled index plane, so pixel equality with a vendor scr*.gif is unreachable and unclaimed; header bytes + counter law are pinned instead. Witness scripts/tALTCHORDG_witness.sh (scr000.gif + scr001.gif written by the live game, PIL-decodable, non-blank; an unwritable dir refuses WITHOUT burning the counter). |
| Alt-W/E/D/F, Alt-R, Alt-P | 0x11/0x12/0x20/0x21/0x13/0x19 -> 0x54df2/0x54dd7/0x54d5c/0x54e32/0x54ee7/0x54f41 | toggles on `[0x10ba0]` etc; R/P = the WINEVENT.BIN record/playback trio 0x5987c/0x598a8/0x598fc | — | ALL gated `[0x10ba0]==-1` = the `nougat.lf` debug flag (measured 0 in 266/277 saves) — **DEAD IN SHIPPED PLAY** |
| ANYTHING ELSE (no ALT held) | pump 0x54976 broadcast msg3 ebx=char ecx=sc | — | K1 text field | append char if 0-9A-Za-z space -, length-capped |
| (same) | | | K2 (0x3aa08) | sc ESC posts msg 2 to child window; sc R/T/I/O/S/M/Z/1/2 debug arms gated [0x10ba0] |
| (same) | | | K3 RESWIN | sc Kp7/Kp9 -> posY=-100 (scroll TOP); Kp1/Kp3 -> +1e6 (BOTTOM); M/J/K/L -> 0x479a5 pump/latch reset (unnamed); '-'/'=' -> pump scale x0.8/x1.25 (guards 0.1/10.0); rest default hover re-hit (tRESWINKEY-1 corrections) |
| (same) | | | K4 COSMOSWnd | sc '-'/'=' [0x9f108] x0.8/x1.25 UNGATED (same shared scale, own constant copies ds:0xf29/0xf2d/0xf35/0xf3d, measured identical); sc S debug-only; rest silent |
| (same) | | | K5 BatModeWnd | falls into mouse-move body (quirk) |
| (same) | | | other 26 tables | DROP at fn_0x336b4 0x30fa9 |

## F3 PORT COMPARISON + DELTA DECISION
The port (rewrite/src/ui/ui.cpp SDLK sites 1307/1372/1375/1386 + title.cpp
1228/1242) routes ESC, RETURN/SPACE, and labelled Alt-chords; it has NO
text-input path (no SDL_TEXTINPUT anywhere — grep). NO PORT CHANGE THIS
ITERATION, because:
(a) K1 is real vendor law but the port has no text-entry screen yet (save =
    slot list t387, no name entry); when one is built, K1's charset/length law
    is the spec (recorded here).
(b) SUPERSEDED by tRESWINKEY-1 (2026-12-18, docs/re/_wip_tRESWINKEY.md):
    both floats are NAMED — [w+0xe3] = camera position Y clamped per paint
    (scroll to top/bottom sentinels), [0x9f108] = pump delta scale (x0.8/
    x1.25 guarded 0.1/10.0, measured 40/40 saves). PORTED: the eight scroll
    keys + '-'/=' on the research screen (ResCam::pumpScale, kScrollToTop/
    Bottom, resPumpScaleStep; pin test_reswinkey_treswinkey). The cosmos
    handler's same-scale arms are NOT ported (the port's cosmos zoom is a
    different mechanism, sysZoomScalar — named residue for a future task).
(c) K2/K4-debug arms are gated on [0x10ba0]; K4's Z/X scale arms are ungated
    but act on the same unnamed [0x9f108]; K5 is an unreplicated vendor quirk
    (msg 3 falling into a mouse hit-test with char-as-coordinate) — replicating
    it would invent behaviour the player cannot reliably observe.
(d) The input_surface_audit DEAD-AFFORDANCES count is unaffected: no new
    UI-command constant was declared.
Caveat banked: this census is STATIC (no live witness of a msg-3 delivery
through a consumer; the live-witness wish from tFLEETMSG45GESTURE already
covers msg 4/5 capture — a keypress capture would additionally witness K1/K3).
