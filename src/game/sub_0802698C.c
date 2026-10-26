#include "global.h"

struct Sel {
    u8 pad0[0x17];
    u8 x17;
    u8 x18;
    u8 pad19[0xF];
    u16 x28;
};

extern struct Sel *gUnk_030000F4;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];

void sub_0802698C(void)
{
    if (gUnk_030000F4->x18 != 0) {
        gUnk_030000F4->x18--;
    }
    if (gUnk_030000F4->x28 > 0x3B) {
        gUnk_030000F4->x17 = 0x11;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
