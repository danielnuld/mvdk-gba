#include "global.h"

struct Ctx {
    u8 *src;
    u32 x04;
    u32 x08;
    u32 x0C;
    u8 *x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 pad17;
    u16 x18;
    u8 pad1A[2];
    void *x1C;
    u32 x20;
    u32 x24;
    u16 x28;
};
extern struct Ctx gUnk_03001770;
u32 sub_08034854(u32 size);

void sub_080348C8(u8 *src, u32 b, u32 c, u32 d)
{
    gUnk_03001770.src = src;
    gUnk_03001770.x04 = b;
    gUnk_03001770.x08 = c;
    gUnk_03001770.x0C = d;
    gUnk_03001770.x10 = src + *(u16 *)(src + 4);
    if (src[10] == 4)
        gUnk_03001770.x14 = 2;
    else
        gUnk_03001770.x14 = 3;
    gUnk_03001770.x16 = (1 << gUnk_03001770.x14) - 1;
    gUnk_03001770.x15 = 0x40 >> (3 - gUnk_03001770.x14);
    gUnk_03001770.x18 = gUnk_03001770.x08;
    gUnk_03001770.x1C = (void *)sub_08034854(0x1B8);
    gUnk_03001770.x24 = 0;
    gUnk_03001770.x20 = 0;
    gUnk_03001770.x28 = 0x8000;
}
