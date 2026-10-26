#include "player.h"

struct Cur {
    u8 pad[2];
    u16 x2;
};

struct Row {
    u8 pad[3];
    s8 x3;
    u8 rest[0x20];
};

extern s8 gUnk_0300008B;
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct Cur *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_085E3820[];
extern u8 gUnk_085E3818[];
extern struct Row gUnk_085E3590[];

void sub_0801A69C(void)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;
    struct Cur *c;

    dma[0] = (u32)gUnk_085E3820 + gUnk_0300008B * 0x400;
    dma[1] = gUnk_0300192C + 0x06010000;
    dma[2] = 0x84000100;
    dma[2];
    dma[0] = (u32)gUnk_085E3818;
    c = gUnk_03000094;
    dma[1] = (u32)&gUnk_03000EA0[c->x2];
    dma[2] = 0x84000002;
    dma[2];
    gUnk_03000EA0[c->x2].tileNum += gUnk_03001930;
    gUnk_03000EA0[c->x2].x = gUnk_085E3590[gUnk_0300008B].x3 + 0xAC;
    gUnk_03000EA0[c->x2].y = gUnk_085E3590[gUnk_0300008B].x3 + 0x30;
    gUnk_03000EA0[gUnk_03000094->x2].priority = 2;
    gUnk_03001930 += 0x20;
    gUnk_0300192C += 0x400;
    gUnk_03000094->x2++;
}
