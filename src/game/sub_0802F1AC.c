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

void sub_0802F1AC(u8 i, u16 v)
{
    gUnk_0807CA94->h4[i] = v;
}
