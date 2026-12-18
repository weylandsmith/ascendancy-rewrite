# _wip_tMSG3CENSUS — msg-3 key-broadcast consumer census

Task: STATE.md NEXT ACTION tMSG3CENSUS (2026-12-18). Question: does ANY window
handler consume msg 3 (the key broadcast from pump fn_0x53d46 0x54976,
ebx=scancode [0x484c4], ecx=char [0x484c6])? Method: static census over
work/ascend_restored.bin via scripts/tMSG3CENSUS_sweep.py (insn index cached at
scratchpad/msg3_insn_index.pkl), _tables.py (vtable census), _trace.py (per-
handler msg-3 walk). ~12 probes in.

## F1 — DISPATCH MECHANISM (measured this session)

[w+0xa7] is the window handler VTABLE; slot +8 is the msg dispatcher.
- BROADCAST fn_0x56b5c: 0x56c6b `mov ebp,[eax+0xa7]`, 0x56c74 `call [ebp+8]`
  with edx=msg id (u16 sar'd from the stack arg at [esp+6]), ebx=arg1, ecx=arg2.
  For msg 3: ebx=[0x484c4] SCancode, ecx=[0x484c6] ASCII char (pump 0x5495b..
  0x54976, tFLEETLIST-R9 F3).
- TARGETED fn_0x56ca4: 0x56cd1 `mov esi,[eax+0xa7]`, 0x56cda `call [esi+8]`,
  msg id arrives in EBX (0x56ca8 mov edi,ebx; 0x56cd7 movsx edx,di).
- VTABLE ADDRESS SPELLING (measured): the imm stored at [w+0xa7] appears in the
  restored image BOTH obj1-relative (e.g. `mov [eax+0xa7],0x58e8` at 0x1ac21)
  and payload-absolute (`mov [edx+0xa7],0x88498` at 0x1abe6), and
  0x58e8+0x82bb0 == 0x88498 (pointer law OQ-011 obj1 data base). Normalise
  imm<0x82bb0 by +0x82bb0 before dedupe — otherwise the census double-counts
  (34 raw -> 31 distinct tables).

## F2 — THE 31 DISTINCT HANDLER TABLES AND THEIR MSG-3 VERDICT

31 distinct vtables, 28 distinct +8 handlers (0x336b4 generic x4 tables,
0x336b0->jmp 0x336b4). msg-3 walk = follow the dispatch tree with id=3.
VERDICT DROPS-VIA-GENERIC = reaches fn_0x336b4 whose 0x30f55 arm
(cmp dx,2/jb 0x30f9f; cmp dx,1/je 0x30d37; else 0x30fa9 xor eax,eax;ret)
drops msg 3. Full table in /tmp output; summary:

DROPS-VIA-GENERIC (msg 3 dead): handlers 0x156d4, 0x336b4(x4 tables), 0x336b0,
0x2bee0, 0x2b414, 0x2b384(->0x33ff8), 0x33708, 0x32664 (STATSHIPLST, matches
tFLEETLIST-R9 F4), 0x31760, 0x33ff8, 0x354f8, 0x37894, 0x36348, 0x3d2fc,
0x4dd50, 0x528ec, + (trace tail pending).

DEFAULT-RET candidates (msg 3 reaches a handler-local ret, NOT the generic
drop — must check whether the terminal block READS ebx/ecx):
  0x1aef8 (table 0x88498) — path 0x1af0a cmp dx,0x3a jb -> 0x1b82b cmp dx,6 jb
    -> 0x1b889 cmp dx,3 jb -> 0x1b8c2? (3 is NOT <3; falls) 0x1b895 cmp dx,4
    jbe 0x1b070 -> 3<=4 TAKEN -> block 0x1b070.. ret 0x1b084. *** THE ONLY
    HANDLER WITH AN EXPLICIT cmp dx,3 ARM ON THE msg-3 PATH — PRIME SUSPECT.
  0x2a290 (0x885cc): cmp ax,0xc ja -> fallthrough to ret 0x2a2d8 (msg 3 falls
    through the switch bounds check? walk says falls to ret — verify).
  0x26b34 (0x885fc): -> 0x27614 block -> ret 0x2763d.
  0x33940 (0x887f0): ret 0x33a07 with NO cmp on path.
  0x37b6c (0x88934): -> 0x37cf7 ret.
  0x3cb00 (0x889b4): -> ret 0x3cb97 no cmp.
  0x3aa08 (0x889cc): 0x3b95d cmp dx,3 je 0x3aea0 -> *** EXPLICIT msg-3 ARM;
    0x3aea3 cmp eax,0x17 / 0x3aed6 cmp eax,0x13 / 0x3aee8 cmp eax,1 -> reads
    EAX-derived values — needs a close read (what is eax at 0x3aea0?).
  0x47614 (0x88a60): 0x47d8f cmp dx,3 jbe 0x47aa1 -> ret 0x47ad4 — spans 2 AND
    3 together (jbe), needs a read whether ebx/ecx are consumed.
  0x320f8 (0x88838): WALK-TRUNCATED (handler addr not in the decode index —
    it is a THUMB-side?/mis-sweep address; investigate: 0x320f8 should be code).

## F3 — DEEP TRACE (scripts/tMSG3CENSUS_deep2.py, per-entry capstone decode)

The linear sweep MISALIGNS at 0x51cc4 and 0x320f8 (both decode cleanly from
their own entry: 0x51cc4 `push esi; push edi; push ebp; sub esp,0x1bc; mov
edi,eax; mov [esp+0x1b4],dx` — a longer insn from 0x51cbe swallowed the entry).
Any future handler census MUST decode per-entry, not from the global sweep
(tFLEETLIST-R9's sweep-based F1 census is therefore incomplete for those two
handlers — its 0x191/0x192 immediate conclusion is unaffected: immediates were
scanned over the whole region, but the HANDLER-ENTRY dispatch of 0x51cc4
(FLEETWND) was never actually decoded there; re-verified this session:
0x51cc4 msg-3 path -> GENERIC-DROP, so R9's conclusion stands).

TRACE RESULT (msg id = 3 in edx; ecx = ASCII char, ebx = scancode; walk with
jump-table support; calls are leaves): 31 tables -> verdicts:

  GENERIC-DROP only (msg 3 dead): 0x885e4/0x88868/0x88c0c/0x88c24 (table slots
  that ARE fn_0x336b4), 0x887d8 (0x336b0 jmp 0x336b4), 0x886b8->0x33ff8,
  0x8889c (0x33ff8), 0x888d0 (0x354f8), 0x88a00 (0x3d2fc), 0x88b58 (FLEETWND
  0x51cc4 — R9 confirmed), 0x88b70 (0x51834), 0x88820 (STATSHIPLST 0x32664 —
  R9 confirmed), 0x88850 (0x31760), 0x886a0 (0x2b414), 0x88808 (0x33708),
  0x88400 (0x156d4 — all msg-3 paths end in generic drop or a CALL-LEAF whose
  path never reads ecx-with-msg3).

  *** MSG-3 CONSUMERS (the answer to the open question — these DO branch on
  msg 3 and then branch on the CHAR in ecx):
  A. handler 0x26b34 (table 0x885fc, installer 0x2683f): path 0x26b4b cmp
     dx,0x1a jb 0x27dca -> 0x27dca cmp dx,6 jb 0x27e05 -> 0x27e05 cmp dx,2 jb
     0x27e71 -> 0x27e11 cmp dx,3 jbe 0x27614. AT 0x27614: `mov eax,ecx;
     cmp ecx,0x13; jb 0x27650; jbe 0x27476; cmp ecx,0x26; jb 0x2763e; jbe
     0x273a0; cmp ecx,0x2e; je 0x2736f; xor eax,eax; ret` — a CHAR SWITCH on
     the msg-3 ecx. (0x13, 0x14..0x26, 0x2e — needs reading: which chars do
     what.)
  B. handler 0x3aa08 (table 0x889cc, installer 0x3a758): prologue stores
     0x3aa1a mov [ebp-0x14],ebx (scancode) / 0x3aa1d mov [ebp-0x1c],ecx (char),
     then 0x3b95d `cmp dx,3 je 0x3aea0`; at 0x3aea0 `mov eax,[ebp-0x1c]` (the
     CHAR) then a switch: 0x3aea3 cmp eax,0x17 / jb 0x3aed6 / jbe 0x3ad62;
     0x3aeae cmp eax,0x1f / jb 0x3aecb / jbe 0x3ae63; 0x3aeb5 cmp eax,0x31 /
     jb 0x3aef1 / jbe 0x3adbf; 0x3aec0 cmp eax,0x32 je 0x3ad84; 0x3aecb cmp
     eax,0x18 je 0x3addb; 0x3aed6 cmp eax,0x13 jb/jbe 0x3aedb->0x3adfc; 0x3aee1
     cmp eax,0x14 je 0x3ae72; 0x3aee8 cmp eax,1 je 0x3ad05; default 0x3aef1 =
     tail call [ebx+0xc] refresh with edx=0. *** A REAL KEY CONSUMER.
  C. handler 0x47614 (table 0x88a60, installers 0x48f5f AND 0x57873 — two
     windows share it): 0x47624 cmp dx,6 jb 0x47d7f -> 0x47d7f cmp dx,2 jb
     0x47e44 -> 0x47d8f cmp dx,3 jbe 0x47aa1. AT 0x47aa1: `mov eax,ecx;
     cmp ecx,0x2e jb 0x47af9 / jbe 0x478a0; cmp ecx,0x49 jb 0x47ad5 / jbe
     0x47a53; cmp ecx,0x4f jb 0x47b31 / jbe 0x47a7a; cmp ecx,0x51 je 0x47a7a;
     else 0x47ac5 mov eax,esi; call 0x47478; xor eax,eax; ret` — CHAR switch
     over '.'(0x2e), 'I'(0x49), 'O'(0x4f), 'Q'(0x51) — LETTER KEYS. NOTE the
     arm is 2<=dx<=3 (jbe), SHARED with msg 2 (the refresh broadcast from
     fn_0x56e10 0x56f0f); whether msg 2 can carry a char value that collides
     needs the fn_0x56e10 ecx check (msg 2 posts with ecx=? — verify).
  D. handler 0x320f8 (table 0x88838, installer 0x31c5a): entry 0x320f8 `push
     esi; push edi; sub esp,8; mov esi,eax; mov [esp],dx; mov edi,ecx; mov
     edx,ebx; mov eax,[esp]; dec eax; cmp ax,8; ja 0x322d8` — msg-id jump
     table on (id-1) with 9 slots; msg 3 -> slot 2. EDI=char stored first
     thing. Path traced to CALL 0x32000 leaf — needs the slot-2 body read.
  E. handler 0x1aef8 (table 0x88498 — 16 msg-id arms incl. 0x3): msg 3 path
     0x1b895 cmp dx,4 jbe 0x1b070 -> 0x1b070 `cmp byte [ebp+0xb7],4 / jne
     0x1b085 / mov eax,-1 / ret` — reads NO key register; state-gated no-op
     for msg 3 unless [ebp+0xb7]==4 (then falls to 0x1b085 — read pending).

## F4 — PUMP REGISTER CORRECTION + THE MSG-3 CONSUMERS (THE ANSWER)

F4a PUMP (0x5495b..0x54976, re-read verbatim this session):
  0x5495b push 0 / 0x5495d mov edx,3 / 0x54962 mov eax,esi / 0x54964 xor ecx,ecx
  0x54966 xor ebx,ebx / 0x54968 `mov cx,[0x484c4]` / 0x5496f `mov bx,[0x484c6]`
  0x54976 call 0x56b5c  ==>  MSG 3 CARRIES **ecx = SCANCEODE, ebx = ASCII
  CHAR** — the R9 wip F3 note ("ebx=scancode ecx=char") is TRANSPOSED. The INT
  16h reader 0x2a6e3..0x2a730 confirms: AH=1 probe, AH=0 read -> `xor dh,ah;
  mov [0x484c6],dx` (AL=char) and `sar eax,8; mov [0x484c4],ax` (AH=scancode).
  fn_0x56b5c passes ebx->[esp] (arg1=CHAR), ecx->[esp+4] (arg2=SCANCEODE).

F4b THE CONSUMERS (deterministic msg-id walk, scripts/tMSG3CENSUS_walk.py;
spill-slot lineage tracked across calls; full output /tmp/msg3_walk5.txt):
Of the 31 handler vtables, msg 3 reaches a handler-local arm in exactly FIVE:

1. HANDLER 0x33940 (table 0x887f0; the GENERIC text-field widget — the four
   tables whose +8 slot IS fn_0x336b4 route msg 3 to the drop, but windows
   whose +8 is 0x33940 CONSUME it). Entry: 0x33944 mov edi,edx; 0x33946
   mov edx,ebx(SCAN); 0x33948 mov eax,ecx(CHAR); 0x3394a `cmp di,3 / jne
   0x33b1f`. msg-3 arm 0x33954: reads/clears [w+0xbd], ACCEPT PREDICATE
   0x33964..0x3398a: char in '0'-'9' | 'A'-'Z' | 'a'-'z' | 0x20 | '-'
   (reject -> 0x33af2); length gate 0x339bb cmp [w+0xb1],[w+0xaf]; accept ->
   0x339c4 call 0x2f784 (append char to the text buffer [w+0xab]).
   *** THIS IS THE VENDOR'S ENTIRE TYPING SURFACE: text fields eat alnum/space/
   hyphen out of the msg-3 broadcast. ESC/ENTER are NOT here (they die in the
   dispatcher fn_0x54d18 before the broadcast).

2. HANDLER 0x3aa08 (table 0x889cc) — msg 3 arm 0x3b95d `cmp dx,3 je 0x3aea0`;
   0x3aea0 `mov eax,[ebp-0x1c]` (the CHAR, stored at entry 0x3aa1d) then a char
   switch: 1 -> 0x3ad05 (POSTS MSG 2 via fn_0x56ca4 to the sibling window
   [w+0x35]/[w+0x3d] — the ONLY non-debug key action in this handler);
   0x13/0x14/0x17/0x18/0x1f/0x30/0x31/0x32 -> ALL gated `cmp dword [0x10ba0],0
   je default` (t191 debug-flag law) — debug cheats on the selected-object
   record [0x43508] (0x32 toggles [w+0x5a] when [0x484ac]!=0; the rest mutate
   0x43508 fields via 0x38f68/0x38ba4/0x38818). Default 0x3aef1 = refresh via
   [w+0xa7]+0xc. CONSUMER: YES, but debug-gated except char 1.

3. HANDLER 0x47614 (table 0x88a60, installed by TWO window creators 0x48f5f
   and 0x57873): arm 0x47d8f `cmp dx,3 / jbe 0x47aa1` SHARED by msg 2 AND 3
   (msg 2 posts ecx=0 from fn_0x56e10 0x56f0b — char-0 collides with the
   char<0x2e arm, which is debug-gated so msg 2 falls through to the default
   harmlessly). Char switch at 0x47aa1: <=0x2e -> 0x478a0 DEBUG-GATED
   ([0x10ba0]); 0x4a..0x4f -> 0x47a53 sets [w+0xe3]=0xc2c80000 + refresh
   (NOT gated); 0x50/0x51 -> 0x47a7a sets [w+0xe3]=0x49742400 + refresh (NOT
   gated — cmp ecx,0x4f jb 0x47b31 then cmp ecx,0x51 je 0x47a7a: ONLY 0x51
   ('Q') is live); default -> 0x47ac5 mov eax,esi; call 0x47478 (cursor-vs-
   window geometry re-hover using [0x484ec]/[0x484f0], no key state).
   CONSUMER: YES — 'O'/'P' (0x4f falls into the 0x4a..0x4f arm? NO: jb 0x4f
   -> 0x47b31 default, jbe 0x4f -> 0x47a53, so the arm is 0x4a..0x4f INCLUSIVE
   of 0x4f 'O' and 'Q' 0x51) set the [w+0xe3] value.

4. HANDLER 0x26b34 (table 0x885fc): arm 0x27e11 `cmp dx,3 / jbe 0x27614`
   (msgs 2+3) -> char switch 0x27614 (0x13/0x14..0x26/0x2e/0xc/0xd/0x1f) —
   EVERY arm opens `cmp dword [0x10ba0],0 / je <ret-or-default>`: the whole
   msg-3 surface of this window is DEBUG-ONLY (cheats iterating the 0x1ee-
   stride record table at 0x12e16). Non-debug msg 3 = silent ret 0.

5. HANDLER 0x320f8 (table 0x88838): msg-id jump table 0x1d524 (idx=id-1,
   9 slots); msg 3 slot -> 0x32122 `call 0x32000` = a LIST RE-LAYOUT (loops
   [0x13b98] records, writes word [rec*14+[w+0xab]+0xc] = 5*table0x12e18[idx]
   +0x14) then falls through to the generic 0x336b4 call at 0x32132. It does
   NOT read the char: msg 3 = "re-layout then generic". NOT a key consumer.

ALL OTHER 26 TABLES: msg 3 -> generic fn_0x336b4 -> 0x30fa9 `xor eax,eax; ret`
(DROP). FLEETWND 0x51cc4 and STATSHIPLST 0x32664 confirmed drop (R9 stands).

## F5 — WHAT THIS MEANS FOR THE PORT
The port's key surface (ui.cpp SDLK sites 1307/1372/1375/1386 — ESC,
RETURN/SPACE on popups) vs the vendor: the vendor's NON-DEBUG key surface is
(a) the game dispatcher fn_0x54d18 (ESC + macro/debug keys, already mapped per
the assignment), (b) TEXT FIELDS consuming alnum/space/hyphen (handler
0x33940 — does the port's name-entry accept exactly that charset?), (c) 'O'
and 'Q' on the two windows sharing table 0x88a60 ([w+0xe3] = a 4-byte mode
word 0xc2c80000 / 0x49742400 — window identity pending), (d) char 1 (Ctrl-A)
on the 0x3aa08 window posting msg 2 to its sibling. Everything else is
debug-flag ([0x10ba0]) gated and OUT OF SCOPE for a faithful port.

## PENDING (identity work)
- NAME the windows owning tables 0x887f0 (text field), 0x889cc, 0x88a60,
  0x885fc (windows.txt TYPE correlation; installer 0x48f5f pushes 0x82=130).
- Port comparison: does the port's text-entry charset match 0-9A-Za-z space -?
- msg 2 char-0 collision note above is the full account; no further check.
