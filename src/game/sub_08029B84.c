#include "global.h"

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern u8 gUnk_03000C1C;
extern u8 gUnk_03000EA0[];
extern u8 gUnk_03000E00[];

void sub_08031AD4(u16 *);
void sub_0802F890(u8 *, u16 *, u16 *, u16 *);
void sub_08030C84(u16 *, u16 *, u16 *);

void sub_08029B84(void)
{
    struct { u32 a; u16 s[3]; } l;
    u16 *p4, *p6, *p8;
    u16 v;
    volatile u32 *dma;

    p4 = &l.s[0];
    *p4 = 0;
    v = gUnk_03001930;
    p6 = &l.s[1];
    *p6 = v;
    v = gUnk_0300192C;
    p8 = &l.s[2];
    *p8 = v;
    if (gUnk_03000C1C == 0) {
        l.a = 0xA0;
        dma = (volatile u32 *)0x040000D4;
        dma[0] = (u32)&l.a;
        dma[1] = (u32)gUnk_03000EA0;
        dma[2] = 0x85000100;
        dma[2];
        sub_08031AD4(p4);
        sub_0802F890(gUnk_03000E00, p4, p6, p8);
        sub_08030C84(p4, p6, p8);
        dma[0] = (u32)gUnk_03000EA0;
        dma[1] = 0x07000000;
        dma[2] = 0x84000100;
        dma[2];
    }
}
