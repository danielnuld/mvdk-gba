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

extern u16 gUnk_030002D0;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_085DEA94[];
extern const u8 gUnk_085DEA9C[];
extern const u8 gUnk_082EC748[];
extern const u8 gUnk_082EC750[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_08035A5C(u8 x, u8 y, u8 n, u16 v, u8 pal)
{
    u32 xl = x + (n - 1) * 8;
    s32 i;

    if (pal != 0) {
        for (i = 0; i < n; i++) {
            DMA3_SET(((u16)(v % 10) << 6) + (u32)gUnk_085DEA9C, gUnk_0300192C + 0x06010000, 0x84000010);
            DMA3_SET(gUnk_085DEA94, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
            gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
            gUnk_03000EA0[gUnk_030002D0].x = xl - i * 8;
            gUnk_03000EA0[gUnk_030002D0].y = y;
            gUnk_03000EA0[gUnk_030002D0].priority = 0;
            gUnk_03001930 += 2;
            gUnk_0300192C += 0x40;
            gUnk_030002D0++;
            v = v / 10;
        }
    } else {
        for (i = 0; i < n; i++) {
            DMA3_SET(((u16)(v % 10) << 6) + (u32)gUnk_082EC750, gUnk_0300192C + 0x06010000, 0x84000010);
            DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
            gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
            gUnk_03000EA0[gUnk_030002D0].x = xl - i * 8;
            gUnk_03000EA0[gUnk_030002D0].y = y;
            gUnk_03000EA0[gUnk_030002D0].paletteNum = 9 - pal;
            gUnk_03000EA0[gUnk_030002D0].priority = 0;
            gUnk_03001930 += 2;
            gUnk_0300192C += 0x40;
            gUnk_030002D0++;
            v = v / 10;
        }
    }
}
