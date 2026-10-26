#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
};

extern u8 gUnk_085DEA9C[];
extern u8 gUnk_085DEA94[];
extern u8 gUnk_082EC750[];
extern u8 gUnk_082EC748[];
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08017BD0(u8 x, u8 y, u8 n, u16 v, u8 flag)
{
    s32 i;
    s32 xr = x + (n - 1) * 8;

    if (flag) {
    for (i = 0; i < n; i++) {
        DMA3_SET(gUnk_085DEA9C + (u16)(v % 10) * 0x40, 0x06010000 + gUnk_0300192C, 0x84000010);
        DMA3_SET(gUnk_085DEA94, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
        gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03001930;
        gUnk_03000EA0[gUnk_03000094->index].x = xr - i * 8;
        *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = y;
        gUnk_03000EA0[gUnk_03000094->index].priority = 0;
        gUnk_03001930 += 2;
        gUnk_0300192C += 0x40;
        gUnk_03000094->index++;
        v = v / 10;
    }
    } else {
    for (i = 0; i < n; i++) {
        DMA3_SET(gUnk_082EC750 + (u16)(v % 10) * 0x40, 0x06010000 + gUnk_0300192C, 0x84000010);
        DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
        gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03001930;
        gUnk_03000EA0[gUnk_03000094->index].x = xr - i * 8;
        *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = y;
        gUnk_03000EA0[gUnk_03000094->index].paletteNum = 9;
        gUnk_03000EA0[gUnk_03000094->index].priority = 0;
        gUnk_03001930 += 2;
        gUnk_0300192C += 0x40;
        gUnk_03000094->index++;
        v = v / 10;
    }
    }
}
