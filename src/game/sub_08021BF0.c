#include "global.h"

struct Ctx {
    u8 x00;
    u8 state;
    u8 pad02[0x12];
    u16 timer;
    u8 x16;
    u8 x17;
};

extern struct Ctx *gUnk_030000D4;
extern u32 gUnk_030000DC;
extern u32 gUnk_030000E0;
extern u32 gUnk_08079878[];
extern u32 gUnk_080798B0[];

void sub_08021BF0(void)
{
    if (gUnk_030000D4->timer == 0x3C) {
        gUnk_030000D4->state = 2;
        gUnk_030000DC = gUnk_08079878[gUnk_030000D4->state];
        gUnk_030000E0 = gUnk_080798B0[gUnk_030000D4->state];
        gUnk_030000D4->timer = 0;
    }
}
