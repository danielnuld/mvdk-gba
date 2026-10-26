#include "global.h"

struct Sel {
    u8 pad0[0x17];
    u8 x17;
    u8 pad18[0x10];
    u16 x28;
};

extern struct Sel *gUnk_030000F4;
extern u8 *gUnk_030000E8;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];

void sub_080268E0(void)
{
    if (gUnk_030000E8[4] != 0 && gUnk_030000E8[5] != 0) {
        if (gUnk_030000E8[6] == 0) {
            gUnk_030000E8[5]--;
            gUnk_030000E8[6] = 1;
        } else {
            gUnk_030000E8[6]--;
        }
    }
    if (gUnk_030000F4->x28 == 8) {
        gUnk_030000E8[7] = 0;
    }
    if (gUnk_030000F4->x28 > 8) {
        if (gUnk_030000E8[6] == 0) {
            gUnk_030000E8[4]--;
            gUnk_030000E8[6] = 1;
        } else {
            gUnk_030000E8[6]--;
        }
    }
    if (gUnk_030000F4->x28 > 0xF) {
        gUnk_030000F4->x17 = 0xF;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
