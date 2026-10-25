#include "player.h"

struct Slot {
    u32 x00, x04;
    s16 x08;
    u8 x0A, x0B;
    u16 x0C, x0E;
    u8 x10, x11;
    u16 x12;
};

struct Frame {
    u8 x00;
    u8 pad[0x23];
};

struct Ent {
    u32 x00;
    u32 x04;
    struct Frame *x08;
    u16 x0C;
    u8 pad0E[0x2A];
    u8 x38;
    u8 pad39[3];
    u32 x3C;
    u16 x40;
    u16 x42;
    u16 x44;
    u16 pad46;
    u32 x48;
    u32 x4C;
};

extern u32 gUnk_03001BE8;
extern struct Slot *gUnk_03001C18;
extern u8 gUnk_03001C24;
extern struct OamData gUnk_03000EA0[];
extern s16 gUnk_03001724;
extern u8 gUnk_030012F4;

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

#define DRAW(MODE)                                                                                 \
    {                                                                                             \
        volatile u32 *dma = (volatile u32 *)0x040000D4;                                           \
        DMA3_SET(o->x00, &gUnk_03000EA0[*oamIdx], 0x84000002);                                    \
        DMA3_SET(o->x04 + o->x08[gUnk_03001C18[o->x0C].x0E].x00 * o->x44 * 4, 0x06010000 + *vram, \
                 (o->x42 >> 2) | 0x84000000);                                                     \
        gUnk_03000EA0[*oamIdx].x = gUnk_03001C18[o->x0C].x08 - gUnk_03001724;                     \
        gUnk_03000EA0[*oamIdx].y = gUnk_03001C18[o->x0C].x0A - gUnk_030012F4 + 1;                 \
        if (!(o->x3C & 0x400))                                                                    \
            gUnk_03000EA0[*oamIdx].paletteNum = o->x38;                                           \
        MODE                                                                                      \
        if (o->x3C & 1)                                                                           \
            gUnk_03000EA0[*oamIdx].hFlip = 1;                                                     \
        gUnk_03000EA0[*oamIdx].priority = o->x38 >> 4;                                            \
        gUnk_03000EA0[*oamIdx].tileNum += *tile;                                                  \
        (*oamIdx)++;                                                                              \
        *tile += o->x40;                                                                          \
        *vram += o->x42;                                                                          \
    }

void sub_08055B2C(u16 *oamIdx, u16 *tile, u16 *vram, u32 unused, struct Ent *o)
{
    if (gUnk_03001BE8 > o->x48 && gUnk_03001BE8 <= o->x4C && gUnk_03001C18[o->x0C].x11 != 0) {
        if (gUnk_03001C24 != 0)
            DRAW(gUnk_03000EA0[*oamIdx].objMode = 2;);
        DRAW();
    }
}
