/* NONMATCHING: logic and instruction shapes match; register allocation differs: the ROM spills keep and ud to
 * the stack (sp, sp+4) and keeps ub in r8, ours keeps keep/ud in registers and spills ub. The w = 0x140 local keeps
 * (yy + 0x140 - k) - 0x3C unfolded as in the ROM. Tried: declaration-order permutations, s16/u16 parameters. */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_08033824(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep = 1;
    s32 x = (s16)gUnk_030012A0;
    s32 y = (s16)gUnk_03001710;
    s32 k = 0x80;
    s32 w = 0x140;
    u16 ud = d * 2;
    u16 ua = a * 2;
    u16 ub = b * 2;
    s16 sc = c * 2;
    s32 lo, hi;

    if (sc < x + 0x60) {
        gUnk_030012A0--;
        sub_08033440();
    } else if (sc > x + 0x140) {
        gUnk_030012A0++;
        sub_08033440();
    } else if ((s16)ua < x + 0x60) {
        gUnk_030012A0--;
        sub_08033440();
    } else if ((s16)ua > x + 0x140) {
        gUnk_030012A0++;
        sub_08033440();
    }

    hi = (s16)gUnk_03001710 + w - k - 0x3C;
    lo = (s16)gUnk_03001710 + k;
    if ((s16)ud < lo) {
        gUnk_03001710 -= 2;
        sub_08033440();
    } else if ((s16)ud > hi) {
        gUnk_03001710 += 2;
        sub_08033440();
    } else if ((s16)ub < lo) {
        gUnk_03001710 += 2;
        sub_08033440();
    } else if ((s16)ub > hi) {
        gUnk_03001710 += 2;
        sub_08033440();
        keep = 0;
    }

    if (keep == 0 || (x == (s16)gUnk_030012A0 && y == (s16)gUnk_03001710))
        gUnk_03001A1C |= 0x80000;
}
