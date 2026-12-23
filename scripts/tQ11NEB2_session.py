#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tQ11-NEBULA-2 — ENTER the system view on the dbg rig (the SCROLLED
kind-4 fleet-row route), then three witnesses, all in one session:

  W1 ROW SCAN (leg sg_lst 0x32664, the fleet row-list walker; eax=fleet window,
     row ptrs win+0xc7+8*i, scroll word win+0x8cd — tP9SHIPGONE measured law).
     Map every row to its ship record; pick the FIRST row whose record byte
     +0x58 == 4 (in-system). Scroll so it is visible (lower gutter click
     615,300 = +1 row, upper 615,150 = -1 row; 4 rows visible), then click the
     row at y = 47 + 106*ivis + 50. THE RUN-4 FAILURE WAS CLICKING AT SCROLL 0
     WHERE ONLY kind-3 rows sat (kind-3 rows go to the PLANET view; 0x1c290
     never fires there — docs/re/_wip_tQ11NEBULA1.md entry laws).
  ENTRY ORACLE: leg q11_item 0x1c290 fires ONLY while the system view paints;
     first fire == entered. Bank the entry stop (cold-leg protocol: read WHILE
     STOPPED, BPDEL * -> re-arm -> RUN), then keep pulsing Button clicks at
     canvas centre (236,240) to accumulate item stops (cap --cap).
  W2 YAW WITNESS (the BG2-B residue): the yaw TRIGGER is the on-screen button
     pair BATROTLEFT/BATROTRIGHT (windows.txt SENDMESSAGE 50/51 -> BatModeWnd
     msg arms 0x1b3cc/0x1b417 set/clear hold bits 0/1 of win+0x4f2f -> the
     msg-0x3a pump 0x1b513 calls 0x1ca00 with edx=-2/+2 -> fild*ds:0x9f108 ->
     0x206a0 ROTATES win+0x4e46 IN PLACE). Click centre (486,418) = the
     BATROTLEFT rect centre (X0 479 Y0 403 X1 493 Y1 433), bank 3+ item stops
     WHILE ROTATING (mat_4e46 must change between stops), click again to stop
     (msg 50 on an armed bit0 clears it + calls the 0x1d7dc repaint stop),
     bank 2 more. This is the live yaw witness no save can give (every banked
     save is a button-released state: yaw 0 in 180/180 — NEBULA-1 F1).
  W3 BG2-C gate OFF (unchanged from tQ11NEB_session): SM CS:<win+0x504a> D:0 ->
     screenshot -> restore 0xffffffff -> screenshot; the pixel diff is the OFF
     witness (gate == 0xffffffff in 786/786 saves).

The q11_item bank dumps 0x24 bytes of the item's record (the NEBULA-1 leg
dumped 0x18 and its +0x14 triple read would have RAISED struct.error — fixed
here) so the D44 kind-3 record triples land in the SAME stop as the item's
projected outputs and the camera block — the same-instant witness the offline
fit (docs/re/_wip_tQ11NEBULA2.md F2, best residual 157 px) needs.

SAFETY (tRIG-1 runbook, binding): scratch game dir only (RESUME.GAM re-seeded
from the md5-verified Oct-29 backup by launch()); private Xvfb (never :9); MCP
out-dial on a private port; ring base MUST == 0x1BF4D8 before arming; kill
recorded PIDs only.

Exit 0 = entered the system view AND >=1 item stop banked. 1 = honest negative.
2 = harness error.

usage: ~/tools/revenv/bin/python scripts/tQ11NEB2_session.py
       [--disp 97] [--port 55997] [--tl 1500] [--cap 10]
"""
import argparse
import json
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
from tQ11NEB_session import Q11   # noqa: E402  (bank_cold, annulus helpers)

P0 = R299.P0
hx = R299.hx
LEGS = {"q11_item": 0x1C290, "sg_lst": 0x32664}
R299.LEGS.update(LEGS)
FLEET_RAIL = (553, 184)
ROT_BTN = (486, 418)          # BATROTLEFT rect centre (windows.txt)
SHIP_LIN = 0x242000 + 0x3A095  # ship array, stride 0x162 (tP9SHIPGONE law)


class Q112(Q11):
    """Q11 + fleet-row scan bank + the widened 0x24-byte record dump."""

    def dump_chunked(self, addr, n, tag, chunk=4096):
        out = b""
        got = 0
        while got < n:
            k = min(chunk, n - got)
            b = self.dump_mem(addr + got, k, f"{tag}_{got:06x}")
            if not b:
                return out if out else None
            out += b
            got += len(b)
            if len(b) < k:
                break
        return out

    def bank_rows(self, tag):
        """sg_lst stop: eax = fleet window; rows win+0xc7+8*i, scroll +0x8cd."""
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        eax = self.read_reg("eax")
        rec["eax"] = hx(eax) if eax else None
        if eax and P0 < eax < 0x10000000:
            blob = self.dump_chunked(eax, 0x910, f"{tag}_win")
            if blob and len(blob) >= 0x8D1:
                rec["rows"] = []
                for i in range(16):
                    p = struct.unpack_from("<I", blob, 0xC7 + 8 * i)[0]
                    if P0 < p < 0x10000000:
                        st = self.dump_mem(p + 0x58, 4, f"{tag}_st{i}")
                        state = st[0] if st else None
                        rec["rows"].append([i, hx(p), state])
                rec["scroll"] = struct.unpack_from("<H", blob, 0x8CD)[0]
                self.log(f"STOP {tag} LST win={hx(eax)} rows="
                         f"{len(rec['rows'])} scroll={rec['scroll']} "
                         f"states={[r[2] for r in rec['rows']]}")
        self.events.append(rec)
        self._persist()
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        self.req("EXEC RUN", 20.0)
        return rec

    def bank_cold(self, tag):
        """NEBULA-1 bank_cold with the record dump WIDENED 0x18 -> 0x24 (the
        F4 bit-clear arm reads [rec+0x14/+0x18/+0x1c]; 0x18 truncated the
        third float and the unpack would raise)."""
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {}
        for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                  "esp"):
            v = self.read_reg(r)
            regs[r] = v
            if v is None:
                self.log(f"STOP {tag}: EV {r} unanswered — partial bank")
                break
        rec["regs"] = {k: hx(v) for k, v in regs.items()}
        eip = regs.get("eip")
        rec["leg"] = self.attribute(eip) if eip else None
        rec["eip_file_off"] = hx(eip - P0) if eip and eip > P0 else None
        leg = rec["leg"]
        ecx = regs.get("ecx")
        esi = regs.get("esi")
        if leg == "q11_item" and ecx and P0 < ecx < 0x10000000:
            cam = self.dump_mem(ecx + 0x4e40, 0xF0, f"{tag}_cam")
            if cam and len(cam) >= 0xF0:
                rec["mat_4e46"] = [round(v, 6) for v in
                                   struct.unpack_from("<9f", cam, 0x06)]
                rec["focal_4e6e"] = struct.unpack_from("<f", cam, 0x2E)[0]
                rec["w4f20_4f26"] = list(struct.unpack_from("<4H", cam, 0xE0))
            gate = self.dump_mem(ecx + 0x504a, 4, f"{tag}_gate")
            if gate and len(gate) >= 4:
                rec["gate_504a"] = struct.unpack_from("<I", gate, 0)[0]
            hold = self.dump_mem(ecx + 0x4f2f, 4, f"{tag}_hold")
            if hold and len(hold) >= 1:
                rec["hold_4f2f"] = hold[0]
            if esi and P0 < esi < 0x10000000:
                it = self.dump_mem(esi, 0x35, f"{tag}_item")
                if it and len(it) >= 0x35:
                    rec["item_kind"] = it[0]
                    rec["item_rec_ptr"] = struct.unpack_from("<I", it, 1)[0]
                    rec["item_x25"] = struct.unpack_from("<i", it, 0x25)[0]
                    # the projected PAIR is the WORDS at +0x29/+0x2b (the
                    # star item reads x=232 y=229 = the pinhole centre words)
                    rec["proj_x_w29"] = struct.unpack_from("<H", it, 0x29)[0]
                    rec["proj_y_w2b"] = struct.unpack_from("<H", it, 0x2B)[0]
                    rec["item_depth2f"] = struct.unpack_from("<f", it, 0x2F)[0]
                    rec["item_idx31"] = it[0x31]
                    rec["item_flags33"] = it[0x33]
                    rp = rec["item_rec_ptr"]
                    if P0 < rp < 0x10000000:
                        rb = self.dump_mem(rp, 0x24, f"{tag}_rec")
                        if rb and len(rb) >= 0x24:
                            rec["rec_bytes"] = rb.hex()
                            rec["rec_ptr0"] = struct.unpack_from("<I", rb, 0)[0]
                            rec["rec_ptr4"] = struct.unpack_from("<I", rb, 4)[0]
                            rec["rec_xyz_08"] = [
                                round(v, 2) for v in
                                struct.unpack_from("<3f", rb, 0x08)]
                            rec["rec_xyz_14"] = [
                                round(v, 2) for v in
                                struct.unpack_from("<3f", rb, 0x14)]
                    self.log(
                        f"STOP {tag} ITEM kind={rec.get('item_kind')} "
                        f"rec=0x{rec.get('item_rec_ptr', 0):x} "
                        f"proj=({rec.get('proj_x_w29')},{rec.get('proj_y_w2b')}) "
                        f"xyz14={rec.get('rec_xyz_14')} "
                        f"gate={rec.get('gate_504a')} "
                        f"hold={rec.get('hold_4f2f')} "
                        f"mat0={rec.get('mat_4e46', ['?'])[0]}")
        else:
            self.log(f"STOP {tag} leg={leg} eip={rec['eip_file_off']}")
        self.events.append(rec)
        self._persist()
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        self.req("EXEC RUN", 20.0)
        return rec

    def _persist(self):
        with open(op.join(self.out, "q11_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55997)
    ap.add_argument("--tl", type=int, default=1500)
    ap.add_argument("--cap", type=int, default=10)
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
    s = Q112(A())
    s.out = op.join(ROOT, "work/r1",
                    f"tQ11NEB2-{time.strftime('%Y%m%d-%H%M%S')}")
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
    s.log(f"tQ11NEB2 out={s.out} legs={ {k: hex(P0 + v) for k, v in LEGS.items()} }")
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
    rc = 1
    summary = {"stops": 0, "kinds": {}, "entered": False}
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

        # ---- W1: fleet row scan (leg sg_lst), pick a state-4 row ----------
        # RUN-1 LESSON (tQ11NEB2-20261223-012615): the walker fires on the
        # OPENING hover but a hover-warp pulse at (183/217,96) NEVER re-fired
        # it after scrolling (3 attempts, 0 fires). The scroll word and row
        # array are therefore read by DIRECT MEMORY READ at a BREAK (the win
        # pointer survives RUN; deterministic, no hover dependency). The
        # state-4 row sat at index 13 of 14 with scroll=0 showing rows 0..3
        # -> scroll DOWN (gutter lower-half click 615,300 = +1 row, tP9SHIPGONE
        # R7 arm 0x192) to scroll = idx-3 so the target lands at ivis=3.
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
                    recs.append(s.bank_rows(f"W1_rows{attempt}"))
                    continue
                tog[0] = not tog[0]
                s.send(["warp", str(200 + (17 if tog[0] else -17)), "96"])
                time.sleep(1.2)
            if recs and recs[0].get("rows"):
                win_lin = int(recs[0]["eax"], 16)
                for i, ptr, st in recs[0]["rows"]:
                    states[i] = (ptr, st)
                s.log(f"W1#{attempt}: win={recs[0]['eax']} scroll="
                      f"{recs[0].get('scroll')} states={ {i: v[1] for i, v in states.items()} }")
                break
            s.log(f"W1 attempt {attempt}: no sg_lst fire")
        if not win_lin or not states:
            s.log("NEGATIVE: fleet row array never banked")
            s.disarm_run("neb2-norow")
            return 1
        tgt_idx = next((i for i in sorted(states)
                        if states[i][1] == 4), None)
        if tgt_idx is None:
            s.log("NEGATIVE: no state-4 row in the banked array")
            s.disarm_run("neb2-norow")
            return 1
        # scroll so tgt_idx is the LAST visible row (ivis=3): scroll=tgt-3,
        # verified by a DIRECT read of win+0x8cd (hover re-fire is not
        # reliable — run-1 lesson), then click y = 47+106*3+50 = 365.
        want_scroll = max(0, tgt_idx - 3)
        # disarm FIRST: the armed sg_lst leg would freeze the guest mid-click
        # if a hover re-fired the walker during the scroll loop
        s.do_break()
        s.req("EXEC BPDEL *", 10.0)
        b = s.dump_mem(win_lin + 0x8CD, 2, "scroll0")
        scroll = struct.unpack("<H", b)[0] if b and len(b) >= 2 else None
        s.log(f"direct scroll read: {scroll} (want {want_scroll}, "
              f"target row {tgt_idx} {states[tgt_idx][0]} state 4)")
        guard = 0
        while scroll is not None and scroll != want_scroll and guard < 14:
            guard += 1
            # clicks only bite while the guest RUNS
            s.req("EXEC RUN", 20.0)
            if scroll > want_scroll:
                s.send(["click", "615", "150"])   # up one row (arm 0x191)
            else:
                s.send(["click", "615", "300"])   # down one row (arm 0x192)
            time.sleep(0.7)
            s.do_break()
            b = s.dump_mem(win_lin + 0x8CD, 2, f"scroll{guard}")
            ns = struct.unpack("<H", b)[0] if b and len(b) >= 2 else None
            s.log(f"scroll click {guard}: {scroll} -> {ns}")
            if ns is None or ns == scroll:
                s.log("scroll word stuck — breaking")
                break
            scroll = ns
        # verify the target row ptr still names a state-4 record at tgt_idx
        tgt_rec = int(states[tgt_idx][0], 16)
        b = s.dump_mem(tgt_rec + 0x58, 4, "tgt_state")
        st_now = b[0] if b else None
        ivis = tgt_idx - (scroll if scroll is not None else want_scroll)
        row_y = 47 + 106 * max(0, min(3, ivis)) + 50
        s.log(f"target row {tgt_idx} state now={st_now} scroll={scroll} "
              f"ivis={ivis} click y={row_y}")
        s.req("EXEC RUN", 20.0)

        # ---- ENTRY: swap to the item leg, click the row, first fire wins ----
        s.legs = ["q11_item"]
        if not s.arm_census(["q11_item"]):
            s.log("NEGATIVE: arm_census q11_item failed")
            return 1
        s.req("EXEC RUN", 20.0)
        entered = False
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
                s.bank_cold(f"enter#{len(s.events)}")
                entered = True
                s.log(f"ENTERED system view via row y={row_y} rep={rep}")
                break
            s.log(f"row click rep {rep}: no fire")
        if not entered:
            s.log("NEGATIVE: row click never fired q11_item")
            s.disarm_run("neb2-nofire")
            return 1
        s.grab("system_view_entered")

        # ---- item stops at rest (cap half) ---------------------------------
        rest_cap = max(2, args.cap // 2)
        t0 = time.time()
        while time.time() - t0 < 150 and \
                len([e for e in s.events if e.get("leg") == "q11_item"]) < rest_cap:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                s.bank_cold(f"rest#{len(s.events)}")
                continue
            s.send(["click", "236", "240"])
            time.sleep(1.2)

        # ---- W2 yaw witness: BATROTLEFT click, bank WHILE rotating ---------
        # windows.txt BATROTLEFT sends msg 50; arm 0x1b3cc: bit0 clear -> SET
        # bit0 (hold byte win+0x4f2f); bit0 set & bit1 clear -> CLEAR bit0 and
        # call the 0x1d7dc repaint-stop. So ONE click starts the spin (the
        # msg-0x3a pump 0x1b513 then calls 0x1ca00(-2) every pass), the NEXT
        # click stops it. The pump repaints on its own tick, but paint legs
        # are proven to need a real Button press to flush (tP9SHIPGONE), so
        # pulse clicks at the canvas centre; a centre click only moves
        # selection, which cannot touch the camera matrix.
        mats_rest = [e.get("mat_4e46") for e in s.events
                     if e.get("leg") == "q11_item" and e.get("mat_4e46")]
        s.log(f"yaw: {len(mats_rest)} rest matrices collected")
        s.send(["click", str(ROT_BTN[0]), str(ROT_BTN[1])])
        time.sleep(1.0)
        spin = []
        t0 = time.time()
        while time.time() - t0 < 90 and len(spin) < 4:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                e = s.bank_cold(f"spin#{len(s.events)}")
                spin.append(e)
                continue
            s.send(["click", "236", "240"])
            time.sleep(1.2)
        s.send(["click", str(ROT_BTN[0]), str(ROT_BTN[1])])  # stop rotate
        time.sleep(1.5)
        t0 = time.time()
        while time.time() - t0 < 40 and \
                len([e for e in s.events
                     if e.get("tag", "").startswith("stop")]) < 2:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                s.bank_cold(f"stop#{len(s.events)}")
                continue
            s.send(["click", "240", "244"])
            time.sleep(1.2)
        s.grab("after_spin")
        mats_spin = [e.get("mat_4e46") for e in spin if e.get("mat_4e46")]
        changed = (bool(mats_rest) and bool(mats_spin) and
                   mats_rest[-1] != mats_spin[0])
        s.log(f"yaw witness: rest mat0={mats_rest[-1][0] if mats_rest else None}"
              f" spin mats={[m[0] for m in mats_spin]} CHANGED={changed}")
        summary["yaw"] = {"rest_mats": mats_rest, "spin_mats": mats_spin,
                          "changed": changed,
                          "hold_flags_spin": [e.get("hold_4f2f") for e in spin]}

        # ---- W3 BG2-C gate OFF witness --------------------------------------
        gate_w = None
        for e in reversed(s.events):
            if e.get("leg") == "q11_item" and e.get("regs", {}).get("ecx"):
                gate_w = int(e["regs"]["ecx"], 16)
                break
        if gate_w:
            def shot(name):
                im = s.grab(name)
                return None if im is None else op.join(
                    s.out, f"{s.no:02d}_{name}.png")
            s.do_break()
            g0 = s.dump_mem(gate_w + 0x504a, 4, "gate_before")
            g0v = struct.unpack_from("<I", g0, 0)[0] if g0 and len(g0) >= 4 else None
            s.log(f"BG2C win=0x{gate_w:x} gate before={g0v:#x}"
                  if g0v is not None else "BG2C gate read FAILED")
            lines, ok, hdr = s.req(
                f"EXEC SM {s.csseg:04X}:{gate_w + 0x504a:08X} D:0", 15.0)
            g1 = s.dump_mem(gate_w + 0x504a, 4, "gate_after")
            g1v = struct.unpack_from("<I", g1, 0)[0] if g1 and len(g1) >= 4 else None
            s.log(f"BG2C SM D:0 hdr={hdr} gate after={g1v:#x}"
                  if g1v is not None else f"BG2C SM hdr={hdr} readback FAILED")
            s.req("EXEC BPDEL *", 10.0)
            s.req("EXEC RUN", 20.0)
            time.sleep(8.0)
            p_off = shot("gate_off")
            s.do_break()
            s.req(f"EXEC SM {s.csseg:04X}:{gate_w + 0x504a:08X} D:0xffffffff",
                  15.0)
            g2 = s.dump_mem(gate_w + 0x504a, 4, "gate_restored")
            g2v = struct.unpack_from("<I", g2, 0)[0] if g2 and len(g2) >= 4 else None
            s.log(f"BG2C restored gate={g2v:#x}" if g2v is not None else
                  "BG2C restore readback FAILED")
            s.req("EXEC RUN", 20.0)
            time.sleep(8.0)
            p_on = shot("gate_on")
            if p_on and p_off:
                from PIL import Image as _Im
                d = s.diff_px(_Im.open(p_off).convert("RGB"),
                              _Im.open(p_on).convert("RGB"))
                s.log(f"BG2C diff_px(off,on)={d} — >0 means the gate changes "
                      f"what paints")
                summary["bg2c"] = {"gate_before": g0v, "gate_off": g1v,
                                   "gate_restored": g2v, "diff_px": d,
                                   "shot_off": p_off, "shot_on": p_on}
        s.disarm_run("neb2")
        items = [e for e in s.events if e.get("leg") == "q11_item"]
        kinds = {}
        for e in items:
            kinds[e.get("item_kind")] = kinds.get(e.get("item_kind"), 0) + 1
        summary["entered"] = entered
        summary["stops"] = len(s.events)
        summary["kinds"] = kinds
        summary["item_stops"] = [
            {k: e.get(k) for k in ("tag", "item_kind", "item_flags33",
                                   "item_rec_ptr", "rec_ptr0", "rec_ptr4",
                                   "rec_xyz_08", "rec_xyz_14", "proj_x_w29",
                                   "proj_y_w2b", "item_depth2f",
                                   "mat_4e46", "focal_4e6e", "w4f20_4f26",
                                   "gate_504a", "hold_4f2f")}
            for e in items]
        with open(op.join(s.out, "q11_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        s.log(f"SUMMARY entered={entered} stops={summary['stops']} "
              f"kinds={kinds} yaw_changed={summary.get('yaw', {}).get('changed')}")
        rc = 0 if items else 1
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
