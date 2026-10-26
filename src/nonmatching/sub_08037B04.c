/* NONMATCHING: &z kept in r6 (callee-saved) in ROM; ours rematerializes sp+offset and swaps z/v stack slots */
#include "global.h"

struct Dma {
    u32 src;
    u32 dst;
    u32 cnt;
};
#define DMA3 ((volatile struct Dma *)0x040000D4)

extern u32 gUnk_03000EA0[];
extern u32 gUnk_03000308;
void sub_080351E0(u32);
void sub_08034CCC(u32, u32, u32, u32, u32);
void sub_08035108(u16 *);

void sub_08037B04(void)
{
    u16 z = 0;
    u32 v = 0xA0;
    DMA3->src = (u32)&v;
    DMA3->dst = (u32)gUnk_03000EA0;
    DMA3->cnt = 0x85000100;
    sub_080351E0(DMA3->cnt);
    sub_08034CCC(gUnk_03000308, 0xFFFF8001, 0x30, -1, 0x10);
    sub_08035108(&z);
    DMA3->src = (u32)gUnk_03000EA0;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x84000100;
    DMA3->cnt;
}
