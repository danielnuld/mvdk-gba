/* NONMATCHING: stack slot order of z/v and &z kept in a callee-saved register (r5), buf in r6 */
#include "global.h"

extern u8 gUnk_03000EA0[];
extern u8 *gUnk_0300029C;

void sub_080351E0(u32);
u32 sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);
void sub_08035108(void *);

void sub_08032708(void)
{
    u16 z = 0;
    u32 v = 0xA0;
    volatile u32 *dma = (volatile u32 *)0x040000D4;
    u8 *buf = gUnk_03000EA0;

    dma[0] = (u32)&v;
    dma[1] = (u32)buf;
    dma[2] = 0x85000100;
    sub_080351E0(dma[2]);
    if (*(u32 ***)(gUnk_0300029C + 0x1008) != 0) {
        sub_08034CCC(**(u32 ***)(gUnk_0300029C + 0x1008), 0xFFFF8001, 0xFFFF8001, -1, 0x10);
    }
    sub_08035108(&z);
    dma[0] = (u32)buf;
    dma[1] = 0x07000000;
    dma[2] = 0x84000100;
    dma[2];
}
