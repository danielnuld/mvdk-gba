#include "player.h"

extern u32 gUnk_03000B54;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_03000C28;
extern u32 gUnk_030000B0;
extern const u8 gUnk_085F49D0[];
extern const u8 gUnk_085F49D8[];

u32 sub_080721A8(u32);

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801B908(void)
{
    u32 zero;

    gUnk_03000B54++;
    zero = 0xA0;
    DMA3_SET(&zero, gUnk_03000EA0, 0x85000100);
    if (gUnk_03000C28 == 0 && sub_080721A8(gUnk_030000B0) != 0) {
        DMA3_SET(gUnk_085F49D0, gUnk_03000EA0, 0x84000002);
        DMA3_SET(gUnk_085F49D8, 0x06010000, 0x84000080);
        gUnk_03000EA0[0].tileNum = 0;
        gUnk_03000EA0[0].x = 0xCC;
        *(u8 *)&gUnk_03000EA0[0] = 0x7C;
        gUnk_03000EA0[0].paletteNum = 0;
        gUnk_03000EA0[0].objMode = 1;
        gUnk_03000EA0[0].priority = 1;
    }
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
}
