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
extern u8 gUnk_03000058;
extern u16 gUnk_03000040;
extern u16 gUnk_03000042;
extern u16 gUnk_03000044;
extern struct OamData gUnk_03000EA0[];
extern s16 gUnk_080785E0[][4];
extern s16 gUnk_080785B0[][4];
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
    s16 x;
    u16 yb;
    u8 pal;

    memcpy(buf, gUnk_080763CC, 6);
    if (gUnk_0300005D != 0) {
        x = gUnk_080785E0[gUnk_03000058][0];
        yb = gUnk_080785E0[gUnk_03000058][2];
    } else {
        x = gUnk_080785B0[gUnk_03000058][0];
        yb = gUnk_080785B0[gUnk_03000058][2];
    }
    pal = buf[gUnk_03000058];
    if (chk(gUnk_03000058)) {
        SPRITE(0x0860C33C, gUnk_03000042, yb - 8)
        SPRITE(0x0860A4AC, gUnk_03000044, yb + 0x38)
    } else {
        SPRITE(0x08602F8C, gUnk_03000042, yb - 8)
        SPRITE(0x086010FC, gUnk_03000044, yb + 0x38)
    }
}
