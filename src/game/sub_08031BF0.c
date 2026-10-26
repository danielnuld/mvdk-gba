#include "global.h"

extern u8 *gUnk_03000284;

u8 *sub_08034854(u32);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08031BF0(void)
{
    u16 z;
    u16 w[2];

    gUnk_03000284 = sub_08034854(0x48);
    z = 0;
    CpuSet(&z, gUnk_03000284, 0x01000024);
}
