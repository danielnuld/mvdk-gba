#include "player.h"

struct Unk8 {
    s32 x;
    s32 y;
};

struct Slot {
    u8 pad_00[0x13];
    u8 x13;
    u8 pad_14[0x37C - 0x14];
};

extern u8 gUnk_0300005D;
extern u8 gUnk_03000058;
extern u16 gUnk_03000040;
extern u16 gUnk_0300004C;
extern struct OamData gUnk_03000EA0[];
extern struct Unk8 gUnk_08078628[];
extern struct Unk8 gUnk_08078610[];
extern const u8 gUnk_080763CC[];
extern struct Slot *gUnk_08078900;

void *memcpy(void *, const void *, u32);

static inline u8 chk(u8 i)
{
    struct Slot *p = &gUnk_08078900[i];
    if (i <= 2 && (p->x13 & 0x80))
        return 1;
    return 0;
}

void sub_08012798(void)
{
    u8 pal[6];
    s16 x, y;
    u8 r;

    memcpy(pal, gUnk_080763CC, 6);
    if (gUnk_0300005D != 0) {
        x = gUnk_08078628[gUnk_03000058 - 6].x;
        y = gUnk_08078628[gUnk_03000058 - 6].y;
    } else {
        x = gUnk_08078610[gUnk_03000058 - 6].x;
        y = gUnk_08078610[gUnk_03000058 - 6].y;
    }
    r = pal[gUnk_03000058 - 6];
    if (chk(gUnk_03000058)) {
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = 0x085FF26C;
        dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
        dma[2] = 0x84000002;
        dma[2];
    }
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_0300004C;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].paletteNum = r;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    } else {
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = 0x085FF26C;
        dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
        dma[2] = 0x84000002;
        dma[2];
    }
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_0300004C;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].paletteNum = r;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    }
}
