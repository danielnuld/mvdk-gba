#include "player.h"

struct FxFrame {
    u8 x00;
    u8 dur;
    u8 pad[0x22];
};

struct FxDesc {
    u8 pad_00[8];
    u16 x08;
    u16 x0A;
    u16 x0C;
    u8 pad_0e[2];
    struct FxFrame *frames;
    u32 oamTemplate;
    u32 gfx;
};

struct Fx {
    struct FxDesc *desc;
    u8 frame;
    u8 timer;
    u8 x06;
    u8 flags;
    u16 x08;
    u8 pad_0a[2];
    s32 x;
    s32 y;
};

extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

#define DRAW(MODE)                                                                      \
    DMA3_SET(d->oamTemplate, &gUnk_03000EA0[*oamIndex], 0x84000002);                    \
    DMA3_SET(d->gfx + d->frames[o->frame].x00 * d->x08 * 4, 0x06010000 + *vramOffset,   \
             0x84000000 | (d->x0C >> 2));                                               \
    p = &gUnk_03000EA0[*oamIndex];                                                      \
    MODE                                                                                \
    p->x = o->x >> 8;                                                                   \
    p->y = o->y >> 8;                                                                   \
    p->tileNum += *tileNum;                                                             \
    p->priority = 0;                                                                    \
    (*oamIndex)++;                                                                      \
    *tileNum += d->x0A;                                                                 \
    *vramOffset += d->x0C;

void sub_0806FEB4(struct Fx *o, u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    struct FxDesc *d = o->desc;
    struct OamData *p;
    DRAW(p->objMode = 2;)
    DRAW()
}
