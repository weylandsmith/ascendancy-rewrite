# tP9-Q10-FLEETLIST — dbg-rig BP session: fleet-list msg intake + the ds:0x9f100 live read

STATUS: RUNNING (session script scripts/tP9Q10_session.py, relaunch wrapper
scripts/tP9Q10_relaunch.sh). Task from STATE.md NEXT ACTION 2026-12-22.

## PRE-FLIGHT (verified this iteration, offline)
- No new sitting outranks the assignment: live-timeline.jsonl last 300 MB =
  13273 rows, turn STATIC 1086 (wall 10:18:04 -> 04:12:46). No re-run of
  r1_t85g_sitting.py needed.
- Static legs re-verified against work/ascend_payload.bin THIS iteration
  (capstone, revenv):
  * 0x33356 `cmp dword [0x9f100],0` — sole referrer (linear sweep re-run,
    flowmap-fleetlist F0 method reproduced: exactly 1 hit in [0x14bb0,0x82bb0)).
    Runtime notation: operand is absolute linear 0x2e1100 (= DS_BASE 0x242000
    + 0x9f100); tNOTATION1_field.py 0x9f100 re-run this iteration: runtime
    sites=1, STORES=0, u32 value 0x0 in 20/20 playcap saves.
  * 0x33374 `mov ebx,0x1c01` / 0x3338b `mov ebx,0x1c02` — the two-selector
    arms confirmed verbatim; both converge on 0x33397 `mov eax,0x7a35c` +
    `call 0x56ca4` (targeted post).
  * fn_0x56ca4 at 0x56cda (dispatch `call [esi+8]`): edi = POSTED msg id
    (0x1c01/0x1c02), ebx = hover row (fn_0x33320 0x33382 sar 0x10), eax =
    target window record, ecx = [esp+0xc] = the ORIGINAL msg id (pushed
    0x33385/0x33393) — one register set names the whole chain (t317 S3 law).
  * Pump posters: 0x54ac5 (edx=4 OR 0xc — the 0xc leg 0x54a9a..0x54aae sets
    edx=0xc then jmp 0x54ac5), 0x54b36 (edx=5).
  * STATSHIPLST entry 0x32664: eax=win rec, edi=msg id, ebp=X, ebx=Y
    (0x32667-0x3266d mov chain, verified this iteration).
  * msg-0xc in-rect gate 0x3275c `cmp byte [esi+0x4f],0x30` — fires ONLY for
    msg 0xc inside the list rect; [w+0x4f] value at the stop settles R9's
    UNKNOWN cell live (t317 S8 static: only store is 0 at 0x30bdb).
- fn_0x33320 entry leg 0x33320: eax=win rec, edx=X, ecx=msg id (caller
  0x32771: movsx ecx,di; mov edx,ebp). Distinguishes "reached fn, gate
  rejected" (0x33340 X-strip / 0x3334d hover==-1) from "never reached".

## LEG SET (file offsets; linear = P0+off, P0 = B-0x88 = 0x1bf450 at
## EXPECT_BASE 0x1bf4d8 — abort if ring base mismatches)
q10_p4c   0x54ac5  pump broadcast msg 4/0xc (edx = the msg id)
q10_p5    0x54b36  pump broadcast msg 5 (edx==5)
q10_lst   0x32664  STATSHIPLST handler entry (edi=msg id word, eax=win rec
                   magic 0x12345678 + name@+0x20)
q10_c4f   0x3275c  msg-0xc in-rect gate (dump [esi+0x4c] 4B; byte+3 = [w+0x4f])
q10_33320 0x33320  fn_0x33320 entry (edx=X, ecx=msg id)
q10_sel   0x33356  THE selector cmp — at the stop MEMDUMPBIN 8B at 0x2e1100
                   (live ds:0x9f100), ecx=hover row, di=msg id
q10_post  0x56cda  dispatch call site (edi=0x1c01/0x1c02/8/1..., ebx=hover
                   row, eax=target win rec -> dump 48B head for name)

## INPUT WINDOWS (cold-leg protocol per tRIG-1 runbook A.6; arm AFTER load;
## click choreography runs LEG-FREE between arms — t302 law)
W0 baseline 30 s no input (attribution: background msg-8/1 traffic through
   fn_0x56ca4 names itself by edi).
W1 xsend `warp` to a fleet row body (200,93) — expect msg 8 intake
   (q10_lst edi=8; q10_post edi=8 targeted; NO q10_sel — msg 8 takes the
   hover road 0x32720, not fn_0x33320).
W2 left clickdn/clickup on row body — expect p4c(edx=4), lst(4), 33320,
   sel(di=4, selector read), post(edi=0x1c01, ecx=4).
W3 right click3 on row body — expect p5(edx=5), lst(5), sel(di=5),
   post(edi=0x1c01, ecx=5). (msg 5 = right PRESS EDGE, tMSG45GESTURE F3.)
W4 shift held (xsend keyup Shift_L = press-only) + left click, then release
   shift — expect p4c(edx=0xc) IF the shift latch fires; lst(0xc); q10_c4f
   fires with the live [w+0x4f] byte (0x30 => emit road, else generic
   handler 0x336b4 = R9 DEAD confirmed live); NO post for 0xc unless 0x30.
Between windows: disarm_run, close_eventwin, back-to-map (STATUS rail
553,145), re-open FLEET (rail 553,184), fleet_open() rail-pixel verify.
Row click NAVIGATES (kind dispatch SET-STATE 16/17, flowmap R4) — that is
expected fallout on the scratch rig, not a failure.

## RIG (tRIG-1 runbook A, scripts/tRIG1_session.py --phase A is the clone
parent): dosbox-x-dbg on work/r1/game-wp (RESUME.GAM = Oct-29 5b382afb, the
launch() copy law), private Xvfb :97, MCP out-dial port 55993, core=normal,
TL 1200. BREAK lottery at title, RUN, Return-to-Current-Game (318,333),
drain popups, ring base B MUST == 0x1bf4d8 before arming. Cold-leg: on fire
read regs WHILE STOPPED, BPDEL *, re-arm all, RUN. One-shot ds:0x9f100 read
taken at the arm-time stop BEFORE the first RUN.

## COLD-LEG CADENCE (tRIG-1 honest note): idle fires are RARE (cos_hdlr 1 in
240 s idle). These legs fire on INPUT, not the pump, so each window carries
its own click; storm cap 5 banked stops per window (each bank ~20-40 s of MCP
round-trips). Whole-log pty census counts every fire regardless.

## MEASURED WITNESSES

### Attempt-2 partial (run work/r1/tP9Q10-20261222-053920, pre-fix script)
- The rig path WORKS end-to-end to an armed cold-leg stop: campaign entered
  via Return-to-Current-Game, ring base B=0x1bf4d8 verified == EXPECT_BASE,
  all 7 legs armed (BPLIST 7 entries), cold-leg bank + re-arm + RUN cycle
  proven: STOP leg=q10_post eip=P0+0x56cda POST id=0x3b tgt='COSMOSWnd'
  (the 0x3b pump message through fn_0x56ca4 — a POSITIVE CONTROL that the
  dispatch-site leg fires and the win-rec magic/name read works).
- DRIVE BUG FOUND AND FIXED (attempt 2, screenshots 04 vs 08): the campaign
  enters at the MAP; (553,145) is the PLANETS rail row (windows.txt TEXTITEM
  'Planets'), NOT a STATUS no-op — the old to_fleet clicked it first,
  navigated to the planet surface (no rail there), and every FLEET-rail click
  after that was dead. Fixed: to_map() ladder (Escape only when NOT on map
  and NOT title — tFLEETROW2 D2 eject law) then SHIPS rail (553,184) only.
- BREAK lottery coin: attempts 1,3,4 lost it ('channel dead (no PONG)' after
  BREAK#0 hdr=None — the known lethal variant, relaunch per t286 law 2);
  attempt 2 won. Loop relaunched attempts 5-10 with the fixed drive.

### Attempt M-run 20261222-065713 (fixed display :99 + diff detector) — LIVE
### MSG INTAKE WITNESSED (cold-leg register banks, all legs armed BPLIST 7):
- W0 baseline: q10_post 0x56cda edi=0x3b tgt='COSMOSWnd' (pump tick through
  the targeted-post fn — positive control that the leg+name read work).
- W1 warp-hover x 183<->217 y=93: q10_post edi=8 ebx=0xb7/0xd9 (X) ecx=0x5d
  (Y) tgt='STATSHIPLST' x3 + q10_lst 0x32664 msg=8 x2. THE msg-8 HOVER ROAD
  (flowmap R1) CONFIRMED LIVE: warp moves -> fn_0x56ca4 TARGETED post of 8 to
  the STATSHIPLST record 0xfe7ac0, whose magic+name read names it verbatim.
- W2 clickdn row body: q10_p4c 0x54ac5 edx=0x4 (THE msg-4 POSTER, pump) and
  q10_lst 0x32664 edx=0x4 (arrival at the STATSHIPLST handler). NOTE edi at
  the ENTRY stop is caller garbage (0x2bc35c) — the entry does mov edi,edx
  AFTER the BP byte; msg_word now reads EDX (fixed this iteration).
- W3 click3 row body: q10_p5 0x54b36 edx=0x5 + q10_lst edx=5 — THE msg-5
  RIGHT-PRESS-EDGE POSTER CONFIRMED LIVE (flowmap R5 trigger half).
- W4 shift+click: q10_post edi=6 then edi=7 (LEAVE/ENTER from the shift key
  chord moving the cursor out) — NO msg 0xc poster fired.
- STILL UNFIRED: q10_33320 (fn_0x33320 entry) and q10_sel (0x33356) — msg 4/5
  reached the STATSHIPLST ENTRY but the chain did not reach fn_0x33320; and
  q10_c4f never fired (msg 0xc never posted: the shift chord produced msg 6/7
  instead — the latch [core+0x24da4] road 0x549de/0x54a3f never took the 0xc
  branch for a synthetic Shift_L chord).
- NEXT FIX IN FLIGHT: (a) read ds:0x9f100 (linear 0x2e1100) at the ARM-TIME
  stop (MEMDUMPBIN before RUN) — the one-shot live read does NOT require the
  leg to fire; (b) dump the STATSHIPLST rect [w+8..w+0x14] at q10_lst stops
  to name why the 0x32730 in-rect test rejected the (200,93) click.

### Attempt-5..10 root cause (run work/r1/tP9Q10-20261222-062120): STALE
### Xvfb :97 HIJACKED THE SESSION — LAW: check /tmp/.X11-unix/X<disp> BEFORE
### launch (guard added to tP9Q10_session.py main). xvfb.out said 'server
### already running' — a Dec-12 640x480 Xvfb :97 pre-empted ours; the game
### ran on the stale server and every grab() was 640x480, so the (80,100)
### canvas-crop law and every pixel detector were blind. THE CLICKS THEMSELVES
### WORKED: raw screenshot _raw_25_tf_b shows the vendor FLEET WINDOW OPEN
### (ship rows Sparrowhawk/Crespor/Erchamion/Ignatz, 'Chamacbies (14 Ships,
### 13 more allowed)') — the rails=0 verdict was a DETECTOR false-negative:
### fleet_open()'s t253 blue bands x606-635 are the PORT's window geometry;
### the VENDOR fleet window's blue scrollbar column is x~278-290 (measured on
### the raw grab, >270 blue px/column). Detector replaced with the r299
### diff-vs-map-baseline law (measured 86348 on the true positive vs the
### 30000 threshold). Relaunched on :99 (verified free) attempts 11-16.



## tP9Q10 iteration 2026-12-22 (late) — INTAKE LEGS WITNESSED; selector gate
## located statically. Run work/r1/tP9Q10-20261222-070739 (display :99, diff
## detector, 20 stops / 7 legs armed):
- WITNESSED LIVE (cold-leg register banks):
  * msg 8 hover: q10_post 0x56cda edi=0x8 tgt='STATSHIPLST' (W1 warp moves),
    and q10_lst 0x32664 msg_word=0x8 esi=0x247c70 (= STATSHIPLST window rec,
    ret0=0x56cdd) — the hover chain POST->handler is fully witnessed.
  * msg 4: q10_p4c 0x54ac5 edx=0x4 (W2 clickdn hold, left button).
  * msg 5: q10_p5  0x54b36 edx=0x5 (W3 click3 right press).
  * msg 0xc: q10_p4c 0x54ac5 edx=0xc (W4 shift+left) — the shift-latch leg.
  * W0 positive control: POST id=0x3b tgt='COSMOSWnd'.
- NOT fired: q10_sel 0x33356 (ds:0x9f100 selector cmp).
- STATIC CAUSE (payload disasm this iteration, scripts/_tmp_q10_dis2.py):
  0x32664 handler dispatch (msg in DX, window in EAX):
    msg<8 -> 0x328da: cmp dx,4; jb 0x3292b; cmp dx,5; jbe 0x32730  [msg 4/5
    -> in-rect]; cmp dx,6; jbe 0x326d6 (6/7 = kill/cursor path);
    else posts 0x1c08-ish via 0x5669c + call 0x33058.
    msg==8 -> 0x32720 -> call 0x33058 (hover handler) -> ret.
  0x32730 in-rect: y vs [w+8]/[w+0x10], x vs [w+0xc]/[w+0x14]; pass ->
    0x32757 cmp edx,0xc; jne 0x32771 -> call 0x33320 (msg!=0xc);
    msg==0xc -> 0x3275c cmp byte [w+0x4f],0x30; je skip; else call 0x336b4.
  0x33320 (THE SELECTOR GATE CHAIN):
    0x33331 edx=[w+0x10]-[w+0xbf]; cmp edx,ecx(ecx=msg param); jbe 0x333b4
    0x33344 ecx=[w+0x8cd] sar 16  (HIGH WORD = hover row, F1 law)
    0x3334d cmp ecx,-1; je 0x3344f          <-- SKIP if hover row == -1
    0x33356 cmp dword [0x9f100],0           <-- THE SELECTOR
    0x3335d jne 0x3338b: ==0 -> ebx=0x1c01 (+[w+0x57]>>16==-1 guard ->
      call 0x4fb30 with eax=0x78638 first); !=0 -> ebx=0x1c02;
      both then eax=0x7a35c (COSMOSWnd), call 0x56ca4 POSTS ebx to COSMOSWnd.
  SEMANTICS [verified static]: ds:0x9f100 selects msg 0x1c01 (zero) vs
  0x1c02 (nonzero) posted to COSMOSWnd on a row click — the two fleet-list
  click messages. TRIGGER chain: msg4/5 -> in-rect -> 0x33320 -> hover-row
  != -1 -> selector cmp. PREDICATE = 0x3334d (hover row) + 0x33356.
- WHY IT DIDN'T FIRE: hover row [w+0x8cd]>>16 was -1 at click time — our
  click point ROW_BODY=(200,93) is in the WINDOW (msg 8 posts to
  STATSHIPLST at that point) but apparently NOT on a ship ROW (header band).
  Msg 8 hover only sets the hover row when the y lands inside the row band
  (0x33058 is the hover handler; the row word is its product).
- FIX for next attempt: (a) one-shot MEMDUMPBIN of ds:0x9f100 (linear
  0x2E1100) at ANY banked stop — the live selector value does NOT require
  the leg to fire; bank_cold now dumps it on the first stop of every window.
  (b) move ROW_BODY y 93 -> 140 (first ship row per the 062120 raw grab:
  rows begin below the 'Chamacbies (14 Ships...)' header band) and W2 pulse
  warps to the row FIRST (msg 8 sets hover row) then clickdn at the SAME
  point so msg 4 arrives with hover-row != -1.
- STOPS ANOMALY (honest note): W2#4/W3#3/W4#3 q10_lst stops show
  msg_word=0xc35c with esi=0x1 ret0=0x56c77 — a non-window eax=1 call into
  0x32664 from dispatcher call-site 0x56c77 (different from the 0x56cda post
  road). Uninterpreted; NOT the STATSHIPLST record. The msg-4/5/0xc witnesses
  stand on q10_p4c/q10_p5 (edx at 0x54ac5/0x54b36), not on these stops.

## tP9Q10 iteration 2026-12-22 (run 082202, attempt M3) — LIVE ds:0x9f100 READ
## + THE SELECTOR CHAIN BREAK NAMED. 20 stops, run dir
## work/r1/tP9Q10-20261222-082202 (display :99, 6 legs armed):
- LIVE SELECTOR READ (one-shot MEMDUMPBIN linear 0x2E1100 at EVERY banked
  stop; raw files MEM_*_SELANY_002E1100.BIN): value 0x00000000 through W0
  baseline, W1 hover, W2 left-hold, W3 right-press; value 0xFFFFFFFF from the
  FIRST W4 (shift+left) stop to the last. THE SELECTOR HAS A LIVE WRITER —
  t316's "zero writers in the code image" census is REFUTED for the dynamic
  value (writer not in the static payload image, or census miss). Correlation
  window: between last W3 stop (sel=0) and first W4 stop (sel=-1) the only
  inputs were W3 right-click pulses and W4's Shift_L keyups + shift-clicks.
  Candidate writers: shift-latch path or msg-5 handler. NOT yet attributed to
  an address — next probe: BP writer watch is impossible (no HW watchpoints
  over MCP?), so discriminate by window order: press-shift-only window, then
  right-click-only window, reading sel between pulses.
- RECT WITNESSED at q10_lst stops (window rec now read from EAX — the entry
  does `mov esi,eax` THREE BYTES AFTER the BP, earlier esi reads were caller
  garbage): STATSHIPLST rect +08=7 +0c=46 +10=632 +14=472 — matches
  windows.txt x 7..632 y 46..472 EXACTLY at runtime.
- THE CHAIN BREAK (why q10_emit 0x32771 / q10_sel 0x33356 never fire):
  msg 4/5/0xc ENTER 0x32664 with eax=STATSHIPLST, edx=4/5/0xc, ebx=200 (X,
  matches the click x), ecx=1 (Y!). The in-rect 0x32742 tests ebx(=entry ecx)
  against [w+0xc]=46..[w+0x14]=472: Y=1 < 46 -> REJECT -> 0x32947 ret. The
  0x33320 selector chain is NEVER ENTERED. msg 8 hover (delivered via
  0x56cdd) carries ebx=200 ecx=93 — CORRECT canvas y. Button msgs arrive via
  call-site 0x56c77 with Y=1 CONSTANT (all three button msgs, both runs).
  NEXT PROBE: disasm dispatcher 0x56c40..0x56c90 — where does the button-msg
  Y come from (different latch than hover's?) and is (ebx,ecx)=(X,Y) or
  (X,button-state) at 0x56c77. If the vendor's own click Y comes from a latch
  our xsend clickdn never updates, the fix is a warp BEFORE clickdn.
- Selector-gate static chain (confirmed this iteration, _tmp_q10_dis2.py):
  0x32771->0x33320: 0x33340 cmp (x1-[w+0xbf]) vs X, jbe skip; 0x3334d hover
  word [w+0x8cf] == -1 skip; 0x33356 cmp ds:0x9f100,0 -> 0 -> post 0x1c01,
  !=0 -> post 0x1c02 to COSMOSWnd via 0x56ca4. NOTE 0x33340 compares X vs
  x1-[w+0xbf] (ecx at 0x33320 entry is the SAVED msg id per 0x3332f `mov
  edi,ecx`... RECHECK: 0x33328 saves edx=X to [esp+4], 0x3332f edi=ecx=msg,
  0x3333a reloads ecx=X; so cmp is (x1-[w+bf]) vs X — a right-edge split).
- NEW WITNESS: msg 0x0e POSTED (W4#4 q10_post edi=0xe) during shift+left —
  a message id not previously witnessed on this surface.
- W2#0 stop leg=None eip=0x690c8 — unrelated BP hit (stale arm?), harmless.

## STATIC CLOSURE of the Q10 premise (same run, capstone over
## work/ascend_payload.bin, 0x8cc83 bytes, full linear sweep):
- BYTE-EXACT referrer census for disp32 0x9f100 (b'\x00\xf1\x09\x00'):
  exactly TWO hits — 0x33358 (inside the cmp at 0x33356, the known reader)
  and 0x415f (inside non-code data; disassembly there is garbage: `adc byte
  ptr [eax-0xefffdf9],ch`). 0x9f104: zero hits. CONFIRMS t316: the static
  image has ZERO direct writers of ds:0x9f100. Yet the LIVE value flipped
  0 -> 0xFFFFFFFF during run 082202 (W3->W4 boundary) — the writer is
  INDIRECT (a pointer/offset table, not a disp32) or data-initialised.
- DISPATCH SATURATION (0x32664 entry, msg in DX — disasm 0x3266f..0x328e4):
  msg<8: 0->0x326d6(kill/cursor path), 1->0x326b8, 4|5->0x32730 in-rect,
  6|7->0x326d6; msg==8/9->0x32720 (0x33058 hover); 0xa..0x190 -> 0x328be;
  msg==0xc reaches 0x32730 in-rect -> 0x32757 cmp edx,0xc -> 0x3275c
  [w+0x4f]==0x30 test -> call 0x336b4. THE 0x33320 SELECTOR CHAIN IS
  REACHED ONLY VIA 0x32771, which requires an IN-RECT msg OUTSIDE {4,5,6,7}
  AND < 0x191 and != 0xc — i.e. msg ids 0xa..0xbb etc. msgs 4/5/0xc can
  NEVER reach the selector. Q10's premise "a row click reaches 0x33356" is
  REFUTED for the click msgs; the row-click effect of msg 0xc is 0x336b4.
- LIVE CORROBORATION (run 082202 q10_witness.json): button msgs 4/5/0xc
  enter 0x32664 with eax=STATSHIPLST (win_name decodes clean), edx=msg,
  ebx=200 (click X) and ecx=1 — Y=1 CONSTANT. Runtime rect +08=7 +0c=46
  +10=632 +14=472 (windows.txt exact). In-rect 0x32742 tests entry-ebx
  (=1 here) against [w+0xc]=46: 1 < 46 -> REJECT at 0x32947 on every button
  msg regardless of the click point. Dispatcher 0x56c60..0x56c74 (the
  0x56c77 ret site) loads ebx=[esp], ecx=[esp+4] from the input pump —
  the pump hands button msgs a Y-word of 1, not the cursor y. So even msg
  4/5 in-rect entry is Y=1-rejected on STATSHIPLST; the REAL row-select
  road is NOT the in-rect 0x33320 chain. (Where the pump builds Y=1:
  0x56ba3 pump loop, [esp+4] — NOT yet traced; named residue.)
- NEW MSG WITNESS: 0x0e posted to STATSHIPLST (W4#4 q10_post edi=0xe)
  during shift+left — first sighting of msg 0xe on this surface.
- Selector-gate semantics restated [verified static]: 0x33320 compares
  (x1-[w+0xbf]) vs X (a right-edge split, NOT a row test), then hover word
  [w+0x8cd]>>16 == -1 skips, then ds:0x9f100==0 -> post 0x1c01 else 0x1c02
  to [w+0x63] slot (COSMOSWnd when 95). It is a ROAD SELECTOR for the
  high-msg in-rect road, not a click-mode flag — and its live value flipped
  to -1 under shift+left input, so it is dynamic.
