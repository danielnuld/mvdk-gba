#include "global.h"
struct G { u8 pad[0x1C]; u32 x1C; void *x20; };
extern struct G gUnk_03000C40;
extern void *sub_08034854(u32 size);
extern void CpuSet(void *src, void *dst, u32 ctrl);
void sub_0802BB4C(void)
{
    volatile u16 z;
    void *m = sub_08034854(0x54);
    gUnk_03000C40.x20 = m;
    z = 0;
    CpuSet((void *)&z, m, 0x0100002A);
    gUnk_03000C40.x1C = 0;
}
