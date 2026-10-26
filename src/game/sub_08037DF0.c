#include "global.h"

struct G {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u8 x04[4];
    u8 pad_08[0x38];
    u16 *x40[4];
    u16 *x50[4];
};
extern struct G gUnk_030017A0;
void CpuSet(void *, void *, u32);

u8 sub_08037DF0(u8 *dst)
{
    volatile u32 a = 0;
    u8 got[4];
    u32 zero;
    s32 i;
    u32 j;
    u32 sum;

    *(volatile u16 *)0x04000208 = 0;
    for (i = 0; i < 4; i++) {
        u16 *t = gUnk_030017A0.x50[i];
        gUnk_030017A0.x50[i] = gUnk_030017A0.x40[i];
        gUnk_030017A0.x40[i] = t;
    }
    *(u32 *)got = *(u32 *)gUnk_030017A0.x04;
    *(u32 *)gUnk_030017A0.x04 = 0;
    *(volatile u16 *)0x04000208 = 1;
    gUnk_030017A0.x03 = 0;
    for (i = 0; i < 2; i++) {
        sum = 0;
        for (j = 0; j < 10; j++)
            sum += gUnk_030017A0.x50[i][j];
        if (got[i] != 0 && (s16)sum == -13) {
            CpuSet(gUnk_030017A0.x50[i] + 2, dst + i * 16, 0x04000004);
            gUnk_030017A0.x03 |= 1 << i;
        }
        zero = 0;
        CpuSet(&zero, gUnk_030017A0.x50[i] + 2, 0x05000004);
    }
    gUnk_030017A0.x02 |= gUnk_030017A0.x03;
    return gUnk_030017A0.x03;
}
