/* NONMATCHING: 2 lines: ROM computes &z (add r5, sp, #8) before the 0 (movs r0, #0); ours the other way round.
 * Stack order needs z as an array (u16 z[1]; a scalar z or a u16 *zp = &z puts z at sp+4) and dma assigned after
 * v = 0xA0 (else its pool load is hoisted to the top). Tried: z[0] = 0, z declared first, s16 z, z[2], a zp
 * pointer (22 lines), struct/u8/u32 z. */
#include "global.h"

extern u8 gUnk_03000EA0[];
extern u8 *gUnk_0300029C;

void sub_080351E0(u32);
u32 sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);
void sub_08035108(void *);

void sub_08032708(void)
{
    u32 v;
    u16 z[1];
    volatile u32 *dma;

    *z = 0;
    v = 0xA0;
    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)&v;
    dma[1] = (u32)gUnk_03000EA0;
    dma[2] = 0x85000100;
    sub_080351E0(dma[2]);
    if (*(u32 ***)(gUnk_0300029C + 0x1008) != 0) {
        sub_08034CCC(**(u32 ***)(gUnk_0300029C + 0x1008), 0xFFFF8001, 0xFFFF8001, -1, 0x10);
    }
    sub_08035108(z);
    dma[0] = (u32)gUnk_03000EA0;
    dma[1] = 0x07000000;
    dma[2] = 0x84000100;
    dma[2];
}
