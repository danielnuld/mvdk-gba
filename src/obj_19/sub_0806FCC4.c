#include "global.h"

extern u16 gUnk_03001724;
extern u16 gUnk_0300074E;
extern u16 gUnk_030012A0;
extern u16 gUnk_030012F4;
extern u16 gUnk_03000750;
extern u16 gUnk_03001710;
extern u8 gUnk_03001B90;
extern s32 gUnk_030009C0;
extern u32 gUnk_03000754;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_0806FCC4(void)
{
    s16 n = 0;
    if ((s16)gUnk_03001724 < (s16)gUnk_0300074E) {
        gUnk_03001724 = gUnk_03001724 + 1;
        gUnk_030012A0 += 2;
    } else if ((s16)gUnk_03001724 > (s16)gUnk_0300074E) {
        gUnk_03001724 = gUnk_03001724 - 1;
        gUnk_030012A0 -= 2;
    } else {
        n = 1;
    }
    if ((s16)gUnk_030012F4 < (s16)gUnk_03000750) {
        gUnk_030012F4 = gUnk_030012F4 + 1;
        gUnk_03001710 += 2;
    } else if ((s16)gUnk_030012F4 > (s16)gUnk_03000750) {
        gUnk_030012F4 = gUnk_030012F4 - 1;
        gUnk_03001710 -= 2;
    } else {
        n = n + 1;
    }
    if (n == 2) {
        u32 *dst;
        gUnk_03001B90 = 5;
        if (gUnk_030009C0 == 0xD) {
            dst = &gUnk_03000754;
            *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
        }
    }
}
