#include "player.h"

struct Tbl {
    u8 x00;
    u8 pad_01[7];
    u32 x08;
    u8 pad_0C[0x18];
};

struct XY {
    s32 x;
    s32 y;
};

extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_030002D0;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_06010000[];
extern u8 gUnk_03000C28;
extern s8 gUnk_030002EB;
extern struct Tbl gUnk_085C2F90[];
extern const u8 gUnk_085C3220[];
extern const u8 gUnk_085C3218[];
extern struct XY gUnk_080A7D98[];

void sub_0801B2CC(u32);

#define DMA3_SET(src, dst, ctrl)                    {                                                   dma[0] = (u32)(src);                            dma[1] = (u32)(dst);                            dma[2] = (ctrl);                                dma[2];                                     }

void sub_08036564(u8 n)
{
    volatile u32 *dma;

    if (gUnk_03000C28 == 0)
        sub_0801B2CC(gUnk_085C2F90[gUnk_030002EB].x08);
    dma = (volatile u32 *)0x040000D4;
    DMA3_SET(gUnk_085C3220 + (gUnk_085C2F90[gUnk_030002EB].x00 << 11), gUnk_06010000 + gUnk_0300192C, 0x84000200);
    DMA3_SET(gUnk_085C3218, &gUnk_03000EA0[gUnk_030002D0], 0x84000002);
    gUnk_03000EA0[gUnk_030002D0].tileNum += gUnk_03001930;
    gUnk_03000EA0[gUnk_030002D0].objMode = 1;
    gUnk_03000EA0[gUnk_030002D0].x = gUnk_080A7D98[(s8)n].x - 8;
    gUnk_03000EA0[gUnk_030002D0].y = gUnk_080A7D98[(s8)n].y - 8;
    gUnk_03000EA0[gUnk_030002D0].priority = 1;
    gUnk_030002D0++;
    gUnk_03001930 += 0x40;
    gUnk_0300192C += 0x800;
}
