#include "global.h"

extern u16 gUnk_03000EA0[];
void CpuSet();

void sub_08032FB0(void)
{
    u16 *q = gUnk_03000EA0;
    u16 *p;
    s32 i;
    for (p = q, i = 0; i < 32; i++) {
        *p++ = 0x200;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x100;
        *p++ = 0x200;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x200;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x200;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0x100;
    }
    CpuSet(q, 0x7000000, 0x200);
}
