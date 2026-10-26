/* NONMATCHING: stack slot order (ROM puts the DMA fill word below the four u16s; we allocate it first), registers follow */
#include "global.h"

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
\
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u16 gUnk_03000EA0[];
extern u32 gUnk_030001A0;
void sub_080573FC(u16 *a, u16 *b, u16 *c, u16 *d, u32 e);

void sub_0802D588(void)
{
    u16 a = 0;
    u16 b = gUnk_03001930;
    u16 c = gUnk_0300192C;
    u16 d = 0;
    u32 v;
    volatile u32 *dma = (volatile u32 *)0x040000D4;

    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    sub_080573FC(&a, &b, &c, &d, gUnk_030001A0);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
}
