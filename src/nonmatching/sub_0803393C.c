/* NONMATCHING: register allocation: the ROM spills x to sp+4 and keeps ua in ip, ud in sb, k in r8; ours keeps x in
 * r6. The s32 dd temp keeps the (s16) delta's lsls/asrs (written inline, fold drops it). A `s32 w = 0x140` local
 * reproduces the unfolded (yy + 0x140 - k) - 0x3C but then CSE puts 0x140 in a register (see sub_08033824).
 * Round 12: the ROM spills x, keep and a 0x140 pseudo because block-local pseudos take r5/r7 in each block; d is copied to sb at entry and ud reuses it. Tried params reassigned in place (d = (u16)(d * 2) etc., all 16 mixes, with/without w = 0x140): 169-195; greedy empty-asm keep-alive insertion: no gain.
 * Round 13: not worked (time); same eviction mechanism as sub_08033824 (see its Round 13 line: k in a high reg forces a second spill reg, whose holders are evicted). 
 * Round 14: not worked (time).
 * Round 15: a function-scope `u16 *py = &gUnk_03001710` used for every gUnk_03001710 access (ROM keeps that
 * address in r5 from the entry): 205. Otherwise not worked (time).
 */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_0803393C(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep = 1;
    s32 x = *(s16 *)&gUnk_030012A0;
    s32 y = *(s16 *)&gUnk_03001710;
    s32 k = 0x80;
    s32 ud = ((u32)d << 17) >> 16;
    s32 ua = ((u32)a << 17) >> 16;
    s32 ub = ((u32)b << 17) >> 16;
    s32 sc = (c << 17) >> 16;
    s32 v;
    s32 dd;

    if (sc < x + 0x60) {
        gUnk_030012A0--;
        sub_08033440();
    } else if (sc > x + 0x140) {
        gUnk_030012A0++;
        sub_08033440();
    } else {
        v = (s16)ua;
        if (v < x + 0x60) {
            dd = (s16)(v - (gUnk_030012A0 + 0xA0));
            gUnk_030012A0 += dd;
            sub_08033440();
        } else if (v > x + 0x140) {
            dd = (s16)(v - (gUnk_030012A0 + 0x140));
            gUnk_030012A0 += dd;
            sub_08033440();
        }
    }
    {
        s32 yy = *(s16 *)&gUnk_03001710;
        s32 yhi = yy + 0x140 - k - 0x3C;
        s32 ylo = yy + k;
        s32 t = (s16)ud;
        s16 w = ub;
        if (t < ylo) {
            dd = (s16)(s32)((w - ylo) * 0.25);
            gUnk_03001710 += dd;
            sub_08033440();
        } else if (t > yhi) {
            dd = (s16)(s32)((w - yhi) * 0.25);
            gUnk_03001710 += dd;
            sub_08033440();
        } else {
            v = w;
            if (v < ylo) {
                dd = (s16)(v - (gUnk_03001710 + k));
                gUnk_03001710 += dd;
                sub_08033440();
            } else if (v > yhi) {
                dd = (s16)(v - yhi);
                gUnk_03001710 += dd;
                sub_08033440();
                keep = 0;
            }
        }
    }
    if (keep == 0 || (x == *(s16 *)&gUnk_030012A0 && y == *(s16 *)&gUnk_03001710))
        gUnk_03001A1C |= 0x80000;
}
