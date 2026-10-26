/* NONMATCHING: logic complete; registers only: gUnk_03000A10 base goes to ip (ROM r4), x/y/oam regs rotate */
#include "player.h"

struct Cam {
    u8 pad_00[0x3C];
    s32 x3C;
    s32 x40;
    u8 x44;
    u8 pad_45[3];
    u32 x48;
};

extern struct Cam gUnk_03000A10;
extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;

#define DMA3_SET(src, dst, ctrl) { \
    volatile u32 *dma = (volatile u32 *)0x040000D4; \
    dma[0] = (u32)(src); \
    dma[1] = (u32)(dst); \
    dma[2] = (ctrl); \
    dma[2]; \
}

void sub_0800CAD4(u16 *oamIndex)
{
    if (gUnk_03000A10.x44 == 5) {
        u16 y;
        s32 x, xs;

        x = (gUnk_03000A10.x3C - gUnk_03001724) << 16;
        y = gUnk_03000A10.x40 - gUnk_030012F4;
        xs = x >> 16;
        if ((u32)(x + 0x200000) > 0x010F0000)
            return;
        if ((s16)y + 0x20 < 0)
            return;
        if ((s16)y > 0x9F)
            return;
        DMA3_SET(0x0851400C, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = xs;
        gUnk_03000EA0[*oamIndex].y = y;
        gUnk_03000EA0[*oamIndex].paletteNum = 9;
    } else if (gUnk_03000A10.x44 == 0x12) {
        u16 y;
        s32 x, xs;

        x = (gUnk_03000A10.x3C - gUnk_03001724) << 16;
        y = gUnk_03000A10.x40 - gUnk_030012F4;
        xs = x >> 16;
        if ((u32)(x + 0x100000) >> 16 > 0xFF)
            return;
        if ((s16)y + 0x10 < 0)
            return;
        if ((s16)y > 0x9F)
            return;
        DMA3_SET(0x082F8F04, &gUnk_03000EA0[*oamIndex], 0x84000002);
        gUnk_03000EA0[*oamIndex].x = xs;
        gUnk_03000EA0[*oamIndex].y = y;
    } else {
        return;
    }
    gUnk_03000EA0[*oamIndex].priority = 1;
    gUnk_03000EA0[*oamIndex].tileNum = gUnk_03000A10.x48;
    gUnk_03000EA0[*oamIndex].objMode = 1;
    (*oamIndex)++;
}
