/* NONMATCHING: transcribed from the ROM (all logic done); the table index is an s32 local (signed bgt like the ROM).
   428 diff lines (was 448). Round 10: in this function plain u16 field stores of 0xFFFF / 0 (x30, x32, x46) expand
   bitfield-style (ldrh; orr/and; strh, visible in -dr) where the ROM has ldr =0xFFFF; strh: `*(s16 *)&t->x30 = -1`
   gives the plain store (the same cast on x46/x32 makes the total worse). Loop: loop.c hoists both the 0x80 (6
   matching movables: the cmd/x16/x17/x10 & 0x80 tests and the x16 = 0x80 store) and the 0, neither gets a register,
   the preheader is empty and jump2 cross-jumps the first `cmd = *p++` test into the bottom copy; the ROM hoists only
   the 0 (into sl). s8 x16 = -0x80, s16 x46 = -1, do/for/goto loop forms do not change that.
   Left as before: register allocation (e, &e->tr[0], the mask and &t->x25 in stack slots) differs throughout
 * Round 14 (428 -> 280, normalised 172 -> 66): the outer command byte c (r2) and the per-track cmd (r8) are separate
 * variables; p++ after each byte copy; v = t->x40 local in the inst arm; env() inline with u32/u8 zero params (the
 * ROM's SI zero r7 + second zero sb); u32 v = 0xFFFF temp for x30 (plain ldr =0xFFFF; strh); x26 s16 with
 * x28 = x26 = ... (store order, no & 0xFFFF); n is one u16 updated through s32 temps (keeps (s16)n and the ldrsb);
 * x2A / x26 as 0x1E00 - half - (k << 16 >> 10) + 0x40 with k built in statements; &ins->x138[((u8 *)ins +
 * (s16)n)[0x1B]] in a statement expression; nn = n << 16 before the x30 store. Left: (1) every second byte copy is
 * ldrb; movs 0xff; ands; strb in the ROM (`*p & m`, u8/u32 bitfields, volatile, s8/u32 loads, asm temps and
 * chained assignments all lose the and); (2) the hoisted SI zero (pseudo 77: x1A..x10/x46/x32/x2C stores) gets no
 * register (ROM sl), so the preheader is empty and the first c test is cross-jumped into the loop bottom; ROM has
 * cmd r8, ins r3, zeros r7/sb; (3) reload registers (the end's 0x4FC - 0x18 is reload move2add: both constants in r3).
 * Greedy empty-asm uses of c/cmd reach 256 but only by moving code around (not kept).
 * Round 15 (280 -> 206, normalised 76 -> 16): (1) the second byte copies use `*p & m` with a function-scope
 * `u32 m = 0xFF;` (a literal 0xFF is folded away at tree level; the variable reaches RTL, loop.c hoists the 255 and,
 * register-less, reload rematerialises `movs r0, #0xff` before each ands as in the ROM); (2) the zero stores
 * x1A..x10 / x46 / x32 / x2C use `u32 z = 0; asm("" : "+r"(z));` at the loop body top: loop.c hoists it into the
 * preheader (sl), so the first c test is no longer cross-jumped. Left: register allocation only: cmd sb (ROM r8),
 * ins r7 (ROM r3 via a copy of the x3C load), SI zero of env/x20 r8 (ROM r7) and QI zero rematerialised (ROM sb),
 * the preheader zero copies the mask zero (ROM own movs r6, #0), entry reload registers, the end's 0x4E4 - 0x18
 * (ROM reload move2add). do-while(0) on the cmd sets / *q = cmd / z: no change.
 * Round 16 (normalised 16 -> 12; every global pseudo now in its ROM register; raw 206 -> 210, all reload rotation):
 * ins scoped inside `if (t->x3C != 0)` (ROM r3 via the copy; cmd r8); x20/env SI zero as `zz` with 3 asm uses
 * (priority above n: r7, n ip); env QI zero as `zb = 0; asm("" : "+r"(zb));` + 20 asm("") fillers (priority between
 * cmd and z: sb, z sl); z as `asm("" : "=r"(z) : "0"(0))` (own movs r6, #0 in the preheader, not a copy of mask).
 * Left: reload only. Entry: insn 4 (set e r0) has REG_DEAD r0, so reload clobbers the inherited r0 for tr = e + 4
 * (ROM copies: adds r1, r0, #0; adds r1, #4 and reuses r0 for e->pos, i.e. r0 must not die there); that shifts the
 * round-robin (loop head temp r0 vs r1, q store cross-jumped into the other arm, the copy of n to ip). asm uses of e
 * at entry add a load; entry statement orders, (u8 *)tr + 0x4E0, e copies, in-place i forms: no fix.
 * Round 17 (210 -> 198, normalised 12 -> 8): `asm("" : "=r"(f) : "0"(e))` at entry with tr = f->tr, p = f->pos (f in
 * r0, live to the pos load): `str r0, [sp]; adds r1, r0, #4` (ROM: adds r1, r0, #0; adds r1, #4, i.e. an in-out
 * reload of a *spilled* e inherited from r0 while r0 stays busy; with f in a hard reg addsi3 takes the 3-operand
 * alternative). The ROM needs r0 holding e (not free) at the tr insn yet no insn setting r0 after the e store:
 * asm "m"(e) (e addressable) gives the same 3-op form (204); asm copy before/after the tr insn kills the r0
 * equivalence (ldr r1, [sp]); address-taken label between e = e_ and its uses breaks inheritance (208); plain e = e_
 * copies are CSE'd away; `asm("" ::: "r0")` at the loop head: no change. Rest: reload rotation (loop-head temp r0 vs
 * ROM r1, q store cross-jumped).
 * Round 18 (unchanged, 198 / normalised 8): the entry `adds r1, r0, #0; adds r1, #4` is reload's in-out reload of
 * `tr = e + 4` with e a spilled pseudo (MEM) whose value reload finds in r0 (find_equiv_reg through the
 * `str r0, [sp]` store) but cannot use as the reload register (r0 must hold a live value there: reload_override_in,
 * then a copy into the reload reg r1); e->pos then reads r0 the same way (`adds r1, r0, r3`). Plain `tr = e->tr;
 * p = e->pos` (no asm copy) gives exactly that reload but r0 is free so it becomes the reload reg (`adds r0, #4`,
 * then e reloaded from the stack for pos: 210); the asm copy of e after the tr insn kills the r0 equivalence
 * (242). Needed: a pseudo allocated to r0 live across the tr insn without an insn setting r0 between the store and
 * tr (an asm copy sets r0; a plain copy is CSE'd into e). Not found.
 * Round 19 (unchanged, 198): mechanism of the entry form found in reload1.c: per-insn spill regs are ordered by the
 * cost of the pseudos live in them (RDBG dump: at the tr insn every reg costs 0 for us, so r0 is the spill reg and
 * becomes the in-out reload register); the ROM's r1 means a pseudo was live in r0 there, and emit_reload_insns then
 * copies from the equivalent r0 found through the param store (`adds r1, r0, #0`). So the ROM is: param e_ kept in r0
 * only for `p = e_->pos`, a copy e spilled (`str r0, [sp]` is the copy insn with the slot substituted), `tr = e->tr`
 * from the spilled pseudo. cse.c make_regs_eqv makes the copy canonical (it lives beyond the block and longer than
 * e_) and rewrites every entry-block use of e_ into e, so e_ dies at the copy and r0 is free: plain `e = e_` forms
 * (tr/pos from either, e_ = 0 after pos, pos first) are all the 210 of the plain draft; `asm("" : "+r"(e_))` after
 * the tr insn to split the class has its input canonicalised to e too (ldr r0, [sp] for pos: 242/238); asm copy with
 * the copy long-lived and e_ for tr/pos: 216 (copy insn adds r1, r0); a second set of e (asm "+r" at the loop end /
 * before e->mask) to drop the REG_EQUIV: 208-210. Needed: a copy insn cse does not canonicalise across.
 */
#include "../sound/snd.h"

struct Vox {
    u8 pad00[0xC];
    u8 x0C;
    u8 x0D;
    u8 x0E;
    u8 pad0F;
    u8 x10;
    s8 x11;
    u8 pad12[0x16];
    u8 x28;
    u8 pad29[7];
};

struct Inst {
    u8 pad00[0x16];
    u8 x16;
    u8 x17;
    u8 pad18[3];
    u8 x1B[0x119];
    u16 x134;
    u8 pad136[2];
    struct Vox *x138;
};

struct Hdr {
    u8 pad00[0x144];
    s16 x144[1];
};

struct Trk {
    u16 x00;
    u8 x02;
    u8 pad03;
    u16 x04;
    u8 pad06[2];
    u16 x08;
    u8 x0A;
    u8 pad0B;
    u16 x0C;
    u8 pad0E[2];
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
    u8 x1A;
    u8 x1B;
    s8 x1C;
    u8 x1D;
    u16 x1E;
    u32 x20;
    u8 x24;
    u8 x25;
    s16 x26;
    s16 x28;
    u16 x2A;
    u8 x2C;
    u8 x2D;
    s8 x2E;
    s8 x2F;
    u16 x30;
    u16 x32;
    u8 x34[8];
    struct Inst *x3C;
    struct Vox *x40;
    u8 pad44[2];
    u16 x46;
    u8 pad48[4];
};

struct Eng {
    struct Hdr *hdr;
    struct Trk tr[16];
    u8 pad4C4[0x20];
    u8 *pos;
    u8 pad4E8[0x14];
    u32 mask;
};

extern u8 gUnk_08B39F1C[];
extern u8 gUnk_08EBFE90[];

u32 sub_080722A8(struct Eng *, struct Trk *);
void sub_080731C4(struct Eng *, struct Trk *);
void sub_08073464(struct Trk *);

static inline void env(struct Trk *t, u16 v, u32 z, u8 zb)
{
    t->x00 = v;
    t->x04 = z;
    t->x02 = zb;
}

void sub_08072368(struct Eng *e)
{
    struct Eng *f;
    struct Trk *tr;
    u32 mask;
    u32 m;
    u8 *p;
    u8 c;
    asm("" : "=r"(f) : "0"(e));
    tr = f->tr;
    mask = 0;
    m = 0xFF;
    p = f->pos;
    c = *p++;

    while (c != 0) {
        u32 i = (u8)((c & 0x3F) - 1);
        u32 z;
        asm("" : "=r"(z) : "0"(0));

        if (i < 16) {
            struct Trk *t;
            u8 *q;
            u8 cmd;

            mask |= 1 << i;
            t = &tr[i];
            if (c & 0x80) {
                cmd = *p++;
            } else {
                cmd = t->x25;
            }
            q = &t->x25;
            {
                s32 k = gUnk_08B39F1C[t->x18];
                if (k < 8 && t->x1A != 0)
                    t->x34[k] = t->x1A;
            }
            t->x1A = z;
            t->x18 = z;
            t->x14 = z;
            t->x12 = z;
            t->x10 = z;
            t->x16 = 0x80;
            if (cmd & 2) {
                t->x12 = *p;
                t->x13 = *p & m;
                p++;
                goto inst;
            } else if (cmd & 0x20) {
                t->x12 = t->x13;
inst:
                t->x3C = (struct Inst *)(gUnk_08EBFE90 + e->hdr->x144[t->x12 - 1] * 0x13C);
                if (t->x3C->x17 & 0x80)
                    t->x2D = t->x3C->x17 & 0x7F;
                {
                struct Vox *v = t->x40;
                if (v != 0) {
                    t->x2C = v->x0C;
                    t->x24 = v->x0C;
                    if (!(t->x40->x10 & 0x80))
                        t->x2D = t->x40->x10;
                }
                }
            }
            if (cmd & 4) {
                t->x14 = *p;
                t->x15 = *p & m;
                p++;
                t->x16 = *p;
                t->x17 = *p & m;
                p++;
            } else if (cmd & 0x40) {
                t->x14 = t->x15;
                t->x16 = t->x17;
            }
            if (cmd & 8) {
                t->x18 = *p;
                t->x19 = *p & m;
                p++;
                t->x1A = *p;
                t->x1B = *p & m;
                p++;
                {
                    s32 k = gUnk_08B39F1C[t->x18];
                    if (k < 8 && t->x1A == 0)
                        t->x1A = t->x34[k];
                }
            } else if (cmd & 0x80) {
                t->x18 = t->x19;
                t->x1A = t->x1B;
            }
            if (cmd & 1) {
                t->x10 = *p;
                t->x11 = *p & m;
                p++;
                goto note;
            } else if (cmd & 0x10) {
                t->x10 = t->x11;
note:
                if (t->x10 <= 0x78) {
                    u16 n = t->x10;

                    if (t->x18 == 3 || t->x18 == 5) {
                        s32 k = (s16)n - 12;
                        { s32 m = t->x40->x11 + k; k = m; }
                        t->x2A = 0x1E00 - ((u8)t->x1C << 24 >> 25) - (k << 16 >> 10) + 0x40;
                    } else {
                        s32 nn;

                        if (t->x3C != 0) {
                            struct Inst *ins = t->x3C;
                            u32 zz;
                            u8 zb;

                            struct Vox *v = ({ u32 k = ((u8 *)ins + (s16)n)[0x1B]; &ins->x138[k]; });

                            if (ins->x17 & 0x80)
                                t->x2D = ins->x17 & 0x7F;
                            if (v->x28 < 3)
                                t->x46 = z;
                            else
                                t->x46 = 0xFFFF;
                            t->x20 = zz = 0;
                            asm("" :: "r"(zz)); asm("" :: "r"(zz)); asm("" :: "r"(zz));
                            zb = 0;
                            asm("" : "+r"(zb));
                            /* 20 fillers: zb live length 58, priority between cmd and z */
                            asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                            asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
                            t->x1E = 1;
                            t->x40 = v;
                            if (!(v->x10 & 0x80))
                                t->x2D = v->x10;
                            t->x2C = v->x0C;
                            t->x1C = v->x0E;
                            t->x2F = (t->x2E * ins->x16) >> 6;
                            t->x2F = (t->x2F * v->x0D) >> 6;
                            env(t, 0x4000, zz, zb);
                            env((struct Trk *)&t->x08, 0x2000, zz, zb);
                            { s32 d = t->x40->x11; s32 m = (s16)n + d; n = m; }
                        }
                        nn = n << 16;
                        { u32 v = 0xFFFF; t->x30 = v; }
                        t->x32 = z;
                        t->x28 = t->x26 = 0x1E00 - (((s32)(nn + 0xFFF40000)) >> 10) - t->x1C / 2 + 0x40;
                        t->x24 = t->x2C;
                        if (t->x1D & 1) {
                            t->x1D = (t->x2C << 1) | 1;
                        } else {
                            t->x1D = t->x2C << 1;
                            sub_080722A8(e, t);
                        }
                    }
                } else if (t->x10 == 0x79) {
                    if (t->x3C != 0)
                        t->x32 = (t->x3C->x134 << 1) | 1;
                } else {
                    t->x2C = z;
                }
                if (t->x18 == 4 || t->x18 == 6)
                    t->x46 = 0xFFFF;
            }
            if (!(t->x16 & 0x80))
                t->x2D = t->x16;
            sub_080731C4(e, t);
            sub_08073464(t);
            *q = cmd;
        }
        c = *p++;
    }
    e->mask = mask;
    e->pos = p;
}
