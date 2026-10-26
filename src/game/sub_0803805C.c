#include "global.h"

struct G {
    u8 pad_00[0x24];
    u8 x24;
    u8 pad_25[3];
    u8 pad_28[0xC];
    s32 x34;
    u8 *x38;
    u8 pad_3C[4];
    s32 x40;
    u8 pad_44[4];
    s32 x48;
};
extern struct G gUnk_030018C0;
void CpuSet(void *, void *, u32);

u32 sub_0803805C(u16 a)
{
    u32 r4 = gUnk_030018C0.x24;
    u8 *m = &gUnk_030018C0.x24;

    switch (gUnk_030018C0.x34) {
    default:
    case 0:
        if (r4 == 5) {
            gUnk_030018C0.x34 = 1;
        } else if (r4 == 6) {
            if (a != 0)
                gUnk_030018C0.x34 = 2;
            else
                gUnk_030018C0.x34 = 1;
        }
        break;
    case 1:
        if (r4 == 6 && a != 0)
            gUnk_030018C0.x34 = 2;
        break;
    case 2:
        if (r4 != 6)
            gUnk_030018C0.x34 = 3;
        break;
    case 5:
        if (r4 - 7 > 1)
            break;
        gUnk_030018C0.x34 = 3;
    case 3:
        if (r4 - 7 <= 1) {
            if (*(volatile u8 *)(m + 2) != 0)
                CpuSet((void *)(m + 4), gUnk_030018C0.x38 + m[1] * 12, m[2] >> 1);
            if (r4 != 8) {
                if (gUnk_030018C0.x48 < gUnk_030018C0.x40)
                    gUnk_030018C0.x48 = m[1] + 1;
            } else {
                gUnk_030018C0.x34 = 4;
            }
        } else {
            gUnk_030018C0.x34 = 5;
        }
        break;
    case 4:
        gUnk_030018C0.x34 = 0;
        break;
    }
    return 0;
}
