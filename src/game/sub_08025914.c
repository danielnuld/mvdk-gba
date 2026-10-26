#include "global.h"

struct W {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
    u8 pad[0x0F];
    u8 x17, x18;
    u8 pad2[0x0F];
    u16 x28;
};

extern struct W *gUnk_030000E8;
extern struct W *gUnk_030000F4;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_08025914(void)
{
    if (gUnk_030000E8->x04 < 3) {
        if (gUnk_030000E8->x06 == 0) {
            gUnk_030000E8->x04++;
            gUnk_030000E8->x06 = 1;
        } else {
            gUnk_030000E8->x06--;
        }
    }
    if (gUnk_030000F4->x28 == 8)
        gUnk_030000E8->x07 = 1;
    if (gUnk_030000F4->x28 > 8) {
        if (gUnk_030000E8->x05 < 3) {
            if (gUnk_030000E8->x06 == 0) {
                gUnk_030000E8->x05++;
                gUnk_030000E8->x06 = 1;
            } else {
                gUnk_030000E8->x06--;
            }
        }
    }
    if (gUnk_030000F4->x28 == 0x10) {
        gUnk_030000E8->x06 = 1;
        gUnk_030000F4->x17 = 6;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
