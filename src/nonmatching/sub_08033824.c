/* NONMATCHING (diff 82 lines, was 108): with the do { } while (0) on y, keep and ud are spilled (sp, sp+4) and d goes to r8
 * as in the ROM; lo is written inline in the two compares (ROM order: hi, (s16)ud, lo). Left: the gUnk_030012A0
 * pointer gets r5 (ROM r4, the y-load pointer r5), and k/y sit in sl/sb (ROM sb/sl): without the wrap k/y are right
 * but ud stays in r7. Tried: do-while nesting on each init and on hi (up to 3 levels), declaration orders (no effect). */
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
