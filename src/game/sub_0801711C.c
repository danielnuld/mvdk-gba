#include "global.h"

extern u8 *gUnk_0300007C;
extern u8 gUnk_03000082;
extern u8 gUnk_03000BD4;

void CpuSet(const void *src, void *dst, u32 control);
u8 sub_0800FB28(u8 a, u8 b, u8 c, u8 *out);

void sub_0801711C(void)
{
    u16 zero;
    u16 *zp = &zero;
    s16 i;

    *zp = 0;
    CpuSet(&zero, gUnk_0300007C, 0x01000010);
    if (gUnk_03000082 < 2) {
        for (i = 0; i < 8; i++)
            gUnk_0300007C[i * 4] = sub_0800FB28(0, gUnk_03000BD4, i, gUnk_0300007C + i * 4 + 1);
    } else if ((u8)(gUnk_03000082 - 2) < 2) {
        for (i = 0; i < 7; i++)
            gUnk_0300007C[i * 4] = sub_0800FB28(1, gUnk_03000BD4 - 1, i, gUnk_0300007C + i * 4 + 1);
    }
}
