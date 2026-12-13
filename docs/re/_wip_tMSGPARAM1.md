# tMSGPARAM1 — where the window library pairs msg with param1 (WIP)

TASK (docs/STATE.md NEXT ACTION 2026-12-13): measure the SITE that hands a window
proc its param1 when a help-block child's SENDPARAM1 field is forwarded with the
click msg. PASS = cited load site (child field offset + the file-offset call
chain into the probed dispatch) + a windows.txt cross-check. OFFLINE ONLY:
work/ascend_payload.bin + capstone, FILE OFFSETS (base 0x88 not applied —
verified at the 0x37b6c prologue).

Tooling: scripts/tMSGPARAM1_dis.py LO HI (generic payload disasm),
scripts/tMSGPARAM1_qscan.py (disp-immediate scan for the msg-queue fields),
scripts/tMSGPARAM1_parser.py (keyword-string xref scan — NEGATIVE, see W3).

## W1 — THE PAIRING SITE IS MEASURED (router msg 4/5 arm)

The generic router arm at **0x30e0e** (the arm t339 documented as "msg 4/5 arm
0x30e0e parent-post") is the site. Verbatim disasm (payload file offsets,
record base = esi):

    0030e0e  cmp ebx, [eax+0x8]   ; click x vs rect
    0030e17  cmp ebx, [eax+0x10]
    0030e20  cmp ecx, [eax+0xc]   ; click y vs rect
    0030e29  cmp ecx, [esi+0x14]
    0030e32  mov  eax, [esi+0x47]      ; <== PARAM1 FIELD LOAD
    0030e35  mov  cx,  word [esi+0x45] ; <== MSG FIELD LOAD (SENDMESSAGE)
    0030e39  mov  [esp], eax           ; param1 parked
    0030e3c  movsx eax, cx
    0030e3f  mov  ebx, [esi+0x4b]      ; <== PARAM2 FIELD LOAD
    0030e42  cmp  eax, 0x3e7           ; msg == 999 sentinel?
    0030e47  jne  0x30e4b
    0030e49  mov  ecx, edi             ;   -> substitute live di
    0030e4b  cmp  dword [esp], 0x3e7   ; param1 == 999 sentinel?
    0030e52  jne  0x30e5a
    0030e54  movsx eax, di
    0030e57  mov  [esp], eax           ;   -> substitute live di
    0030e5a  cmp  ebx, 0x3e7           ; param2 == 999 sentinel?
    0030e60  jne  0x30e65
    0030e62  movsx ebx, di             ;   -> substitute live di
    0030e65  mov  edx, [esi+0x57]      ; SOUNDCHANNEL (hiword) — press sound
    0030e7a  cmp  dword [esi+0x63], 0  ; parent slot id
    0030e7e  jne  0x30e94              ; parented -> parent-post leg
    ; NO-PARENT LEG — queue post
    0030e80  mov  eax, 0x7a35c         ; msg registry
    0030e85  movsx edx, cx             ; edx = MSG  (word [w+0x45])
    0030e88  mov  ecx, ebx             ; ecx = param2 (dword [w+0x4b])
    0030e8a  mov  ebx, [esp]           ; ebx = PARAM1 (dword [w+0x47])
    0030e8d  call 0x56ad4              ; POST TO QUEUE
    ; PARENTED LEG
    0030e94  movsx eax, cx             ; msg (0x3e6 special leg 0x30e9e)
    0030ebd  mov  ecx, [esp]           ; ecx = param1 ([w+0x47])
    0030ec0  push ebx                  ; stack arg = param2 ([w+0x4b])
    0030ec1  mov  edx, [esi+0x63]      ; edx = parent slot id
    0030ec4  mov  ebx, eax             ; ebx = MSG
    0030ec6  mov  eax, 0x7a35c
    0030ecb  call 0x56ca4              ; DELIVER TO PARENT NOW

Register convention (measured at both callees, matches the window-proc
convention used by the ABILITYWIN handler `cmp dx,msg / cmp ebx,param1`):
  * poster  0x56ad4: eax=registry, edx=MSG, ebx=PARAM1, ecx=PARAM2 — it stores
    them as a 10-byte queue record: `mov word [esi+eax*10+0x422c],dx` (0x56b14),
    `mov dword [esi+eax*10+0x422e],edi(=ebx)` (0x56b2e),
    `mov dword [esi+eax*10+0x4232],ecx` (0x56b47), `inc word [esi+0x44ac]`.
  * direct  0x56ca4: eax=registry, edx=slot id, ebx=MSG, ecx=PARAM1, stack=PARAM2;
    it resolves the msg-table entry (`[registry + slot*12 + 4]`, 0x56ccd), loads
    the vtable `[win+0xa7]` and calls `[vtable+8]` with
    `movsx edx, di` (MSG) at 0x56cd7 — so the callee's edx=MSG, ebx=PARAM1
    (came in as the caller's ecx), ecx=PARAM2.
  * the queue drainer 0x56b5c restores them at 0x56c60..0x56c74:
    `mov edx,[esp+6]; sar edx,0x10` (msg), `mov ecx,[esp+4]`, `mov ebx,[esp]`,
    `mov ebp,[eax+0xa7]`, `call dword [ebp+8]` — same (msg, param1, param2)
    triple, read back from the queue record 0x56ad4 wrote.

=> LAW: the window proc's param1 register (ebx) is the record dword at
   **[w+0x47]**; param2 (ecx) is **[w+0x4b]**; the msg is the record WORD at
   **[w+0x45]** (SENDMESSAGE). Each of the three has the 999 (0x3e7) sentinel
   meaning "substitute the live di of the incoming event".
   This MATCHES docs/re/planets-ui.md §2 ("widget byte +0x47 (=SENDPARAM1)")
   and the help-block loader writing child+0x47 from the block's `msg` record
   (_wip_tABILUSE2 W: 'MSG' 0x845c3 -> child+0x47 at 0x3450f), and it
   CONTRADICTS the offset annotation in docs/re/audio.md §6.9 step 1, which
   lists the parse order as SENDMESSAGE (+0x45) -> SENDPARAM1 (+0x4b) ->
   SENDPARAM2 (+0x4f). W2 below settles the parser side.

## W2 — THE RECORD FIELD OFFSETS ARE MEASURED AT THE PARSER (0x575e4 fn)

Method note (TOOLING LAW, cost me two dead scans): capstone's `disasm()`
GENERATOR STOPS AT THE FIRST UNDECODABLE BYTE, so a naive
`for ins in md.disasm(DATA[0x14bb0:0x82bb0])` scan covers only the first few KB
and silently returns ZERO hits (measured: a whole-code-segment scan for
disp 0x45 returned 0 while `mov word [eax+0x45],0` at 0x30bc7 is in range).
scripts/tMSGPARAM1_scan.py `scan(lo,hi,pred)` resumes one byte past each
failure — any whole-segment census MUST use it.

The windows.txt record parser (fn 0x575e4..0x5978f, the one audio.md S6.9
pinned via the X0/Y0/X1/Y1 -> +8/+c/+10/+14 stores) scans the SEND* group with
`lea dst` + `call 0x77fe1(src, fmt, kwbuf, dst)` in FILE ORDER
(census: scripts/tMSGPARAM1_parserstores.py + the resyncing scan):

    0x57e7a  mov word [edx+0x59], ax     ; SOUNDCHANNEL (audio.md S6.9, anchor)
    0x57e7e  lea eax,[edx+0x45]  fmt 0x30e9 '%s %d'   ; SENDMESSAGE
    0x57e98  lea eax,[edx+0x47]  fmt 0x30ef '%s %d'   ; SENDPARAM1
    0x57eb2  lea eax,[edx+0x4b]  fmt 0x30f5 '%s %d'   ; SENDPARAM2
    0x57ecc  lea eax,[edx+0x4f]  fmt 0x30fb '%s %s'   ; HELPINDEX
    0x57f06  lea ecx,[edx+0x6d]  fmt 0x3101 '%s %d'   ; WINITEMS

The immediates are POOL-RELATIVE (pool base 0x82bb0 = obj1 start, pointer law
OQ-011): 0x30e9 -> file 0x85c99 '%s %d', 0x30ef -> 0x85c9f, 0x30f5 -> 0x85ca5,
0x30fb -> 0x85cab '%s %s', 0x3101 -> 0x85cb1 (dumped from the payload; the
0x3000-run also shows 'ows.txt' at 0x85bb0 = the parser's own filename).
windows.txt record field order (extracted/ascend00/windows.txt lines 1596-1615
verbatim) is ... SHAPEFRAME, SOUNDCHANNEL, SENDMESSAGE, SENDPARAM1,
SENDPARAM2, HELPINDEX, WINITEMS — so the scan order pins the offsets:

  LAW (record field map, MEASURED): SENDMESSAGE = WORD [w+0x45],
  SENDPARAM1 = DWORD [w+0x47], SENDPARAM2 = DWORD [w+0x4b], HELPINDEX = +0x4f,
  WINITEMS = +0x6d.  The ctor initialises exactly this trio+HELPINDEX at
  0x30bc7/0x30bcd/0x30bd4/0x30bdb (word/dword/dword/byte = 0).

  *** docs/re/audio.md S6.9 step 1 is WRONG by one field: it lists the parse
  order as SENDMESSAGE (+0x45) -> SENDPARAM1 (+0x4b) -> SENDPARAM2 (+0x4f).
  +0x4b is SENDPARAM2 and +0x4f is HELPINDEX. Its SOUNDCHANNEL +0x59 anchor and
  its 0x30e65 read of [esi+0x57] hiword are unaffected (t437's conclusion stands
  — the SOUNDCHANNEL store 0x57e7a and the read 0x30e65 are both re-confirmed
  above). CORRECTED in audio.md this iteration.

Independent corroboration of +0x47 == SENDPARAM1 (three separate readers):
  * 0x3cc15 `mov eax,[eax+0x47]` then 0x3cc1c `cmp eax,4 -> key 3` and
    0x3cc2d `mov eax,[eax+0x43]; sar 0x10; cmp eax,0x33 -> key 4` — exactly the
    planets-ui.md §2 selector law (PLPOP's SENDPARAM1 is 4, PLBUILD's
    SENDMESSAGE is 51), so +0x47 holds SENDPARAM1 and the msg is read separately.
  * 0x2f320/0x2f323/0x2f326 (and the twin 0x2f4ed..0x2f4f6): a poster that loads
    ecx=[w+0x4b], edx=[w+0x43]>>16, ebx=[w+0x47] and calls the SAME queue poster
    0x56ad4 — same field triple, independent site.
  * the help-block child loader 0x3450f `mov dword [edx+0x47], eax` — the ONLY
    store to +0x47 in the whole code segment outside the ctor
    (resyncing census 0x14bb0..0x82bb0: +0x47 stores = 0x30bcd (ctor 0),
    0x3450f (help loader); +0x45 stores = 0x30bc7 (ctor 0), 0x3d607, 0x3d71a
    (`mov word [edx+0x45],0x33` = hard-coded SENDMESSAGE 51), 0x46a48 (byte),
    0x5571c/0x558ca (`0xc9` = 201), 0x5596d (0)). So a help-block `button /
    msg N` record's N lands in the SENDPARAM1 SLOT +0x47, and the loader never
    touches +0x45 — the help block's `msg` IS param1, not the dispatch msg.

## W3 — NEGATIVE: the keyword strings are NOT in the payload

`SENDMESSAGE`/`SENDPARAM1`/`SENDPARAM2`/`HELPINDEX` do not occur anywhere in
work/ascend_payload.bin (case-insensitive count 0), and there is no
keyword-string table with them in the obj1 pool. The parser does NOT match
keywords — 0x77fe1 is called positionally with a `'%s %d'` fmt per field, which
is why windows.txt fields must appear in fixed order (consistent with t339's
"pinned by the rect stores in windows.txt file order"). Do not hunt for a
keyword table; the ORDER is the mapping. (The only keyword strings present are
short type tags: 'MSG' 0x845c3, 'PANE' 0x845cd, 'GW'/'RW'/... at 0x85bd2.. —
the help-block and window-type tags.)

## W4 — handler-side register convention (what "param1" means)

Window proc vtable slot 8 is the message entry. Both delivery paths land the
same triple in the same registers:
  * direct 0x56ca4: `mov esi,eax(reg) / mov edi,ebx / mov ebx,ecx /
    mov ecx,[esp+0xc]`, resolves the msg-table entry `[reg + slot*12 + 4]`
    (0x56ccd), loads vtable `[win+0xa7]`, `movsx edx,di` (0x56cd7),
    `call [esi+8]` -> proc sees eax=window, edx=MSG, ebx=PARAM1, ecx=PARAM2.
  * queue 0x56b5c drainer leg 0x56c60..0x56c74: `mov edx,[esp+6]; sar edx,0x10`
    (msg word), `mov ecx,[esp+4]`, `mov ebx,[esp]`, `mov ebp,[eax+0xa7]`,
    `call dword [ebp+8]` — same (msg, param1, param2) shape, values restored
    from the queue record.
The ABILITYWIN handler matches: prologue 0x37b6c keeps eax in ebp and tests
`cmp ebx,1` at 0x37c9c on the msg-50 leg — ebx IS param1.
Queue record layout (poster 0x56ad4 writes, drainer 0x55e02/0x55e5a reads):
head dword [reg+0x44aa], count word [reg+0x44ac], record stride 10 =
msg WORD [reg+0x422c+i*10], param1 DWORD [+0x422e], param2 DWORD [+0x4232];
the drainer first memcpy's the whole queue (lea esi,[eax+0x422c] ->
lea edi,[eax+0x436c], 0x140 bytes) and zeroes the count at 0x55e3b.

## W5 — CROSS-CHECK 1 (the one the task asked for): PLBUILD's SENDPARAM1 1
windows.txt ln1603-1615 (verbatim, CRLF normalised): TYPE 29 NAME PLBUILD
PARENT PLANETALLOC ... SENDMESSAGE 51 / SENDPARAM1 1. The msg-51 arm of the
PLANETALLOC window proc (fn 0x3aa08, prologue `push esi/edi/ebp; mov ebp,esp;
sub esp,0x118`) spills its incoming registers at 0x3aa13..0x3aa1d:
`mov [ebp-8],eax / mov [ebp-4],dx / mov [ebp-0x14],ebx / mov [ebp-0x1c],ecx`
— i.e. [ebp-0x14] IS param1. The msg-0x33 leg then tests exactly that:

    003b707  cmp dword [ebp-0x14], 1
    003b70b  jne 0x3b719
    003b70d  mov eax,[ebp-8]
    003b710  mov word [eax+0xae], 0xffff   ; PLBUILD opens the list UNARMED

That is the tPF6-b law ("PLBUILD SENDPARAM1==1 forces cell -1 on every open")
re-derived from the register side: the value that arrives in the handler's
param1 register and is compared to 1 IS the windows.txt SENDPARAM1 of PLBUILD,
and the only field the router loads into that register is [w+0x47]. The
independent paint-side reader 0x3cc15 `mov eax,[eax+0x47]` + remaps
(0x3cc1c key 4->3 for PLPOP whose SENDPARAM1 is 4; 0x3cc29
`mov eax,[eax+0x43]; sar 0x10; cmp eax,0x33 -> key 4` for PLBUILD) confirms it
from the other direction: PLBUILD's SENDPARAM1 1 would collide with PLIND's 1,
which is exactly why the remap exists (already pinned by
test_planetwin_t276 / planets-ui.md §2).

## W6 — CROSS-CHECK 2 (the ability row this residue came from): the ABILITYWIN
help-block pair is the forwarding site's own consumer
The help-block child loader (fn 0x34340.., tag strings pool-relative:
0x19f1='BUTTON' file 0x845a1, 0x1a07='TITLE' file 0x845b7, 0x1a13='MSG' file
0x845c3, 0x1a1d='PANE' file 0x845cd) does, per `button` record:
  * 0x3443a advances the child index ([ebp+0x72] += 4, [ebp+0x66] += 1);
  * 0x344a4/0x344b1 `add eax,0x20` then 0x7739d sprintf -> child+0x20 = TITLE;
  * 0x344e3..0x3450f parses the block's `msg N` and stores it:
      0x344fc mov eax,[ebp+0x76]; 0x34502 mov eax,[eax+0x67] (child array)
      0x34505 add eax,[ebp+0x72]; 0x34507 mov edx,[eax]  ; the child record
      0x34509 mov eax,[ebp+0x46]  ; the parsed msg value
      0x3450f mov dword [edx+0x47], eax        <== SENDPARAM1 SLOT
The loader NEVER touches +0x45 (whole-segment +0x45 store census: 0x30bc7 ctor,
0x3d607/0x3d71a the planet-window synthetic builders — 0x3d71a writes 0x33=51,
0x46a48 a byte in a different struct, 0x5571c/0x558ca 0xc9, 0x5596d 0). So a
help-block child's msg comes ONLY from its windows.txt SENDMESSAGE and its
param1 ONLY from the block's `msg` line.
ABILITYWIN's children are ABILBUTTON0/1 (windows.txt ln2152-2185): BOTH rect
60,100-395,355, BOTH SENDMESSAGE 50, BOTH SENDPARAM1 0; help.txt `help abil19`
declares `button/title Use^Ability/msg 1` + `button/title Cancel/msg 0`.
So a click on a help-block child posts msg=50 with param1=1 (Use) or 0
(Cancel/OK), and the handler dispatches on exactly that pair:
0x37b9c `cmp dx,0x32` -> 0x37c9c `cmp ebx,1` -> 0x37cad FIRE, else 0x37ca1
generic dismiss. tRES23's "msg 50 with SENDPARAM1 = the button's declared msg"
is now MEASURED end-to-end, not inferred from the two tables agreeing.

## W7 — VERDICT: THE RESIDUE IS CLOSED, AND NO REWRITE DELTA IS REQUIRED
The named residue ("the window library's msg->param1 forwarding SITE is not
measured") is CLOSED AT MEASUREMENT:
  SITE      router msg 4/5 arm 0x30e0e; loads 0x30e32 (+0x47 param1),
            0x30e35 (+0x45 msg), 0x30e3f (+0x4b param2); 999-sentinel
            substitution per field 0x30e42/0x30e4b/0x30e5a; parent-post
            0x30ecb (0x56ca4) or queue-post 0x30e8d (0x56ad4).
  CONVENTION window proc entry = vtable [w+0xa7] slot +8 called as
            eax=window, edx=msg, ebx=PARAM1, ecx=param2 — measured at BOTH
            delivery legs (direct 0x56cd7 `movsx edx,di; call [esi+8]`, queue
            drain 0x56c60..0x56c74) and confirmed handler-side by the
            PLANETALLOC spill 0x3aa1a and ABILITYWIN's `cmp ebx,1` 0x37c9c.
  FIELD MAP  SENDMESSAGE WORD +0x45 / SENDPARAM1 DWORD +0x47 / SENDPARAM2
            DWORD +0x4b / HELPINDEX byte +0x4f / WINITEMS +0x6d, pinned by the
            parser's scan ORDER (0x57e7e/0x57e98/0x57eb2/0x57ecc/0x57f06)
            against windows.txt's field order, and corroborated by the FORMAT
            STRINGS: the four numeric fields scan with '%s %d' while HELPINDEX
            scans with '%s %s' (0x30fb -> file 0x85cab) because HELPINDEX takes
            a NAME ("plbuild", "plres"), and WINITEMS takes a count.
  CORRECTION docs/re/audio.md §6.9 step 1 listed the order as SENDMESSAGE
            (+0x45) -> SENDPARAM1 (+0x4b) -> SENDPARAM2 (+0x4f): it skipped
            +0x47 and shifted SENDPARAM1/SENDPARAM2 one field high. +0x4b is
            SENDPARAM2, +0x4f is HELPINDEX. t437's own conclusion (SOUNDCHANNEL
            -> record+0x59, read at 0x30e65) is UNAFFECTED — both sites
            re-confirmed verbatim this iteration.
  NO PORT DELTA the rewrite already reads SENDPARAM1 as the widget's command id
            (rewrite/src/ui/boot.h `int param1; // SENDPARAM1`, planetwin.h
            paintKey from +0x47 with the two remaps, pinned by
            test_planetwin_t276); nothing in rewrite/src used the shifted
            offsets, so nothing changes. No CHANGELOG line (no rewrite/src
            change).
STILL OPEN ON THE ROW (unchanged, named): S1 — the vendor's per-button split
of the ABILBUTTON0/1 full rect. See W8: the help-block-geometry hypothesis was
tested this iteration and is NEGATIVE, so the split is a PAINTER-side property,
not a message-routing one.

## W8 — S1 LEAD TESTED AND NEGATIVE (honest negative; S1 stays open)
Hypothesis tested: the per-button split of the ABILBUTTON0/1 full rect comes
from the help block's own geometry rather than windows.txt. Evidence gathered:
the help-block loader's `SHAPE` arm (tag pool-rel 0x19cd = file 0x8457d
'SHAPE', fmt 0x19e2 = file 0x84592 `'%s %d %d %d %d'`) parses FOUR numbers at
0x343d7..0x343ec into the child's rect words [child+1]/[child+3] (0x343fe/
0x34405) and [child+0x13]/[child+0x15] (0x3440c/0x34413), after zeroing all
four at 0x343ac..0x343c1.
NEGATIVE: `help abil19` (extracted/ascend00/help.txt ln 2421-2444 verbatim)
carries `pos` lines ONLY for the three `text` blocks (10 50, 10 125, 10 160);
BOTH `button` records have NO pos/SHAPE line, so both children keep the
zeroed rect and the split is NOT help-block geometry either. Combined with W6
(both ABILBUTTONs share windows.txt rect 60,100-395,355 and SENDMESSAGE 50)
the ABILITYWIN hit-test cannot distinguish the two faces by child rect at all —
which is exactly what the port already assumes (docs/re/ability-fire-tres23.md
S1: "the port hits the drawn faces"). S1 therefore looks like a PAINTER-side
split (the drawn face geometry), not a message-routing property; naming that
painter site is the next lead, and it is NOT measured here.
