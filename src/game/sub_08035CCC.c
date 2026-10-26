#include "player.h"

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u16 gUnk_030002D0;
extern u8 gUnk_06010000[];
extern const u8 gUnk_082EC750[];
extern const u8 gUnk_082EC748[];

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

/* draws the decimal digits of val (n of them, right to left) as 8x8 OAM sprites at x, y */
void sub_08035CCC(u8 x, u8 y, u8 n, u16 val)
{
    s32 i;
    u32 base = x + (n - 1) * 8;

    for (i = 0; i < n; i++) {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)(gUnk_082EC750 + (u16)(val % 10) * 64);
        dma[1] = gUnk_0300192C + 0x06010000;
        dma[2] = 0x84000010;
        dma[2];
        DMA3_SET(gUnk_082EC748, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
        gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
        gUnk_03000EA0[gUnk_030002D0].x = base - i * 8;
        gUnk_03000EA0[gUnk_030002D0].y = y;
        gUnk_03000EA0[gUnk_030002D0].paletteNum = 9;
        gUnk_03000EA0[gUnk_030002D0].priority = 0;
        gUnk_03001930 += 2;
        gUnk_0300192C += 0x40;
        gUnk_030002D0++;
        val /= 10;
    }
}
