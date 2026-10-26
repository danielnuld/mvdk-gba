#include "global.h"

void sub_0803455C(u32 *src, void *dst);
void LZ77UnCompVram(u32 *src, void *dst);
void LZ77UnCompWram(u32 *src, void *dst);
void CpuSet(void *src, void *dst, u32 ctrl);

void *sub_08034790(u32 *src, void *dst, u32 vram)
{
    u32 h = *src;
    u32 t = (h << 24) >> 28;

    switch (t) {
    case 3: sub_0803455C(src, dst); break;
    case 1:
        if (vram) LZ77UnCompVram(src, dst); else LZ77UnCompWram(src, dst);
        break;
    default: CpuSet(src + 1, dst, (h << 2) >> 11); break;
    }
    return dst;
}
