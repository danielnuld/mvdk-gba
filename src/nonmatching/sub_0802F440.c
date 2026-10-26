/* NONMATCHING: ROM keeps &z in r4 (later r8) and pushes r8; z/f32 stack slots swapped in ours */
#include "player.h"

struct S2 {
    u32 v[2];
};

struct Pair {
    u32 x0;
    u32 x4;
};

extern struct S2 gUnk_08076994;
extern u8 gUnk_0807699C[];
extern struct Pair gUnk_0807CA9C[];
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_030001C8;
extern u8 gUnk_030001C9;
extern u8 gUnk_030001CA;

void sub_080351E0();
void sub_08035108(u16 *p);
void sub_08034CCC(u32 a, u32 b, u32 c, s32 d, u32 e);

#define DMA3_SET(src, dst, ctrl)                            \
    {                                                       \
        volatile u32 *dma = (volatile u32 *)0x040000D4;     \
        dma[0] = (u32)(src);                                \
        dma[1] = (u32)(dst);                                \
        dma[2] = (ctrl);                                    \
        dma[2];                                             \
    }

void sub_0802F440(void)
{
    struct S2 t = gUnk_08076994;
    u16 z = 0;
    u32 f32 = 0xA0;
    s32 i;
    s32 y;

    DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
    sub_080351E0();
    if (gUnk_030001C8 == 0) {
        y = 0x14;
        for (i = 0; i < 2; i++) {
            sub_08034CCC(t.v[i], 0x14, y, -1, i == gUnk_030001C9 ? 2 : 3);
            y += 0x14;
        }
        sub_08034CCC((u32)gUnk_0807699C, 0xFFFF8001, 0x68, -1, i == gUnk_030001C9 ? 2 : 3);
    } else {
        y = 0x14;
        for (i = gUnk_030001CA; gUnk_0807CA9C[i].x0 != 0 && i < gUnk_030001CA + 6; i++) {
            sub_08034CCC(gUnk_0807CA9C[i].x0, 0x14, y, -1, i == gUnk_030001C9 ? 2 : 3);
            y += 0x14;
        }
    }
    sub_08035108(&z);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
