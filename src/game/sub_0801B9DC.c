#include "global.h"

struct Unk66A48 {
    u8 pad0[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
};

extern u32 gUnk_03000B54;
extern u32 gUnk_03000BE0;
extern u8 gUnk_03000BD0;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern struct Unk66A48 gUnk_08866A48;

void sub_08032F24(void *, u32);
void sub_08029CDC(u16, u16, u16);

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_0801B9DC(void)
{
    struct {
        void *p;
        u32 a, b, c;
    } s;
    u16 fill;

    gUnk_03000BE0 = 0;
    gUnk_03000BD0 = 0;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    s.p = &gUnk_08866A48;
    s.a = 0;
    s.b = 0;
    s.c = 0;
    sub_08032F24(&s, 0);
    *(volatile u16 *)0x04000050 = gUnk_08866A48.x30;
    *(volatile u16 *)0x04000052 = gUnk_08866A48.x32;
    *(volatile u16 *)0x04000054 = gUnk_08866A48.x34;
    fill = 0xA0;
    DMA3_SET(&fill, 0x07000000, 0x81000100);
    *(volatile u16 *)0x04000000 = 0x100;
    gUnk_03000B54 = 0;
    sub_08029CDC(gUnk_08866A48.x30, gUnk_08866A48.x32, gUnk_08866A48.x34);
}
