/* NONMATCHING: table base: ROM adds #4 to the table pointer in place for y ((t+4)+i*8, ldrh [r0]) and shares one volatile-like g58 load between buf[] and the slot test with no copy; ours folds y to [r0,#4] and copies i. Structure, DMA/OAM sequences and the two-branch layout match */
#include "player.h"

struct Unk8 {
    s16 x;
    s16 pad;
    s16 y;
    s16 pad2;
};

struct Slot {
    u8 pad_00[0x13];
    u8 x13;
    u8 pad_14[0x37C - 0x14];
};

extern u8 gUnk_0300005D;
extern volatile u8 gUnk_03000058;
extern u16 gUnk_03000040;
extern u16 gUnk_03000042;
extern u16 gUnk_03000044;
extern struct OamData gUnk_03000EA0[];
extern struct Unk8 gUnk_080785E0[];
extern struct Unk8 gUnk_080785B0[];
extern const u8 gUnk_080763CC[];
extern struct Slot *gUnk_08078900;

void *memcpy(void *, const void *, u32);

static inline u8 chk(u8 i)
{
    struct Slot *s = &gUnk_08078900[i];

    if (i <= 2 && (s->x13 & 0x80))
        return 1;
    return 0;
}

#define SPRITE(src, tile, ye)                                             {                                                                             volatile u32 *dma = (volatile u32 *)0x040000D4;                           dma[0] = (src);                                                           dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];                              dma[2] = 0x84000002;                                                      dma[2];                                                               }                                                                         gUnk_03000EA0[gUnk_03000040].tileNum += (tile);                           gUnk_03000EA0[gUnk_03000040].objMode = 1;                                 gUnk_03000EA0[gUnk_03000040].x = x - 8;                                      gUnk_03000EA0[gUnk_03000040].y = (ye);                           gUnk_03000EA0[gUnk_03000040].paletteNum = pal;                            gUnk_03000EA0[gUnk_03000040].priority = 2;                                gUnk_03000040++;

void sub_080129C0(void)
{
    u8 buf[8];
    struct Unk8 *t;
    s16 x;
    u16 yb;
    u8 pal;
    u8 i;
    struct Unk8 *p;

    memcpy(buf, gUnk_080763CC, 6);
    if (gUnk_0300005D != 0) {
        t = gUnk_080785E0;
        i = gUnk_03000058;
        x = t[i].x;
        yb = t[i].y;
    } else {
        t = gUnk_080785B0;
        i = gUnk_03000058;
        x = t[i].x;
        yb = t[i].y;
    }
    i = gUnk_03000058;
    pal = buf[i];
    if (chk(i)) {
        SPRITE(0x0860C33C, gUnk_03000042, yb - 8)
        SPRITE(0x0860A4AC, gUnk_03000044, yb + 0x38)
    } else {
        SPRITE(0x08602F8C, gUnk_03000042, yb - 8)
        SPRITE(0x086010FC, gUnk_03000044, yb + 0x38)
    }
}
