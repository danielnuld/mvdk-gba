#include "global.h"

struct Dma {
    u32 src;
    u32 dst;
    u32 cnt;
};
#define DMA3 ((volatile struct Dma *)0x040000D4)

struct E {
    u8 x00, x01, x02, x03, x04, x05;
    u16 x06;
};
struct F {
    u8 pad[0x108];
    void *x108[1];
};
struct Q {
    u8 pad[0x4C];
    u16 *x4C;
};

extern u32 gUnk_03000EA0[];
extern u16 gUnk_030002F6;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern u8 gUnk_030002F4;
extern u8 gUnk_03000C28;
extern struct E *gUnk_030002FC;
extern struct F *gUnk_030002F0;
extern struct Q gUnk_0882B4C4;
extern void *gUnk_03000300;
extern void *gUnk_03000304;

void sub_08006548(s32, s32, void *, u16 *, s32);
void sub_080375EC(void *, u32);
void sub_080372A0(void);

static inline void DrawE(struct E *e)
{
    sub_08006548(e->x02, e->x03, gUnk_030002F0->x108[e->x00 + e->x04], gUnk_0882B4C4.x4C, 5);
}

void sub_08037848(void)
{
    volatile u16 h;
    volatile u32 v;
    u8 big[0xB84];

    h = 0xA0;
    DMA3->src = (u32)&h;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x81000100;
    DMA3->cnt;
    v = 0xA0;
    DMA3->src = (u32)&v;
    DMA3->dst = (u32)gUnk_03000EA0;
    DMA3->cnt = 0x85000100;
    DMA3->cnt;
    gUnk_03001930 = gUnk_0300192C = gUnk_030002F6 = 0;
    switch (gUnk_030002F4) {
    case 0:
        DrawE(&gUnk_030002FC[0]);
        DrawE(&gUnk_030002FC[1]);
        break;
    case 1:
        DrawE(&gUnk_030002FC[1]);
        sub_080375EC(gUnk_03000300, 0);
        break;
    default:
        sub_080375EC(gUnk_03000304, 1);
        break;
    }
    DMA3->src = (u32)gUnk_03000EA0;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x84000100;
    DMA3->cnt;
    if (gUnk_03000C28 == 0)
        sub_080372A0();
}
