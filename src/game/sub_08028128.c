#include "player.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[0x22];
};

struct AnimDef {
    u16 x0;
    u16 x2;
    u16 x4;
    u16 x6;
    u8 x8;
    u8 pad9[3];
    struct AnimFrame *frames;
    u32 *x10;
    u32 *x14;
};

struct AnimState {
    struct AnimDef *def;
    u16 x4;
    u16 x6;
    u16 x8;
    u16 xA;
    u8 xC;
    u8 xD;
    u16 xE;
    u8 x10;
};

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_08028128(struct AnimState *a)
{
    if (a->xD == 0) {
        DMA3_SET(a->def->x14 + a->def->frames[*(s16 *)&a->xA].x0 * a->def->x6, 0x06010000 + a->x4, 0x84000000 | (a->def->x2 >> 2));
    } else {
        s32 i;
        for (i = 0; i < a->def->x0; i++) {
            DMA3_SET(a->def->x14 + a->def->frames[i].x0 * a->def->x6, (u32)&((u8 *)a->x4)[a->def->x2 * i + 0x06010000], 0x84000000 | (a->def->x2 >> 2));
        }
    }
}
