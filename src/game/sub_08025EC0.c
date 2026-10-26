#include "global.h"

struct A {
    u8 x00, x01, x02;
};

struct B {
    u16 x00;
    u8 x02, x03;
    u8 x04[0x12];
    u8 x16, x17;
};

extern struct A *gUnk_030000F0;
extern struct B *gUnk_030000F4;
extern s16 gUnk_03000C04, gUnk_03000C0C;

void sub_08025EC0(void)
{
    if (gUnk_030000F0->x01 == 0) {
        u8 t = gUnk_030000F4->x04[gUnk_030000F4->x16];
        if (t == 0 || t == 3)
            gUnk_03000C04 = 0x48;
        else if (t == 1 || t == 4)
            gUnk_03000C04 = 0;
        else if (t == 2 || t == 5)
            gUnk_03000C04 = -0x46;
        gUnk_030000F0->x01 = 1;
    } else if (gUnk_030000F0->x01 == 1) {
        if (gUnk_030000F4->x04[gUnk_030000F4->x16] > 2) {
            if (gUnk_03000C0C > 0x50)
                gUnk_03000C0C -= 2;
            else
                gUnk_030000F0->x01 = 2;
        } else {
            if (gUnk_03000C0C > 0x2A)
                gUnk_03000C0C -= 2;
            else
                gUnk_030000F0->x01 = 2;
        }
    } else if (gUnk_030000F0->x01 == 2) {
        if (gUnk_03000C0C <= 0x7F) {
            gUnk_03000C0C += 2;
        } else {
            if (gUnk_030000F4->x16 <= 8)
                gUnk_030000F4->x16++;
            gUnk_030000F0->x01 = 0;
        }
    }
}
