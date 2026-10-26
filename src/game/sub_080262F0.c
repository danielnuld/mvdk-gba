#include "global.h"

struct A {
    u8 x00, x01, x02, x03;
};

struct B {
    u16 x00;
    u16 x02;
    u8 pad[0x24];
    u16 x28;
};

struct E {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

struct V {
    u8 pad[0x108];
    u16 *x108[8];
};

extern struct A *gUnk_030000E8;
extern struct A *gUnk_030000EC;
extern struct B *gUnk_030000F4;
extern struct E *gUnk_030000F8;
extern struct V *gUnk_030000E4;
extern struct { u8 pad[0x44]; u16 *x44; } gUnk_0886022C;
extern u16 gKeysPressed;

void sub_080064D4(s32 *pos, void *h, u16 *dst, s32 a);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080262F0(void)
{
    s32 pos[2];
    if (gUnk_030000EC->x00 == 0 && gUnk_030000F4->x28 < gUnk_030000F4->x02 - 6) {
        pos[0] = gUnk_030000EC->x03;
        pos[1] = 0xD;
        sub_080064D4(pos, gUnk_030000E4->x108[3], gUnk_0886022C.x44, 5);
        if (gKeysPressed & 1) {
            sub_08071990(0x9F, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_030000EC->x02 = 2;
            gUnk_030000EC->x00 = 1;
            pos[0] = gUnk_030000EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, gUnk_030000E4->x108[3][0], gUnk_030000E4->x108[3][1], gUnk_0886022C.x44, 5, 0);
            sub_080064D4(pos, gUnk_030000E4->x108[gUnk_030000EC->x01 + 4], gUnk_0886022C.x44, 5);
        }
    } else if (gUnk_030000EC->x00 != 0) {
        gUnk_030000EC->x02--;
        if (gUnk_030000F8[gUnk_030000E8->x01].x03 != 0x7C)
            gUnk_030000F8[gUnk_030000E8->x01].x03 += 0x18;
        if (gUnk_030000F8[gUnk_030000E8->x03].x03 != 0x34) {
            gUnk_030000F8[gUnk_030000E8->x03].x03 -= 0x18;
        } else {
            u8 t;
            gUnk_030000EC->x00 = 0;
            gUnk_030000EC->x02 = 2;
            gUnk_030000EC->x01 = 0;
            t = gUnk_030000E8->x01;
            gUnk_030000E8->x01 = gUnk_030000E8->x03;
            gUnk_030000E8->x03 = t;
            pos[0] = gUnk_030000EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, gUnk_030000E4->x108[gUnk_030000EC->x01 + 3][0], gUnk_030000E4->x108[gUnk_030000EC->x01 + 3][1], gUnk_0886022C.x44, 5, 0);
            sub_080064D4(pos, gUnk_030000E4->x108[3], gUnk_0886022C.x44, 5);
        }
        if (gUnk_030000EC->x01 < 2 && gUnk_030000EC->x02 == 0) {
            gUnk_030000EC->x02 = 2;
            pos[0] = gUnk_030000EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, gUnk_030000E4->x108[gUnk_030000EC->x01 + 4][0], gUnk_030000E4->x108[gUnk_030000EC->x01 + 4][1], gUnk_0886022C.x44, 5, 0);
            gUnk_030000EC->x01++;
            sub_080064D4(pos, gUnk_030000E4->x108[gUnk_030000EC->x01 + 4], gUnk_0886022C.x44, 5);
        } else if ((*(u32 *)gUnk_030000EC & 0xFFFF00) == 0x200) {
            gUnk_030000EC->x02 = 2;
            pos[0] = gUnk_030000EC->x03;
            pos[1] = 0xD;
            sub_080065F4(pos, gUnk_030000E4->x108[gUnk_030000EC->x01 + 3][0], gUnk_030000E4->x108[gUnk_030000EC->x01 + 3][1], gUnk_0886022C.x44, 5, 0);
            sub_080064D4(pos, gUnk_030000E4->x108[3], gUnk_0886022C.x44, 5);
        }
    }
}
