#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tQ11-NEBULA-1 — dbg-rig live capture for the BG2-B/C nebula residues + the
D44 per-planet FIELD-POSITION law (STATE.md Q11, triage docs/re/_wip_tQ11NEBULA1.md).

STATIC GROUND (docs/re/_wip_tQ11NEBULA1.md F1-F5, all cited from
work/r331_disasm.txt before this run):
  LEG q11_item 0x1c290  the display-list item dispatch (`cmp bh,0x4` with
      esi = item ptr, ecx = BatModeWnd). Fires once per item per system-view
      paint pass -> ONE leg yields kind, record ptr, item flags, AND the whole
      camera block read off ecx. Cache-line rule (tP9Q10): 0x1c290 and 0x1c299
      share a 64-byte line, so ONLY 0x1c290 is armed.
  LEG q11_mcopyA 0x1cb51  copy win+0x4eea -> win+0x4e46 (matrix source A)
  LEG q11_mbld   0x1cc34  the matrix builder call 0x203b8 (args 1.0, 100000.0,
                          fild [win+0x4f26]=35, [win+0x4f20]>>16=229)
  LEG q11_mcopyB 0x1d2fe  copy win+0x56e -> win+0x4e46 (matrix source B)
  (four legs, four DISTINCT 64-byte lines: 0x1c280 / 0x1cb40 / 0x1cc20 /
  0x1d2c0 — the tP9Q10 one-arm-per-line rule is respected.)

WHAT EACH BANK DUMPS (cold-leg protocol: reads WHILE STOPPED, then
BPDEL/re-arm/RUN — the r299 hot-leg chain is NOT used):
  q11_item: 0x35 bytes at esi (kind +0, record ptr +1, scale +0xf, vis +0x23,
    outputs +0x25/+0x27/+0x29, depth +0x2f, idx +0x31, flags +0x33) +
    0x100 bytes at ecx+0x4e40 (camera block: matrix 0x4e46, focal 0x4e6e,
    centre words 0x4f20/0x4f22, angles 0x4f16/0x4f1a/0x4f1e, tilt-in 0x4f26) +
    dword at ecx+0x504a (the BG2-C gate) + dword at ecx+0x1d32 (item count) +
    0x18 bytes at [esi+1] (the record the item points at) +
    9 floats at ecx+0x4f80+12*(idx>>24) when flags bit 0x10 (the D44
    per-item world-position table row).
  matrix legs: 0x24 bytes at reg+0x4e46 BEFORE the copy/builder runs + reg.

BG2-C LEG (after the item legs): BREAK -> SM CS:<win+0x504a> D:0 (gate OFF,
the memory write no save can witness — 786/786 saves carry 0xffffffff) -> RUN
-> screenshot -> BREAK -> SM D:0xffffffff -> RUN -> screenshot. The screenshot
DIFF is the OFF witness; the static reading (F3: 0x1a87f `je` skips the kind-4
item's draw entirely) predicts nebula pixels vanish, nothing replaces them.

SAFETY (tRIG-1 runbook, binding): scratch game dir work/r1/game-wp only
(RESUME.GAM re-seeded from the md5-verified Oct-29 backup by the inherited
launch — the proven dbg-rig campaign route); private Xvfb (never :9); MCP
out-dial on a private port; ring base MUST == 0x1BF4D8 before arming;
kill recorded PIDs only; production ring never the savedir.

Exit 0 = >=1 q11_item stop banked with a decoded camera block.
     1 = honest negative. 2 = harness error.

usage: ~/tools/revenv/bin/python scripts/tQ11NEB_session.py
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

P0 = R299.P0
LEGS = {"q11_item": 0x1C290, "q11_mcopyA": 0x1CB51,
        "q11_mbld": 0x1CC34, "q11_mcopyB": 0x1D2FE}
R299.LEGS.update(LEGS)
FLEET_RAIL = (553, 184)
FLEET_ROW = (200, 93)


class Q11(R299.Sess):
    """Cold-leg variant: bank WHILE STOPPED, then BPDEL * -> re-arm -> RUN."""

    def annulus_pips(self, map_im0):
        """t308 green-annulus pip law, verbatim from r1_dbg_session
        .star_candidates: the three annulus greens, >=10-px clusters,
        exclude d_ic<50 (Icarus' own pip)."""
        px = map_im0.load()
        GREENS = {(0, 85, 40), (0, 113, 56), (0, 142, 69)}
        gp = [(x, y) for y in range(60, 440)
              for x in range(40, 456) if px[x, y] in GREENS]
        gpset = set(gp)
        seen, cands = set(), []
        from collections import deque as _dq
        for p in gp:
            if p in seen:
                continue
            q = _dq([p])
            seen.add(p)
            pts = []
            while q:
                cx0, cy0 = q.popleft()
                pts.append((cx0, cy0))
                for nx in range(cx0 - 8, cx0 + 9):
                    for ny in range(cy0 - 8, cy0 + 9):
                        if (nx, ny) in gpset and (nx, ny) not in seen:
                            seen.add((nx, ny))
                            q.append((nx, ny))
            if len(pts) < 10:
                continue
            mx = sum(a for a, _ in pts) // len(pts)
            my = sum(b for _, b in pts) // len(pts)
            d_ic = ((mx - 238) ** 2 + (my - 282) ** 2) ** 0.5
            if d_ic < 50:
                continue
            cands.append((d_ic, mx, my))
        cands.sort()
        return cands

    def enter_via_annulus(self, map_im):
        """Click a green-annulus star pip; entered == screen diff > 15000
        (the tSYSSCR9* measured threshold)."""
        if map_im is None:
            return None
        cands = self.annulus_pips(map_im)
        self.log(f"annulus pips: {len(cands)} nearest={cands[:3]}")
        tried = []
        for cd, x, y in cands[:6]:
            tried.append((x, y))
            self.send(["click", str(x), str(y)])
            time.sleep(2.5)
            im = self.grab("sys_try")
            d = self.diff_px(map_im, im)
            self.log(f"annulus pip click ({x},{y}) screen diff {d}")
            if d > 15000:
                return im
        self.log(f"no annulus pip entered a view; tried {tried}")
        return None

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
        leg = rec["leg"]
        ecx = regs.get("ecx")
        esi = regs.get("esi")
        if leg == "q11_item" and ecx and P0 < ecx < 0x10000000:
            # window identity check: magic + class name at +0x20
            head = self.dump_mem(ecx, 0x30, f"{tag}_winhead")
            if head and len(head) >= 0x2A:
                rec["win_magic"] = R299.hx(struct.unpack_from("<I", head, 0)[0])
                rec["win_name"] = head[0x20:0x2a].split(b"\x00")[0] \
                    .decode("latin1", "replace")
            cam = self.dump_mem(ecx + 0x4e40, 0xF0, f"{tag}_cam")
            if cam and len(cam) >= 0xF0:
                rec["mat_4e46"] = [round(v, 6) for v in
                                   struct.unpack_from("<9f", cam, 0x06)]
                rec["focal_4e6e"] = struct.unpack_from("<f", cam, 0x2e)[0]
                rec["a4f16"] = struct.unpack_from("<f", cam, 0xD6)[0]
                rec["a4f1a"] = struct.unpack_from("<f", cam, 0xDA)[0]
                rec["a4f1e"] = struct.unpack_from("<f", cam, 0xDE)[0]
                rec["w4f20_4f26"] = list(struct.unpack_from("<4H", cam, 0xE0))
                rec["mat_4eea"] = [round(v, 6) for v in
                                   struct.unpack_from("<9f", cam, 0xAA)]
            gate = self.dump_mem(ecx + 0x504a, 4, f"{tag}_gate")
            if gate and len(gate) >= 4:
                rec["gate_504a"] = struct.unpack_from("<I", gate, 0)[0]
            cnt = self.dump_mem(ecx + 0x1d32, 4, f"{tag}_cnt")
            if cnt and len(cnt) >= 4:
                rec["item_count"] = struct.unpack_from("<I", cnt, 0)[0]
            if esi and P0 < esi < 0x10000000:
                it = self.dump_mem(esi, 0x35, f"{tag}_item")
                if it and len(it) >= 0x35:
                    rec["item_kind"] = it[0]
                    rec["item_rec_ptr"] = struct.unpack_from("<I", it, 1)[0]
                    rec["item_scale"] = struct.unpack_from("<I", it, 0x0F)[0]
                    rec["item_vis"] = struct.unpack_from("<I", it, 0x23)[0]
                    rec["item_25"] = struct.unpack_from("<i", it, 0x25)[0]
                    rec["item_x27"] = struct.unpack_from("<i", it, 0x27)[0]
                    rec["item_y29"] = struct.unpack_from("<i", it, 0x29)[0]
                    rec["item_depth2f"] = struct.unpack_from("<f", it, 0x2F)[0]
                    rec["item_idx31"] = it[0x31]
                    rec["item_flags33"] = it[0x33]
                    rp = rec["item_rec_ptr"]
                    if P0 < rp < 0x10000000:
                        rb = self.dump_mem(rp, 0x18, f"{tag}_rec")
                        if rb and len(rb) >= 0x18:
                            rec["rec_bytes"] = rb.hex()
                            rec["rec_xyz_lo"] = [
                                round(v, 2) for v in
                                struct.unpack_from("<3f", rb, 0x14)]
                            rec["rec_xyz_mid"] = [
                                round(v, 2) for v in
                                struct.unpack_from("<3f", rb, 0x08)]
                    # D44: the per-item world-position table row
                    if rec["item_flags33"] & 0x10:
                        rowno = rec["item_idx31"] >> 24
                        tb = self.dump_mem(ecx + 0x4F80 + 12 * rowno, 12,
                                           f"{tag}_pos{rowno}")
                        if tb and len(tb) >= 12:
                            rec["pos_table_row"] = rowno
                            rec["pos_xyz"] = [round(v, 2) for v in
                                              struct.unpack("<3f", tb)]
                    self.log(
                        f"STOP {tag} ITEM kind={rec.get('item_kind')} "
                        f"flags={rec.get('item_flags33')} "
                        f"rec=0x{rec.get('item_rec_ptr', 0):x} "
                        f"xyzlo={rec.get('rec_xyz_lo')} "
                        f"pos={rec.get('pos_xyz')} "
                        f"gate={rec.get('gate_504a')} cnt={rec.get('item_count')} "
                        f"mat0={rec.get('mat_4e46', ['?'])[0]} "
                        f"focal={rec.get('focal_4e6e')} "
                        f"cw={rec.get('w4f20_4f26')}")
        elif leg in ("q11_mcopyA", "q11_mcopyB", "q11_mbld"):
            reg = {"q11_mcopyA": regs.get("eax"), "q11_mcopyB": regs.get("ecx"),
                   "q11_mbld": regs.get("edx")}[leg]
            rec["matbase"] = R299.hx(reg) if reg else None
            if reg and P0 < reg < 0x10000000:
                mb = self.dump_mem(reg + 0x4E46, 0x24, f"{tag}_mat")
                if mb and len(mb) >= 0x24:
                    rec["mat_before"] = [round(v, 6) for v in
                                         struct.unpack("<9f", mb)]
                src = self.dump_mem(reg + (0x4EEA if leg == "q11_mcopyA"
                                           else 0x56E), 0x24, f"{tag}_src")
                if src and len(src) >= 0x24:
                    rec["src_mat"] = [round(v, 6) for v in
                                      struct.unpack("<9f", src)]
            self.log(f"STOP {tag} MATBASE={rec['matbase']} "
                     f"before={rec.get('mat_before')}")
        else:
            self.log(f"STOP {tag} leg={leg} eip={rec['eip_file_off']} "
                     f"regs={rec['regs']}")
        self.events.append(rec)
        with open(op.join(self.out, "q11_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        self.req("EXEC RUN", 20.0)
        return rec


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
    s = Q11(A())
    s.out = op.join(ROOT, "work/r1",
                    f"tQ11NEB-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(op.join(s.out, "save"), exist_ok=True)
    s.savedir = op.join(s.out, "save")
    s.logp = op.join(s.out, "session.log")
    s.dbl = op.join(s.out, "dosbox.out")
    s.ptylog = op.join(s.out, "mcp-pty.log")
    s.transcript = op.join(s.out, "mcp-transcript.txt")
    s.pty_off = 0
    s.events = []
    s.legs = list(LEGS)
    s.pay = open(R299.R293.PAYLOAD, "rb").read()
    s.log(f"tQ11NEB out={s.out} legs={ {k: hex(P0 + v) for k, v in LEGS.items()} }")
    # stale-display guard (tP9Q10)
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
    summary = {"stops": 0, "kinds": {}, "windows": {}}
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
        # ---- enter the SYSTEM VIEW (BG2/D44 need the view painting) ----
        # ATTEMPT 1 LESSON (run 20261222-223719): FLEET row-1 jump (diff
        # 64740) landed in the PLANET view — that row was a kind-3 (planet)
        # row; kind-3 rows navigate to the planet view where 0x1c290 NEVER
        # runs (tP9SHIPGONE:587 "kind 3 -> planet view"). ATTEMPT 2/3 LESSON
        # (runs 225045/231329): the green-annulus pip click SELECTS on the
        # galaxy map but never enters a system view (6 pips x 2 passes, all
        # diffs <= 384 px = repaint only; tSYSSCR9g verdicts carry no
        # entered=True either). THE PROVEN ENTRY IS tP9SHIPGONE's (ran
        # 20261222-145312, W3 paint leg fired kinds {4:9}): FLEET rail
        # 553,184 -> click a KIND-4 (state==4 in-system) SHIP row ->
        # 0x51ff6 SET-STATE 16 system view. Row y = 47 + 106*ivis + 50.
        # THE LEG IS THE ENTRY ORACLE: arm q11_item FIRST, then try rows;
        # 0x1c290 fires only while the system view paints, so first-fire ==
        # entered. Planet-view rows fire nothing and escape back to fleet.
        map_im = s.grab("map_baseline")
        if not s.close_eventwin():
            s.log("eventwin close failed (nonfatal, continuing)")
        s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
        time.sleep(2.5)
        fim = s.grab("fleet_open")
        fd = s.diff_px(map_im, fim) if fim else 0
        s.log(f"FLEET rail click diff={fd}")
        s.legs = ["q11_item"]
        if not s.arm_census(s.legs):
            s.log("NEGATIVE: arm_census failed")
            return 1
        s.req("EXEC RUN", 20.0)
        entered = False
        for row_y in (96, 202, 308, 414):
            fired = False
            t0 = time.time()
            while time.time() - t0 < 40 and not fired:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    fired = True
                    break
                s.send(["click", "200", str(row_y)])
                time.sleep(1.5)
                s.send(["click", "236", "240"])   # canvas pulse (repaint)
                time.sleep(1.5)
            if fired:
                # the guest is STOPPED at the leg — bank the entry stop now
                # (bank_cold re-arms + RUNs, so window 1 continues cleanly).
                time.sleep(1.5)
                s.pty_new()
                s.bank_cold(f"cl#{len(s.events)}")
                entered = True
                s.log(f"ENTERED system view via fleet row y={row_y} "
                      f"(q11_item fired)")
                break
            s.log(f"fleet row y={row_y}: no fire (planet view or miss) — "
                  "escape back")
            s.send(["key", "Escape"])
            time.sleep(1.5)
            s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
            time.sleep(2.0)
        if not entered:
            s.log("NEGATIVE: no fleet row entered the system view")
            s.disarm_run("q11-nofire")
            return 1
        s.grab("system_view_entered")
        # ---- WINDOW 1: keep firing the item leg for more items ----
        t0 = time.time()
        while time.time() - t0 < 180 and len(s.events) < args.cap:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                s.bank_cold(f"cl#{len(s.events)}")
                continue
            # pulse to keep repaints coming (tP9SHIPGONE law: paint capture
            # windows MUST pulse; SDL rejects synthetic MotionNotify so a bare
            # warp is not a pulse — a real Button press is. Pulse target
            # (236,240) = canvas centre, empty space away from the right rail
            # (x>=474), the bottom button row, and the corner info panels.)
            s.send(["click", "236", "240"])
            time.sleep(1.2)
        items = [e for e in s.events if e.get("leg") == "q11_item"]
        # WINDOW 2: the three matrix-provenance legs (cap 6) — which site
        # writes win+0x4e46 during a live view, and does it ever change.
        mats = []
        s.disarm_run("q11-items")
        s.legs = ["q11_mcopyA", "q11_mbld", "q11_mcopyB"]
        if s.arm_census(s.legs):
            s.req("EXEC RUN", 20.0)
            t0 = time.time()
            while time.time() - t0 < 120 and len(mats) < 6:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    time.sleep(1.5)
                    s.pty_new()
                    mats.append(s.bank_cold(f"m#{len(mats)}"))
                    continue
                s.send(["warp", "236", "240"])
                time.sleep(1.2)
        s.log(f"stops={len(s.events)} item-stops={len(items)} mat-stops={len(mats)}")
        # ---- BG2-C: gate OFF via SM write + screenshot pair ----
        gate_w = None
        for e in reversed(items):
            if e.get("regs", {}).get("ecx"):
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
            s.log(f"BG2C win=0x{gate_w:x} gate before={g0v:#x}" if g0v is not None
                  else "BG2C gate read FAILED")
            lines, ok, hdr = s.req(
                f"EXEC SM {s.csseg:04X}:{gate_w + 0x504a:08X} D:0", 15.0)
            g1 = s.dump_mem(gate_w + 0x504a, 4, "gate_after")
            g1v = struct.unpack_from("<I", g1, 0)[0] if g1 and len(g1) >= 4 else None
            s.log(f"BG2C SM D:0 hdr={hdr} gate after={g1v:#x}" if g1v is not None
                  else f"BG2C SM hdr={hdr} readback FAILED")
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
        s.disarm_run("q11")
        kinds = {}
        for e in items:
            kinds[e.get("item_kind")] = kinds.get(e.get("item_kind"), 0) + 1
        summary["stops"] = len(s.events)
        summary["kinds"] = kinds
        summary["item_stops"] = [
            {k: e.get(k) for k in ("tag", "item_kind", "item_flags33",
                                   "item_rec_ptr", "rec_xyz_lo", "pos_xyz",
                                   "item_x27", "item_y29", "item_depth2f",
                                   "mat_4e46", "focal_4e6e", "w4f20_4f26",
                                   "gate_504a", "item_count", "win_name")}
            for e in items]
        summary["matrix_stops"] = [e for e in mats]
        with open(op.join(s.out, "q11_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        s.log(f"SUMMARY stops={summary['stops']} kinds={kinds}")
        rc = 0 if items else 1
        s.log(f"PHASE rc={rc}")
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
