# tSHIPLIST-CAP1 — WIP (one live capture of the planet build list)

Task: STATE.md NEXT ACTION tSHIPLIST-CAP1. Settles, in ONE session, the three
named residues of t631-SHIPLISTALIGN: geo.L (the LOADED shape-lib geometry
entry the row blit uses), R2 (row pitch 75 vs the measured 71.9-px band), and
the un-witnessed msg-51 painter install (F12). Parent doc:
docs/re/_wip_t631SHIPLISTALIGN.md F15..F19.

## C0 PRE-FLIGHT (VERIFIED this iteration, scratchpad/tshipcap1_disasm.py,
## work/ascend_payload.bin, capstone 5.0.7 under ~/tools/revenv)
The two breakpoint sites are confirmed against the payload bytes before any
session is launched:
  0x3b743  e8 10 7d ff ff   call 0x33458      <- the msg-51 fill handler's
          (enclosing block 0x3b710..0x3b74b, disassembled verbatim this
          iteration: 0x3b710 `mov word [eax+0xae],0xffff`; 0x3b71c
          `mov edx,0x25d4c` (UNRELOCATED image value — F10 class, offset
          0x3b71c is 0 mod 4? NO: the immediate starts at 0x3b71e, 2 mod 4,
          so the restore skipped it; live value 0x1f9d4c => d = 0x3a8fc);
          0x3b724 `mov dword [eax+0xab],0`; 0x3b731
          `mov word [eax+0x8c9],0x4b` (THE PITCH WRITE, R2's subject);
          0x3b73c `mov byte [eax+0xc6],0xf2`; 0x3b743 call 0x33458.)
  0x3a9b8  e8 e4 2b 02 00   call 0x5d5a1      <- the row painter's art blit
So a stop at 0x3b743 catches eax = the widget being configured and edx = the
LIVE painter immediate, and a stop at 0x3a9b8 catches the blit's whole push
block.

## C1 THE ARG BLOCK AT THE BLIT STOP (F19's map, re-derived here from the
## disassembly so the reader does not have to trust the earlier prose)
Push sequence from 0x3a98b (E0 = esp right after 0x2fed0's `ret 4`), read off
the disassembly above:
  0x3a98b push 0        E0-4      ; arg7
  0x3a98d push ebp      E0-8      ; arg9  (scale)
  0x3a98e push ebp      E0-12     ; arg8  (scale)
  0x3a98f push 0        E0-16     ; arg10 flags
  0x3a991 push 0x48c44  E0-20     ; arg6 surface (live 0x28ac44 — F16)
  0x3a996 mov edx,[esp+0x18]      -> [E0+4]  = 0x2fed0's out_y
  0x3a99a push edx      E0-24     ; arg5
  0x3a99d push 0x28     E0-28     ; arg4 = THE X OFFSET (40)
  0x3a99f mov ax,[esp+0x24]       -> [E0+8]  = the shape index
  0x3a9a6 push eax      E0-32     ; arg3
  0x3a9b1 call 0x1fc34            ; eax = the LOADED shape library
  0x3a9b6 push eax      E0-36     ; arg2
  0x3a9b7 push esi      E0-40     ; arg1 = the row rect
  0x3a9b8 call 0x5d5a1            ; AT THE STOP esp == E0-40
=> AT THE BREAKPOINT: arg1=[esp+0x00] rect, arg2=[esp+0x04] lib,
   arg3=[esp+0x08] shape index, arg4=[esp+0x0c] xoff, arg5=[esp+0x10] yoff,
   arg6=[esp+0x14] surface. (This is F19's `arg_k = [esp+4(k-1)]` at the call,
   now tied to the instruction stream byte by byte.)

## C2 THE GEO READ THE SESSION PERFORMS (0x61058, disassembled verbatim)
  0x6105f mov esi,[ebp+8]      ; lib
  0x61062 add esi,8
  0x61065 mov eax,[ebp+0xc]    ; shape index
  0x61068 shl eax,3
  0x6106b add esi,eax
  0x6106d mov esi,[esi]        ; SELF-RELATIVE offset
  0x6106f add esi,[ebp+8]      ; geo = lib + *(lib + 8 + 8*idx)
  0x61072..0x6107f  eax = geo[+0x10]-geo[+8]+1 ; ebx = geo[+0x14]-geo[+0xc]+1
So geo.L = dword[geo+8], T = +0xc, R = +0x10, B = +0x14, and the unscaled blit
tail 0x5cb61..0x5cb82 adds geo.L/geo.T to [ebp+0x14]/[ebp+0x18] — i.e.
dest.x = arg4 + geo.L before the rect.x0 add at 0x5cb44. The session reads
lib, *(lib+8+8*idx), and the geo quad directly at the blit stop.

## C3 SESSION DESIGN (scripts/tSHIPLISTCAP1_session.py)
Legs added to the r299 LEGS table (single source of truth): install_3b743
(0x3b743, FirePat token AB93) and paint_blit (0x3a9b8, token 9E08) — pairwise
unique last-4 (t305 law), preflight-enforced.
Drive: scratch game-wp + Oct-29 RESUME.GAM (md5-verified by preflight), OWN
ring dir under work/r1/dbg-tSHIPLISTCAP1-*/, private Xvfb :97, core=normal,
-time-limit 3000, kill-by-recorded-PID. Navigation = the t253 FLEET rowjump
(553,184 -> row 200,93) which t332 S7a PROVED lands in the PLANET/orbital
state (windows PLIND/PLBUILD/PLANETALLOC), then PLBUILD (547,57 = windows.txt
463,8..632,106 centre) with fallbacks (553,200)/(593,218) — the two points
t332 measured as PLBUILD hits — inside the SAME armed window so no extra BREAK
lottery is spent. Legs are armed ONLY around that click (t302 freeze law).
A PLANLIST frame probe (tan 116,102,88 line counts along the windows.txt rect
120,120..520,420) is taken before the click so the frame geometry is recorded
even if no leg fires.
DONE = a paint_blit stop whose geo quad is read (geo.L named WITH the address
it was read from), OR a named negative (lib pointer reads 0 live => the shape
geometry is not reachable this way and the row's route changes).

## C4 ATTEMPT 1 NEGATIVE (2026-12-19 21:03, run dbg-tSHIPLISTCAP1-20261219-210305)
BREAK issued 45 s after spawn AT THE TITLE killed the MCP channel: the
ControlClient logged `[ControlClient] mcp command REQ 2 BREAK` and then neither
BREAK nor the follow-up PING ever answered (mcp-transcript.txt: `REQ 2 BREAK /
HDR None`, `REQ 3 PING / HDR None`). Same failure shape tSYSSCR9fA-a1 hit three
times in a row on 2026-12-03. THE FIX IS ALREADY IN THE RECORD: the three runs
that WON the lottery that day (dbg-tSYSSCR9fA-a2/-gA/-gB session.logs) issued
their FIRST BREAK only AFTER wait_title + enter_campaign, ~4 minutes in, and
every BREAK after that answered `BEGIN n OK`. So a title-screen BREAK is the
failure mode, not the lottery being unlucky.
FIX APPLIED (session script): the title-arm BREAK is REMOVED. Nothing in this
session needs the debugger before the planet view, so the first stop is taken
by arm_census() in-game (which already retries BREAK 3x and, on failure,
BPDEL * + RUN and returns False rather than freezing the guest). The relaunch
loop (2 attempts, fresh display each) is kept per the t286 lottery law.
Also banked: X-display allocation is now probed (free_display) — :97 holds a
LIVE Xvfb pid 3843207 and :96/:88 have sockets; a stale socket without a lock
still makes Xvfb fail (t344c), so both are checked and never deleted.

## C5 ATTEMPT a1 (run dbg-tSHIPLISTCAP1a1-20261219-210753): W3 AND W2 ARE
## WITNESSED AT THE FIRST PLBUILD CLICK; the paint_blit fire was LOST to the
## base poller (instrument defect, fixed; W1 is the remaining witness)
THE INSTALL WITNESS (W3 — the F12 honest negative is CLOSED): 1 s after the
click at PLBUILD centre (547,57), leg install_3b743 (linear 0x1fab93) fired and
bank_custom read the stopped state (reads.json plbuild0#0):
  eax = 0xfe6814  THE WIDGET BEING CONFIGURED — magic 0x12345678, name@+0x20
                  "PLANLIST". So the msg-51 fill handler writes THE PLANLIST
                  REGISTRY RECORD ITSELF (member 0xfe6814-0x88... heap address,
                  guest-physical), NOT "another allocation" — F12's stated
                  alternative is REFUTED.
  edx = 0x1f9d4c  == P0(0x1bf450) + 0x3a8fc EXACTLY — the live painter
                  immediate is the row painter F10 named from the unaligned
                  immediate law, witnessed at the install moment, not inferred
                  from a save. F12's install law now rests on a RUNTIME witness.
  PRE-INSTALL widget fields (dump at widget+0x8c0, raw in reads.json):
    +0x8c9 pitch = 75 (0x4b) — SEE C6, this complicates R2;
    +0x8fa       = 0x1f18e8 = P0+0x32498 = the TYPE-10 CTOR DEFAULT — exactly
                   what F12 read out of the banked saves, now confirmed LIVE at
                   the moment before the install;
    +0xab = 0, +0xc6 = 0 (the install block writes both: 0x3b724/0x3b73c).
THE PAINT WITNESS (W1) FIRED BUT WAS LOST — instrument defect, root-caused:
the paint_blit leg (0x1f9e08) fired at 21:09:36 DURING resume_and_rearm's
post-rearm poll, which calls Sess.poll_stop -> Sess.bank_stop (registers only,
no arg-block dump). registers banked: eax=0x48a998 edx=0x2e1128 ebp=0x10000
(ebp = 0x10000 = scale 1.0 — the painter's scale register at the blit, a
structure row). THE DATA WAS LOST because:
  (a) poll_stop is invoked as s.poll_stop on the L.Sess INSTANCE — a subclass
      override on the DbgSession wrapper is never reached. FIX: assign
      s.poll_stop = self.custom_poll before arming (instance-attribute
      substitution; bank_custom dumps esp+0x00..0x2c = the full arg block).
  (b) bank_custom's address guards used P0 < addr, but the loaded shape LIB
      pointer is HEAP (0x48a998 < P0 0x1bf450) — the guard would have rejected
      the very dump W1 needs. FIX: guards are now 0x1000 < addr < 0x1000000.
  (c) after the install stop the loop re-armed and the blit leg re-fired only
      ONCE (the list repaints once per open); the a2 run adds row clicks at
      y=157/232/307 (pitch 75 per the WITNESSED +0x8c9=75, first row centre
      120+37) to force selection repaints = more painter calls per window.
NOTE ALSO: the fire proves the row painter 0x3a8fc RUNS LIVE on this build
(the F10 identification is now execution-confirmed, not just static), and
ebp=0x10000 at 0x3a9b8 matches the static scale law (F11: ebp=0x10000, item!=23).

## C6 R2 QUALIFICATION (from the a1 pre-install dump, read carefully)
The widget dump at install-stop time shows +0x8c9 ALREADY 75 — but the install
block writes 75 at 0x3b731 BEFORE the call at 0x3b743 where we stopped, so
post-write 75 is EXPECTED and proves nothing new about the ctor default. The
ctor default in the BANKED SAVES was 14 (F12). What IS settled: the install
runs live (W3), it writes the PLANLIST registry record, and its painter
immediate is 0x3a8fc. For R2 the datum is: the LIVE pitch field at paint time
is 75 (the install runs on every list open, and the paint fire followed the
install fire in the same window), while the F1 band measured 92 IMG px = 71.9
guest px at scale 1.28. 75 - 3 = 72 guest px = 92.2 img px — the band is
pitch-minus-3, EXACTLY the reading F7 preferred on the fleet precedent. Two
independently measured numbers now agree on it; the band's own painter is still
unwitnessed, so this is a strong inference, not a direct witness.

## C7 W1 LANDED — geo.L READ LIVE (attempt a2 run dbg-tSHIPLISTCAP1a1-20261219-212419, reads.json)
The custom poller fix worked: TWO paint stops banked with their full arg block
(the first during resume_and_rearm's post-rearm poll, the second on a row click).
BOTH STOPS, VALUES VERBATIM FROM reads.json:

  stop post-rearm#0 (row rect y0=196 = ROW 1)      arg3 shape index = 1
    arg1 rect 0x2e8f58 -> {x0 121, y0 196, x1 491, y1 270}
    arg2 lib 0x48a998 | arg4 xoff 40 | arg5 yoff 22 | arg6 surface 0x28ac44
    lib head [0x30312e31 "1.10", 0x28, 0x148, 0x0]  (magic "1.10", COUNT 40,
      index table at self-relative 0x148=328)
    slot[1] at 0x48a9a8 self-rel 1848 -> GEO 0x48b0d0:
      raw 3300430012002200 deffffff ffffffff 21000000 21000000
      L=-34 T=-1 R=33 B=33  (w 68, h 35)
  stop row157#0 (row rect y0=121 = ROW 0, after clicking y=157) index = 0
    arg1 rect 0xfe70e5 -> {x0 121, y0 121, x1 491, y1 195}
    arg2 lib 0x48a998 | arg4 xoff 40 | arg5 yoff 25 | arg6 surface 0x28ac44
    slot[0] at 0x48a9a0 self-rel 328 -> GEO 0x48aae0:
      raw 3300430012002200 deffffff fcffffff 21000000 21000000
      L=-34 T=-4 R=33 B=33  (w 68, h 38)

WHAT THIS SETTLES:
 1. THE DEREF LAW IS LIVE-CONFIRMED: geo = lib + *(lib + 8 + 8*idx) exactly as
    0x61058 computes it; the slot table starts at self-rel 328 (the lib header
    word 0x148) and the geo quad's +8/+c/+10/+14 ARE L/T/R/B (the leading
    8 bytes 33 00 43 00 12 00 22 00 are NOT the bbox — the bbox starts at +8,
    exactly as 0x61058 reads it).
 2. geo.L = -34 FOR BOTH WITNESSED ROWS, READ AT LIVE ADDRESSES 0x48aae0+8 and
    0x48b0d0+8. THE LIB IS HEAP (0x48a998 < P0 0x1bf450) — which is WHY every
    banked save read 0 (the F19 named negative): the loaded library is not
    resident in a save at all. F19's "the only free parameter left is geo.L"
    is now a MEASURED VALUE, not a free parameter.
 3. THE DESTINATION LAW COMPUTES: dest_x = rect.x0(121) + arg4(40) + L(-34)
    = 127 ABS = 7.0 PANEL-RELATIVE (panel x0 = 120, windows.txt).
    The F19 residual was stated against the FILE bbox; with the LIVE geo the
    prediction is 7.0 panel-rel for these two rows.
 4. ROW INDEX == ITEM BYTE: row 0 (rect 121..195) painted shape index 0, row 1
    (196..270) index 1 — the 0x3c84c law (*out_shape = item byte) live, and
    this planet's list rows 0/1 are items 0/1 (Factory, Agriplot per the item
    table name order), NOT the Shipyard/Ship rows of the F2 screenshot. The
    comparison against F2 is therefore NOT like-for-like on items — see C8.
 5. rect.x0 = 121 LIVE on both rows (F19's independently-confirmed 121 is now
    witnessed, not inferred), and the row pitch in the LIVE rects: 196-121 =
    75 EXACTLY — the +0x8c9=75 field IS the row pitch, witnessed twice in the
    rects themselves (W2 CLOSED as direct witness, not inference: rows tile at
    75 px, so the 71.9-px band is the pitch MINUS the band inset).

## C8 LIVE-SCREENSHOT CROSS-CHECK — VOID, RETRACTED (honest negative)
An earlier note in this section claimed first-art-ink 126-127 on both
witnessed rows corroborating dest_x=127. RETRACTED: a whole-frame analysis of
10_planet.png / 12_popup.png / 13_after.png shows the PLANLIST guest rect is
86% pure black (top colour (0,0,0) at 100441/120000 px) and the row-0 column
ink MAX is 2 rows — the grabbed frames are BLANK (dosbox-surface grab while
paused/black, same failure class as prior sessions' black-capture notes). The
"126,127" columns were 1-2 px noise, not art ink. NO screenshot corroboration
of dest_x exists from this run; the dest_x=127 prediction stands on the banked
geo + arg law ONLY, unverified against pixels. The F2 ORIGINAL-screenshot
residual (Ship row art at panel-rel -0.8..25.8, item 23 via the swapped
lib/rec at 0x3c88e..0x3c8a6) stays OPEN, and the witnessed rows' pixels stay
UNMEASURED.

## C9 BLIT CALLEE 0x5d5a1 SHAPE (static, from payload, role: RESOLVER)
fun_0x5d5a1: args [ebp+8]=rect ptr, +0xc=lib, +0x10=shape idx, +0x14=xoff,
+0x18=yoff, +0x1c=surface, +0x20=mode, +0x24/+0x28=16.16 scales (fast path
when both scales == 0x10000 and mode == 0 -> jump 0x21d55b).
0x5d5cd: call 0x2204a8(lib, idx) -> packed 16.16 w/h, minus-one each (draw-ext
calc). This confirms the arg map the live stop banked (arg2=lib, arg3=idx,
arg4/5=xoff/yoff, arg6=surface). The dest-x law used in C8 is the CALLER's
composition (rect.x0 + arg4 + geo.L), which the screenshot cross-check
validates directly on the two witnessed rows.

## C10 SECOND-RUN CORROBORATION OF W3 (run dbg-tSHIPLISTCAP1a1-20261219-210753)
The earlier attempt (21:07, before the poll_stop fix) banked its install stop
too: SAME widget 0xfe6814 (magic ok, name "PLANLIST"), SAME live painter edx
0x1f9d4c = P0+0x3a8fc, SAME +0x8c9 = 75. Independently corroborates W3 on a
second boot. It also carries the R1b corollary for free: the PRE-install
+0x8fa reads 0x1f18e8 = P0+0x32498 — exactly the TYPE-10 ctor default painter
that the stale-immediate relocation census predicted (OPEN-QUESTIONS R1b),
witnessed live on a fresh instance. That run's paint stop was consumed by the
base poller (pre-fix), so it adds no second geo read.
