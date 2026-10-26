/* NONMATCHING: the loop bound 0xFF7 is a loop-hoisted REG_EQUIV pseudo; greg gives it r4 (dead 0x1000 arg reg) and reload turns it into subs r4,#9, while ROM gives stored r4 and loads 0xFF7 from the pool into r2. Declaration order, stored type, loop forms do not change it. */
#include "global.h"

extern u32 gUnk_03000124;
extern u16 gUnk_0300012A;
extern u16 gUnk_03000128;
extern u8 gUnk_02032FF8[];

void sub_080740C0(u16, u32, u32, u32);

#define RD16(a) (*(u8 *)(a) | (*(u8 *)((a) + 1) << 8))

u32 sub_0802A0A8(void)
{
    u8 *p = gUnk_02032FF8;
    u8 *buf;
    u16 sum;
    u16 i;
    u32 stored;
    u32 v;

    if (gUnk_03000124 == 0)
        return 0;
    if (gUnk_0300012A == 0xFFFF)
        return 0;
    sub_080740C0(gUnk_0300012A, 0, 0x02032000, 0x1000);
    if (p[0] == 0x44 && p[1] == 0x4B) {
        if (RD16(0x02032FFA) == 0x1000) {
            stored = RD16(0x02032FFE);
            sum = 0;
            buf = (u8 *)0x02032000;
            for (i = 0; i <= 0xFF7; i++) {
                v = buf[i] + 1;
                sum = sum + (v + i);
            }
            if (stored == sum) {
                gUnk_03000128 = RD16(0x02032FFC);
                return 1;
            }
        }
    }
    return 0;
}
