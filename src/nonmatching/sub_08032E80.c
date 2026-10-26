/* NONMATCHING: CpuSet arg 0 copy (adds r0,r4) is emitted after the constant args */
#include "global.h"

extern u8 *gUnk_03000E8C;

void CpuSet(const void *src, void *dst, u32 control);
void sub_0802C104(u32, u32, void *);

void sub_08032E80(u8 *p)
{
    u8 *q;
    u32 off = *(u32 *)(p + 0x1C);

    if (off != 0) {
        gUnk_03000E8C = p + off;
        q = gUnk_03000E8C + 4;
        CpuSet(q, (void *)0x05000000, 0x100);
        sub_0802C104(0, 0, q);
    }
}
