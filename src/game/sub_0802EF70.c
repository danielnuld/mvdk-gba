#include "global.h"

struct Gd {
    s32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
    u8 x68[1];
};
struct In { u32 x0; u16 x4; };

extern struct Gd *gUnk_0807CA94;
void CpuSet(void *src, void *dst, u32 ctrl);

static inline s32 FindFree2(void)
{
    s32 i = 0;
    if ((gUnk_0807CA94->x66 >> i) & 1) {
        do {
            i++;
            if (i > 10) break;
        } while ((gUnk_0807CA94->x66 >> i) & 1);
    }
    return i;
}

static inline s32 FindFree(void)
{
    s32 i = 0;
    if ((gUnk_0807CA94->x64 >> i) & 1) {
        do {
            i++;
            if (i > 10) break;
        } while ((gUnk_0807CA94->x64 >> i) & 1);
    }
    return i;
}

s32 sub_0802EF70(struct In *p)
{
    s32 id, j;
    u8 *dst;
    volatile u16 z;

    id = FindFree();
    gUnk_0807CA94->x64 |= 1 << id;
    gUnk_0807CA94->h4[id] = 0;
    gUnk_0807CA94->x1C[id] = 0;
    gUnk_0807CA94->x4C[gUnk_0807CA94->cnt] = id;
    j = FindFree2();
    gUnk_0807CA94->x66 |= 1 << j;
    gUnk_0807CA94->x58[gUnk_0807CA94->cnt] = j;
    dst = (u8 *)gUnk_0807CA94 + (j * 0xC00 + 0x68);
    z = 0;
    CpuSet((void *)&z, dst, 0x01000600);
    CpuSet(p, dst, (u32)(p->x4 + 0x34) >> 1);
    gUnk_0807CA94->cnt++;
    return id;
}
