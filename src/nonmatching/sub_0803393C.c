/* NONMATCHING: register allocation: the ROM spills x to sp+4 and keeps ua in ip, ud in sb, k in r8; ours keeps x in
 * r6. The s32 dd temp keeps the (s16) delta's lsls/asrs (written inline, fold drops it). A `s32 w = 0x140` local
 * reproduces the unfolded (yy + 0x140 - k) - 0x3C but then CSE puts 0x140 in a register (see sub_08033824).
 * Round 12: the ROM spills x, keep and a 0x140 pseudo because block-local pseudos take r5/r7 in each block; d is copied to sb at entry and ud reuses it. Tried params reassigned in place (d = (u16)(d * 2) etc., all 16 mixes, with/without w = 0x140): 169-195; greedy empty-asm keep-alive insertion: no gain.
 * Round 13: not worked (time); same eviction mechanism as sub_08033824 (see its Round 13 line: k in a high reg forces a second spill reg, whose holders are evicted). 
 * Round 14: not worked (time).
 * Round 15: a function-scope `u16 *py = &gUnk_03001710` used for every gUnk_03001710 access (ROM keeps that
 * address in r5 from the entry): 205. Otherwise not worked (time).

 * Round 16: rewritten in the sub_08033824 draft style (px/py pointers, u16 ud/ua/ub and s16 sc locals, w = 0x140 for
 * the unfolded yhi, dd temps kept, no do-while on y): 175 -> 125 (register-normalised 43 -> 21). Global alloc now
 * matches the ROM for px r4, ub r6, ud sb, y sl, ua ip, x/keep on the stack; left: k r5 (ROM r8) and w r8 (ROM none,
 * rematerialised). The ROM's entry `mov sb, r3` is reload evicting d from r3 (spill reg for keep = 1) and
 * retry_global_alloc moving it to sb (same in sub_08033824). Tried: asm +r/r on d, address-taken labels at entry
 * (189), u16/s16 params (127-139), do-while on keep/x/y/w (135-181), hc.py do-while levels (k -> 3 only), greedy
 * empty-asm over k,w,x,keep,ud: no gain.
 * Round 17: not worked (time spent on sub_080386DC / sub_08004634).
 * Round 18: asm("" :: "g"(w)) at the end (no effect: w stays in r8); plain k = 0x80 (163: ub r5, x r6, k r7 evicted
 * and rematerialised, w r8); block-local `{ s32 w = 0x140; hi = ...; }` + plain k gives k r8 directly (ub r5, the
 * two first-half 0x140s become one global pseudo in r6, x r7 not evicted: 179); per-use `w = 0x140; asm volatile`
 * constants on top of that: 193. Reading of the ROM: ub r6 (pass-0 used-so-far), x r5 and k r7 by global, the
 * 0x140s local temps; reload then evicts r5/r7 (x spilled, k retried into r8). Not reproduced.
 * Round 19 (unchanged, 125 / 21): reload reads (patched compiler, helpers/rd.sh): the final reload register per
 * insn is round-robin over the function-wide spill set minus the regs of pseudos live there (finish_spills
 * `used_spill_regs`), so the ROM's r5/r3/r7 at the y load only need those regs free there, not 3 needs. Pre-reload
 * target: px r4, x r5, ub r6, k r8 (needs r5-r7 taken when k is allocated), ud sb, y sl, ua ip, 0x140 none, d evicted
 * from r3 (`mov sb, r3` = retry). Tried: plain k + block-local y-part w + x raised by 4 asm "g" uses (x r5, ub r6,
 * first-half 0x140 r7, k r8, but x never evicted, ua r0: 163/33); w at the top (w r8, k r7 evicted: 159/47);
 * y raised by 4 asm uses (y r7, d retried into sl: 167/31). Nothing explains what evicts x (cost 4 refs) before
 * ub (cost 4 refs in r6) in the ROM; 0x140 must stay out of every register.
 */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_0803393C(s32 a, s32 b, s32 c, s32 d)
{
    u16 *px = &gUnk_030012A0;
    u16 *py = &gUnk_03001710;
    u32 keep;
    s32 x;
    s32 y;
    s32 k;
    s32 w;
    u16 ud;
    u16 ua;
    u16 ub;
    s16 sc;
    s32 lo, hi, v, dd;

    keep = 1;
    x = (s16)*px;
    y = (s16)*py;
    do { do { do { k = 0x80; } while (0); } while (0); } while (0);
    asm("" :: "r"(k));
    w = 0x140;
    ud = d * 2;
    ua = a * 2;
    ub = b * 2;
    sc = c * 2;

    if (sc < x + 0x60) {
        (*px)--;
        sub_08033440();
    } else if (sc > x + 0x140) {
        (*px)++;
        sub_08033440();
    } else {
        v = (s16)ua;
        if (v < x + 0x60) {
            dd = (s16)(v - (*px + 0xA0));
            *px += dd;
            sub_08033440();
        } else if (v > x + 0x140) {
            dd = (s16)(v - (*px + 0x140));
            *px += dd;
            sub_08033440();
        }
    }

    hi = (s16)gUnk_03001710 + w - k - 0x3C;
    lo = (s16)gUnk_03001710 + k;
    if ((s16)ud < lo) {
        dd = (s16)(s32)(((s16)ub - lo) * 0.25);
        gUnk_03001710 += dd;
        sub_08033440();
    } else if ((s16)ud > hi) {
        dd = (s16)(s32)(((s16)ub - hi) * 0.25);
        gUnk_03001710 += dd;
        sub_08033440();
    } else {
        v = (s16)ub;
        if (v < lo) {
            dd = (s16)(v - (gUnk_03001710 + k));
            gUnk_03001710 += dd;
            sub_08033440();
        } else if (v > hi) {
            dd = (s16)(v - hi);
            gUnk_03001710 += dd;
            sub_08033440();
            keep = 0;
        }
    }
    asm("" :: "r"(ud));

    if (keep == 0 || (x == (s16)gUnk_030012A0 && y == (s16)*py))
        gUnk_03001A1C |= 0x80000;
}
