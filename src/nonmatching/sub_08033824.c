/* NONMATCHING (diff 68 lines, was 82): with the do { } while (0) on y, keep and ud are spilled (sp, sp+4) and d goes to r8
 * as in the ROM; lo is written inline in the two compares (ROM order: hi, (s16)ud, lo). A block-scoped
 * u16 *px = &gUnk_030012A0 for the first if-chain removes gcse's copy and puts the arm pointer in r4 as in the ROM.
 * Left: the x load uses its own pseudo (r5, then `adds r4, r5, #0`; ROM loads x through r4, y-load pointer r5), and
 * k/y sit in sl/sb (ROM sb/sl). Tried (round 10): px at function scope or the block opened before x (worse), a py
 * pointer block for the second chain (no effect), do-while 0-3 levels on y x k, on ud, keep, x, each arm (worse/none). */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_08033824(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep;
    s32 x;
    s32 y;
    s32 k;
    s32 w;
    u16 ud;
    u16 ua;
    u16 ub;
    s16 sc;
    s32 lo, hi;

    keep = 1;
    x = (s16)gUnk_030012A0;
    do { y = (s16)gUnk_03001710; } while (0);
    k = 0x80;
    w = 0x140;
    ud = d * 2;
    ua = a * 2;
    ub = b * 2;
    sc = c * 2;

    {
    u16 *px = &gUnk_030012A0;
    if (sc < x + 0x60) {
        (*px)--;
        sub_08033440();
    } else if (sc > x + 0x140) {
        (*px)++;
        sub_08033440();
    } else if ((s16)ua < x + 0x60) {
        (*px)--;
        sub_08033440();
    } else if ((s16)ua > x + 0x140) {
        (*px)++;
        sub_08033440();
    }

    }
    hi = (s16)gUnk_03001710 + w - k - 0x3C;
    if ((s16)ud < (s16)gUnk_03001710 + k) {
        gUnk_03001710 -= 2;
        sub_08033440();
    } else if ((s16)ud > hi) {
        gUnk_03001710 += 2;
        sub_08033440();
    } else if ((s16)ub < (s16)gUnk_03001710 + k) {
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
