# tALTCHORD-X — the loop-exit teardown is NAMED: Alt-X = save ascend.cfg + save resume.gam + terminate to DOS

Task: docs/STATE.md NEXT ACTION tALTCHORD-X (1) name the two calls pump fn
0x20fd4 makes after the ascend.cfg save at 0x217e3, (2) trace the Alt-X arm to
its terminus, (3) port the campaign-rail Alt-X only if the teardown is named,
(4) strict-close leg (c) only on a named teardown.

Tooling (all decode from SAVE runtime bytes per the tNOTATION-1 law; H from the
BDA scan, P0 from the window-class vtable anchor DS 0x5af0 entry0 == P0+0x2b3cc):
`scripts/tALTCHORDX_dis.py` (disasm / E8-xref / DS data dump),
`scripts/tALTCHORDX_exit.py` + `scripts/tALTCHORDX_exit2.py` (the exit chain),
`scripts/tALTCHORDX_exitscan.py` (the terminate census). Witness save 51.sav:
H=0x88, P0=0x1bf450, DS runtime 0x242000 == payload 0x82bb0.

## F0 — TWO NOTATION TRAPS, both caught by a self-test (keep this)

1. The two callee addresses tALTCHORD-M F12 printed (`call 0x53fe8`,
   `call 0x20778`) are RUNTIME-LINEAR. Payload = runtime − P0:
   0x213438→0x53fe8, 0x1dfbc8→0x20778, 0x1dfb78→0x20728, 0x1dfca8→0x20858,
   0x1dfe00→0x209b0, 0x1e0098→0x20c48, 0x218c60→0x59810 (the ascend.cfg SAVE),
   0x218e18→0x599c8. A disassembler printing `ins.address` and one printing
   `ins.address - P0` describe the same code with two number systems — pin which
   one you are reading before quoting an address.
2. A DS data immediate `imm` reads at member index `imm + H`, NOT `imm - P0 + H`.
   The wrong form reads ZEROS and looks like "the string is not there" — it cost
   this iteration one wrong conclusion ("0x9ea is not a string"). Self-test that
   catches it in two seconds: DS+0x1ca1 must read `abres%02d` (cited
   docs/re/aicode.md:1279 as file 0x84851) and DS+0x2a14 must read `%d %d`
   (docs/re/audio.md:129). Both pass with `imm + H`, both read zeros otherwise.

## F1 — TEARDOWN CALL 1 (0x217ef, eax=0x2429ea, edx=0) WRITES resume.gam  [RESOLVER]

`0x2429ea` is a STRING-POOL OFFSET and the string is `resume.gam`
(member 0x242a72; neighbours in the same pool: "GIF SCRATCH.DATA",
"OPENING.GIF", "..\corn.cpp"). The task's hint list (message id / resource id /
class index) is WRONG on all three counts — it is a FILENAME. Whole-payload
immediate census: `0x2429ea` appears at EXACTLY ONE site, 0x217e9 (this call).
The string exists 9 times in the member; the other reference sites are
0x2151c (DS+0x9ad copy, `call 0x2376d3` on the boot path — the "does a resume
exist" probe) and 0x52b76 (DS+0x2c2e copy, feeding the SAME fn at 0x52b80).

fn 0x53fe8 (payload 0x53fe8..0x5417b, read end to end) is a general
"serialise a record blob to the file named in eax" writer:

    0x53ff1 mov edx,eax            ; edx = filename
    0x53ff5 call 0x20728           ; OPEN
    0x53ffc call 0x20858           ; status; jne -> ERROR ARM 0x5417c
    0x54009 mov eax,[0x254e10]     ; THE TURN COUNTER (STATE.md: day == turn)
    0x54015 [0x255b96]>>16         ; a race/record COUNT used as the loop bound
    0x54028 [0x2b658e]             ; the player's own race index
    0x5403a/0x54067/0x54093  three stride-0x1ee loops over tables 0x254c29,
              0x254c2a, 0x254fd3 -> dword-per-race arrays at blob+0x120/+0x13c/+0x158
    0x540d7 stride math ((x*31*8)-x)*2 == x*0x3c6 over record base 0x254e16
              -> 0x200310 / 0x2003cc / 0x200650 -> blob+0x178/+0x17c/+0x180
    0x54148 call 0x20c48           ; WRITE — int 21 AH=0x40, the SAME writer fn
                                   ; tALTCHORD-M cited for the ascend.cfg SAVE
    0x5414f call 0x25604 (eax=0x254e10)   ; turn counter, blob arg
    0x5415b call 0x5a208 (eax=0x2bc35c)
    0x54169 call 0x20778           ; CLOSE
    0x5417c ERROR ARM: mov eax,0xaa (a string inside the "..\batcon.cpp" assert
              block) -> call 0x21a20 (assert/fail) -> 0x5a208 -> 0x20778 close.

Four callers (whole-payload E8 census): 0x217ef (this teardown), 0x290c8,
0x35707 (t315's digit window, passes a caller-built name at esp+0x118), 0x52b80
(passes the DS+0x2c2e `resume.gam` copy). SO 0x53fe8 is a general snapshot
writer, NOT a quit-only routine — reading it as "the quit action" would be the
D46 error in reverse. What the teardown uniquely decides is that this write
happens ON THE EXIT PATH.

## F2 — TEARDOWN CALL 2 (0x217fb, eax=esp+0x418) CLOSES THE PUMP'S OWN FILE BLOB  [RESOLVER]

The 0x418-byte blob sits inside the pump's own 0x558-byte frame (opened on its
boot path). fn 0x20778 (payload 0x20778..0x207aa):

    0x2077c call 0x209b0                    ; flush/commit leg
    0x20781 cmp dword [ebx+0x110], -1       ; +0x110 open-state flag; the sibling
                                            ; fn at 0x207ab sets 0 on an open
                                            ; attempt and 0xffffffff on FAILURE,
                                            ; which pins -1 == closed
    0x2078a mov ecx,[ebx+0x10c]; test; je   ; handle buffer
    0x20796 call 0x2a50c                    ; release the handle buffer
    0x207a1 call 0x76ccc
    0x207aa ret

Same fn closes the ascend.cfg handles at 0x597fe / 0x5986a (tALTCHORD-M F1) and
has 30 call sites — a generic close, not a quit action.

## F3 — THE TRIGGER->PREDICATE->RESOLVER CHAIN FOR Alt-X IS NOW COMPLETE

    TRIGGER   Gate B 0x54939 `cmp eax,[0x28a4a4]` (ALT held) — UPSTREAM of the
              whole tree, so the chord is live on EVERY screen.
              -> dispatcher fn 0x54d18, scancode word [0x28a4c4];
                 `cmp ax,0x31 / jb 0x2143cb` -> second-level dispatcher at
                 payload 0x54f7b: `cmp ax,0x2d / je 0x214217` (payload 0x54dc7).
                 Scancode 0x2d == 'X'. A whole-code-span branch census
                 (jcc/jmp/call targeting payload 0x54dc7) finds EXACTLY ONE
                 branch in, at 0x54f7f — that `je` — so the arm is reached
                 only through this scancode dispatch and never implicitly falls
                 through from a neighbour. (A naive scan for jump tables aimed
                 at it finds nothing, which is why an earlier pass called the
                 arm unreachable: the dispatch is cmp/je chains, not a table.)
    PREDICATE NONE inside the arm. 0x54dc7 is `xor ecx,ecx; mov [0x24860c],ecx;
              mov eax,0; ret` — unconditional. SIX arms in the tree DO carry a
              guard, `cmp dword [0x252ba0],-1 / jne 0x214466` (0x54d5c, 0x54dd7,
              0x54df2, 0x54e32, 0x54ef4, 0x54f4f — whole-code-span displacement
              census of that guard word), and that guard word is NAMED by address
              arithmetic: runtime 0x252ba0 == DS+0x10ba0, the `nougat.lf` DEBUG
              flag OQ-ALTCHORD already cites (measured 0 = debug OFF in 266/277
              ordinary saves, and the arms behind it are the W/E/D/F/R/P debug
              set = DEAD IN SHIPPED PLAY). So the guard marks DEAD arms, and
              Alt-X carrying no such gate matches every SHIPPED arm, each
              checked at its own head: Alt-M 0x54e16, Alt-N 0x54e24, Alt-G
              0x54e69 have NO predicate; Alt-S 0x54d74 and Alt-L 0x54d9c carry
              only a SCREEN predicate (`[core+0x4226]>>16 != 8`, suppressed on
              the ship-design screen). Alt-X is therefore live on EVERY screen
              unconditionally — consistent with its own title button label
              `EXITTODOS` (windows.txt 154/170). (Witness save 51.sav reads the
              debug flag 0xffffffff = ON; irrelevant to Alt-X, never tested.)
    RESOLVER  [0x24860c] = 0. The pump's loop guard at 0x217d5 is
              `cmp dword [0x24860c],-1 / je <back to the pump>`, so clearing it
              makes the pump FALL THROUGH to its exit tail (0x217de..0x2180b):
                0x217e3 call 0x59810      ; ascend.cfg SAVE (tALTCHORD-M F1)
                0x217ef call 0x53fe8      ; resume.gam WRITE (F1 above)
                0x217fb call 0x20778      ; close the pump's file blob (F2)
                0x2180b ret
    TERMINUS  caller 0x7b817 (inside fn 0x7b7d7) -> call 0x780ba -> two indirect
              calls through the fn-pointer table at DS+0x9724/+0x9728
              (runtime 0x237479 = payload 0x78029 a stack-depth restore loop;
              runtime 0x237509 = payload 0x780b9 a bare `ret` stub) ->
              tail-jump 0x237a28 (payload 0x785d8):
                0x785e3 call 0x23acc1     ; final teardown (eax=0, edx=0xff)
                0x785e9 mov ah,0x4c
                0x785eb int 0x21          ; *** DOS TERMINATE ***
              CENSUS (scripts/tALTCHORDX_exitscan.py, whole code span): 74
              `int 0x21` sites total, and EXACTLY ONE whose nearest preceding
              AX/AH loader is 0x4C — this one. (Plus five `int 0x20` PSP
              terminates at 0x4165a/0x4187d/0x72330/0x75ff4/0x7c4e2, in other
              runtimes, none on this chain.) So the pump's return is the
              process exit, and there is no second exit route competing with it.

VERDICT: leg (c) is CLOSED AT MEASUREMENT. The vendor's Alt-X is
**save-then-terminate**: ascend.cfg, then resume.gam, then DOS terminate. It is
NOT an eject-to-title. That distinguishes it from the ESC arm (0x54e96, pops via
FUN_00057020, no exit syscall — the tESC-1 ejection law the port already
implements). The port may therefore implement Alt-X as a process exit from any
screen, and MUST NOT implement it as another Escape.

## F4 — what the vendor persists on the Alt-X path that the port cannot copy

`resume.gam` is the vendor's own resume store (docs/re/r1-savestate.md S-t50:
the shipped file is 81,647 B, byte-identical to live RAM planet records;
REFUTED-ROUTES 2026-11-11 t439: the drivers never wrote the banked copy, so
title "Return to Current Game" returns turn 1086). The port deliberately does
NOT fake that format (title.cpp:1570 — "the vendor's RESUME.GAM is NOT faked
(REFUTED-ROUTES: resume.gam lacks the reference metadata; supply-your-own slots
only)"). So the port's Alt-X writes the ONE file of the three whose format it
does have — ascend.cfg, already written on every exit path by tALTCHORD-M's
AudioCfgGuard — and terminates; the resume-snapshot half is a NAMED GAP, not a
silently-invented format.

## F5 — PORT (what ships) and the named deltas

Ported (ui.cpp KMOD_ALT chain, ui.h `CampaignExit`/`exitForAltChord`):
  Alt-X on the CAMPAIGN RAIL terminates the process, on every screen, matching
  the vendor's Gate-B-upstream reachability. `quitCause = "alt-x-quit"`,
  `quit = true`, and CRITICALLY `toTitle` stays FALSE — main()'s `if (!toTitle)
  break;` then SDL_Quit + return, which is the process exit. Escape keeps its
  eject-to-title leg (tESC-1). The two exits now differ in exactly one bit:
  whether the process survives. Pin: tests/test_altchordx_taltchordx.cpp.

NAMED DELTAS (measured, deliberately NOT ported):
  (1) MODAL GUARD. The vendor's Alt-X arm carries NO predicate. The six arms in
      that tree that DO gate on `cmp [0x252ba0],-1` (0x54d5c/0x54dd7/0x54df2/
      0x54e32/0x54ef4/0x54f4f) are the DEBUG arms — that word is DS+0x10ba0, the `nougat.lf`
      debug flag OQ-ALTCHORD already cites (0 = off in 266/277 ordinary saves),
      so the guard marks dead-in-shipped-play arms, NOT modals. (This corrects
      this iteration's first reading, which called it an unnamed modal guard.)
      The port's whole ALT chain sits behind `!abilityOpen` (the t409 modal
      model), so in the port Alt-X is inert while the ability modal is open
      where the vendor's would fire. Kept as-is: carving a chord-level exception
      into the port's own modal model is a bigger invention than the delta, and
      no witness shows the vendor firing Alt-X under a modal.
  (2) NO RESUME SNAPSHOT (F4): the vendor writes resume.gam on the exit path;
      the port has no cited writer for that format and does not invent one.
      ascend.cfg IS written on this path (tALTCHORD-M's guard covers every
      return, including this one).
  (3) The vendor's terminate is DOS `int 21/AH=4C`; the port returns from
      main() — the same observable effect on every host SDL runs on.

## F6 — ledger disposition

OQ-ALTCHORD leg (c) "Alt-X's teardown path past the loop exit is UNTRACED" ->
CLOSED at measurement (F1/F2/F3). Leg (d)'s Alt-X HALF -> CLOSED AND SHIPPED
(F5). Legs (a) Alt-G effect, (b) Alt-N effect, (e) RETURN/SPACE (user call),
(f) the '-'/=' ALT-gating delta stay OPEN, untouched. The `[0x252ba0]` modal
guard's meaning is a NEW named unknown (F5 delta 1) — it is not a new ledger row
by itself; it is recorded here and in the row's STILL-OPEN text.
