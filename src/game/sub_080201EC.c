#include "player.h"
#include "menu0802.h"

struct Row {
    u8 x0;
    u8 pad[0x23];
};

extern struct OamData gUnk_03000EA0[];
extern struct Row gUnk_082B34B4[];
extern u8 gUnk_082B354C[];
extern u8 gUnk_082B3544[];
extern struct Row gUnk_082B55E4[];
extern u8 gUnk_082B567C[];
extern u8 gUnk_082B5674[];

#define DMA3_SET(src, dst, ctrl) { \
    volatile u32 *dma = (volatile u32 *)0x040000D4; \
    dma[0] = (u32)(src); \
    dma[1] = (u32)(dst); \
    dma[2] = (ctrl); \
    dma[2]; \
}

#define SPRITE(oxe, oye, idx, tbl, srcA, srcB, pal) { \
    *ox = (oxe); \
    *oy = (oye); \
    DMA3_SET((srcA) + (tbl[idx].x0 << 10), 0x06010000 + *vram, 0x84000100); \
    DMA3_SET(srcB, &gUnk_03000EA0[*oam], 0x84000002); \
    gUnk_03000EA0[*oam].x = *ox; \
    *(u8 *)&gUnk_03000EA0[*oam] = *oy; \
    gUnk_03000EA0[*oam].tileNum += *tile; \
    gUnk_03000EA0[*oam].priority = 1; \
    gUnk_03000EA0[*oam].paletteNum = (pal); \
    (*oam)++; \
    *vram += 0x400; \
    *tile += 0x20; \
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200); \
}

#define SPRITE_A(k) \
    SPRITE(gUnk_030000D8[k].x1 + 0xf, gUnk_030000D4->x3 - 0x10, gUnk_030000D0->x4, gUnk_082B34B4, \
           gUnk_082B354C, gUnk_082B3544, gUnk_030000D8[k].x6)

#define SPRITE_B(k) \
    SPRITE(gUnk_030000D8[k].x2, gUnk_030000D4->timer - 0xa, gUnk_030000D0->x5, gUnk_082B55E4, \
           gUnk_082B567C, gUnk_082B5674, gUnk_030000D8[k].x6)

void sub_080201EC(u16 *oam, u16 *tile, u16 *vram, s32 *ox, s32 *oy)
{
    if (gUnk_030000D0->x8 != 0) {
        if (gUnk_030000D0->x1 == 0)
            SPRITE_A(0)
        if (gUnk_030000D0->x1 == 1)
            SPRITE_A(1)
        if (gUnk_030000D0->x1 == 2)
            SPRITE_A(2)
    }
    if (gUnk_030000D0->x7 != 0) {
        if (gUnk_030000D0->x1 == 0)
            SPRITE_B(0)
        if (gUnk_030000D0->x1 == 1)
            SPRITE_B(1)
        if (gUnk_030000D0->x1 == 2)
            SPRITE_B(2)
    }
}
