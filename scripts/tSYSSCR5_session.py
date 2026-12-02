#!/usr/bin/env python3
"""tSYSSCR-5 — DEBUGGER-LEG WITNESS AT THE STATE-16 PAINT BLITS (S2b/S3).

Legs (file offsets, lin = P0 + off):
  embl1   0x2837d  emblem TABLE/RAW blit call 0x5d5a1 (state-16 paint fn
                   0x26b8f..0x28e6e; args esp: win+4, shape, 0, libA, libB,
                   0x48c44lin, 0, 0x10000, 0x10000, flag — esp-traced
                   docs/re/_wip_tSYSSCR5.md F5a)
  embl2   0x283cd  emblem RAW blit call 0x5caac (record byte[rec+2])
  child4  0x26eda  child-widget paint dispatch call [ecx+4] msg 0xfffffe2d
                   (eax=child window, ecx=[eax+0xa7] vtable) — the F10
                   fallback painter; the vtable TARGET addr names the painter
  listblit 0x2cdcc S3 planets-list scaled blit (scale 0x5555, tSYSSCR-3)
  scaled  0x5d5a1  the scaled blitter ENTRY (catches every scaled blit incl
                   0x2cb72/0x2ce9c/0x509fd; scale args at esp+0x1c/+0x20)

AT EACH STOP (custom bank, dumps BEFORE resume):
  regs; [esp+0..0x2c] the blit args; per-leg shape decode
  (shape=[esp+4]: hdr 0x40 + rec0 hdr at shape+[shape+8]); mgr slot table
  ds:0x9f10c+4k (k=0..7) + mgr+0x2ee0; lib handles ds:0x4846a+0x40;
  slot words ds:0x6fd44+0x40; ACTIVE TABLE ds:0x8308 256B; for child4 the
  vtable [ecx] 16B ([ecx+4] = paint fn linear).
DS BASE 0x242000 (pointer law); MGR linear 0x2DE10C verified vs save-RAM name
table (F5b) at session start via the ring save BEFORE arming.

Laws honoured: t303 census (arm only around polled clicks, bank cap 6),
t302 resume protocol (via resume_and_rearm), t304 core=normal conf, t305
FirePat detection, t286 BREAK lottery relaunch (live_attempt attempts=2),
scratch game-wp only, private Xvfb :97, -time-limit, kill recorded PIDs.

Exit 0 = embl1 or child4 banked with arg dumps; 1 = negative; 2 harness.
"""
import json
import os
import os.path as op
import struct
import sys
import time
import types

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0
DSB = 0x242000
MGR = DSB + 0x9F10C
TABLE8308 = DSB + 0x8308
HANDLES = DSB + 0x4846A
SLOTS = DSB + 0x6FD44

L.LEGS.update({
    "embl1": 0x2837D,
    "embl2": 0x283CD,
    "child4": 0x26EDA,
    "listblit": 0x2CDCC,
    # CONTROL leg (t308-verified cold leg: fires 1x per ENTERED galaxy-map
    # star click, DAT_43504 store, fn 0x28e70). Session 1's zero-fire verdict
    # is WEAK without it — session 2 arms it and expects >=1 on the star click.
    "ctrl43504": 0x28EC2,
    # COSMOSWnd slot-2 msg handler (t305: fired 41-106x in system views).
    # Prologue 0x26b34: esi=eax(win), msg=dx ([esp+0x38]). Logging dx at each
    # stop names the msg stream the state-16 window ACTUALLY receives, so the
    # msg->branch map (0x26b4b chain: <0x1a->0x27dca, <=0x1a?->0x271da,
    # <0x3b->0x27d2a, <=0x3b->0x27a18, <0x3e->0x27cce, <=0x3e->0x27824,
    # <=0x3f->0x27ad2, ==0x42->0x27b87, else fallthrough 0x26b8f) can be
    # resolved offline instead of by arming every branch.
    "cosmsg": 0x26B34,
    # paint-path entry legs (session 2): state-16 paint fn entry + backdrop
    # blit. If embl1 stays silent while these fire, the header disc is NOT
    # 0x2837d (F10 child-vtable route becomes primary).
    "paint16": 0x26B8F,
    "backdrop": 0x26F10,
})


def hx(v):
    return hex(v) if isinstance(v, int) else None


def bank_stop5(self, tag):
    """Custom bank: FULL arg dumps BEFORE resume, then t302 resume protocol."""
    rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
    regs = {}
    for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp"):
        regs[r] = self.read_reg(r)
    rec["regs"] = {k: hx(v) for k, v in regs.items()}
    eip = regs.get("eip")
    rec["leg"] = self.attribute(eip) if eip else None
    rec["eip_file_off"] = hx(eip - P0) if eip and eip > P0 else None
    try:
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            b = self.dump_mem(esp, 0x30, f"{tag}_esp")
            if b and len(b) >= 0x30:
                a = struct.unpack("<12I", b[:0x30])
                rec["args"] = [hx(x) for x in a]
                leg = rec["leg"]
                # arg layout at the CALL-site legs (embl1/embl2/listblit):
                # [esp+4]=shape, [esp]=dest (embl: win+4; listblit: lea'd rect
                # buffer ptr). LEG 'scaled' sits at the 0x5d5a1 ENTRY: [esp]=
                # return addr, args shift +1 (win+4=[esp+4], shape=[esp+8],
                # scales=[esp+0x24]/[esp+0x28], flag=[esp+0x2c]).
                off = 1 if leg == "scaled" else 0
                shape = a[1 + off]
                if leg == "scaled":
                    rec["ret0"] = hx(a[0])
                    rec["scales"] = [hx(a[9]), hx(a[10])]
                    rec["flag"] = hx(a[11])
                if leg == "listblit":
                    rp = a[0]
                    rec["rect_ptr"] = hx(rp)
                    if P0 < rp < 0x10000000:
                        rb2 = self.dump_mem(rp, 0x10, f"{tag}_rect")
                        if rb2 and len(rb2) >= 0x10:
                            rec["rect"] = list(struct.unpack("<4i", rb2))
                if leg in ("embl1", "embl2", "listblit", "scaled",
                           "backdrop") and P0 < shape < 0x10000000:
                    sb = self.dump_mem(shape, 0x40, f"{tag}_shape")
                    if sb and len(sb) >= 0x18:
                        rec["shape_hdr"] = [hx(x) for x in
                                            struct.unpack("<16I", sb[:0x40])]
                        r0 = struct.unpack_from("<I", sb, 8)[0]
                        if 0 <= r0 < 0x100000:
                            rb = self.dump_mem(shape + r0, 0x18,
                                               f"{tag}_rec0")
                            if rb and len(rb) >= 0x18:
                                L0, T0, R0, B0 = struct.unpack("<4i", rb[:16])
                                rec["rec0"] = {"off": hx(r0), "L": L0, "T": T0,
                                               "R": R0, "B": B0,
                                               "w": R0 - L0 + 1,
                                               "h": B0 - T0 + 1}
                        # shape+0x320 area holds the size word per 0x1fc34
                        # (mgr+ebx*4+0x320 law applies to the MGR, not shape)
                if leg == "child4":
                    ecx = regs.get("ecx")
                    eax = regs.get("eax")
                    if ecx and P0 < ecx < 0x10000000:
                        vb = self.dump_mem(ecx, 0x10, f"{tag}_vtbl")
                        if vb and len(vb) >= 8:
                            v0, v4 = struct.unpack("<2I", vb[:8])
                            rec["vtable"] = {"ptr": hx(ecx), "slot0": hx(v0),
                                             "slot4_paint": hx(v4),
                                             "slot4_file": hx(v4 - P0)
                                             if v4 > P0 else None}
                    if eax and P0 < eax < 0x10000000:
                        wb = self.dump_mem(eax, 0x30, f"{tag}_child")
                        if wb and len(wb) >= 0x30:
                            nm = wb[0x20:0x2C].split(b"\x00")[0] \
                                .decode("latin1", "replace")
                            rec["child"] = {"ptr": hx(eax), "name": nm,
                                            "magic_ok": struct.unpack_from(
                                                "<I", wb, 0)[0] == 0x12345678}
                # window record for blit legs (arg0 = win+4)
                win = a[0] - 4
                if leg in ("embl1", "embl2", "listblit", "scaled") and \
                        P0 < win < 0x10000000:
                    wb = self.dump_mem(win, 0x30, f"{tag}_win")
                    if wb and len(wb) >= 0x30:
                        nm = wb[0x20:0x2C].split(b"\x00")[0] \
                            .decode("latin1", "replace")
                        rec["win"] = {"ptr": hx(win), "name": nm,
                                      "magic_ok": struct.unpack_from(
                                          "<I", wb, 0)[0] == 0x12345678}
                # globals (identical across stops but cheap and decisive)
                mb = self.dump_mem(MGR, 0x20, f"{tag}_mgr")
                if mb and len(mb) >= 0x20:
                    rec["mgr_slots0_7"] = [hx(x) for x in
                                           struct.unpack("<8I", mb[:0x20])]
                mb2 = self.dump_mem(MGR + 0x2EE0, 0x10, f"{tag}_mgrst")
                if mb2 and len(mb2) >= 0x10:
                    rec["mgr_state"] = [hx(x) for x in
                                        struct.unpack("<4I", mb2)]
                hb = self.dump_mem(HANDLES, 0x40, f"{tag}_handles")
                if hb and len(hb) >= 0x40:
                    hw = struct.unpack("<16I", hb[:0x40])
                    rec["lib_handles"] = [hx(x) for x in hw]
                sbw = self.dump_mem(SLOTS, 0x40, f"{tag}_slots")
                if sbw and len(sbw) >= 0x40:
                    rec["slot_words"] = [hx(x) for x in
                                         struct.unpack("<32H", sbw[:0x40])]
                tb = self.dump_mem(TABLE8308, 0x100, f"{tag}_table8308")
                if tb and len(tb) >= 0x100:
                    rec["table8308"] = tb.hex()
    except Exception as e:  # NEVER block the resume
        rec["dump_error"] = repr(e)[:200]
    self.log(f"STOP5 {tag} leg={rec['leg']} eip_file={rec['eip_file_off']} "
             f"args={rec.get('args')} rec0={rec.get('rec0')} "
             f"win={rec.get('win', {}).get('name')} "
             f"paint={rec.get('vtable', {}).get('slot4_file')}")
    self.hits.append(rec)
    with open(op.join(self.out, "hits.json"), "w") as fh:
        json.dump(self.hits, fh, indent=1)
    self.resume_and_rearm(rec.get("leg"))
    return rec


class Dbg5(D.DbgSession):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.s.bank_stop = types.MethodType(bank_stop5, self.s)

    def run_phases(self):
        base = [p for p in self.phases if p != "viewrepaint"]
        if base != self.phases:
            saved, self.phases = self.phases, base
            try:
                res = super().run_phases()
            finally:
                self.phases = saved
        else:
            res = super().run_phases()
        if "viewrepaint" not in self.phases:
            return res
        s = self.s
        # ON MAP now (star phase escaped). Arm, click a star (view-open paint
        # INSIDE the window), then FORCE repaints: arrow keys rotate the dial
        # (tNGS dial law: L/R world-Y, U/D world-X) -> field+header repaint.
        if res is None:
            return None
        if not s.assert_on_map("vr_prearm"):
            res["viewrepaint"] = {"skipped": "not_on_map"}
            return res
        if not s.arm_census(self.legs):
            res["viewrepaint"] = {"skipped": "arm"}
            return res
        s.req("EXEC RUN", 20.0)
        time.sleep(0.5)
        im0 = s.grab("vr_map")
        cands = self.star_candidates(im0) if im0 is not None else []
        if cands:
            _, xx, yy = cands[0]
            s.send(["click", str(int(xx)), str(int(yy))])
            s.log(f"VIEWREPAINT star click ({xx},{yy}) inside armed window")
        time.sleep(2.0)
        for k in ("Down", "Down", "Up", "Up", "Left", "Right"):
            s.send(["key", k])
            time.sleep(0.7)
        recs = s.census_window("viewrepaint", self.window)
        s.disarm_run("viewrepaint")
        s.persist()
        res["viewrepaint"] = {"stops": None if recs is None else len(recs)}
        return res


def attempt(tag, legs, phases, window, disp, port, tl, settle, star_max):
    """Copy of D.live_attempt with Dbg5 injected (bank_stop5)."""
    import socket
    ds = Dbg5(tag, legs, phases, window, disp, port, tl, settle, star_max)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR5 dbg-session start out={s.out} legs={legs} "
              f"phases={phases} window={window}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s before BREAK")
        time.sleep(settle)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost — relaunch")
            return 1
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"post-lottery RUN hdr={hdr}")
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        time.sleep(settle)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        if not rows or not rows[-1].get("recs"):
            s.log("NEGATIVE: ring has no ship records")
            return 1
        mem = s.read_mem(rows[-1]["path"])
        if mem is None:
            s.log("NEGATIVE: ring save unreadable")
            return 1
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} "
              f"(expect {hex(L.EXPECT_BASE)})")
        if B != L.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — armed addresses invalid")
            return 1
        # VERIFY the mgr identity in the LIVE ring save before arming
        H = _find_h(mem)
        if H is None:
            s.log("NEGATIVE: BDA H not found in ring save")
            return 1
        name = mem[DSB + 0x9F10C + 0x7D0 + H:
                   DSB + 0x9F10C + 0x7D0 + H + 18].split(b"\x00")[0]
        s.log(f"MGR PRECHECK: slot0 name={name!r} (expect SMRACE19.SHP)")
        rec = {"mgr_slot0": name.decode("latin1", "replace")}
        with open(op.join(s.out, "mgr_precheck.json"), "w") as fh:
            json.dump(rec, fh)
        s.legs = legs
        s.census = True
        s.pay = open(L.R293.PAYLOAD, "rb").read()
        ph_res = ds.run_phases()
        if ph_res is None:
            return 2
        s.probes.append({"probe": "phases", "result": {
            k: (v if isinstance(v, dict) else
                (0 if v is None else len(v))) for k, v in ph_res.items()}})
        ds.whole_log_census()
        # verdict: any embl1/child4 stop with arg dumps
        good = [h for h in s.hits if h.get("leg") in
                ("embl1", "child4", "listblit", "scaled") and h.get("args")]
        verdict = {"pass": bool(good), "n_stops": len(s.hits),
                   "n_good": len(good),
                   "legs": sorted({str(h.get("leg")) for h in s.hits})}
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(verdict, fh, indent=1)
        s.log(f"VERDICT {json.dumps(verdict)}")
        rc = 0 if good else 1
        return rc
    finally:
        ds.teardown()


def _find_h(mem):
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    return hs[0] if len(hs) == 1 else None


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR5")
    ap.add_argument("--phases", default="baseline,star3,hold")
    ap.add_argument("--window", type=int, default=100)
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55997)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--star-max", type=int, default=3)
    ap.add_argument("--attempts", type=int, default=2)
    a = ap.parse_args()
    legs = ["embl1", "embl2", "child4", "listblit", "ctrl43504",
            "paint16", "backdrop"]
    rc = D.preflight(legs)
    if rc:
        return rc
    with __import__("socket").socket() as sk:
        sk.setsockopt(__import__("socket").SOL_SOCKET,
                      __import__("socket").SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===")
        rc = attempt(a.tag + f"-a{att}", legs, a.phases.split(","),
                     a.window, a.disp, a.port, a.tl, a.settle, a.star_max)
        print(f"attempt {att} rc={rc}")
        if rc == 0:
            return 0
        if rc == 2:
            return 2
    return 1


if __name__ == "__main__":
    sys.exit(main())
