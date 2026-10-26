#include "player.h"

struct Ent {
    u8 pad0[0x10];
    u32 src;
    u8 pad14[4];
};

struct In {
    s16 idx;
    u16 x2;
    u8 x4;
    u8 x5;
};

extern struct Ent gUnk_086593A0[];
extern u16 gUnk_030000BE;
extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_030000B8[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801C51C(struct In *p)
{
    struct Ent *e = &gUnk_086593A0[p->idx];
    DMA3_SET(e->src, &gUnk_03000EA0[gUnk_030000BE], 0x84000002);
    gUnk_03000EA0[gUnk_030000BE].tileNum = gUnk_030000B8[p->x2];
    gUnk_03000EA0[gUnk_030000BE].objMode = 1;
    gUnk_03000EA0[gUnk_030000BE].x = p->x4;
    *(u8 *)&gUnk_03000EA0[gUnk_030000BE] = p->x5;
    gUnk_03000EA0[gUnk_030000BE].priority = 2;
    gUnk_030000BE++;
}
