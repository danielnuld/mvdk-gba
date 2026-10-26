#include "global.h"

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

extern u32 gUnk_030001B4;
extern u32 gUnk_030001A8;
extern u32 gUnk_030001C0;
extern u32 gUnk_030001AC;
extern u8 *gUnk_030001BC;
extern u16 gUnk_03000EA0[];

void sub_08034884(u32);
u8 *sub_08034854(u32);
void sub_080381E4(u32, u32);

void sub_0802DD4C(void)
{
    u32 v;

    if (gUnk_030001B4 == 0) {
        gUnk_030001A8 = 0;
        gUnk_030001C0 = 0x2000000;
        gUnk_030001AC = 0;
    }
    sub_08034884(3);
    {
        u8 **dst = &gUnk_030001BC;
        u8 *q;
        *dst = q = sub_08034854(0x40);
        *q = 0;
    }
    sub_080381E4(gUnk_030001C0, 0x1000);
    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    *(volatile u16 *)0x04000000 &= 0xFDFF;
}
