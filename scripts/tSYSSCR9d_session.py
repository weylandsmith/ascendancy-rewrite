#!/usr/bin/env python3
"""tSYSSCR-9D — BPX THE SHIP ARM (no pixel arms; F34/F36 refuted that geometry).

QUESTION (docs/re/_wip_tSYSSCR8.md F36/F37, STATE.md tSYSSCR-9D): during a
system-view ENTRY + repaints, does fn 0x14bc0's SHIP-ROW ARM (edi sign-clear
path 0x14d07..0x14f2d) ever RUN, and what is the live ROW OBJECT the arm reads
(settles F36(2): cross-stride reads on the 123-B grid record vs a larger
embedded struct)?

LEGS (payload file offsets; code-linear = file + P0 0x1bf450, NO +H — the
r299 BP law `EXEC BP CS:<P0+off>`, verified bytes this session vs
work/ascend_payload.bin):
  mode_gate  0x164ba  `cmp byte [ebp+0xb9],2` at the SOLE caller 0x164ee of
                      fn 0x14bc0 (F38: exactly one caller). Mode 2 -> ebx=0
                      -> je 0x14d07 SHIP ARM; mode 3 -> ebx=-1 SPHERE ARM.
                      AT THIS STOP: ebp = window record (mov ebp,eax 0x16428),
                      [ebp+0xac] = the pointer the call passes in edx ->
                      fn 0x14bc0's esi ROW OBJECT, [ebp+0xb5] = rect source,
                      [ebp+0x18] = the lib word for the post-call 0x1fc34.
                      Fires for EVERY row paint in BOTH modes -> the hit
                      count + mode byte is the decisive "did mode 2 ever run"
                      datum, and its [ebp+0xac] dump settles F36(2) EVEN IF
                      ship_arm never fires.
  ship_arm   0x14d07  `mov eax,[esi+0x54]` — first insn of the ship arm; at
                      the stop esi = the row object (prologue 0x14bcd mov
                      esi,edx already ran). esi window 0x00..0xb0 dumped.
  raw_blit   0x14f28  `call 0x5caac` — the NON-OWN raw smship blit.
  pip_call   0x53dd8  pip helper ENTRY; ret0 disambiguates caller:
                      0x14c9c = sphere-arm pip call, 0x14f51 = ship-arm pip
                      call, 0x1d944 = the OTHER 0x53dd8 caller fn 0x1d85a
                      (measured live t9dA-a1 — a NON-row-painter pip user).
                      pip_helper 0x53e58 DROPPED as a leg (a1 FREEZE LAW, see
                      HL note): it is the call target INSIDE 0x53dd8's body
                      and its stop render was below the FirePat token floor.
Last-4 tokens 4010/590a/4157/4378/3228 pairwise unique (law 9).

MACHINERY: r299 census mode (arm_census BREAK+pmode gate, re-arm-all per stop,
whole-log pty census = authoritative hit counts even past the bank cap).
Per-leg BANK QUOTAS: a leg hits s.witnessed once its quota is banked, so
resume_and_rearm (census mode re-arms all non-witnessed) DROPS it — hot legs
cannot starve ship_arm. Banked-stop dumps: regs, esp 0x140 code-stack scan,
esi-0x40..+0x180 window, and for mode_gate the ebp+0xa0..0xe0 window plus the
DEREFERENCED [ebp+0xac] row-object window (the F36(2) settle).

DRIVE: fresh Xvfb (F28/F29), entry gate = star candidates, close_eventwin,
arm on the bare map, RUN, click cands[0] (VEGA k=0 per F35), 4 repaint pulses,
then disarm + whole-log census. rc 0 = mode_gate>=1 (decisive datum banked).
"""

import json
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0
MYLEGS = {
    "fn_entry":   0x14bc0,   # fn 0x14bc0 ENTRY: edi = mode arg (sign set =
                             # sphere path, clear = ship arm), edx = ROW
                             # OBJECT arg (esi not yet set — dump edx-deref).
                             # Fires for EVERY row paint BOTH modes:
                             # entry-count vs ship_arm-count = the mode split.
                             # (a1 EVIDENCE: t9d's sphere fire stack top
                             # 0x14c75 sits under 0x32aa2's vtable call
                             # `call dword [esi+0x8fa]` — fn 0x14bc0 IS
                             # reached through a vtable, so the E8-caller
                             # 0x164ee mode_gate is NOT guaranteed on the
                             # view-entry paint path; fn_entry is.)
    "mode_gate":  0x164ba,
    "ship_arm":   0x14d07,
    "raw_blit":   0x14f28,
    "pip_call":   0x53dd8,
}
L.LEGS.update(MYLEGS)          # arm_all/fire_pats read the shared dict
LEG_ORDER = ["fn_entry", "mode_gate", "ship_arm", "raw_blit", "pip_call"]
QUOTA = {"fn_entry": 3, "mode_gate": 2, "ship_arm": 3, "raw_blit": 1,
         "pip_call": 2}
CAP_TOTAL = 11
# a1 FREEZE LAW (run dbg-tSYSSCR9dA-a1): pip_helper 0x53e58 is the call
# TARGET inside pip_call 0x53dd8's body — banking pip_call then RUN re-stopped
# instantly at pip_helper, and because 0x213228/0x2132A8 share the "2132"
# prefix ncurses redrew only "A8" (2 chars < FirePat's 4-char floor): the stop
# was INVISIBLE to pty pattern detection and the guest sat frozen. Detection
# here is therefore the BARE HL_STOP marker (emitted ONLY on the stop line,
# debug.cpp:1586-87, token-length independent) + EV-eip ATTRIBUTION.
HL = L.HL_STOP

ROW_FIELDS = (0x14, 0x16, 0x52, 0x54, 0x56, 0x57, 0x88, 0x8c, 0x98, 0xa7)


def row_fields(buf, base):
    """Decode the F36 gate fields from a buffer whose `base` offset is the
    row-object origin (buf[base+off]); returns {off: value} + name@+0x24."""
    out = {}
    for off in ROW_FIELDS:
        p = base + off
        if p + 4 <= len(buf):
            out[hex(off)] = struct.unpack_from("<I", buf, p)[0]
    if base + 0x24 + 24 <= len(buf):
        nm = buf[base + 0x24:base + 0x40].split(b"\x00")[0]
        out["name_at24"] = nm.decode("latin1", "replace")
    return out


def make_bank(s):
    """Custom bank_stop: my dumps FIRST, then the r299 resume/rearm."""
    def bank(tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {r: s.read_reg(r) for r in
                ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                 "esp")}
        rec["regs"] = {k: (hex(v) if v is not None else None)
                       for k, v in regs.items()}
        eip = regs.get("eip")
        rec["eip_file_off"] = (eip - P0) if (eip and eip > P0) else None
        rec["leg"] = s.attribute(eip) if eip else None
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 0x140, f"{tag}_esp")
            if eb and len(eb) >= 8:
                chain = []
                for o in range(0, 0x110, 4):
                    v = struct.unpack_from("<I", eb, o)[0]
                    if P0 <= v < L.CODE_END:
                        chain.append(hex(v - P0))
                rec["code_stack"] = chain
        # ROW OBJECT: at ship_arm/raw_blit/pip_call it's esi (set by the
        # prologue); at fn_entry it's the edx ARG (prologue not yet run).
        rowp = regs.get("edx") if rec["leg"] == "fn_entry" \
            else regs.get("esi")
        if rowp and P0 < rowp < 0x40000000:
            wb = s.dump_mem(rowp - 0x40, 0x1C0, f"{tag}_row")
            if wb and len(wb) >= 0x1C0:
                rec["rowp"] = hex(rowp)
                rec["rowp_00_b0_hex"] = wb[0x40:0x40 + 0xb0].hex()
                rec["rowp_fields"] = row_fields(wb, 0x40)
        ebp = regs.get("ebp")
        if ebp and P0 < ebp < 0x40000000:
            wb2 = s.dump_mem(ebp, 0xE0, f"{tag}_ebp")
            if wb2 and len(wb2) >= 0xC0:
                rec["ebp"] = hex(ebp)
                rec["ebp_b9_mode"] = wb2[0xb9]
                rec["ebp_dwords_a4_d0"] = [hex(x) for x in
                                           struct.unpack_from(
                                               "<11I", wb2, 0xa4)][::1]
                rp2 = struct.unpack_from("<I", wb2, 0xac)[0]
                rec["ebp_ac_rowp"] = hex(rp2)
                if P0 < rp2 < 0x40000000 and rp2 != rowp:
                    rb = s.dump_mem(rp2 - 0x40, 0x1C0, f"{tag}_ebprow")
                    if rb and len(rb) >= 0x1C0:
                        rec["ebp_ac_fields"] = row_fields(rb, 0x40)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.log(f"STOP {tag} leg={rec['leg']} eip={rec['eip_file_off'] and hex(rec['eip_file_off'])} "
              f"rowp={rec.get('rowp')} mode={rec.get('ebp_b9_mode')} "
              f"name={rec.get('rowp_fields', {}).get('name_at24')!r} "
              f"chain={rec.get('code_stack', [])[:4]}")
        leg = rec.get("leg")
        if leg is None:
            # unattributable stop (EV-eip not a leg): BPDEL * + re-arm all,
            # never resume onto a still-armed fired bp (t302 freeze law)
            s.req("EXEC BPDEL *", 15.0)
            s.witnessed.discard(None)
            s.arm_all([l for l in s.legs if l not in s.witnessed])
            s.req("EXEC RUN", 20.0)
            return rec
        n = sum(1 for h in s.hits if h.get("leg") == leg)
        if n >= QUOTA.get(leg, 2):
            s.witnessed.add(leg)
            s.log(f"QUOTA {leg} banked {n} -> dropped from re-arm set")
        s.resume_and_rearm(leg)
        # DRAIN: resume_and_rearm's own BREAK render carries an HL marker;
        # without this drain the bare-HL window detector banks a phantom stop
        # at wherever the recovery BREAK landed.
        time.sleep(0.5)
        s.pty_new()
        return rec
    return bank


def window(s, tag, seconds, cap):
    t_end = time.time() + seconds
    n = 0
    px = getattr(s, "pulse_xy", None)
    n_left = getattr(s, "pulse_clicks", 0) if px is not None else 0
    t_pulse = time.time() + 1.5
    while time.time() < t_end and n < cap:
        txt = s.pty_new()
        # a1 FREEZE LAW: detect the BARE HL_STOP marker (token-length
        # independent); attribute via EV-eip inside bank().
        if txt and HL in txt:
            time.sleep(1.0)
            s.pty_new()
            s.bank_stop(f"{tag}#{n}")
            n += 1
            continue
        # STUCK GUARD (a1 freeze law): EXEC answers while RUNNING on this
        # build (r299 BPDEL note), so read_reg can't detect a freeze; use
        # BREAK every ~20 idle s: if the guest was frozen at a leg, the BREAK
        # lands there and EV-eip attributes it -> bank; else RUN again.
        if time.time() - t_pulse > 20 and n < cap:
            if s.do_break():
                e = s.read_reg("eip")
                if e is not None and s.attribute(e):
                    s.log(f"STUCK-GUARD {tag}: BREAK landed on leg "
                          f"{s.attribute(e)} eip={hex(e)} -> banking")
                    s.bank_stop(f"{tag}#{n}_stuck")
                    n += 1
                    continue
                s.req("EXEC RUN", 20.0)
                time.sleep(0.5)
                s.pty_new()   # drain the BREAK landing render (HL marker)
            t_pulse = time.time() + 1.5
            continue
        if px is not None and n_left and time.time() >= t_pulse:
            s.log(f"PULSE {tag}#{n} at {px}")
            s.send(["click", str(int(px[0])), str(int(px[1]))])
            n_left -= 1
            t_pulse = time.time() + 1.5
            continue
        time.sleep(1.0)
    s.log(f"WINDOW {tag}: {n} stops banked ({seconds}s cap {cap})")
    return n


class S9(D.DbgSession):
    def run_phases(self):
        s = self.s
        s.census = True
        s.legs = list(LEG_ORDER)
        s.bank_stop = make_bank(s)
        res = {}
        if not s.assert_on_map("prearm"):
            return {"fail": "not_on_map"}
        s.close_eventwin()
        im0 = s.grab("ve_map")
        cands = self.star_candidates(im0) if im0 is not None else []
        if not cands:
            return {"fail": "no_star_candidates_after_gate", **res}
        if not s.arm_census(LEG_ORDER):
            return {"fail": "arm_failed", **res}
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} legs={LEG_ORDER}")
        # DRAIN the arm-time BREAK stop-render (contains an HL marker) so the
        # bare-HL window detector doesn't false-fire on it.
        time.sleep(1.5)
        s.pty_new()
        # PHASE 1: mapidle baseline (system view CLOSED -> expect ~0 fires)
        res["mapidle_stops"] = window(s, "idle", 25, 3)
        # PHASE 2: view entry + repaint pulses
        _, xx, yy = cands[0]
        s.pulse_xy = (xx, yy)
        s.pulse_clicks = 4
        s.send(["click", str(int(xx)), str(int(yy))])
        s.log(f"VIEWENTRY star click ({xx},{yy}) + 4 pulses armed")
        res["ve_stops"] = window(s, "ve", 240,
                                 max(1, CAP_TOTAL - res["mapidle_stops"]))
        s.pulse_xy = None
        s.pulse_clicks = 0
        im1 = s.grab("ve_after")
        res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
        s.log(f"VIEWENTRY screen diff={res['viewentry_diff']}")
        s.disarm_run("ve")
        return res


def attempt(tag, disp, port, tl, settle):
    ds = S9(tag, LEG_ORDER, [], 240, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR9d session start out={s.out}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s")
        time.sleep(settle)
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        on_map = False
        for k in range(3):
            time.sleep(settle if k == 0 else 4)
            im = s.grab(f"entry_gate{k}")
            cands = ds.star_candidates(im) if im is not None else []
            if cands:
                s.log(f"ENTRY-GATE ok: {len(cands)} star candidates")
                on_map = True
                break
            s.log(f"ENTRY-GATE miss {k}: Escape + reclick 318,333")
            s.send(["key", "Escape"])
            time.sleep(2)
            s.send(["click", "318", "333"])
        if not on_map:
            s.log("NEGATIVE: entry gate never reached the map — fail fast")
            return 1
        time.sleep(2)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        res = ds.run_phases()
        # whole-log pty census = authoritative per-leg fire counts
        whole = open(s.ptylog, "rb").read().decode("utf-8", "replace")
        counts = {n: sum(len(p.findall(whole))
                         for p in L.fire_pats(P0 + MYLEGS[n]))
                  for n in LEG_ORDER}
        res["pty_census"] = counts
        res["banked_by_leg"] = {
            n: sum(1 for h in s.hits if h.get("leg") == n)
            for n in LEG_ORDER}
        res["banked_total"] = len(s.hits)
        s.probes.append({"probe": "t9d-census", "counts": counts})
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(res, fh, indent=1)
        s.log(f"VERDICT {json.dumps(res)}")
        rc = 0 if counts.get("mode_gate", 0) >= 1 else 1
        return rc
    finally:
        ds.teardown()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR9dA")
    ap.add_argument("--disp", default="99")
    ap.add_argument("--port", type=int, default=55999)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=3)
    a = ap.parse_args()
    rc = D.preflight(LEG_ORDER)
    if rc:
        return rc
    import socket
    with socket.socket() as sk:
        sk.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===", flush=True)
        rc = attempt(a.tag + f"-a{att}", a.disp, a.port, a.tl, a.settle)
        print(f"attempt {att} rc={rc}", flush=True)
        if rc in (0, 2):
            return rc
    return 1


if __name__ == "__main__":
    sys.exit(main())
