/* NONMATCHING: only the frame layout differs: ROM has f32@sp+4, z@sp+8, t@sp+0xC; a u16 z[1] array gives the ROM's &z-in-r8 code but puts z above t (0x10); plain u16 z goes to sp+4. Declaration and statement order do not change the slot order (tried all permutations; z[2], struct z, f32[1], u32 t[2] too). */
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
    struct S2 t;
    u16 z[1];
    u32 f32;
    s32 i;
    s32 y;

    t = gUnk_08076994;
    z[0] = 0;
    f32 = 0xA0;
    DMA3_SET(&f32, gUnk_03000EA0, 0x85000100);
    sub_080351E0();
    if (gUnk_030001C8 == 0) {
        for (i = 0, y = 0x14; i < 2; i++, y += 0x14)
            sub_08034CCC(t.v[i], 0x14, y, -1, i == gUnk_030001C9 ? 2 : 3);
        sub_08034CCC((u32)gUnk_0807699C, 0xFFFF8001, 0x68, -1, i == gUnk_030001C9 ? 2 : 3);
    } else {
        for (i = gUnk_030001CA, y = 0x14; gUnk_0807CA9C[i].x0 != 0 && i < gUnk_030001CA + 6; i++, y += 0x14)
            sub_08034CCC(gUnk_0807CA9C[i].x0, 0x14, y, -1, i == gUnk_030001C9 ? 2 : 3);
    }
    sub_08035108(z);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
