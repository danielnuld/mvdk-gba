#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern const struct OamData gUnk_082E8304;
extern struct {
    u8 pad[0xC];
    u32 x0C;  /* base tile number */
} gUnk_03001B30;

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

/* puts a frame of 16 px sprites around the box (left, top)-(right, bottom) into the shadow OAM at *n */
void sub_080430D4(u16 *n, s32 left, s32 right, s32 top, s32 bottom)
{
    s32 i;

    for (i = left + 16; i < right; i += 16) {
        DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
        gUnk_03000EA0[*n].x = i;
        gUnk_03000EA0[*n].y = top;
        gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 4;
        gUnk_03000EA0[*n].paletteNum = 6;
        (*n)++;
        DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
        gUnk_03000EA0[*n].x = i;
        gUnk_03000EA0[*n].y = bottom;
        gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 4;
        gUnk_03000EA0[*n].paletteNum = 6;
        (*n)++;
    }
    for (i = top + 16; i < bottom; i += 16) {
        DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
        gUnk_03000EA0[*n].x = left;
        gUnk_03000EA0[*n].y = i;
        gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C;
        gUnk_03000EA0[*n].paletteNum = 6;
        (*n)++;
        DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
        gUnk_03000EA0[*n].x = right;
        gUnk_03000EA0[*n].y = i;
        gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C;
        gUnk_03000EA0[*n].paletteNum = 6;
        (*n)++;
    }
    DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
    gUnk_03000EA0[*n].x = left;
    gUnk_03000EA0[*n].y = top;
    gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 8;
    gUnk_03000EA0[*n].paletteNum = 6;
    (*n)++;
    DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
    gUnk_03000EA0[*n].x = right;
    gUnk_03000EA0[*n].y = top;
    gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 8;
    gUnk_03000EA0[*n].paletteNum = 6;
    gUnk_03000EA0[*n].hFlip = 1;
    (*n)++;
    DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
    gUnk_03000EA0[*n].x = left;
    gUnk_03000EA0[*n].y = bottom;
    gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 8;
    gUnk_03000EA0[*n].paletteNum = 6;
    gUnk_03000EA0[*n].vFlip = 1;
    (*n)++;
    DMA3_SET(&gUnk_082E8304, &gUnk_03000EA0[*n], 0x84000002);
    gUnk_03000EA0[*n].x = right;
    gUnk_03000EA0[*n].y = bottom;
    gUnk_03000EA0[*n].tileNum = gUnk_03001B30.x0C + 8;
    gUnk_03000EA0[*n].paletteNum = 6;
    gUnk_03000EA0[*n].hFlip = 1;
    gUnk_03000EA0[*n].vFlip = 1;
    (*n)++;
}
