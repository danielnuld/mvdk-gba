#include "global.h"

struct Unk0D20 {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
    u16 x10;
    u16 x12;
};

extern struct Unk0D20 gUnk_03000D20;
void sub_0802BFC0(void *arg, void (*fn)(), s32 line);
void sub_0802C1C0();

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

void sub_0802C144(s32 a)
{
    struct Unk0D20 *g = &gUnk_03000D20;

    if (g->x10 != 0x400 && g->x00 != 0 && g->x04 != 0) {
        DMA3_SET(g->x00, 0x05000000, 0x80000100);
        DMA3_SET(g->x04, 0x05000200, 0x84000080);
        a = g->x10 - a;
        if (a <= 0x9F) {
            if (a < 0)
                a = 0;
            sub_0802BFC0(g, sub_0802C1C0, a);
        }
    }
}
