#include "global.h"

struct Gd {
    u32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
    u8 x68[1];
};

extern struct Gd *gUnk_0807CA94;
void CpuSet(void *src, void *dst, u32 ctrl);

void sub_0802F06C(void)
{
    volatile u16 z;
    z = 0;
    CpuSet((void *)&z, gUnk_0807CA94, 0x01000034);
}
