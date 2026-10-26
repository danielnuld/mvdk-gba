#include "player.h"

extern u16 gUnk_03000040;
extern u16 gUnk_0300004A;
extern u8 gUnk_0300005C;
extern struct OamData gUnk_03000EA0[];
extern const u8 gUnk_080763D2[];

void *memcpy(void *, const void *, u32);

void sub_080128EC(void)
{
    s16 xs[2];

    memcpy(xs, gUnk_080763D2, 4);
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = 0x0860FDCC;
        dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
        dma[2] = 0x84000002;
        dma[2];
    }
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_0300004A;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = xs[gUnk_0300005C];
    gUnk_03000EA0[gUnk_03000040].y = 0x51;
    gUnk_03000EA0[gUnk_03000040].priority = 0;
    gUnk_03000040++;
}
