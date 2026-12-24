#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tQ11-NEBULA-4-RIG — the two rig legs NEBULA-3 left open (docs/re/
_wip_tQ11NEBULA2.md "WHAT THE NEXT SESSION MUST DO" items 1 and 2).

ENTRY: the proven NEBULA-2 F4 route (fleet rail click -> sg_lst row scan ->
scroll to the state-4 row -> row click -> first q11_item fire == entered).

W1 YAW HOLD + RATE (the pump is 0x1b513, the matrix mutator is 0x1ca00):
  TRIGGER  BATROTLEFT button (windows.txt SENDMESSAGE 50) -> msg arm 0x1b3cc
           sets/clears hold bit0 of win+0x4f2f.
  PUMP     0x1b513 reads win+0x4f2f; bits 0|1 -> edx = +2 (both) / -2 (bit0);
           then `test BYTE [ebp+0x4f2f],0x5; je ret` else call 0x1d7dc repaint.
  RESOLVER 0x1ca00 = fild edx; fmul ds:0x9f108; add eax,0x4e46; call 0x206a0
           (rotates the 3x3 AT win+0x4e46 AND the companion at +0x4e7a).
  Legs armed DURING the hold: pump 0x1b513 + rot 0x1ca00 (eax=win at both).
  The NEBULA-2 F6 failure used xsend `click` (press+release); this run uses
  `clickdn` (press-only) then reads win+0x4f2f AT A BREAK (cold-leg law),
  then banks (wall-clock, hold byte, mat win+0x4e46) per 0x1ca00 fire ->
  per-pass yaw delta AND pump pass rate. ds:0x9f108 (the degrees->radians
  constant, NOT in the payload file image) is dumped live. Release is
  `clickup` (the release edge must NOT toggle bit0 per the msg-50 arm);
  verify hold byte clears and the rot leg goes quiet.

W2 BG2-C GATE PAIR, corrected write form (NEBULA-2 F7: `SM CS:lin D:0`
landed, restore `D:0xffffffff` read back 0x0 — the literal was rejected, so
the prior "gate=0 persisting" was an UNVERIFIED restore, not evidence):
  break -> read gate win+0x504a -> write 0 -> READ-BACK VERIFY -> RUN 8s ->
  shot OFF -> break -> write ON through a candidate ladder (SM D:-1, SMV
  d:-1, SMV d:0xffffffff, SMV b:ff ff ff ff) until a read-back == 0xffffffff
  -> RUN 8s -> shot ON -> diff. NO view input between the two shots.

SAFETY (tRIG-1 runbook, binding): scratch game dir only (RESUME.GAM re-seeded
from the md5-verified Oct-29 backup by launch()); private Xvfb (never :9); MCP
out-dial on a private port; ring base MUST == 0x1BF4D8 before arming; kill
recorded PIDs only; NEVER mount game/.

Exit 0 = both legs produced a verdict. 1 = honest negative (partial banked).
2 = harness error.

usage: ~/tools/revenv/bin/python scripts/tQ11NEB4_rig.py \
       [--disp 94] [--port 55994] [--tl 1500]
"""
import argparse
import json
import math as _m
import os
import os.path as op
import signal
import struct
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL              # noqa: E402
import r299_leg_session as R299   # noqa: E402
import r293_move_session as R293  # noqa: E402
from tQ11NEB2_session import Q112  # noqa: E402  (bank_cold 0x24 record dump,
#                                     bank_rows, dump_chunked — the NEBULA-1
#                                     Q11.bank_cold 0x18 dump RAISES here)

P0 = R299.P0
hx = R299.hx
LEGS = {"q11_item": 0x1C290, "sg_lst": 0x32664,
        "pump": 0x1B513, "rot": 0x1CA00}
R299.LEGS.update(LEGS)
FLEET_RAIL = (553, 184)
ROT_BTN = (486, 418)          # BATROTLEFT rect centre (windows.txt)
CONST_9F108 = 0x9F108         # fmul operand at 0x1ca0b (data seg, not file)


class Q114(Q112):
    """Q11 bank_cold (item stops) + a spin bank for pump/rot legs."""

    def read_u32(self, addr, tag):
        b = self.dump_mem(addr, 4, tag)
        return struct.unpack_from("<I", b, 0)[0] if b and len(b) >= 4 else None

    def read_f32(self, addr, tag):
        b = self.dump_mem(addr, 4, tag)
        return struct.unpack_from("<f", b, 0)[0] if b and len(b) >= 4 else None

    def bank_spin(self, tag):
        """pump/rot leg fire: win = eax at 0x1ca00 (`add eax,0x4e46`), ebp at
        the 0x1b513 pump (`mov bl,[ebp+0x4f2f]`). Cold-leg protocol: read
        WHILE STOPPED, then BPDEL * -> re-arm -> RUN."""
        rec = {"tag": tag, "wall": time.time()}
        eip = self.read_reg("eip")
        rec["eip_file_off"] = hx(eip - P0) if eip and eip > P0 else None
        rec["leg"] = self.attribute(eip) if eip else None
        eax = self.read_reg("eax")
        ebp = self.read_reg("ebp")
        ecx = self.read_reg("ecx")
        win = eax if (eax and P0 < eax < 0x10000000) else None
        if win is None and ebp and P0 < ebp < 0x10000000:
            win = ebp
        if win is None and ecx and P0 < ecx < 0x10000000:
            win = ecx
        rec["win"] = hx(win) if win else None
        if win:
            hold = self.dump_mem(win + 0x4F2F, 1, f"{tag}_hold")
            rec["hold"] = hold[0] if hold else None
            cam = self.dump_mem(win + 0x4E46, 0x3C, f"{tag}_cam")
            if cam and len(cam) >= 0x3C:
                rec["mat"] = [round(v, 6) for v in struct.unpack_from("<9f", cam, 0)]
                rec["focal"] = struct.unpack_from("<f", cam, 0x28)[0]
            if self.legs and "rot" in self.legs:
                rec["const9f108"] = self.read_f32(CONST_9F108, f"{tag}_c9f")
        self.events.append(rec)
        self._persist()
        self.log(f"STOP {tag} win={rec['win']} hold={rec['hold']} "
                 f"mat0={rec.get('mat', ['?'])[0]} "
                 f"c9f={rec.get('const9f108')}")
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        self.req("EXEC RUN", 20.0)
        return rec

    def _persist(self):
        with open(op.join(self.out, "q114_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="94")
    ap.add_argument("--port", type=int, default=55994)
    ap.add_argument("--tl", type=int, default=1500)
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
    s = Q114(A())
    s.out = op.join(ROOT, "work/r1",
                    f"tQ11NEB4-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(op.join(s.out, "save"), exist_ok=True)
    s.savedir = op.join(s.out, "save")
    s.logp = op.join(s.out, "session.log")
    s.dbl = op.join(s.out, "dosbox.out")
    s.ptylog = op.join(s.out, "mcp-pty.log")
    s.transcript = op.join(s.out, "mcp-transcript.txt")
    s.pty_off = 0
    s.events = []
    s.legs = ["sg_lst"]
    s.pay = open(R299.R293.PAYLOAD, "rb").read()
    s.log(f"tQ11NEB4 out={s.out} legs={ {k: hex(P0 + v) for k, v in LEGS.items()} }")
    n = str(args.disp).lstrip(":")
    sock, lockf = f"/tmp/.X11-unix/X{n}", f"/tmp/.X{n}-lock"
    if op.exists(sock):
        import socket as _s
        alive = True
        try:
            _p = _s.socket(_s.AF_UNIX)
            _p.connect(sock)
            _p.close()
        except OSError:
            alive = False
        if alive:
            print(f"HARNESS ERROR: display :{n} LIVE-already; pick a free one")
            return 2
        os.remove(sock)
        if op.exists(lockf):
            os.remove(lockf)
        s.log(f"cleared stale X display :{n}")
    s.launch()
    summary = {"entered": False, "yaw": {}, "gate": {}}
    rc = 1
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
        s.log(f"ring base B={hx(B)} expect {hx(R299.EXPECT_BASE)}")
        if B != R299.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — arm addresses invalid")
            return 1

        # ---- ENTRY (NEBULA-2 F4 route, verbatim choreography) -------------
        map_im = s.grab("map_baseline")
        if not s.close_eventwin():
            s.log("eventwin close failed (nonfatal)")
        s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
        time.sleep(2.5)
        fim = s.grab("fleet_open")
        s.log(f"FLEET rail click diff={s.diff_px(map_im, fim) if fim else 0}")
        s.legs = ["sg_lst"]
        if not s.arm_census(["sg_lst"]):
            s.log("NEGATIVE: arm_census sg_lst failed")
            return 1
        s.req("EXEC RUN", 20.0)
        win_lin, states = None, {}
        tog = [True]
        for attempt in range(3):
            recs = []
            t0 = time.time()
            while time.time() - t0 < 40 and not recs:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    time.sleep(1.5)
                    s.pty_new()
                    recs.append(s.bank_rows(f"rows{attempt}"))
                    continue
                tog[0] = not tog[0]
                s.send(["warp", str(200 + (17 if tog[0] else -17)), "96"])
                time.sleep(1.2)
            if recs and recs[0].get("rows"):
                win_lin = int(recs[0]["eax"], 16)
                for i, ptr, st in recs[0]["rows"]:
                    states[i] = (ptr, st)
                s.log(f"rows#{attempt}: win={recs[0]['eax']} scroll="
                      f"{recs[0].get('scroll')} states={ {i: v[1] for i, v in states.items()} }")
                break
            s.log(f"rows attempt {attempt}: no sg_lst fire")
        if not win_lin or not states:
            s.log("NEGATIVE: fleet row array never banked")
            s.disarm_run("neb4-norow")
            return 1
        tgt_idx = next((i for i in sorted(states)
                        if states[i][1] == 4), None)
        if tgt_idx is None:
            s.log("NEGATIVE: no state-4 row in the banked array")
            s.disarm_run("neb4-norow")
            return 1
        want_scroll = max(0, tgt_idx - 3)
        s.do_break()
        s.req("EXEC BPDEL *", 10.0)
        b = s.dump_mem(win_lin + 0x8CD, 2, "scroll0")
        scroll = struct.unpack("<H", b)[0] if b and len(b) >= 2 else None
        s.log(f"direct scroll read: {scroll} (want {want_scroll}, "
              f"target row {tgt_idx} {states[tgt_idx][0]} state 4)")
        guard = 0
        # tQ11NEB4 FIX: a single equal read is NOT "stuck" — the NEBULA-2 run
        # measured a transient garbage read (7 -> 29295 -> 7), and this run's
        # first attempt aborted at scroll=2 on one equal read, so the row click
        # hit row 5 (state 5) instead of the state-4 row and never entered.
        # Retry the SAME direction up to 3 times per step, and distrust reads
        # outside 0..count as dbg-console read races.
        nrows = len(states)
        stuck = 0
        while scroll is not None and scroll != want_scroll and guard < 30:
            guard += 1
            s.req("EXEC RUN", 20.0)
            if scroll > want_scroll:
                s.send(["click", "615", "150"])
            else:
                s.send(["click", "615", "300"])
            time.sleep(0.7)
            s.do_break()
            ns = None
            for rb in range(3):
                b = s.dump_mem(win_lin + 0x8CD, 2, f"scroll{guard}r{rb}")
                v = struct.unpack("<H", b)[0] if b and len(b) >= 2 else None
                if v is not None and v <= nrows:
                    ns = v
                    break
                s.log(f"scroll read {guard}r{rb} = {v} out of range — retry")
            s.log(f"scroll click {guard}: {scroll} -> {ns}")
            if ns is None:
                stuck += 1
                if stuck >= 3:
                    s.log("scroll read dead 3x — breaking")
                    break
                continue
            if ns == scroll:
                stuck += 1
                if stuck >= 3:
                    s.log(f"scroll word stuck at {scroll} after 3 tries")
                    break
            else:
                stuck = 0
            scroll = ns
        tgt_rec = int(states[tgt_idx][0], 16)
        b = s.dump_mem(tgt_rec + 0x58, 4, "tgt_state")
        st_now = b[0] if b else None
        ivis = tgt_idx - (scroll if scroll is not None else want_scroll)
        if not (0 <= ivis <= 3):
            # the target is not on screen: fall back to a state-4 row that IS
            s.log(f"target row {tgt_idx} ivis={ivis} OFF-SCREEN (scroll="
                  f"{scroll}) — falling back to a visible state-4 row")
            vis = [i for i in range(14)
                   if i in states and states[i][1] == 4
                   and 0 <= i - (scroll or 0) <= 3]
            if not vis:
                s.log("NEGATIVE: no state-4 row visible at this scroll")
                s.disarm_run("neb4-offscreen")
                return 1
            tgt_idx = vis[0]
            tgt_rec = int(states[tgt_idx][0], 16)
            ivis = tgt_idx - (scroll or 0)
            s.log(f"fallback target row {tgt_idx} ivis={ivis}")
        row_y = 47 + 106 * max(0, min(3, ivis)) + 50
        s.log(f"target row {tgt_idx} state now={st_now} scroll={scroll} "
              f"ivis={ivis} click y={row_y}")
        s.req("EXEC RUN", 20.0)
        s.legs = ["q11_item"]
        if not s.arm_census(["q11_item"]):
            s.log("NEGATIVE: arm_census q11_item failed")
            return 1
        s.req("EXEC RUN", 20.0)
        entered = False
        win_view = win_lin
        for rep in range(10):
            t0 = time.time()
            fired = False
            while time.time() - t0 < 8 and not fired:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    fired = True
                    break
                s.send(["click", "200", str(row_y)])
                time.sleep(1.2)
                s.send(["click", "236", "240"])
                time.sleep(1.2)
            if fired:
                time.sleep(1.5)
                s.pty_new()
                e = s.bank_cold(f"enter#{len(s.events)}")
                entered = True
                if e.get("regs", {}).get("ecx"):
                    win_view = int(e["regs"]["ecx"], 16)
                s.log(f"ENTERED system view via row y={row_y} rep={rep} "
                      f"win={hx(win_view)}")
                break
            s.log(f"row click rep {rep}: no fire")
        summary["entered"] = entered
        if not entered:
            s.log("NEGATIVE: row click never fired q11_item")
            s.disarm_run("neb4-nofire")
            return 1
        s.grab("system_view_entered")
        s.send(["clickup", str(236), str(240)])  # ensure no stuck button
        time.sleep(1.0)

        # rest matrix (view entered, no rotate input yet)
        rest = [e for e in s.events if e.get("leg") == "q11_item"]
        if rest:
            summary["yaw"]["entry_mat"] = rest[0].get("mat_4e46")
            summary["yaw"]["entry_hold"] = rest[0].get("hold_4f2f")

        # ---- W1: yaw hold via FULL click (run-3 F1: xsend `clickdn` press-
        # only sent NO message — hold stayed 0 and the rot leg (single caller
        # 0x1b531, reachable only with hold bit0|bit1) never fired in 240 s.
        # The vendor button therefore SENDS msg 50 ON THE RELEASE EDGE, so a
        # full click = exactly ONE msg 50 = bit0 SET (arm 0x1b3cc), and the
        # pump 0x1b513 spins yaw edx=-2 per pass until the NEXT full click
        # clears bit0.) rot leg only: the pump BP 0x1b513 sits BEFORE its
        # hold test and would flood. q11_item stays armed as the F6(b)
        # repaint-reach witness. --------------------------------------------
        s.do_break()
        s.legs = ["rot", "q11_item"]
        if not s.arm_census(["rot", "q11_item"]):
            s.log("NEGATIVE: arm_census spin legs failed")
            return 1
        s.req("EXEC RUN", 20.0)
        time.sleep(1.0)
        s.send(["click", str(ROT_BTN[0]), str(ROT_BTN[1])])
        s.log("FULL click BATROTLEFT sent (release-edge law, run-3 F1)")
        n_rot = sum(1 for e in s.events if e.get("leg") == "rot")
        t0 = time.time()
        while time.time() - t0 < 60 and n_rot < 1:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.2)
                s.pty_new()
                e = s.bank_spin(f"spin#{len(s.events)}")
                if e.get("leg") == "rot":
                    n_rot += 1
                continue
            # pointer-only pulses: if the msg-0x3a pump is message-driven
            # rather than main-loop-driven, these tick it without clicking
            # anything (warp = no button events, no selection change)
            s.send(["warp", "300", "300"])
            time.sleep(0.4)
            s.send(["warp", "320", "320"])
            time.sleep(0.4)
        s.log(f"first rot bank after {time.time()-t0:.1f}s: n={n_rot}")
        # RATE MEASUREMENT: BP hits stop the CPU, so the fire cadence through
        # the BP measures OUR re-arm overhead, not the pump. Instead: bank #1
        # froze the CPU AT 0x1ca00 (before the rotation applies) -> yaw0 plus
        # the live ds:0x9f108 constant; then drop BPs, free-run TWO intervals
        # (warp-pulsed), break and read the mat -> dyaw over T1=2s and T2=10s;
        # the pair resolves the mod-360 wrap for any rate < 180/T1 deg/s.
        rate = None
        rots1 = [e for e in s.events if e.get("leg") == "rot" and e.get("mat")]
        if rots1:
            yaw0 = _m.degrees(_m.atan2(rots1[0]["mat"][2], rots1[0]["mat"][0]))
            const = rots1[0].get("const9f108")

            def yaw_at(tag):
                h = s.dump_mem(win_view + 0x4E46, 0x3C, tag)
                if h and len(h) >= 0x3C:
                    m1 = struct.unpack_from("<9f", h, 0)
                    return _m.degrees(_m.atan2(m1[2], m1[0])), m1
                return None, None

            s.req("EXEC BPDEL *", 10.0)
            tA = time.time()
            s.req("EXEC RUN", 20.0)
            tb = time.time()
            while time.time() - tb < 2.0:
                s.send(["warp", "300", "300"])
                time.sleep(0.4)
                s.send(["warp", "320", "320"])
                time.sleep(0.4)
            s.do_break()
            tB = time.time()
            y1, m1 = yaw_at("mat_t1")
            s.req("EXEC RUN", 20.0)
            tb = time.time()
            while time.time() - tb < 10.0:
                s.send(["warp", "300", "300"])
                time.sleep(0.4)
                s.send(["warp", "320", "320"])
                time.sleep(0.4)
            s.do_break()
            tC = time.time()
            y2, m2 = yaw_at("mat_t2")
            hold_mid2 = s.dump_mem(win_view + 0x4F2F, 1, "hold_mid2")
            if y1 is not None and y2 is not None:
                d1 = (y1 - yaw0 + 540.0) % 360.0 - 180.0
                d2 = (y2 - yaw0 + 540.0) % 360.0 - 180.0
                T1, T2 = tB - tA, tC - tA
                cands = []
                for k in (-3, -2, -1, 0, 1, 2, 3):
                    r = (d2 + 360.0 * k) / T2 if T2 > 0 else 0.0
                    if T1 > 0 and abs(r * T1 - d1) < 30.0:
                        cands.append(round(r, 3))
                per_pass = (const * 180.0 / _m.pi * -2.0) if const else None
                rate = {"yaw0": round(yaw0, 4), "yaw_t1": round(y1, 4),
                        "yaw_t2": round(y2, 4), "dyaw_t1": round(d1, 3),
                        "dyaw_t2": round(d2, 3), "T1_s": round(T1, 2),
                        "T2_s": round(T2, 2),
                        "deg_per_s_candidates": cands,
                        "const_9f108": const,
                        "pred_deg_per_pass": per_pass,
                        "hold_during": (hold_mid2[0] if hold_mid2 else None),
                        "mat_t2": [round(v, 6) for v in m2]}
            summary["yaw"]["rate"] = rate
            s.log(f"RATE: {rate}")
        # hold byte while spinning (CPU stopped, read directly)
        hold_mid = None
        if win_view:
            h = s.dump_mem(win_view + 0x4F2F, 1, "hold_mid")
            hold_mid = h[0] if h else None
        summary["yaw"]["hold_during_spin"] = hold_mid
        s.log(f"HOLD during spin = {hold_mid} "
              f"(bit0 {'SET — release-edge arm CONFIRMED' if hold_mid and hold_mid & 1 else 'CLEAR'})")
        s.req("EXEC RUN", 20.0)
        # stop: second full click -> arm 0x1b3cc bit0-set&bit1-clear path
        # clears bit0 + repaint-stop. Re-click until the hold reads clear.
        hold_after = None
        for try_i in range(3):
            s.send(["click", str(ROT_BTN[0]), str(ROT_BTN[1])])
            s.log(f"stop click {try_i} sent")
            time.sleep(2.0)
            # re-arm rot leg and watch 12 s for any fire (quiet == stopped)
            if not s.arm_census(["rot"]):
                s.log("stop-check re-arm failed (continuing)")
            n_at = len(s.events)
            tq = time.time()
            while time.time() - tq < 12:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                    time.sleep(1.2)
                    s.pty_new()
                    s.bank_spin(f"poststop#{len(s.events)}")
                    break
                time.sleep(0.5)
            quiet = all(e.get("leg") != "rot" for e in s.events[n_at:])
            s.do_break()
            if win_view:
                h = s.dump_mem(win_view + 0x4F2F, 1, f"hold_after{try_i}")
                hold_after = h[0] if h else None
            s.log(f"after stop click {try_i}: hold={hold_after} "
                  f"rot_quiet_12s={quiet}")
            if hold_after is None or not (hold_after & 1):
                break
        summary["yaw"]["hold_after_stop_click"] = hold_after
        n_rot = sum(1 for e in s.events if e.get("leg") == "rot")
        s.req("EXEC BPDEL *", 10.0)
        s.req("EXEC RUN", 20.0)
        # quiescence check: legs disarmed, NO view input — two shots 6 s apart
        # must be pixel-identical or the camera is still moving (stuck hold),
        # which would confound W2 exactly like NEBULA-2 F7.
        time.sleep(10.0)
        q1 = s.grab("quiesce1")
        time.sleep(6.0)
        q2 = s.grab("quiesce2")
        dq = s.diff_px(q1, q2) if (q1 and q2) else -1
        summary["yaw"]["quiesce_diff"] = dq
        s.log(f"quiescence diff(10s apart, no input) = {dq} "
              f"(nonzero => camera NOT at rest)")
        rots = [e for e in s.events if e.get("leg") == "rot" and e.get("mat")]
        deltas = []
        for a, b_ in zip(rots, rots[1:]):
            if a["mat"] and b_["mat"] and a["mat"] != b_["mat"]:
                y0 = _m.degrees(_m.atan2(a["mat"][2], a["mat"][0]))
                y1 = _m.degrees(_m.atan2(b_["mat"][2], b_["mat"][0]))
                d = (y1 - y0 + 540.0) % 360.0 - 180.0
                deltas.append({"dt_s": round(b_["wall"] - a["wall"], 3),
                               "dyaw_deg": round(d, 4),
                               "yaw0": round(y0, 4), "yaw1": round(y1, 4)})
        summary["yaw"]["rot_banks"] = len(rots)
        summary["yaw"]["deltas"] = deltas
        summary["yaw"]["const9f108"] = [e.get("const9f108") for e in rots[:3]]
        summary["yaw"]["mats"] = [e["mat"] for e in rots[:10]]
        s.log(f"yaw deltas: {deltas}")

        # ---- W2: BG2-C gate pair with PROOF OF REPAINT (run-3 F3: with no
        # repaint trigger between write and shot the framebuffer never
        # re-rendered — 4 bit-identical frames proved the cull never RAN, not
        # that it does nothing). The gate 0x1a87f `cmp BYTE[esi],4 / cmp
        # [eax+0x504a],0 / je skip` sits in the per-item visibility predicate
        # 0x1a4f8 (returns 0 at 0x1a51f / -1 at 0x1a8bd; called by the frame
        # painter 0x1d893/0x1d8a7/0x1d92f), so gate==0 culls kind-4 items
        # BEFORE the kind drawer 0x1c290. Witness = kind-4 FIRE COUNT of the
        # q11_item leg per window + a canvas pixel diff. Repaint trigger: the
        # SAME canvas click (236,240) in both windows (proven paint-pulse from
        # the NEBULA-2 rest-stop loop); identical input -> identical selection
        # state, so the ONLY variable between windows is the gate byte.
        # Write form: run-3 F2 law — SM/SMV D: literals >= 0x80000000 land
        # ZERO; use `SMV lin b:ff ff ff ff` for ON and verify EVERY write by
        # dump read-back (hdr OK is never proof).
        gate_w = None
        for e in reversed(s.events):
            if e.get("leg") == "q11_item" and e.get("regs", {}).get("ecx"):
                gate_w = int(e["regs"]["ecx"], 16)
                break
        gate_w = gate_w or win_view
        if not gate_w:
            s.log("NEGATIVE: no window pointer for the gate leg")
            s.disarm_run("neb4-nowin")
            rc = 0 if summary["yaw"].get("rate") else 1
            return rc

        def wr(cmd):
            lines, ok, hdr = s.req(f"EXEC {cmd}", 15.0)
            return hdr

        def wb(val):
            """write gate := val; verify read-back (b: form last, it is the
            only form that lands 0xffffffff — run-3 F2)."""
            lin = gate_w + 0x504A
            if val == 0:
                cands = [f"SM {s.csseg:04X}:{lin:08X} D:0"]
            else:
                cands = [f"SMV {lin:08X} b:{val & 0xff:02x} "
                         f"{(val >> 8) & 0xff:02x} {(val >> 16) & 0xff:02x} "
                         f"{(val >> 24) & 0xff:02x}"]
            v = None
            for c in cands:
                hdr = wr(c)
                v = s.read_u32(lin, "gate_try")
                s.log(f"gate write {c!r} hdr={hdr} readback="
                      f"{hex(v) if v is not None else None}")
                if v == val:
                    return c, v
            return None, v

        def gate_window(tag, gate_val):
            """break -> set gate -> RUN -> click repaint pulse -> count
            q11_item kind fires -> shot. Returns (kinds dict, shot path,
            gate readback)."""
            s.do_break()
            cmdv, gv = wb(gate_val)
            if gv != gate_val:
                s.log(f"{tag}: gate write FAILED (readback {gv})")
                return None, None, gv
            s.legs = ["q11_item"]
            if not s.arm_census(["q11_item"]):
                s.log(f"{tag}: arm q11_item failed")
                return None, None, gv
            s.req("EXEC RUN", 20.0)
            kinds = {}
            n_events = 0
            t0 = time.time()
            while time.time() - t0 < 25 and n_events < 40:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    time.sleep(1.0)
                    s.pty_new()
                    # LIGHT bank: esi -> item kind byte only (a full
                    # bank_cold per item x 30/frame is too slow)
                    esi = s.read_reg("esi")
                    kind = None
                    if esi and P0 < esi < 0x10000000:
                        kb = s.dump_mem(esi, 1, f"{tag}_k{n_events}")
                        kind = kb[0] if kb else None
                    kinds[kind] = kinds.get(kind, 0) + 1
                    n_events += 1
                    s.req("EXEC BPDEL *", 10.0)
                    s.arm_all(s.legs)
                    s.req("EXEC RUN", 20.0)
                    continue
                s.send(["click", "236", "240"])
                time.sleep(1.0)
            s.do_break()
            s.req("EXEC BPDEL *", 10.0)
            gv_now = s.read_u32(gate_w + 0x504A, f"{tag}_rb")
            s.req("EXEC RUN", 20.0)
            time.sleep(3.0)
            im = s.grab(f"{tag}_shot")
            path = op.join(s.out, f"{s.no:02d}_{tag}_shot.png")
            s.log(f"{tag}: gate={hex(gv_now) if gv_now is not None else None} "
                  f"item fires={n_events} kinds={kinds}")
            return kinds, path, gv_now

        g0 = s.read_u32(gate_w + 0x504A, "gate_before")
        s.log(f"BG2C win={hx(gate_w)} gate before="
              f"{hex(g0) if g0 is not None else None}")
        kinds_off, p_off, g_off = gate_window("gateoff", 0)
        kinds_on, p_on, g_on = gate_window("gateon", 0xFFFFFFFF)
        pair = {"win": hx(gate_w), "before": g0,
                "off_rb": g_off, "on_rb": g_on,
                "kinds_gate_off": kinds_off, "kinds_gate_on": kinds_on,
                "shot_off": p_off, "shot_on": p_on}
        if p_off and p_on:
            from PIL import Image as _Im
            ia = _Im.open(p_off).convert("RGB")
            ib = _Im.open(p_on).convert("RGB")
            dfull = s.diff_px(ia, ib)
            ca = ia.crop((0, 0, 466, 480))
            cb = ib.crop((0, 0, 466, 480))
            dcanvas = s.diff_px(ca, cb)
            pair["diff_full"] = dfull
            pair["diff_canvas_x466"] = dcanvas
            s.log(f"BG2C diff full={dfull} canvas(x<466)={dcanvas}")
        # restore ON and verify (scratch hygiene: saved default is ON)
        cmd2, g_fin = wb(0xFFFFFFFF)
        pair["final_rb"] = g_fin
        s.log(f"gate RESTORED={hex(g_fin) if g_fin is not None else None}")
        s.req("EXEC RUN", 20.0)
        time.sleep(4.0)
        summary["gate"] = pair
        s.disarm_run("neb4")
        with open(op.join(s.out, "q114_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        yaw_ok = bool(summary["yaw"].get("rate")) or \
            summary["yaw"].get("hold_during_spin") is not None
        gate_ok = (g_off == 0 and g_on == 0xFFFFFFFF and
                   kinds_off is not None and kinds_on is not None)
        s.log(f"SUMMARY entered={entered} yaw_evidence={yaw_ok} "
              f"gate_pair_valid={gate_ok}")
        rc = 0 if (yaw_ok and gate_ok) else 1
        return rc
    finally:
        try:
            s.req("EXEC BPDEL *", 5.0)
        except Exception:
            pass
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
