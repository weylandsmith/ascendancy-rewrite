# tABILS1 — what splits the ABILITY dialog's two button faces (WIP)

TASK (docs/STATE.md NEXT ACTION 2026-12-13): name the site that maps a click
point to the right ABILITYWIN face. Both `help abil19` button records carry NO
geometry (`help.txt` ln 2439-2431: `button / title Use^Ability / msg 1`, then
`button / title Cancel / msg 0` — no pos/SHAPE line; verified verbatim this
iteration) and both ABILBUTTON0/1 windows.txt records share rect 60,100-395,355
(windows.txt ln 2152-2185), so the hit-test cannot separate them by child rect
(tMSGPARAM1 W8). PASS = a cited site showing which geometry the click->face
mapping uses. OFFLINE ONLY: work/ascend_payload.bin + capstone, FILE OFFSETS
(base 0x88 NOT applied), via scripts/tMSGPARAM1_scan.py (resyncing scan —
REQUIRED: plain disasm() stops at the first undecodable byte).

OPENING LEAD (from _wip_tABILUSE2.md W6, not yet measured): the help-block
child loader's keyword pool holds 'BPOS' 0x845e1, 'BL' 0x845ec, 'BR' 0x845ef,
and W6 recorded that 'BL'/'BR' "position the button bar from the PARENT's
width/height (0x345d8 / 0x34622)". If the loader synthesises each button
child's rect from the parent width at those sites, the split is LOADER-side,
not painter-side, and the STATE.md premise is wrong. Census note: `BPOS`, `BL`
and `BR` appear ZERO times at line start in extracted/ascend00/help.txt, so
abil19 never exercises them — their default leg is what matters.

## W1 THE SPLIT IS A LAYOUT PASS, NOT A PAINTER-ONLY PROPERTY (measured)

The premise in the assignment ("the split is PAINTER-side") is HALF RIGHT: the
geometry is computed and WRITTEN INTO THE CHILD RECORDS by the ABILITYWIN draw
proc, so the hit-test sees the split rects too. Site: fn **0x34a04** (prologue
`push ebx/ecx/esi/edi/ebp; sub esp,0x80`), whose ONLY caller image-wide is
**0x37cff** — inside the ABILITYWIN message handler 0x37b6c region, on the
msg-0/other leg that returns via 0x37cf1 (`e8 00 cd ff ff` = rel32 to 0x34a04).
(resyncing E8 census over 0x14bb0..0x82bb0, scripts/tABILS1_split.py: exactly
one call into 0x34a00..0x34d18.)

W1a THE LAYOUT LOOP 0x34a7d..0x34b1d — equal-width columns over the parent's
    inner width, assigned ONLY to children whose field +0x35 is -1:

      0034a7d  mov ebx,[esp+0x74]        ; ebx = window record (the ABILITYWIN)
      0034a81  mov ebx,[ebx+0x69]        ; child count (hiword) — same field the
      0034a84  sar ebx,0x10              ;   help loader bound-checks at 0x3444d
      0034a87  cmp eax,ebx / jge exit    ; loop bound = child count
      0034a8f  mov ebx,[ebx+0x67]        ; child pointer array
      0034a92  mov ebx,[edx+ebx]         ; child[k]
      0034a95  cmp dword [ebx+0x35],-1   ; *** THE FILTER ***
      0034a99  jne 0x34a79               ;   skip children that HAVE a slot
      0034a9b  add esi,4 / inc edi       ; esi = running x, edi = slot count
      0034a9f  mov [esp+esi-4],eax       ; remember the index

      0034aad  mov esi,[win+8]           ; x cursor starts at the window's own
      0034ab0  mov ebx,[win+8]           ;   left edge ...
      0034ab3  add esi,8                 ;   ... + 8
      0034ab6  add ebx,0x147             ;   ... and the right stop = left + 0x147
      0034abe  test edi,edi / jle exit   ; no unassigned children -> nothing to do
      0034ac2  shl edi,2                 ; ecx = slot count (divisor)
      0034acb..0x34b1d  PER SLOT:
      0034ad8  mov dword [child+8],esi       ; left  = running cursor
      0034ae7  mov dword [child+0xc],eax     ; top   = [win+0xc] + 0xd9
      0034afa  mov dword [child+0x14],eax    ; right = [win+0xc] + 0xf7
      0034b02  idiv ecx  (eax = ebx-si = right_stop - cursor)   ; SLIT WIDTH
      0034b04  add esi,eax                   ; cursor += remaining/remaining_slots
      0034b09  cmp esi,ebx / jle / 0034b0d mov esi,ebx   ; clamp to the stop
      0034b13  mov dword [child+0xc],esi     ; (second write of the left field)

    So each unassigned child gets a column: left = cursor, right = [win+0xc]+
    0xf7, top = [win+0xc]+0xd9, and the cursor advances by (stop-cursor)/slots.
    For ABILITYWIN ([win+8]=60 per windows.txt X0=60, [win+0xc]=100 per Y0=100)
    with the two ABILBUTTON children unassigned: stop = 60+0x147 = 387, top =
    100+0xd9 = 313, right = 100+0xf7 = 347, and the two columns split 68..387.
    [inferred: the numeric substitution; the FORMULA is verified.]

W1b THE PAINTER READS THE SAME RECORDS: the draw pass 0x34bd1 walks the record
    array at [win+0xc95] stride 0x1b (count [win+0xda3]) and for a type-1
    record (byte +0xf test, `cmp ah,1` at 0x34c48) copies a 5-dword rect into
    the child window record: `lea edi,[eax+8]` + five `movsd` 0x34cbd..0x34cc6
    where eax = [ebp+0xb] (record field +0xb) — i.e. the child's rect
    +8/+0xc/+0x10/+0x14 (the same fields the loader's PANE arm writes at
    0x3455d/0x34563/0x34569/0x34575) is REFRESHED from the record at paint time.

W1c THE FILTER FIELD +0x35 IS "LAYOUT SLOT", NOT A HIT FLAG. Whole-segment
    store census (scripts/tABILS1_f35.py, 34 sites) shows +0x35 is written to
    -1 in 12 places (init/reset: 0x30b99, 0x30d44, 0x30dbb, 0x34033, 0x26f8f,
    0x2b398, ...) and to a small index in 0x16d7f/0x16dcc/0x3d765. In the WM
    dispatch region it is READ as a slot index: 0x56927, 0x56a8d, 0x56c1a.
    -1 = "unassigned". [inferred: -1 means unassigned, from the 0x34a95 filter
    plus the -1 init writes; the index semantics are the readers' business.]

W1d THE BPOS/BL/BR ALTERNATIVE IS MEASURED AND IS NOT WHAT abil19 USES. The
    help loader has a `BPOS` arm at 0x3457d (tag pool-imm 0x1a31 = file 0x845e1
    'BPOS', fmt 0x1a36 '%s %s') that reads a NAME and compares it against 'BL'
    (0x1a3c) / 'BR' (0x1a3f), writing the child rect from the PARENT's geometry:
      BL: [child+4]=[win+8]+0xf   [child+8]=[win+0x14]-0x32
          [child+0xc]=[win+8]+0x5a [child+0x10]=[win+0x14]-0xf
      BR: [child+4]=[win+0x10]-0x5a [child+8]=[win+0x14]-0x32
          [child+0xc]=[win+0x10]-0xf [child+0x10]=[win+0x14]-0xf
    CENSUS (scripts/tABILS1_pool.py): 'BPOS' appears 0 times in
    extracted/ascend00/help.txt (same for BL/BR/SHAPE/PANE), so NO help block
    uses it. The two ABILITY buttons are laid out by W1a, not BPOS.

## W2 THE SPLIT SITE IS THE ABILITYWIN PAINT VTABLE SLOT'S LAYOUT PASS (CLOSES S1)

THE SITE, named: fn **0x34a04**, whose ONLY caller image-wide is **0x37cff** —
the FIRST instruction of **0x37cf8**, which the ABILITYWIN class vtable holds at
slot **+0xc** (restored-image dword @0x88940 = 0x37cf8; the same vtable's +0x8
@0x8893c = 0x37b6c, the msg handler tRES23/tABIL-USE-2 worked — so 0x34a04 runs
on every ABILITYWIN repaint, `call dword [ebx+0xc]` being the repaint slot the
handler itself invokes at 0x37c90/0x37cec). Verified by u32 scan of
work/ascend_restored.bin: 0x37cf8 occurs at exactly ONE address in the whole
image (0x88940), and 0x34a04 at none (reached only by the one E8 at 0x37cff).
NOTE the two-image offset: payload file offsets are base-0x88 (ascend_payload.bin);
the vtable dword scan must use ascend_restored.bin.

W2a THE LAYOUT PASS WRITES THE CHILD RECTS (file offsets, verbatim):
      0034a13  push 0xf2; lea esi,[eax+4]; call 0x5e940      ; frame chrome
      0034a2a  cmp word [win+0x18],-1 / jne 0x34a5e          ; optional bg fill
      0034a6e  eax=0x7a35c(registry), edx=win+4, edi=0, esi=0, call 0x55240
      --- COLLECT PHASE 0x34a73..0x34aa3 ---
      0034a7d  mov ebx,[win]  ; 0034a81 mov ebx,[ebx+0x69] ; sar ebx,0x10
               ; bound = child count (same [win+0x69]>>16 the help loader
               ;   bound-checks at 0x3444d)
      0034a8f  mov ebx,[ebx+0x67]      ; child pointer array
      0034a92  mov ebx,[edx+ebx]       ; child k (edx = 4k, +4 per iteration)
      0034a95  cmp dword [ebx+0x35],-1 ; *** THE FILTER: slot field must be -1
      0034a99  jne skip                ; child not in the bar -> skipped
      0034a9b  add esi,4 / inc edi / mov [esp+esi-4],eax  ; record index, count++
      --- LAYOUT PHASE 0x34aad..0x34b1d ---
      0034aad  esi = [win+8] + 8          ; x cursor = window X0 + 8
      0034ab0  ebx = [win+8] + 0x147      ; right STOP = X0 + 327
      0034abe  test edi,edi / jle 0x34b1f ; no qualifying children -> nothing
      0034ac2  ecx = slot count (edi<<2>>2) ; divisor
      per slot (edi = child ptr, ebp = index into the collected list):
      0034adc  mov [edi+8],   esi              ; X0 = cursor
      0034ae7  mov [edi+0xc], [win+0xc] + 0xd9 ; Y0 = window Y0 + 217
      0034afa  mov [edi+0x14],[win+0xc] + 0xf7 ; Y1 = window Y0 + 247
      0034af8  edx = ebx - esi                 ; remaining width
      0034b02  idiv ecx                        ; remaining / remaining slots
      0034b04  esi += eax                      ; advance cursor
      0034b09/0x34b0d clamp cursor to the stop
      0034b06  add edi,4                       ; child_ptr + 4
      0034b13  mov [edi+0xc], esi              ; == [child+0x10] = X1 = cursor
    FIELD MAP CHECK: +8/+0xc/+0x10/+0x14 are X0/Y0/X1/Y1 — the same four
    fields the windows.txt parser stores X0/Y0/X1/Y1 into (docs/re/audio.md
    S6.9 step 1, and the help loader's PANE arm 0x3455d/0x34563/0x34569/
    0x34575), and the same four the click router tests (0x30e0e/0x30e17/
    0x30e20/0x30e29: `cmp ebx,[eax+8] / cmp ebx,[eax+0x10] / cmp ecx,[eax+0xc]
    / cmp ecx,[esi+0x14]`). So the layout pass OVERWRITES the hit rectangle.

W2b THE LAW (ability dialog button geometry): the two button children of a help
    dialog are laid out at paint time as EQUAL-WIDTH COLUMNS of a 30-px band:
      x from window X0+8 to window X0+327, split evenly by `idiv` over the
      qualifying children in child-array order; y from window Y0+217 to Y0+247.
    For ABILITYWIN (windows.txt X0=60 Y0=100) with the two `button` children of
    `help abil19`: band x 68..387, y 317..347; column 1 = 68..227, column 2 =
    227..387. Child order is the help-block order (loader 0x3443a bumps the
    child index per `button` keyword, tABILUSE2 W6a), so COLUMN 1 = the FIRST
    button record = `Use^Ability` (msg 1) and COLUMN 2 = `Cancel` (msg 0).
    [inferred] the arithmetic substitution; [verified] the formula and the
    child ordering.

## W3 FIELD +0x35 IS A WINDOW-LAYOUT SLOT, AND THE HELP CHILDREN KEEP IT AT -1

The layout filter (`cmp dword [child+0x35],-1`) only admits children whose +0x35
is -1, so the law depends on what the value is for help-block children.
MEASURED:
  * ctor 0x30b74 (the window-record init; callers 0x30acd, 0x3254d, 0x354a2)
    zeroes +0x35 at 0x30b99 — so a freshly created window record has +0x35 = 0,
    NOT -1.
  * -1 is written by the generic window-message dispatcher 0x33ff8's arms:
    0x34033 (`msg` in {6,7} and >=0xc branch group) and 0x30d37/0x30dbb. Each
    writes [w+0x35]=-1 AND [w+0x39]=-1 then calls the repaint vtable slot
    `call dword [ebx+0xc]` with edx=0 — i.e. -1 means "unplaced, re-layout me".
  * the ONLY non-(-1) writer is 0x16d67..0x16dd5, a loop over child indices
    0..8 that stamps +0x35/+0x39 with a computed slot value (0, or -1/not-(-1)
    parity per index) — a nine-slot dock layout for a DIFFERENT window class
    (loop bound `cmp eax,9` at 0x16db0, and the 5/9 split at 0x16dbc).
  * the help-block child loader (0x34340..0x34649) NEVER writes +0x35 (census
    of +0x35 stores: 34 sites, none in 0x34340..0x34649). So a `button` child
    keeps whatever the ctor left: 0, which is NOT -1 — UNLESS the dispatcher's
    -1 arm runs for it first.
  CONSEQUENCE, STATED AS THE OPEN RESIDUE: whether the ABILITYWIN help children
  are laid out by 0x34a04 depends on their +0x35 at first paint. The ctor value
  0 would EXCLUDE them (filter wants -1). The measured sites do not settle it;
  what settles it is which message the child receives between creation and the
  first repaint (0x34a04 runs from the ABILITYWIN paint slot 0x37cf8, and the
  -1 arms at 0x34033/0x30d37/0x30dbb each repaint immediately after writing -1).
  [unverified] — do NOT cite the +0x35 filter as proven to fire for abil19's
  buttons. What IS proven: the split GEOMETRY formula, its site, and that it is
  the only code in the image that writes child rects outside the windows.txt
  parser and the help loader.

## W4 WHAT THE PIXEL WITNESSES DO AND DO NOT SETTLE

Both banked witnesses (scratchpad/Chamachies-special-ability-ready.png 936x685,
scratchpad/chamachies-special-ability-charging.png 817x609) and their crops
(work/r1/bar_*.png) were measured (scripts/tABILS1_bar_measure.py,
scripts/tABILS1_seam.py). The crops' generating script did not survive, so
their pixel->guest scale is NOT calibratable from the files themselves; the
full screenshots' frame detection lands on the screen-edge bevel, not the
dialog frame. What the crops DO show, scale-free:
  * the READY bar's label ink spans x/W 0.25..0.42 and 0.74..0.85 (two label
    clusters), and the CHARGING bar's ink spans 0.46..0.58 — ONE centred label.
    Consistent with W2b's two equal columns vs one survivor, but consistent
    with other splits too. NOT a discriminating witness.
DO NOT claim the screenshots confirm the 8/327 insets. A discriminating witness
needs a native-resolution capture of the dialog with its own frame in shot.

## W5 THE ARMING CHAIN IS CLOSED — S1 IS CLOSED AT MEASUREMENT

W3's open residue ("does a help-block child ever get +0x35 == -1?") is CLOSED
the same iteration, by the message the loader itself sends each child:

  (1) THE HELP LOADER SENDS MSG 14 TO EVERY CHILD IT CREATES [verified disasm,
      fn 0x34340.. the 'BUTTON' arm, immediately after the child-index bump]:
        0x3446b mov edx,[ebp+0x76]     ; parent window
        0x34471 mov edx,[edx+0x67]     ; child pointer array
        0x34474 add edx,[ebp+0x72]     ; + child index*4
        0x34476 push 0                 ; param2 = 0
        0x34478 mov ebx,0xe            ; *** MSG = 14 ***
        0x3447d mov edx,[edx]          ; the new child record
        0x3447f mov eax,0x7a35c        ; msg registry
        0x34484 xor ecx,ecx            ; param1 = 0
        0x34486 mov edx,[edx+0x41]     ; the child's WINDOW INDEX
        0x34489 call 0x56ca4           ; deliver NOW (tMSGPARAM1 W4 convention)
  (2) MSG 14'S HANDLER UNPLACES THE WINDOW [verified]. 0x56ca4 resolves
      `[registry + slot*12 + 4]` (0x56ccd) and calls the window proc vtable
      slot +8 with edx=msg (0x56cd7). The generic window proc 0x33ff8 falls
      through to 0x336b4, whose dispatch (0x336be..0x336fe) routes
      `cmp dx,0xe / jb 0x30f46 / jbe 0x30dbb` — msg 14 lands on
        0x30dbb  mov dword [eax+0x35], -1
        0x30dc2  mov dword [eax+0x39], -1
        0x30dc9  ... call dword [ebx+0xc]     ; repaint
      So EVERY freshly built help-block child carries +0x35 = -1, which is
      exactly the filter the ABILITYWIN layout pass tests at 0x34a95.
  (3) THE HIDE DISARMS IT [verified, and this is new law for tABIL-USE-2 W3].
      The collapse leg hides child[0] with `call 0x56ca4(msg 2)` (0x37bdb,
      ebx=2). Msg 2 dispatches 0x336b4 -> 0x30f55 -> `cmp dx,2 / jbe 0x30d63`,
      and 0x30d63 does
        0x30d66 call 0x314e8
        0x30d6b mov dword [esi+0x39], 0
        0x30d72 mov dword [esi+0x35], 0     ; *** PLACED / left-the-layout ***
        0x30d79/0x30dad call 0x56730 / 0x56434 (registry ops, ebx=-1)
      (tWIN's msg table: 2/3 -> 0x30d63 = hide, 1 -> 0x30d37 and 14 -> 0x30dbb
      = unplace, 15 -> 0x30dd2 = place.) So hiding a child REMOVES it from the
      next layout pass, and msg 14 puts it back.
  (4) CONSEQUENCE — THE SURVIVOR EXPANDS, IT DOES NOT KEEP A RESERVED SLOT.
      With child[0] hidden (+0x35 = 0) the layout pass counts ONE qualifying
      child, so the divisor at 0x34b02 is 1 and child[1] takes the WHOLE band:
      X0 = 60+8 = 68, X1 = 60+327 = 387, y 317..347 — one bar spanning the
      dialog, which is exactly what the ready-vs-charging witness pair shows
      (_wip_tABILUSE2 W7: "ONE label: OK, centred, bar spanning the dialog
      width"). The port's "slot is still reserved so the survivor does not
      slide" is therefore WRONG and is corrected in W6.

## W6 THE LAW (S1 CLOSED) AND THE PORT DELTA

LAW — ABILITYWIN BUTTON GEOMETRY (closes OQ-RESEARCH residue S1):
  * SITE: 0x34a04, reached ONLY from 0x37cff, the first instruction of the
    ABILITYWIN PAINT proc 0x37cf8 = vtable slot +0xc of the ABILITYWIN class
    record (restored-image dword 0x88940; slot +0x8 @0x8893c is the msg proc
    0x37b6c — the same vtable tRES23/tABIL-USE-2 worked). So the split is
    computed on EVERY ABILITYWIN repaint, before the record-array painter.
  * WHO: every child of [win+0x67] whose layout slot [child+0x35] == -1; that
    set is exactly the help-block children, armed by msg 14 at creation (W5(1))
    and disarmed to 0 by a hide (W5(3)).
  * GEOMETRY (verbatim 0x34aad..0x34b1d): cursor = [win+8] + 8; stop =
    [win+8] + 0x147; each column X0 = cursor, Y0 = [win+0xc] + 0xd9, Y1 =
    [win+0xc] + 0xf7, then cursor += (stop - cursor) / (remaining columns)
    (signed idiv at 0x34b02), clamped to the stop; X1 = the advanced cursor
    (the `add edi,4` at 0x34b06 makes the 0x34b13 store land on child+0x10).
    Fields are X0/Y0/X1/Y1 = +8/+0xc/+0x10/+0x14 (docs/re/audio.md S6.9
    windows.txt field order), i.e. the SAME four fields the click router tests
    (0x30e0e/0x30e17/0x30e20/0x30e29) — so the hit test sees exactly the laid-out
    columns. THE SPLIT IS NEITHER TEXT-WIDTH NOR LAST-DRAWN-WINS: it is equal
    columns of a fixed band.
  * FOR ABILITYWIN (windows.txt X0=60 Y0=100 X1=395 Y1=355): band x 68..387
    (= X0+8 .. X1-8), y 317..347 (= Y0+217 .. Y0+247 = Y1-38 .. Y1-8), 30 px
    tall. Two visible buttons -> child[0] `Use^Ability` (msg 1) x 68..227,
    child[1] `Cancel` (msg 0) x 227..387. Collapsed (Use hidden) -> the OK
    survivor x 68..387. [inferred: the arithmetic substitution; the formula,
    the child order (loader 0x3443a bumps the child index per `button` record)
    and the band arithmetic are verified.]
PORT DELTA (rewrite/src/ui/abilitylaw.h):
  (a) abilityButtonHit/abilityButtonHitGated carved TEXT-WIDTH faces
      (x = x0+10 + sum(textWidth+12), y = y1-40..y1-19). Replace with the
      measured band + equal-column split.
  (b) the collapsed survivor must occupy the WHOLE band, not a reserved slot.

## W7 PORT DELTA APPLIED (tABILS1)

rewrite/src/ui/abilitylaw.h:
  * NEW abilityButtonBandX0/X1/Y0/Y1() = kAbilityWin.x0+8 / x0+0x147 /
    y0+0xd9 / y0+0xf7 (68 / 387 / 317 / 347 for ABILITYWIN) — the band the
    layout pass 0x34aad..0x34b1d writes.
  * NEW abilityButtonEdges(visible) = the 0x34b02 signed-`idiv` equal-column
    split (`cursor += (stop-cursor)/left`), returning visible+1 x-edges.
    visible=2 -> {68,227,387}; visible=1 -> {68,387}.
  * abilityButtonHit rewritten to the band + equal columns; the WidthFn
    argument is now IGNORED (the vendor split is text-independent) — kept in
    the signature so callers/tests keep compiling and so a mutation that
    reintroduces text-width geometry is caught by the pins.
  * abilityButtonHitGated rewritten: a hidden (collapsed) child consumes NO
    column, so the survivor expands to the whole band. The previous "slot is
    reserved, the survivor does not slide" reading is REFUTED by W5(3)
    (msg 2 -> 0x30d63 writes [w+0x35]=0, which disarms the layout slot).
rewrite/src/ui/ui.cpp (the ability-dialog draw loop): faces are laid out
  through the SAME abilityButtonEdges/band helpers the hit test uses, and a
  hidden child is skipped entirely (no column consumed). Labels are centred in
  their column. Draw and hit can no longer drift: the wiring pin test greps
  for abilityButtonEdges(abilVisible) + abilityButtonBandY0() + the
  "hidden child takes no column (0x30d63)" marker, and asserts the old
  text-width line `bx += w + 10;` is GONE.
Tests rewritten to the measured geometry: test_abilityfire_tres23
  tres23_ability_button_hit_routes_msgs (band constants 68/387/317/347, edges
  {68,227,387}, a rename that changes label width must NOT move the boundary,
  band-outside clicks -> -1) and test_abilitygate_tabiluse test 4 (collapsed
  survivor owns the whole band: x=68 routes msg 1 open and msg 0 collapsed).

## W8 CORROBORATION: 0x34a04 IS THE GENERIC DIALOG PAINT SLOT, AND THE msg-14
## ARM LIVES IN THE SAME VTABLE FAMILY (u32 scan of work/ascend_restored.bin)

  * restored 0x888a4 -> 0x33ff8  (msg proc) and 0x888a8 -> 0x34a04 (paint proc)
    — the GENERIC dialog vtable: the msg proc that contains the msg-14 ->
    0x30dbb unplace arm (0x33ff8 -> 0x336b4 dispatch) and the layout/paint proc
    0x34a04 sit in the SAME vtable, slots +0x8 and +0xc.
  * restored 0x8893c -> 0x37b6c (msg proc) and 0x88940 -> 0x37cf8 (paint proc)
    — the ABILITYWIN vtable, same slot layout; its paint slot 0x37cf8 CHAINS
    into the generic layout pass as its FIRST call (0x37cff `call 0x34a04`),
    then draws the dialog body (the 0x37d04.. text/box legs).
  * So: every ABILITYWIN repaint runs the equal-column layout pass over the
    children first, and the children's msg-14 arming lands in the generic msg
    proc. Both halves of the W5 chain are in one vtable family, which is why
    the law holds for any help-block dialog, not just ABILITYWIN.
  * 0x34a04 has exactly ONE caller image-wide (0x37cff), so the layout pass
    runs for ABILITYWIN specifically — the generic vtable's own +0xc slot is
    0x34a04, i.e. the chain is "ABILITYWIN paint -> generic dialog paint".
  * NOTE THE TWO IMAGE BASES (cost a probe): work/ascend_payload.bin is
    base-0x88-NOT-applied (all code offsets in this doc are that numbering);
    work/ascend_restored.bin has the base applied, so a u32 vtable scan for a
    code address must use the RESTORED image (0x37cf8 appears at restored
    0x88940 and NOWHERE in the payload copy).

## W9 THE LAST LINK: THE CLICK ROUTER HIT-TESTS THE CHILD RECT THE LAYOUT PASS
## WROTE, AND POSTS THAT CHILD'S OWN msg/param1 (S1 CLOSED END TO END)

The msg 4/5 router arm (tMSGPARAM1 W1's forwarding site) is the click
hit-test, and it tests the RECT FIELDS OF THE RECORD IT THEN READS THE MSG
FROM:

    0030e0e  cmp ebx,[eax+8]   / jl 0x30fa9     ; click.x vs X0
    0030e17  cmp ebx,[eax+0x10]/ jg 0x30fa9     ; click.x vs X1
    0030e20  cmp ecx,[eax+0xc] / jl 0x30fa9     ; click.y vs Y0
    0030e29  cmp ecx,[esi+0x14]/ jg 0x30fa9     ; click.y vs Y1
    0030e32  mov eax,[esi+0x47]                 ; that record's SENDPARAM1
    0030e35  mov cx, word [esi+0x45]            ; that record's SENDMESSAGE

+8/+0xc/+0x10/+0x14 are X0/Y0/X1/Y1 (docs/re/audio.md S6.9 parser field order)
and +0x45/+0x47 are SENDMESSAGE/SENDPARAM1 (tMSGPARAM1 W2, pinned by the
parser's scan order and format strings). The help-block child loader writes
+0x47 per `msg` record (0x3450f), so `esi` here is a CHILD record — i.e. the
router tests the child's rect, which is exactly what the ABILITYWIN paint
slot's layout pass 0x34a04 wrote into the child at 0x34adc/0x34ae7/0x34afa/
0x34b13. CLOSED END TO END, no inference left:

  help `button` record -> child window (loader 0x3443a index bump, msg 14 at
  0x34489 arms its layout slot [child+0x35] = -1 via 0x33ff8 -> 0x336b4 ->
  0x30dbb) -> ABILITYWIN paint slot 0x37cf8 -> layout pass 0x34a04 writes that
  child's X0/Y0/X1/Y1 as an EQUAL COLUMN of the band x X0+8..X0+327, y Y0+217..
  Y0+247 -> the click router 0x30e0e hit-tests those exact fields and posts that
  child's SENDMESSAGE 50 / SENDPARAM1 (the block's `msg` value) -> ABILITYWIN
  handler 0x37b6c `cmp dx,0x32` -> 0x37c9c `cmp ebx,1` -> FIRE or dismiss.

WHY THE OLD READING LOOKED IMPOSSIBLE: windows.txt gives BOTH ABILBUTTON0/1
the full rect 60,100-395,355 (ln 2152-2185), so a STATIC reading of the table
says the two children overlap completely and no click can separate them. The
table is only the INITIAL rect — the paint-time layout pass overwrites it per
child at every repaint. tMSGPARAM1 W8's "cannot be a child-rect property" was
right about the TABLE and wrong about runtime: it IS a child-rect property,
just one written at paint time rather than parsed.

## W10 PIXEL CONFIRMATION ON THE TWO USER WITNESSES (scripts/tABILS1_pixlaw.py)

The two scratchpad screenshots are the vendor's own dialog, so the W2/W5
geometry is falsifiable against them. Calibration is independent of the
prediction: sx/ox are fit from the dialog's OWN left/right frame lines (the
outermost thin bright columns at a body row, which sit at the window rect
X0=60 / X1=395); the label centres are then pure predictions.

READY witness (scratchpad/Chamachies-special-ability-ready.png, 936x685):
  frame cols img 120.5 / 600.0 -> sx=1.4313, ox=34.6; predicted band img
  132..589, column centres img 245.7 / 474.0. MEASURED label ink groups
  [206..284] centre img 245.0 -> guest 147.0 vs predicted 147.5 (delta -0.52
  guest px) and [455..499] centre img 477.0 -> guest 309.1 vs predicted 307.0
  (delta +2.07 guest px, i.e. ~3 image px — the label ink is not perfectly
  symmetric: "Cancel" has no descender-weight left glyph). BOTH HIT.

CHARGING witness (scratchpad/chamachies-special-ability-charging.png, 817x609,
child[0] hidden per tABIL-USE-2): frame cols img 105.0 / 524.0 -> sx=1.2507,
ox=30.0; whole-band centre predicted img 314.5 (guest 227.5). MEASURED single
label ink group [306..325] centre img 315.5 -> guest 228.3, delta +0.80 guest
px. HIT. THE SUPERSEDED RESERVED-SLOT READING (tABIL-USE-2: the survivor keeps
column 2) predicts the OK label at guest 307.0 -> img 414 — off by ~80 image
px, decisively refuted by this witness.

Also falsified by the READY witness: the port's PRE-W2 text-width left-packing
law (first label's left edge at the band start guest ~68+2) — the measured
first label spans img 206..284 = guest 119.8..174.2, i.e. CENTRED in column 1
(68..227), not left-packed at its start.

CAVEAT KEPT HONEST: the two witnesses are the only two states ever captured of
this dialog, both are 2-button-or-fewer, and the y-band was located per-image
from its own bright frame rows rather than predicted (the anisotropic DOSBox
scale makes the y prediction less tight than x). The x-law — equal columns,
hidden child takes no column — is what the pixels confirm.

## SCRIPT INDEX (what each tABILS1_* script is; run with
## /home/hrethric/tools/revenv/bin/python from the repo root)
  tABILS1_pixlaw.py   THE PIXEL TEST (W10). Standalone PIL, no deps on the other
                      scripts. Keep and re-run if the band law is ever touched.
  tABILS1_mutate.py   the two mutations that must go RED (band inset, reserved
                      -slot regression); md5-restores abilitylaw.h.
  tABILS1_split.py    finds the split site + its sole caller (W2).
  tABILS1_vtable.py   the restored-image vtable scan (W2/W8: 0x8893c/0x88940).
  tABILS1_census.py   readers/writers of the dialog record array +0xc95 stride 0x1b.
  tABILS1_f35.py      who writes child +0x35, and WM mode-2 0x56ca4 (W3/W5).
  tABILS1_hit.py      the hit-test / router +0x45/+0x47 post (W9).
  tABILS1_slot35.py   WM dispatch region 0x56bf0..0x56ca4 + slot-35 use.
  tABILS1_wmstate.py  WM state-call 0x56ca4 modes 0xe vs 2.
  tABILS1_pool.py     help-block keyword pool dump (W1: BPOS is unused).
  tABILS1_bar_measure.py / tABILS1_seam.py  earlier pixel probes, superseded by
                      tABILS1_pixlaw.py (kept as the trail; they assume crop
                      provenance that was never documented).
  DELETED THIS ITERATION (dead, superseded, and each carried a known bug that
  the doc's numbers do NOT depend on): tABILS1_band.py and tABILS1_fieldmap.py
  (both called scan(lo,hi,None), which matches NOTHING — the helper returns only
  matched instructions, so those runs printed empty output and proved nothing)
  and tABILS1_reach.py (operator-precedence bug in its E8/E9 filter; the corrected
  scan lives in the W2/W8 notes). Do not cite those three; cite pixlaw/split/
  vtable/f35/hit instead.
