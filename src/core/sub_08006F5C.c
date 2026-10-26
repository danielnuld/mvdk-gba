#include "global.h"

extern u32 gUnk_030009B0[];
void CpuSet(void *src, void *dst, u32 cnt);

void sub_08006F5C(s32 a, s32 b)
{
    u16 zero;
    u16 *z = &zero;
    *z = 0;
    CpuSet(&zero, gUnk_030009B0, 0x01000002);
    gUnk_030009B0[0] = a << 8;
    gUnk_030009B0[1] = b << 8;
}
