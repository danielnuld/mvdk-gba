/* NONMATCHING: duplicated bodies in both arms of an unused slot test keep the ROM dead movs r0,#1/#0; left: ROM reloads gUnk_03000058 for the test and orders the table loads differently (registers/order only) */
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
extern struct Unk8 gUnk_080785E0[];
extern struct Unk8 gUnk_080785B0[];
extern struct Slot *gUnk_08078900;

static inline u8 chk(u8 i)
{
    if (i <= 2 && (gUnk_08078900[i].x13 & 0x80))
        return 1;
    return 0;
}

void sub_08012680(void)
{
    struct Unk8 *t;
    s16 x, y;

    if (gUnk_0300005D != 0)
        t = gUnk_080785E0;
    else
        t = gUnk_080785B0;
    x = t[gUnk_03000058].x;
    y = t[gUnk_03000058].y;
    if (chk(gUnk_03000058)) {
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = 0x085FB7DC;
        dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
        dma[2] = 0x84000002;
        dma[2];
    }
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_03000048;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    } else {
    {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = 0x085FB7DC;
        dma[1] = (u32)&gUnk_03000EA0[gUnk_03000040];
        dma[2] = 0x84000002;
        dma[2];
    }
    gUnk_03000EA0[gUnk_03000040].tileNum += gUnk_03000048;
    gUnk_03000EA0[gUnk_03000040].objMode = 1;
    gUnk_03000EA0[gUnk_03000040].x = x - 8;
    gUnk_03000EA0[gUnk_03000040].y = y - 8;
    gUnk_03000EA0[gUnk_03000040].priority = 2;
    gUnk_03000040++;
    }
}
