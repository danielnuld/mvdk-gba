/* NONMATCHING: stack slots swapped: ROM has f32 at sp+4 and z (r4) at sp+8, ours the reverse */
#include "global.h"

extern struct OamData gUnk_03000EA0[];
extern s32 gUnk_03000288;
extern u32 gUnk_03000294;
extern u32 gUnk_03000298;
extern u8 gUnk_080769F4[];

void sub_080351E0();
void sub_08035108(u16 *p);
void sub_08034CCC(u32 a, u32 b, u32 c, s32 d, u32 e);
void sub_08031D44(u32 a, u32 b, u32 c, u32 d);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_080320E4(void)
{
    u16 z;
    u16 *zp = &z;
    u32 f32;

    *zp = 0;
    f32 = 0xA0;
    DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
    sub_080351E0();
    switch (gUnk_03000288) {
    case 1:
        sub_08031D44(gUnk_03000294, gUnk_03000298, 0x14, 0);
        break;
    case 3:
    case 4:
    case 5:
        sub_08034CCC((u32)gUnk_080769F4, 0xFFFF8001, 0x14, -1, 2);
        break;
    }
    sub_08035108(zp);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
