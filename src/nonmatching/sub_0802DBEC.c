/* NONMATCHING: stack layout (ROM has the DMA fill word below the u16 whose address is passed to sub_08035108) and the registers that follow */
#include "global.h"

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

extern u16 gUnk_03000EA0[];
extern u32 gUnk_030001A8;
extern u8 *gUnk_030001AC;
extern u32 gUnk_030001B0;
extern u8 *gUnk_030001BC;
extern u8 *gUnk_030001C0;
extern void *gUnk_0807C9CC[];
extern void *gUnk_0807C990[];

void sub_080351E0(void);
u32 sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);
void sub_08031D44(u32 a, u32 b, u32 c, u32 d);
void sub_08035108(u16 *p);

void sub_0802DBEC(void)
{
    u32 v;
    u16 w;
    u16 *p;
    u16 *q;
    u32 x;
    void *o;

    p = &w;
    *p = 0;
    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    sub_080351E0();
    x = 0x1A;
    o = gUnk_0807C9CC[gUnk_030001A8];
    q = p;
    if (o != 0)
        sub_08034CCC(o, 0xFFFF8001, 0x8A, -1, 0x52);
    if (gUnk_030001A8 != 6 || *(u8 *)(gUnk_030001AC + 0x24) == 0)
        x = sub_08034CCC(gUnk_0807C990[gUnk_030001A8], 0xFFFF8001, 0x1A, -1, 0x12);
    if (gUnk_030001A8 == 6)
        sub_08031D44(gUnk_030001B0, (u32)gUnk_030001AC, x, (u32)gUnk_030001C0);
    if (gUnk_030001A8 - 4 <= 1) {
        if (*gUnk_030001BC == 0) {
            u8 *src = gUnk_030001C0 + 0x10;
            u8 *dst;
            *gUnk_030001BC = 0x22;
            dst = gUnk_030001BC + 1;
            while (*src != 0)
                *dst++ = *src++;
            *dst = 0x22;
            dst[1] = 0;
        }
        sub_08034CCC(gUnk_030001BC, 0xFFFF8001, x, -1, 0x12);
    } else if (gUnk_030001A8 - 9 <= 1) {
        sub_08034CCC(gUnk_030001BC, 0xFFFF8001, x, -1, 0x12);
    }
    sub_08035108(q);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
