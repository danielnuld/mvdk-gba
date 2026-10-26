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
extern u16 gUnk_03000048;
extern struct OamData gUnk_03000EA0[];
extern s16 gUnk_080785E0[][4];
extern s16 gUnk_080785B0[][4];
extern struct Slot *gUnk_08078900;

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

static inline u8 chk(void)
{
    u8 i = gUnk_03000058;
    struct Slot *s = &gUnk_08078900[i];

    if (i <= 2 && (s->x13 & 0x80))
        return 1;
    return 0;
}

void sub_08012680(void)
{
    s16 x, y;

    if (gUnk_0300005D != 0) {
        x = gUnk_080785E0[gUnk_03000058][0];
        y = gUnk_080785E0[gUnk_03000058][2];
    } else {
        x = gUnk_080785B0[gUnk_03000058][0];
        y = gUnk_080785B0[gUnk_03000058][2];
    }
    if (chk()) {
    DMA3_SET(0x085FB7DC, &gUnk_03000EA0[gUnk_03000040], 0x84000002);
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_03000048;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    } else {
    DMA3_SET(0x085FB7DC, &gUnk_03000EA0[gUnk_03000040], 0x84000002);
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_03000048;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    }
}
