#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP9-Q10-FLEETLIST — dbg-rig BP session for the fleet-list msg intake and
the ONE-SHOT live read of ds:0x9f100 (the 0x1c01-vs-0x1c02 selector).

Task: docs/STATE.md NEXT ACTION tP9-Q10 (2026-12-22). Legs + windows:
docs/re/_wip_tP9Q10.md. Rig = tRIG1 phase A (docs/re/_wip_tRIG1.md runbook A,
cold-leg protocol tP9MUSICCYCLE3 F7: read registers WHILE STOPPED).

LEG SET (file offsets; linear = P0+off; every leg byte-verified against
work/ascend_payload.bin this iteration, see _wip_tP9Q10.md PRE-FLIGHT):
  q10_p4c   0x54ac5  pump broadcast msg 4/0xc (edx = msg id)
  q10_p5    0x54b36  pump broadcast msg 5
  q10_lst   0x32664  STATSHIPLST handler entry (edi = msg id word)
  q10_c4f   0x3275c  msg-0xc in-rect gate ([w+0x4f] live dump = R9 datum)
  q10_33320 0x33320  fn_0x33320 entry (edx=X, ecx=msg id)
  q10_sel   0x33356  THE selector cmp — live MEMDUMPBIN of ds:0x9f100
                     (linear 0x2e1100) at the fire + di/hover ecx
  q10_post  0x56cda  fn_0x56ca4 dispatch site (edi=posted id, ebx=hover row,
                     eax=target win rec -> magic+name)

WINDOWS (each: arm -> RUN -> input -> bank stops (cap) -> disarm leg-free):
  W0 baseline 30 s no input (attribution of background msg-8/1 traffic)
  W1 warp row body (200,93)                 -> expect msg 8 intake
  W2 click  row body                        -> msg 4 -> 0x1c01
  W3 click3 row body (right press edge)     -> msg 5 -> 0x1c01
  W4 Shift_L held + click row body          -> msg 0xc + [w+0x4f] datum
ONE-SHOT: at the first arm stop (pmode, pre-RUN) dump 8 B at 0x2e1100 and
cross-check the runtime bytes at P0+0x33356 against the notation law
(runtime disp32 == 0x2e1100 = DS_BASE 0x242000 + 0x9f100, NOT the image
notation 0x9f100 — tNOTATION-1).

SAFETY (tRIG-1 runbook): scratch game dir work/r1/game-wp only (launch()
re-seeds RESUME.GAM from the Oct-29 backup, md5-verified by the r299 main
law); private Xvfb; MCP out-dial on a private port; kill recorded PIDs only;
production ring never the savedir; ring base MUST == EXPECT_BASE before
arming.

Exit 0 = selector read landed AND >=1 click-leg witness. 1 = honest negative.
2 = harness error.

usage: tP9Q10_session.py [--disp 97] [--port 55993] [--tl 1200]
                         [--cap 5] [--windows W0,W1,W2,W3,W4]
"""
import argparse
import json
import os
import os.path as op
import signal
import time

import sys
ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL              # noqa: E402
import r299_leg_session as R299   # noqa: E402
import r293_move_session as R293  # noqa: E402

P0 = R299.P0
SELECTOR_LIN = 0x242000 + 0x9F100      # 0x2e1100 (runtime absolute, no H)
SEL_OFF = 0x33356
LEGS = {"q10_p4c": 0x54AC5, "q10_p5": 0x54B36, "q10_lst": 0x32664,
        # q10_c4f (0x3275c) and q10_33320 (0x33320) DROPPED after run
        # 20261222-065713: msg 4/5 REACHED the STATSHIPLST entry (edx=4/5
        # banked) but neither downstream leg ever fired across multiple
        # pulses with BPs armed. 0x33320 and 0x33356 share one 64-byte line,
        # and 0x3275c shares one with 0x32771 — dosbox software BPs are
        # per-code-cache-block; two arms in one block lose the second (t305
        # family hazard). One leg per line now; 0x32771 (emit-road entry,
        # msg!=0xc branch) discriminates "rect rejected" from "line lost".
        # [w+0x4f] (the msg-0xc gate datum) is read from the q10_lst WIDE
        # dump instead; msg-0xc posts are caught by q10_p4c (edx==0xc at the
        # 0x54ac5 convergence).
        "q10_emit": 0x32771, "q10_sel": SEL_OFF, "q10_post": 0x56CDA}
R299.LEGS.update(LEGS)
FLEET_RAIL = (553, 184)
STATUS_RAIL = (553, 145)
ROW_BODY = (200, 93)               # r299 FLEET_ROWS[0] x=200 row body


class Q10(R299.Sess):
    """Cold-leg variant: bank registers + leg-specific memory WHILE STOPPED,
    then BPDEL * -> re-arm -> RUN (never bank after RUN — F7 law)."""

    def bank_cold(self, tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {}
        for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                  "esp"):
            v = self.read_reg(r)
            regs[r] = v
            if v is None:
                self.log(f"STOP {tag}: EV {r} unanswered — partial bank")
                break
        rec["regs"] = {k: R299.hx(v) for k, v in regs.items()}
        eip = regs.get("eip")
        rec["leg"] = self.attribute(eip) if eip else None
        rec["eip_file_off"] = R299.hx(eip - P0) if eip and eip > P0 else None
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = self.dump_mem(esp, 16, f"{tag}_esp")
            if eb and len(eb) >= 12:
                import struct as st
                r0 = st.unpack_from("<I", eb, 0)[0]
                rec["ret0"] = R299.hx(r0)
                rec["ret0_file_off"] = (R299.hx((r0 & 0xFFFFFF) - P0)
                                        if P0 <= (r0 & 0xFFFFFF)
                                        < R299.CODE_END else None)
        leg = rec["leg"]
        esi = regs.get("esi")
        eax = regs.get("eax")
        # ONE-SHOT LIVE READ (tP9Q10): ds:0x9f100 selector dumped at EVERY
        # banked stop — the value does not require the 0x33356 leg to fire.
        try:
            sa = self.dump_mem(SELECTOR_LIN, 8, f"{tag}_selany")
            if sa and len(sa) >= 4:
                import struct as st
                rec["selector_u32_any"] = st.unpack_from("<I", sa, 0)[0]
                rec["selector_nb_any"] = st.unpack_from("<I", sa, 4)[0]
                self.log(f"STOP {tag} SEL-any ds:0x9f100="
                         f"{rec['selector_u32_any']:#x}")
        except Exception:
            pass
        if leg == "q10_sel":
            b = self.dump_mem(SELECTOR_LIN, 8, f"{tag}_sel")
            if b:
                import struct as st
                rec["selector_u32"] = st.unpack_from("<I", b, 0)[0]
                rec["selector_nb_u32"] = st.unpack_from("<I", b, 4)[0]
                self.log(f"STOP {tag} SEL ds:0x9f100 = "
                         f"{rec['selector_u32']:#x} nb="
                         f"{rec['selector_nb_u32']:#x}")
            # tNOTATION-1 cross-check AT THE LIVE FIRE: the runtime bytes at
            # P0+0x33356 must decode `cmp dword [0x2e1100],0` (DS_BASE
            # 0x242000 + 0x9f100), NOT the restored-image notation 0x9f100.
            rb = self.dump_mem(P0 + SEL_OFF, 7, f"{tag}_selbytes")
            if rb and len(rb) >= 7:
                import struct as st
                rec["sel_runtime_disp32"] = st.unpack_from("<I", rb, 3)[0]
                rec["sel_bytes"] = rb.hex(" ")
            if esi and P0 < esi < 0x10000000:
                # fn_0x33320 does `mov esi,eax` (win rec); [esi+0x8cd] dword
                # low word = scroll offset, high word = hover row (F1 law).
                b2 = self.dump_mem(esi + 0x8c8, 16, f"{tag}_win8c8")
                if b2 and len(b2) >= 0x10:
                    import struct as st
                    rec["w_8cd_raw"] = st.unpack_from("<I", b2, 5)[0]
        elif leg == "q10_emit":
            # 0x32771: in-rect PASSED, msg!=0xc branch; next call is 0x33320
            # (selector chain). Dump the three gates the selector sits
            # behind: rect pass (implied), 0x33342 (X vs [w+0x10]-[w+0xbf]),
            # 0x3334d (hover row [w+0x8cd]>>16 == -1 skips the selector).
            # ENTRY REGS at 0x32771: esi=win, edi=msg id (measured W2: entry
            # ebx=Xint ecx=Yint; 0x32771 passes edx=ebp=X, ecx=msg).
            rec["emit_msg"] = R299.hx(regs.get("edi") or 0)
            if esi and P0 < esi < 0x10000000:
                b = self.dump_mem(esi, 0xd4, f"{tag}_emitw")
                if b and len(b) >= 0xd4:
                    import struct as st
                    rec["emit_win"] = {
                        "+08_x0": st.unpack_from("<I", b, 0x08)[0],
                        "+0c_y0": st.unpack_from("<I", b, 0x0c)[0],
                        "+10_x1": st.unpack_from("<I", b, 0x10)[0],
                        "+14_y1": st.unpack_from("<I", b, 0x14)[0],
                        "+bf": st.unpack_from("<I", b, 0xbf)[0],
                        "+8cd": st.unpack_from("<I", b, 0xcd)[0]}
                    self.log(
                        f"STOP {tag} EMIT msg={rec['emit_msg']} "
                        f"x0={rec['emit_win']['+08_x0']} "
                        f"y0={rec['emit_win']['+0c_y0']} "
                        f"x1={rec['emit_win']['+10_x1']} "
                        f"bf={rec['emit_win']['+bf']} "
                        f"hover={rec['emit_win']['+8cd'] >> 16:#x} "
                        f"gate={rec['emit_win']['+10_x1'] - rec['emit_win']['+bf']}")
        elif leg == "q10_post":
            rec["posted_id"] = R299.hx(regs.get("edi") or 0)
            rec["hover_row"] = R299.hx(regs.get("ebx") or 0)
            if eax and P0 < eax < 0x10000000:
                head = self.dump_mem(eax, 48, f"{tag}_tgt")
                if head and len(head) >= 48:
                    rec["tgt_name"] = head[0x20:0x2c].split(b"\x00")[0] \
                        .decode("latin1", "replace")
            self.log(f"STOP {tag} POST id={rec['posted_id']} "
                     f"row={rec['hover_row']} tgt={rec.get('tgt_name')!r}")
        elif leg == "q10_lst":
            # AT THE ENTRY 0x32664 the msg id is in EDX (the entry code is
            # `mov edi,edx` — edi is caller garbage until it executes; W2#4
            # measured edi=0x2bc35c garbage vs edx=0x4 true). THE WINDOW REC
            # IS IN EAX, NOT ESI: `mov esi,eax` executes at 0x32667, three
            # bytes AFTER the entry BP fires, so esi is caller garbage at the
            # stop (measured W1#1: esi=0x247c70 decoded win_name 'H\x15\x1f'
            # — garbage). 0x32667 `mov esi,eax` / 0x3266b `mov ebp,ebx` /
            # 0x3266d `mov ebx,ecx` fix the handler's real registers.
            rec["msg_word"] = R299.hx((regs.get("edx") or 0) & 0xFFFF)
            rec["ebx"] = R299.hx(regs.get("ebx") or 0)
            rec["ecx"] = R299.hx(regs.get("ecx") or 0)
            win = eax  # the handler's window pointer arrives in EAX
            if win and P0 < win < 0x10000000:
                head = self.dump_mem(win, 48, f"{tag}_head")
                if head and len(head) >= 48:
                    import struct as st
                    rec["win_name"] = head[0x20:0x2c].split(b"\x00")[0] \
                        .decode("latin1", "replace")
                    # RUNTIME RECT: 0x32730..0x3274e tests ebp(=entry ebx)
                    # against [w+8],[w+0x10] and ebx(=entry ecx) against
                    # [w+0xc],[w+0x14].
                    rec["rect"] = {
                        "+08": st.unpack_from("<I", head, 8)[0],
                        "+0c": st.unpack_from("<I", head, 12)[0],
                        "+10": st.unpack_from("<I", head, 16)[0],
                        "+14": st.unpack_from("<I", head, 20)[0]}
        elif leg in ("q10_p4c", "q10_p5"):
            rec["msg_id"] = R299.hx(regs.get("edx") or 0)
            self.log(f"STOP {tag} {leg} edx={rec['msg_id']}")
        self.events.append(rec)
        with open(op.join(self.out, "q10_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        lines, ok, hdr = self.req("EXEC RUN", 20.0)
        return rec


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55993)
    ap.add_argument("--tl", type=int, default=1200)
    ap.add_argument("--cap", type=int, default=5)
    ap.add_argument("--windows", default="W0,W1,W2,W3,W4")
    args = ap.parse_args()
    for p, why in [(R299.DBG_BIN, "dbg bin"), (R293.SCRATCH, "scratch"),
                   (R299.R293.PAYLOAD, "payload"), (R299.R293.OCT29, "oct29")]:
        if not op.exists(p):
            print(f"HARNESS ERROR: missing {why} {p}")
            return 2
    if op.abspath(R293.SCRATCH).startswith(op.join(ROOT, "game") + op.sep):
        print("HARNESS ERROR: refusing to mount game/")
        return 2

    class A:
        disp = args.disp
        port = args.port
        tl = args.tl
        boot = 240
    s = Q10(A())
    s.out = op.join(ROOT, "work/r1",
                    f"tP9Q10-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(op.join(s.out, "save"), exist_ok=True)
    s.savedir = op.join(s.out, "save")
    s.logp = op.join(s.out, "session.log")
    s.dbl = op.join(s.out, "dosbox.out")
    s.ptylog = op.join(s.out, "mcp-pty.log")
    s.transcript = op.join(s.out, "mcp-transcript.txt")
    s.pty_off = 0
    s.events = []
    s.probes = []
    s.legs = list(LEGS)
    s.pay = open(R299.R293.PAYLOAD, "rb").read()
    s.log(f"tP9Q10 out={s.out} legs={s.legs}")
    # GUARD (tP9Q10 measured twice): (a) a LIVE Xvfb on the chosen display
    # makes our own Xvfb die ("server already running") while everything else
    # uses the stale server; (b) a DEAD socket left by a previous SIGKILLed
    # Xvfb also blocks ours — probe liveness and clean the stale pair
    # (socket + /tmp/.X<n>-lock) only when connect() is refused.
    n = str(args.disp).lstrip(":")
    sock, lockf = f"/tmp/.X11-unix/X{n}", f"/tmp/.X{n}-lock"
    if op.exists(sock):
        import socket as _s
        alive = True
        try:
            probe = _s.socket(_s.AF_UNIX)
            probe.connect(sock)
            probe.close()
        except OSError:
            alive = False
        if alive:
            print(f"HARNESS ERROR: display :{n} LIVE-already; pick a free one")
            return 2
        os.remove(sock)
        if op.exists(lockf):
            os.remove(lockf)
        s.log(f"cleared stale X display :{n} (socket refused connect)")
    s.launch()
    rc = 1
    summary = {"windows": {}, "selector": None, "notation": None}
    try:
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log("settling 45s before BREAK lottery")
        time.sleep(45)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost — relaunch")
            return 1
        s.req("EXEC RUN", 20.0)
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        time.sleep(30)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        if not rows:
            s.log("NEGATIVE: ring empty")
            return 1
        mem = s.read_mem(rows[-1]["path"])
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={R299.hx(B)} expect {R299.hx(R299.EXPECT_BASE)}")
        if B != R299.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — arm addresses invalid")
            return 1

        def arm():
            if not s.arm_census(s.legs):
                s.log("ARM FAILED")
                return False
            s.req("EXEC RUN", 20.0)
            time.sleep(0.5)
            return True

        def bank_window(tag, seconds, pulse=None, finish=None):
            """arm -> RUN -> pulse input on QUIET iterations only (t320 pulse
            law: never mid bank_stop cascade) -> bank fires (cap) -> finish()
            -> disarm leg-free. Holding the button (clickdn) makes msg 4
            REPEAT every pump pass (tMSG45GESTURE F3), so the p4c -> lst ->
            33320 -> sel -> post chain walks across successive stops of ONE
            held click."""
            t0 = time.time()
            recs = []
            if not arm():
                return recs
            while time.time() - t0 < seconds and len(recs) < args.cap:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    time.sleep(1.5)
                    s.pty_new()
                    recs.append(s.bank_cold(f"{tag}#{len(recs)}"))
                    continue
                if pulse:
                    pulse()
                time.sleep(1.2)
            if finish:
                finish()
                time.sleep(1.0)
            s.disarm_run(tag)
            by_leg = {}
            for r in recs:
                k = r.get("leg") or "?"
                by_leg.setdefault(k, []).append(
                    r.get("msg_id") or r.get("msg_word")
                    or r.get("posted_id") or r.get("selector_u32")
                    or r.get("w_4f") or "")
            summary["windows"][tag] = {
                "stops": len(recs), "by_leg": by_leg,
                "selectors": [r.get("selector_u32") for r in recs
                              if r.get("leg") == "q10_sel"],
                "w4f": [r.get("w_4f") for r in recs
                        if r.get("leg") == "q10_c4f"]}
            s.log(f"WINDOW {tag}: stops={len(recs)} by_leg={by_leg}")
            s.persist()
            with open(op.join(s.out, "q10_summary.json"), "w") as fh:
                json.dump(summary, fh, indent=1)
            return recs

        # Map baseline for the escape ladder (screenshot 04 of attempt 2:
        # the campaign ENTERS at the map; escape_to_map law t293: Escape
        # from a sub-screen backs out, Escape AT the map ejects to title —
        # so every Escape is gated on NOT-on-map and NOT-title.)
        map_im = s.grab("map_baseline")
        s.log(f"map baseline grabbed={map_im is not None}")

        def on_map():
            if map_im is None:
                return True
            im = s.grab("onmap")
            if im is None:
                return False
            if s.orange_frac(im) > 0.20:
                return False
            return s.diff_px(map_im, im) < 15000

        def to_map():
            for step in range(3):
                if on_map():
                    return True
                im = s.grab(f"tomap{step}")
                if im is not None and s.orange_frac(im) > 0.20:
                    s.log(f"to_map: TITLE on screen at step {step} — eject "
                          "law, abort")
                    return False
                s.send(["key", "Escape"])
                time.sleep(2.0)
            return on_map()

        # FLEET-OPEN DETECTOR (tP9Q10 MEASURED, run 20261222-062120): the
        # t253 rail-pixel bands (x606-635) are the PORT's window, NOT the
        # vendor's — on the vendor FLEET screen those bands hold ZERO blue
        # px (the vendor scrollbar column is x~278-290 game coords). The
        # tf_b screenshot proves the vendor FLEET window WAS open while the
        # detector said rails=0. Detector now = diff-vs-map-baseline >= 30000
        # (r299 open_fleet law), which measured 86348 on the true positive.
        def fleet_now():
            im = s.grab(f"tf_{int(time.time()*10) % 100000}")
            if im is None or map_im is None:
                return False, im
            return s.diff_px(map_im, im) >= 30000, im

        # fleet window open + on-map gate. MEASURED (attempt 2,
        # 20261222-053920 screenshot 04 vs 08): (553,145) is the PLANETS rail
        # row, NOT a no-op STATUS — clicking it navigated to the planet
        # surface where no rail exists, so the FLEET click did nothing.
        # SHIPS rail (553,184) FIRST, from the map (ladder first).
        def to_fleet():
            s.close_eventwin()
            if not to_map():
                s.log("to_fleet: could not reach the map")
                return False
            opened, im = fleet_now()
            if opened:
                return True
            s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
            time.sleep(2.5)
            opened, im = fleet_now()
            s.log(f"to_fleet pass1 open={opened}")
            if opened:
                return True
            if im is not None and s.orange_frac(im) > 0.20:
                s.log("to_fleet: TITLE on screen — abort (eject law)")
                return False
            s.send(["key", "Escape"])
            time.sleep(2.0)
            s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
            time.sleep(2.5)
            opened, im = fleet_now()
            s.log(f"to_fleet pass2 open={opened}")
            return opened

        wins = [w.strip() for w in args.windows.split(",")]
        if "W0" in wins:
            bank_window("W0_baseline", 30)
        if "W1" in wins and to_fleet():
            # hover only: warp moves the cursor; msg 8 (hover) posts through
            # fn_0x56ca4 (flowmap R1) — expect q10_post edi=8, NO q10_sel.
            # Alternate x by +/-17 px so each pulse is a MOVE (the msg-8 road
            # fires on the mouse-MOVED changed-flag, ds:0x484e8).
            tog = [True]

            def w1_pulse():
                tog[0] = not tog[0]
                s.send(["warp", str(ROW_BODY[0] + (17 if tog[0] else -17)),
                        str(ROW_BODY[1])])
            bank_window("W1_warp_row", 30, pulse=w1_pulse)
        if "W2" in wins and to_fleet():
            # LEFT PRESS HELD: msg 4 repeats every pump pass (tMSG45GESTURE
            # F3) — clickdn holds, pulse re-presses on quiet iterations,
            # clickup releases at window end.
            bank_window("W2_left_row", 45,
                        pulse=lambda: s.send(["clickdn", str(ROW_BODY[0]),
                                              str(ROW_BODY[1])]),
                        finish=lambda: s.send(["clickup", str(ROW_BODY[0]),
                                               str(ROW_BODY[1])]))
        if "W3" in wins and to_fleet():
            # RIGHT PRESS EDGE: msg 5 posts ONCE per press (changed-flag AND
            # down) — pulse a full click3 per quiet iteration.
            bank_window("W3_right_row", 45,
                        pulse=lambda: s.send(["click3", str(ROW_BODY[0]),
                                              str(ROW_BODY[1])]))
        if "W4" in wins and to_fleet():
            # SHIFT + LEFT: pump 0x54a9a posts msg 0xc when the shift latch
            # [core+0x24da4] is armed; expect q10_p4c edx=0xc and the q10_c4f
            # [w+0x4f] datum (R9 row of flowmap-fleetlist).
            def w4_pulse():
                s.send(["keyup", "Shift_L"])
                time.sleep(0.4)
                s.send(["clickdn", str(ROW_BODY[0]), str(ROW_BODY[1])])
                time.sleep(0.4)
                s.send(["clickup", str(ROW_BODY[0]), str(ROW_BODY[1])])

            def w4_finish():
                s.send(["key", "Shift_L"])   # release the latch fully
            bank_window("W4_shift_left", 45, pulse=w4_pulse, finish=w4_finish)

        # verdict
        stops = s.events
        sel_reads = [r for r in stops if r.get("leg") == "q10_sel"
                     and "selector_u32" in r]
        click_legs = [r for r in stops if r.get("leg") in
                      ("q10_p4c", "q10_p5", "q10_lst", "q10_emit", "q10_post")]
        s.log(f"RESULT stops={len(stops)} selector_reads={len(sel_reads)} "
              f"click_leg_stops={len(click_legs)}")
        rc = 0 if (sel_reads and click_legs) else 1
        s.log(f"tP9Q10 rc={rc}")
        return rc
    finally:
        try:
            s.req("EXEC BPDEL *", 5.0)
        except Exception:
            pass
        with open(op.join(s.out, "q10_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        try:
            os.kill(s.child.pid, signal.SIGKILL)
            s.log(f"[teardown] SIGKILL dosbox pid={s.child.pid}")
        except Exception:
            pass
        time.sleep(1.0)
        if getattr(s, "xv", None):
            try:
                os.kill(s.xv.pid, signal.SIGKILL)
            except Exception:
                pass


if __name__ == "__main__":
    sys.exit(main())
