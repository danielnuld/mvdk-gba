#include "global.h"

struct Ctx {
    u8 pad0[0x17];
    u8 x17;
    u8 pad18[0x10];
    u16 x28;
};

extern struct Ctx *gUnk_030000F4;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern const u32 gUnk_080798E8[];
extern const u32 gUnk_08079938[];

void sub_08027B9C(void)
{
    if (gUnk_030000F4->x28 == 0x3c) {
        gUnk_030000F4->x17 = 1;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
