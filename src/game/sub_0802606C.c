#include "global.h"

struct A {
    u8 x00, x01, x02;
};

struct C {
    u8 x00, x01, x02, x03, x04, x05, x06, x07, x08, x09, x0A, x0B;
};

struct B {
    u8 pad[0x17];
    u8 x17;
    u8 pad2[0x10];
    u16 x28;
};

struct E {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

extern struct C *gUnk_030000E8;
extern struct A *gUnk_030000F0;
extern struct B *gUnk_030000F4;
extern struct E *gUnk_030000F8;
extern s16 gUnk_03000C0C;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_0802606C(void)
{
    if (gUnk_03000C0C > 0x2A) {
        gUnk_03000C0C -= 2;
        return;
    }
    if (gUnk_03000C0C > 0xA)
        gUnk_03000C0C -= 2;
    if (gUnk_030000E8->x09 < 4) {
        if (gUnk_030000E8->x0B == 0) {
            gUnk_030000E8->x09++;
            gUnk_030000E8->x0B = 5;
        } else {
            gUnk_030000E8->x0B--;
        }
    }
    if (gUnk_030000F4->x28 > 0x1D) {
        gUnk_030000F4->x17 = 0xA;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        if (gUnk_030000F0->x02 == 0) {
            gUnk_030000F8[gUnk_030000E8->x01].x05 = 0;
            gUnk_030000E8->x01 = gUnk_030000E8->x02;
        } else if (gUnk_030000F0->x02 == 2) {
            gUnk_030000F8[gUnk_030000E8->x03].x05 = 0;
            gUnk_030000E8->x03 = gUnk_030000E8->x02;
        } else if (gUnk_030000F0->x02 == 1) {
            gUnk_030000F8[gUnk_030000E8->x02].x05 = 0;
        }
        gUnk_030000F4->x28 = 0;
    }
}
