#include "global.h"

struct Sel {
    u8 pad0[0x17];
    u8 x17;
    u8 pad18[0xC];
    u16 x24;
    u16 x26;
    u16 x28;
};

struct Rec {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

struct Frame {
    u8 x0;
    u8 pad[7];
};

extern struct Sel *gUnk_030000F4;
extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];
extern struct Rec gUnk_0811C010[];
extern struct Rec gUnk_0811F5F4[];

void sub_080269E4(void)
{
    if (gUnk_030000F4->x28 != 0) {
        gUnk_030000F4->x17 = 0x12;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        {
            if ((u8)(gUnk_030000F8[gUnk_030000E8[2]].x0 - 1) < 2 || gUnk_030000F8[gUnk_030000E8[2]].x0 == 4 || gUnk_030000F8[gUnk_030000E8[2]].x0 == 5) {
                gUnk_030000E8[0xB] = gUnk_0811C010[gUnk_030000E8[0xA]].x1;
            } else if (gUnk_030000F8[gUnk_030000E8[2]].x0 == 3) {
                gUnk_030000E8[0xB] = gUnk_0811F5F4[gUnk_030000E8[0xA]].x1;
            }
        }
        {
            u8 k = gUnk_030000F8[gUnk_030000E8[2]].x0;
            if (k == 1 || k == 3) {
                gUnk_030000F4->x24 = 0x50;
                gUnk_030000F4->x26 = 0x50;
            } else if (k == 2) {
                gUnk_030000F4->x24 = 0x5F;
                gUnk_030000F4->x26 = 0x32;
            } else if (k == 4) {
                gUnk_030000F4->x24 = 0x8C;
                gUnk_030000F4->x26 = 0x32;
            } else if (k == 5) {
                gUnk_030000F4->x24 = 0xDC;
                gUnk_030000F4->x26 = 0x32;
            }
        }
        gUnk_030000F4->x28 = 0;
    }
}
