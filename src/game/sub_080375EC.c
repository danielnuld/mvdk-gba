#include "global.h"

struct OamData {
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 matrixNum:3;
    u32 hFlip:1;
    u32 vFlip:1;
    u32 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
    u16 affineParam;
};

struct Frame {
    u8 x00;
    u8 pad01[7];
    s32 x08;
    u8 pad0C[0x18];
};

struct AnimDef {
    u16 x00;
    u16 x02;
    u16 x04;
    u16 x06;
    u8 pad08[4];
    struct Frame *x0C;
    u32 x10;
    u32 x14;
};

struct Obj {
    s32 x00;
    s32 x04;
    s16 x08;
    s16 x0A;
    s16 x0C;
    s16 x0E;
    u32 x10;
};

struct Dma {
    u32 src;
    u32 dst;
    u32 cnt;
};
#define DMA3 ((volatile struct Dma *)0x040000D4)

extern struct AnimDef gUnk_086593A0[];
extern u16 gUnk_0300192C;
extern u16 gUnk_030002F6;
extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03001930;

void sub_080375EC(struct Obj *o, u8 flip)
{
    struct AnimDef *d = &gUnk_086593A0[o->x08];

    if (d->x0C->x08 < 0) {
        struct AnimDef *s = (struct AnimDef *)d->x0C;
        u32 f = s->x0C->x08;
        s16 n = (f >> 24) * (u8)(f >> 16);
        u16 sz;

        if (f & 0x40)
            sz = n >> 2;
        else
            sz = n >> 3;
        DMA3->src = s->x14 + s->x0C[o->x0C].x00 * (s16)sz * 4;
        DMA3->dst = 0x06010000 + gUnk_0300192C;
        DMA3->cnt = (n / 4) | 0x84000000;
        DMA3->cnt;
        DMA3->src = s->x10;
        DMA3->dst = (u32)&gUnk_03000EA0[gUnk_030002F6];
        DMA3->cnt = 0x84000002;
        DMA3->cnt;
        gUnk_03000EA0[gUnk_030002F6].tileNum += gUnk_03001930;
        gUnk_03000EA0[gUnk_030002F6].x = o->x00 >> 8;
        gUnk_03000EA0[gUnk_030002F6].y = o->x04;
        gUnk_03000EA0[gUnk_030002F6].hFlip = flip;
        gUnk_03000EA0[gUnk_030002F6].priority = 3;
        gUnk_03001930 += n >> 5;
        gUnk_0300192C += n;
        gUnk_030002F6++;
    }
    DMA3->src = d->x14 + d->x0C[o->x0C].x00 * d->x06 * 4;
    DMA3->dst = 0x06010000 + gUnk_0300192C;
    DMA3->cnt = (d->x02 >> 2) | 0x84000000;
    DMA3->cnt;
    DMA3->src = d->x10;
    DMA3->dst = (u32)&gUnk_03000EA0[gUnk_030002F6];
    DMA3->cnt = 0x84000002;
    DMA3->cnt;
    gUnk_03000EA0[gUnk_030002F6].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030002F6].x = o->x00 >> 8;
    gUnk_03000EA0[gUnk_030002F6].y = o->x04;
    gUnk_03000EA0[gUnk_030002F6].hFlip = flip;
    gUnk_03000EA0[gUnk_030002F6].priority = 3;
    gUnk_03001930 += d->x04;
    gUnk_0300192C += d->x02;
    gUnk_030002F6++;
}
