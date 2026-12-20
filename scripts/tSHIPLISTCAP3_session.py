#!/usr/bin/env python3
"""tSHIPLIST-CAP3 — witness the item-23 (Ship) PLANLIST row by PREDICATE
ROUTE: NOP the 0x38422 built-Shipyard sub-predicate (scratch copy only),
let the vendor's OWN paint path draw the Ship row, and bank its swapped-lib
geo + 0x8000 scale + the label-call args.

Task: docs/STATE.md NEXT ACTION tSHIPLIST-CAP3; parents docs/re/
_wip_t631SHIPLISTCAP2.md (C0..C8) and _wip_t631SHIPLISTCAP3.md (C1..C3).

WHY THE PATCH IS LEGITIMATE HERE (evidence-role law): the 0x38422 predicate
(call 0x39a9c at 0x38427) is a PREDICATE gate, statically banked in
_wip_t631SHIPLISTCAP3.md C1 + planets-ui.md S15/S16. We port NOTHING from
it; the patch exists only to let the vendor's PAINT path (the target of this
capture) run for item 23 on a scratch campaign that has no built Shipyard.
Every painted byte of the Ship row remains unpatched vendor code.

THE PATCH (verified against work/ascend_payload.bin this iteration; bytes
  bdffffffff 83fdff 750e [80fa17 7509 89f0 e86e160000 89c5] 80fa05...):
  P0+0x38422: cmp dl,0x17 / jne 0x38430 / mov eax,esi / call 0x39a9c /
  mov ebp,eax  ->  14x 0x90 NOP. Non-23 items already took the jne to
  0x38430, so their path is byte-identical; item 23 now falls into 0x38430
  carrying ebp = the pop verdict (0x38418 sets ebp=-1 on pop-PASS) — the
  FINAL AND at 0x386fe (test ebp/test edi) then admits the row exactly like
  every other pop-passing item. NOPing only the 7 bytes up to the call
  would leave `mov ebp,eax` clobbering the verdict with the accumulator —
  the 14-byte span covers it (bytes banked in C3).
  WRITE VERB: EXEC SMV <linear> b:90 ... — debug.cpp:2702 (mem_writed/w/b_
  checked); PROVEN LIVE by r290_poke_session.py:518 (OQ-021 closure).
  Read-back via MEMDUMPBIN MUST equal 90*14 before the ladder runs; a
  mismatch aborts the patch (ladder then just repeats CAP2).

NEW LEG label_call_3a9fb (0x3a9fb `call 0x2fb38`, the label draw): at the
stop ecx = 0x73e40+id*0x28+0xa name ptr (file 0x73e4a+id*40 — linear),
edx = 0x50 label width, edi = P0+0x7d3aa (5-dword row-rect copy just done
by the movsd chain 0x3a9f6..0x3a9fa), esi = source row rect. That is the
LABEL-CALL-ARGS half of OQ-SHIPLISTALIGN for EVERY painted row, not just 23.

EXIT 0: item-23 paint stop banked (ebp scale + lib + geo) — or, honest
negative branch, patch read-back OK + full ladder with no item-23 paint.
EXIT 1: no paint stop banked. EXIT 2: harness error.
"""
import json
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)

import r299_leg_session as L                                    # noqa: E402
import tSHIPLISTCAP1_session as C1                              # noqa: E402
import tSHIPLISTCAP2_session as C2                              # noqa: E402

P0 = L.P0
# DATA_BASE LAW (live-verified THIS run dbg-tSHIPLISTCAP3a1-20261220-092258):
# disassembly DATA addresses map to linear 0x242000 + X, NOT P0 + X. Two
# witnesses at the 0x3a9fb label stop: ecx = 0x2b5e4a = 0x242000+0x73e4a
# (item-name table imm 0x73e40) and eax = 0x2bf3a2 = 0x242000+0x7d3a2
# (rect-copy imm 0x7d3a2). Third witness: r299's member law [00285504] ==
# member 0x28558c = 0x242000+0x43504+0x88 ([0x43504] data addr). Code
# addresses keep P0 (0x3a9fb -> 0x1f9e4b live). A P0-based DATA read returns
# CODE BYTES (run 2 read [P0+0x43508] = 0x8bfffe6f = garbage).
DATA_BASE = P0 + 0x82BB0      # == 0x242000 at the deterministic base
TAG = "tSHIPLISTCAP3"
L.LEGS["label_call_3a9fb"] = 0x3A9FB   # kept defined for RE; NOT armed in
LEGS = ["install_3b743", "paint_blit"]  # run 5 (see C7-e: label leg fires
                                        # right after EVERY paint stop ->
                                        # doubles the resume_and_rearm
                                        # recursion -> cap hit -> frozen)

import re
# t305 UNDERCOUNT STRIKES (run 2, dbg-tSHIPLISTCAP3a1-20261220-092258): the
# paint fire rendered its DrawCode token as "08" (2 hex chars — cell-diff
# rendering), below FirePat's len>=4 floor. resume_and_rearm's liveness peek
# MISSED the re-fire (reported liveness=False after 40 s of the guest being
# frozen AT the fire) and bank_loop's leg_pats missed it too — the guest sat
# stopped at 0x1f9e08 from 09:24:42 to disarm and every scroll click hit a
# frozen guest. Permissive detector: any HL_STOP token = something stopped;
# attribution is always EV-eip in bank_custom. With THIS 3-leg set every
# token suffix down to 1 char is unambiguous (AB93/9E08/9E4B end 3/8/B).
FIRE_ANY = re.compile(re.escape(L.HL_STOP)
                      + r"((?:[0-9A-Fa-f]{4}:)?[0-9A-Fa-f]{1,8}) [0-9A-F]")


class AnyFire:
    """leg_pats shim: .search() on ANY DrawCode stop token, so BOTH
    resume_and_rearm's liveness peek and custom_poll see short tokens."""

    def search(self, text):
        return FIRE_ANY.search(text)

    def findall(self, text):
        return FIRE_ANY.findall(text)

PATCH_ADDR = P0 + 0x38422
PATCH_EXPECT = bytes.fromhex("80fa17" "7509" "89f0" "e86e160000" "89c5")
PATCH_NEW = b"\x90" * 14

u32, s32, u16 = C2.u32, C2.s32, C2.u16


class Cap3(C2.Cap2):

    def __init__(self, *a, **kw):
        super().__init__(*a, **kw)
        self.patched = None       # None = not attempted yet
        self.patch_rec = None

    # ---- predicate readout + the NOP patch (runs once, frozen) ----------
    def predicate_readout_and_patch(self, tag):
        s = self.s
        rec = {"tag": tag, "kind": "pred-patch",
               "wall": time.strftime("%H:%M:%S")}
        pre = s.dump_mem(PATCH_ADDR, 14, f"{tag}_patchpre")
        rec["patch_pre"] = pre.hex() if pre else None
        # ---- predicate INPUT readout (diagnostic: WHICH leg the scratch
        # campaign fails; the patch bypasses all of them for item 23) ----
        # DATA_BASE LAW: data-segment immediates load at 0x242000+X (run-2
        # live witness ecx=0x2b5e4a=0x242000+0x73e4a), NOT P0+X.
        pb = s.dump_mem(DATA_BASE + 0x43508, 4, f"{tag}_planetptr")
        owner = None
        if pb and len(pb) >= 4:
            planet = u32(pb, 0)
            rec["planet_rec"] = hex(planet)
            if 0x1000 < planet < 0x1000000:
                pd = s.dump_mem(planet, 0x60, f"{tag}_planet")
                if pd and len(pd) >= 0x58:
                    owner = pd[0x57]
                    nslots = u16(pd, 0x1A)
                    slots = u32(pd, 0x10)
                    rec.update({"owner": owner, "nslots": nslots,
                                "slots_ptr": hex(slots),
                                "pop_word42": u16(pd, 0x42),
                                "used_word4c": u16(pd, 0x4C)})
                    yard = []
                    if 0x1000 < slots < 0x1000000 and 0 < nslots <= 64:
                        sd = s.dump_mem(slots, nslots * 4, f"{tag}_slots")
                        if sd and len(sd) >= nslots * 4:
                            for i in range(nslots):
                                v = struct.unpack_from("<I", sd, 4 * i)[0]
                                if (v >> 8) & 0xFF == 22:
                                    yard.append({"slot": i, "raw": hex(v),
                                                 "w2_bit0": (v >> 16) & 1})
                    rec["shipyard_slots_0x3958c_law"] = yard
        rb = s.dump_mem(DATA_BASE + 0x16145, 2, f"{tag}_racecount")
        if rb and len(rb) >= 2:
            rec["race_count_16145"] = u16(rb, 0)
        if owner is not None and 0 <= owner < 8:
            rr = s.dump_mem(DATA_BASE + 0x12E16 + owner * 494, 0x18,
                            f"{tag}_race")
            if rr and len(rr) >= 0x18:
                rec["race_b0"] = rr[0]
                p7 = u32(rr, 7)
                rec["race_ptr_at7"] = hex(p7)
                if 0x1000 < p7 < 0x1000000:
                    b14 = s.dump_mem(p7 + 0x14, 1, f"{tag}_race14")
                    if b14:
                        rec["race_ptr7_byte14"] = b14[0]
        tb = s.dump_mem(DATA_BASE + 0x13BC5 + 0x14, 0x60 * 4, f"{tag}_tbl14")
        if tb and len(tb) >= 0x60 * 4:
            rec["tbl_first4_byte14"] = [tb[i] for i in
                                        range(0x14, 0x60 * 4, 0x60)]
        tk = s.dump_mem(DATA_BASE + 0x74744, 2, f"{tag}_techcount")
        if tk and len(tk) >= 2:
            rec["tech_count_74744"] = u16(tk, 0)
        m1 = s.dump_mem(DATA_BASE + 0x7478B, 4, f"{tag}_req1mask")
        if m1 and len(m1) >= 4:
            rec["req1_owned_mask"] = hex(u32(m1, 0))
        # ---- the patch itself (SMV, proven verb) ----
        if pre != PATCH_EXPECT:
            rec["patch"] = "ABORT bytes-mismatch (ladder runs unpatched)"
            self.patched = False
        else:
            vals = " ".join("b:90" for _ in range(14))
            lines, ok, hdr = s.req(f"EXEC SMV {PATCH_ADDR:08X} {vals}", 15.0)
            rec["smv_hdr"] = hdr
            rec["smv_lines"] = lines
            post = s.dump_mem(PATCH_ADDR, 14, f"{tag}_patchpost")
            rec["patch_post"] = post.hex() if post else None
            self.patched = (post == PATCH_NEW)
            rec["patch"] = "OK" if self.patched else "WRITE-FAIL"
        s.log(f"PATCH {PATCH_ADDR:08x} {rec['patch']} "
              f"pre={rec['patch_pre']} post={rec['patch_post']}")
        self.reads.append(rec)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        return rec

    # ---- the label-call stop: name ptr + rect copy + width ----------------
    def bank_label(self, tag):
        s = self.s
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S"),
               "leg": "label_call_3a9fb"}
        regs = {r: s.read_reg(r) for r in
                ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "esp")}
        rec["regs"] = {k: (hex(v) if isinstance(v, int) else v)
                       for k, v in regs.items()}
        eax, ecx, edx = regs.get("eax"), regs.get("ecx"), regs.get("edx")
        esi, edi, esp = regs.get("esi"), regs.get("edi"), regs.get("esp")
        # regparm3 at the call: eax=0x7d3a2-ptr edx=0x50(width) ecx=name
        rec["eax"] = hex(eax) if eax is not None else None
        rec["edx_width"] = edx
        if ecx and DATA_BASE + 0x73E40 <= ecx < DATA_BASE + 0x74600:
            rec["item_id_from_name"] = (ecx - (DATA_BASE + 0x73E4A)) // 0x28
            nb = s.dump_mem(ecx, 0x20, f"{tag}_name")
            if nb:
                rec["name"] = nb.split(b"\0")[0].decode("latin1", "replace")
        # the movsd chain 0x3a9f6..0x3a9fa advanced esi/edi by 5 dwords;
        # the rect copy lives at edi-0x14, its source at esi-0x14
        if edi and DATA_BASE + 0x7D3AA + 0x14 <= edi < DATA_BASE + 0x7D400:
            rb = s.dump_mem(edi - 0x14, 0x14, f"{tag}_rectcopy")
            if rb and len(rb) >= 0x14:
                rec["rect_copy"] = [s32(rb, 4 * i) for i in range(5)]
        if esi and 0x1000 + 0x14 < esi < 0x1000000:
            sb = s.dump_mem(esi - 0x14, 0x14, f"{tag}_rectsrc")
            if sb and len(sb) >= 0x14:
                rec["rect_src"] = [s32(sb, 4 * i) for i in range(5)]
        if eax and 0x1000 < eax < 0x1000000:
            ab = s.dump_mem(eax, 0x14, f"{tag}_eaxstruct")
            if ab and len(ab) >= 0x14:
                rec["eax_words"] = [s32(ab, 4 * i) for i in range(5)]
        if esp and 0x1000 < esp < 0x1000000:
            sb = s.dump_mem(esp, 0x20, f"{tag}_stk")
            if sb and len(sb) >= 0x20:
                rec["stk_args"] = [hex(u32(sb, 4 * i)) for i in range(8)]
        im = s.grab(f"stop_{tag}")
        rec["list_ink"] = C2.list_ink(im)
        s.log(f"LABEL {tag} name={rec.get('name')!r} "
              f"item={rec.get('item_id_from_name')} w={rec.get('edx_width')} "
              f"rect={rec.get('rect_copy')} ink={rec['list_ink']}")
        return rec

    def bank_custom(self, tag):
        s = self.s
        eip = s.read_reg("eip")
        leg = s.attribute(eip) if eip else None
        if leg == "label_call_3a9fb":
            rec = self.bank_label(tag)
            self.reads.append(rec)
            s.hits.append(rec)
            with open(op.join(s.out, "hits.json"), "w") as fh:
                json.dump(s.hits, fh, indent=1)
            s.resume_and_rearm(leg)
            return rec
        if leg == "install_3b743" and self.patched is None:
            self.predicate_readout_and_patch(tag)
        return super().bank_custom(tag)

    # ---- watchdog: is the guest frozen at a leg the poller missed? ------
    def drain_frozen(self, tag, max_n=12):
        """BREAK + EV eip repeatedly: while stopped AT a leg address, the
        token detector missed that fire (same-EIP re-render emits an EMPTY
        ncurses cell-diff — run-4 death mode: the post-rearm recursion cap
        of 3 leaves no poller live, the next fire freezes the guest and the
        scroll clicks then hit a stopped CPU). Bank each frozen stop (which
        resumes + re-arms) until the guest is running free."""
        s = self.s
        recs = []
        for i in range(max_n):
            s.req("EXEC BREAK", 10.0)
            time.sleep(1.0)
            eip = s.read_reg("eip")
            leg = s.attribute(eip) if eip else None
            if not leg:
                s.req("EXEC RUN", 20.0)
                break
            s.log(f"WATCHDOG {tag}#{i}: frozen at leg {leg} "
                  f"eip={hex(eip) if eip is not None else '?'} — banking")
            recs.append(self.bank_custom(f"watchdog-{tag}-{i}"))
        return recs

    # ---- drive: same as CAP2, cap 30, patch-guarded ----------------------
    def run_phases(self):
        s = self.s
        out = {}
        s.poll_stop = self.custom_poll
        # t305 UNDERCOUNT FIX (runs 2/3 froze this way): resume_and_rearm
        # calls arm_all on every re-arm, which RESETS leg_pats to the lossy
        # FirePat set (len>=4 floor) — a fire rendering its DrawCode token
        # short ("08" for 0x1f9e08, measured runs 3+4) was then missed and
        # the guest sat frozen at the fire. Wrap arm_all so leg_pats is
        # ALWAYS the permissive detector.
        orig_arm = s.arm_all

        def arm_keep(*a, **kw):
            r = orig_arm(*a, **kw)
            s.leg_pats = [AnyFire()]
            return r
        s.arm_all = arm_keep
        # RUN-4 FREEZE ROOT CAUSE (dbg-...-104033 session.log): with BOTH
        # paint_blit and label_call_3a9fb armed, EVERY row fires BOTH legs
        # -> two nested resume_and_rearm cycles per row -> _rr_depth hits
        # the cap of 3 at row 3 ("post-rearm: recursion cap hit, RUN stays
        # clean" path never reached because the fire arrives AFTER the cap
        # check) -> next fire arrives with no poll running -> guest frozen,
        # scroll clicks hit a stopped guest, ladder died at item 2. FIX:
        # arm ONLY paint_blit (legs list above); the label-call args are
        # readable at the paint stop itself (the label pushes 0/0xff/-1/1
        # live at esp+0x28..0x34 there, ecx-name recomputable as
        # DATA_BASE+0x73e4a+id*40). PLUS a watchdog: after every bank_loop,
        # if the pty shows an unbanked fire token, bank it explicitly.
        if not self.planet_view():
            out["nav"] = "FAILED"
            return out
        out["nav"] = "ok"
        if not s.arm_census(self.legs):
            out["arm"] = "FAILED"
            return out
        out["arm"] = "ok"
        s.leg_pats = [AnyFire()]
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr}")
        time.sleep(0.5)
        s.send(["click", "547", "57"])
        s.log("PLBUILD click (547,57)")
        recs = self.bank_loop("open", 90, cap=6)
        if not recs:
            recs = self.drain_frozen("open")
        out.setdefault("stops", []).extend(recs)
        out["patched"] = self.patched
        idle = 0
        for k in range(30):
            if self.ship_row_seen():
                break
            n_before = len(self.reads)
            s.send(["click", str(C2.ARROW_BOTTOM[0]), str(C2.ARROW_BOTTOM[1])])
            s.log(f"scroll-down click #{k} at {C2.ARROW_BOTTOM}")
            recs = self.bank_loop(f"scr{k}", 15, cap=6)
            if not recs:
                # the guest may be FROZEN at a fire whose same-EIP re-render
                # emitted no detectable token (run-4 death mode): BREAK +
                # EV eip and bank each frozen leg stop
                recs = self.drain_frozen(f"scr{k}")
            out.setdefault("stops", []).extend(recs)
            # IDLE counts NEW BANKED READS, not bank_loop returns: nested
            # post-rearm polls bank into self.reads and their return value
            # is discarded by resume_and_rearm (run-4 idle miscount).
            new_paints = sum(1 for r in self.reads[n_before:]
                             if r.get("leg") == "paint_blit")
            if new_paints == 0:
                idle += 1
                if idle >= 2:
                    s.log("scroll exhausted (2 idle clicks)")
                    break
            else:
                idle = 0
        im = s.grab("final_open")
        out["final_ink"] = C2.list_ink(im)
        s.log(f"FINAL frame ink={out['final_ink']}")
        s.disarm_run("cap3")
        out["ship_seen"] = self.ship_row_seen()
        out["open_frame"] = self.open_frame_seen()
        s.persist()
        with open(op.join(s.out, "reads.json"), "w") as fh:
            json.dump(self.reads, fh, indent=1)
        return out


def analyse(run_dir):
    p = op.join(run_dir, "reads.json")
    if not op.exists(p):
        print("no reads.json")
        return 1
    reads = json.load(open(p))
    print(f"reads: {len(reads)}")
    pred = [r for r in reads if r.get("kind") == "pred-patch"]
    for r in pred:
        print(f"\n[PRED-PATCH {r['tag']}] {r.get('patch')}")
        for k in ("patch_pre", "patch_post", "planet_rec", "owner",
                  "nslots", "shipyard_slots_0x3958c_law", "race_b0",
                  "race_ptr_at7", "race_ptr7_byte14", "tbl_first4_byte14",
                  "tech_count_74744", "req1_owned_mask"):
            if k in r:
                print(f"  {k} = {r[k]}")
    ship = False
    print("\nPAINT STOPS (item ladder):")
    for r in reads:
        if r.get("leg") != "paint_blit":
            continue
        geo = r.get("geo") or {}
        print(f"[PAINT {r['tag']}] item={r.get('item_byte')} "
              f"({r.get('item_name')}) scale={r.get('scale_ebp')} "
              f"rec_idx={r.get('rec_index_word')} lib={r.get('arg_lib')} "
              f"geo L={geo.get('L')} T={geo.get('T')} R={geo.get('R')} "
              f"B={geo.get('B')} w={geo.get('w')} h={geo.get('h')} "
              f"panel-rel-pred={r.get('art_left_panel_rel_pred')} "
              f"ink={r.get('list_ink')}")
        if r.get("item_byte") == 23:
            ship = True
    print("\nLABEL-CALL STOPS (0x3a9fb, args of call 0x2fb38):")
    for r in reads:
        if r.get("leg") != "label_call_3a9fb":
            continue
        print(f"[LABEL {r['tag']}] item={r.get('item_id_from_name')} "
              f"name={r.get('name')!r} rect_copy={r.get('rect_copy')} "
              f"rect_src={r.get('rect_src')}")
    patched = bool(pred and pred[0].get("patch") == "OK")
    print(f"\nPATCH: {pred[0].get('patch') if pred else 'NOT ATTEMPTED'}")
    print(f"SHIP ROW (item 23) painted: {ship}")
    if ship:
        return 0
    if patched:
        print("NAMED NEGATIVE: predicate NOPed (read-back verified), ladder "
              "walked, item 23 still never painted")
        return 0
    return 1


def main():
    rc = C1.D.preflight(LEGS)
    if rc:
        return rc
    final = 1
    run_dir = None
    for att in (1, 2):
        disp = C1.free_display()
        if disp is None:
            print("HARNESS ERROR: no free X display in 99..104")
            return 2
        port = 56001 + att - 1
        if not C1.D.port_free(port):
            print(f"HARNESS ERROR: port {port} busy")
            return 2
        tag = f"{TAG}a{att}"
        print(f"=== ATTEMPT {att} disp=:{disp} port={port} "
              f"{time.strftime('%H:%M:%S')}", flush=True)
        rc, run_dir = attempt(tag, disp, port)
        print(f"attempt {att} rc={rc} run={run_dir}", flush=True)
        final = rc
        if rc == 0:
            break
    print(f"RUN DIR {run_dir}")
    analyse(run_dir)
    return final


def attempt(tag, disp, port):
    ds = Cap3(tag, LEGS, ["planetbuild"], window=90, disp=disp, port=port,
              tl=3000, settle=45, star_max=0, out_prefix="dbg")
    s = ds.s
    run_dir = s.out
    rc = 1
    try:
        s.log(f"{tag} start out={s.out} legs={LEGS}")
        s.launch()
        if s.connect() is None:
            s.log("NEGATIVE: no MCP connection")
            return 1, run_dir
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1, run_dir
        s.log("settling 60s, then title (no title-arm BREAK — CAP1 law)")
        time.sleep(60)
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1, run_dir
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1, run_dir
        time.sleep(10)
        s.log(f"post-load drain closed {s.drain_popups()}")
        rows = s.ring_mem_rows()
        if not rows or not rows[-1].get("recs"):
            s.log("NEGATIVE: ring has no ship records")
            return 1, run_dir
        mem = s.read_mem(rows[-1]["path"])
        import r1_slot as SL
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} expect {hex(L.EXPECT_BASE)}")
        if B != L.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — armed addresses invalid")
            return 1, run_dir
        s.legs = LEGS
        s.census = True
        s.pay = open(L.R293.PAYLOAD, "rb").read()
        res = ds.run_phases()
        _cnt = {k: (v if isinstance(v, (str, int)) else
                    ("true" if v is True else
                     ("false" if v is False else len(v))))
                for k, v in (res or {}).items()}
        s.log(f"PHASES {json.dumps(_cnt)}")
        ds.whole_log_census()
        rc = 0 if (res or {}).get("ship_seen") or \
            (res or {}).get("patched") else 1
    finally:
        ds.teardown()
    return rc, run_dir


if __name__ == "__main__":
    sys.exit(main())
