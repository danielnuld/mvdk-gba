#include "player.h"

struct Unk03000B90 {
    u8 pad_00[0x10];
    s16 x10;
    s16 x12;
};

struct Unk03000398 {
    s32 x00;
    s32 x04;
    u8 x08;
    u8 x09;
    u8 x0A;
    u8 x0B;
};

struct Unk080B6C30 {
    u8 pad[8];
};

extern struct Unk080B6C30 *gUnk_030003A4;
extern struct Unk03000B90 gUnk_03000B90;
extern struct Unk080B6C30 gUnk_080B6C30[][6];
extern u8 gUnk_030003B8;
extern u8 gUnk_030003B9;
extern struct Unk03000398 gUnk_03000398;
extern struct Player *gUnk_030019AC;
extern s16 gUnk_030003A8;

void sub_0804FB18(void)
{
    gUnk_030003A4 = &gUnk_080B6C30[gUnk_03000B90.x12][gUnk_03000B90.x10];
    gUnk_030003B8 = 0;
    gUnk_030003B9 = 1;
    gUnk_03000398.x08 = 1;
    gUnk_03000398.x09 = 0;
    gUnk_03000398.x0A = 0;
    gUnk_03000398.x0B = 0;
    if (gUnk_030019AC->x40 == 0)
        gUnk_03000398.x00 = gUnk_030019AC->x + 0xC00;
    else
        gUnk_03000398.x00 = gUnk_030019AC->x + 0x400;
    gUnk_03000398.x04 = gUnk_030019AC->y;
    gUnk_030003A8 = -1;
}
