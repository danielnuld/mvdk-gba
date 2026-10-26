/* NONMATCHING: unused 0xB84-byte local sits below h/v in ours (ROM has h/v at sp+4/+8); callee-saved reg use also differs */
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

void sub_08037848(void)
{
    u8 big[0xB84];

    {
    u16 h;
    h = 0xA0;
    DMA3->src = (u32)&h;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x81000100;
    DMA3->cnt;
    }
    {
    u32 v;
    v = 0xA0;
    DMA3->src = (u32)&v;
    DMA3->dst = (u32)gUnk_03000EA0;
    DMA3->cnt = 0x85000100;
    DMA3->cnt;
    }
    gUnk_030002F6 = 0;
    gUnk_0300192C = 0;
    gUnk_03001930 = 0;
    if (gUnk_030002F4 == 0) {
        sub_08006548(gUnk_030002FC[0].x02, gUnk_030002FC[0].x03,
                     gUnk_030002F0->x108[gUnk_030002FC[0].x00 + gUnk_030002FC[0].x04],
                     gUnk_0882B4C4.x4C, 5);
        sub_08006548(gUnk_030002FC[1].x02, gUnk_030002FC[1].x03,
                     gUnk_030002F0->x108[gUnk_030002FC[1].x00 + gUnk_030002FC[1].x04],
                     gUnk_0882B4C4.x4C, 5);
    } else if (gUnk_030002F4 == 1) {
        sub_08006548(gUnk_030002FC[1].x02, gUnk_030002FC[1].x03,
                     gUnk_030002F0->x108[gUnk_030002FC[1].x00 + gUnk_030002FC[1].x04],
                     gUnk_0882B4C4.x4C, 5);
        sub_080375EC(gUnk_03000300, 0);
    } else {
        sub_080375EC(gUnk_03000304, 1);
    }
    DMA3->src = (u32)gUnk_03000EA0;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x84000100;
    DMA3->cnt;
    if (gUnk_03000C28 == 0)
        sub_080372A0();
}
