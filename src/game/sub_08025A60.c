#include "global.h"

struct W {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
    u8 pad[0x0F];
    u8 x17, x18;
    u8 pad2[0x0F];
    u16 x28;
};

struct V {
    u8 pad[0x124];
    u16 *x124;
};

extern struct W *gUnk_030000F0;
extern struct W *gUnk_030000F4;
extern struct V *gUnk_030000E4;
extern struct { u8 pad[0x44]; u16 *x44; } gUnk_0886022C;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_08025A60(void)
{
    s32 pos[2];
    pos[0] = 8;
    pos[1] = 4;
    sub_080065F4(pos, gUnk_030000E4->x124[0], gUnk_030000E4->x124[1], gUnk_0886022C.x44, 5, 0);
    gUnk_030000F0->x01 = 1;
    if (gUnk_030000F4->x28 != 0) {
        gUnk_030000F4->x17 = 8;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
        sub_0807204C(0x2A, 0x80, 1);
    }
}
