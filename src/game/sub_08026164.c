#include "global.h"

struct A {
    u8 x00, x01, x02, x03;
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

struct V {
    u8 pad[0x114];
    void *x114;
    u8 pad2[0x28];
    u16 *x140;
};

extern struct C *gUnk_030000E8;
extern struct A *gUnk_030000EC;
extern struct A *gUnk_030000F0;
extern struct B *gUnk_030000F4;
extern struct E *gUnk_030000F8;
extern struct V *gUnk_030000E4;
extern struct { u8 pad[0x44]; u16 *x44; } gUnk_0886022C;
extern s16 gUnk_03000C0C;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_080064D4(s32 *pos, void *h, u16 *dst, s32 a);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);

void sub_08026164(void)
{
    if (gUnk_03000C0C <= 0x7F) {
        gUnk_03000C0C += 2;
        return;
    }
    if (gUnk_030000F0->x02 == 0) {
        if (gUnk_030000F8[gUnk_030000E8->x02].x03 != 0x34)
            gUnk_030000F8[gUnk_030000E8->x02].x03--;
        if (gUnk_030000F8[gUnk_030000E8->x03].x03 != 0x7C)
            gUnk_030000F8[gUnk_030000E8->x03].x03--;
    } else if (gUnk_030000F0->x02 == 2) {
        if (gUnk_030000F8[gUnk_030000E8->x02].x03 != 0x7C)
            gUnk_030000F8[gUnk_030000E8->x02].x03++;
        if (gUnk_030000F8[gUnk_030000E8->x01].x03 != 0x34)
            gUnk_030000F8[gUnk_030000E8->x01].x03++;
    } else if (gUnk_030000F0->x02 == 1) {
        if (gUnk_030000F8[gUnk_030000E8->x01].x03 != 0x34)
            gUnk_030000F8[gUnk_030000E8->x01].x03++;
        if (gUnk_030000F8[gUnk_030000E8->x03].x03 != 0x7C)
            gUnk_030000F8[gUnk_030000E8->x03].x03--;
    }
    if (gUnk_030000F4->x28 > 0x63) {
        s32 pos[2];
        pos[0] = gUnk_030000EC->x03;
        pos[1] = 0xD;
        sub_080065F4(pos, gUnk_030000E4->x140[0], gUnk_030000E4->x140[1], gUnk_0886022C.x44, 5, 0);
        gUnk_030000EC->x03 = 0xA;
        pos[0] = gUnk_030000EC->x03;
        sub_080064D4(pos, gUnk_030000E4->x114, gUnk_0886022C.x44, 5);
        gUnk_030000E8->x09 = 0;
        gUnk_030000E8->x0B = 5;
        gUnk_030000F0->x02 = 3;
        gUnk_030000F4->x17 = 0xB;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
