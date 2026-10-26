/* NONMATCHING: 26 lines. volatile CpuFill tmp z0 fixed the zero sharing. Left: ROM computes &t (sp+8) before &z (sp+0xc, sb); and in the sub_08034CCC call the ROM stores the stack arg 0x10 before loading 0xFFFF8001 into r1 (looks like combine folded the constant into the r1 move; ours keeps the precomputed pseudo). Prototype/global types do not change it. */
#include "global.h"

struct H {
    u16 v;
};
struct Dma {
    u32 src;
    u32 dst;
    u32 cnt;
};
#define DMA3 ((volatile struct Dma *)0x040000D4)

extern u32 gUnk_03000EA0[];
extern u32 gUnk_03000308;
extern u8 gUnk_08B2AD88[];
extern u8 gUnk_080A86EC[];
void CpuSet(void *, void *, u32);
void sub_08071EE4(void);
void sub_08034898(s32);
void sub_080348C8(void *, u32, u32, u32);
void sub_08033EA0(void *);
void sub_08033EE0(void);
void sub_080351E0(u32);
void sub_08034CCC(u32, u32, u32, u32, u32);
void sub_08035108(u16 *);
void sub_08037B04(void);

void sub_08037A04(u32 a)
{
    volatile u16 z0;
    u16 z;
    *(volatile u16 *)0x04000000 = 0x80;
    *(volatile u16 *)0x04000208 = 0;
    sub_08071EE4();
    sub_08034898(-1);
    sub_080348C8(gUnk_08B2AD88, 0, 0, 0);
    sub_08033EA0(sub_08037B04);
    z0 = 0;
    CpuSet((void *)&z0, (void *)0x05000000, 0x01000100);
    CpuSet(gUnk_080A86EC, (void *)0x05000200, 3);
    gUnk_03000308 = a;
    z = 0;
    {
        volatile u32 t = 0xA0;
        DMA3->src = (u32)&t;
        DMA3->dst = (u32)gUnk_03000EA0;
        DMA3->cnt = 0x85000100;
        sub_080351E0(DMA3->cnt);
    }
    sub_08034CCC(gUnk_03000308, 0xFFFF8001, 0x30, -1, 0x10);
    sub_08035108(&z);
    DMA3->src = (u32)gUnk_03000EA0;
    DMA3->dst = 0x07000000;
    DMA3->cnt = 0x84000100;
    DMA3->cnt;
    *(volatile u16 *)0x04000200 = 0;
    *(volatile u16 *)0x04000004 = 8;
    *(volatile u16 *)0x04000000 = 0x1140;
    *(volatile u16 *)0x04000050 = 0;
    *(volatile u16 *)0x04000052 = 0;
    *(volatile u16 *)0x04000054 = 0;
    for (;;)
        sub_08033EE0();
}
