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

extern struct OamData gUnk_03000EA0[];

void sub_080281C8(struct AnimState *a, u32 x, u32 y, u16 *idx, s32 flag)
{
    struct OamData *o = &gUnk_03000EA0[*idx];
    if (a->xD != 0) {
        s32 i;
        for (i = 0; i < a->def->x0;) {
            DMA3_SET(a->def->x10, o, 0x84000002);
            o->y = y;
            o->x = x;
            o->tileNum = i * a->def->x4 + a->x6;
            if (a->xC != 0)
                o->paletteNum = a->xC - 1;
            if (flag != 0)
                o->objMode = 1;
            o->priority = a->x10;
            i++;
            x += a->def->x8;
            o++;
            (*idx)++;
        }
    } else {
        DMA3_SET(a->def->x10, o, 0x84000002);
        o->y = y;
        o->x = x;
        o->tileNum = a->x6;
        if (a->xC != 0)
            o->paletteNum = a->xC - 1;
        if (flag != 0)
            o->objMode = 1;
        o->priority = a->x10;
        (*idx)++;
    }
}
