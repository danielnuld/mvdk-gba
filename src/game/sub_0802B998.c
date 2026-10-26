#include "global.h"

extern u8 sub_080006D8[];
extern u32 gUnk_03000C2C;
extern u32 gUnk_03000970[];
extern u32 gUnk_0807AA1C[];
extern u32 sub_08034854(u32 size);
extern void CpuSet(void *src, void *dst, u32 ctrl);

void sub_0802B998(void)
{
    u8 *src = sub_080006D8;
    u32 dst = sub_08034854(0x1068);
    u32 *d;
    u32 *s;
    s32 i;
    CpuSet(src, (void *)dst, 0x0400041A);
    gUnk_03000C2C = dst;
    d = gUnk_03000970;
    s = gUnk_0807AA1C;
    for (i = 14; i >= 0; i--)
        *d++ = dst + (*s++ - (u32)src);
}
