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
    void *x124;
    u8 pad2[0x18];
    void *x140;
};

extern struct W *gUnk_030000EC;
extern struct W *gUnk_030000F4;
extern struct V *gUnk_030000E4;
extern struct { u8 pad[0x44]; u16 *x44; } gUnk_0886022C;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u32 gUnk_080798E8[], gUnk_08079938[];

void sub_080064D4(s32 *pos, void *h, u16 *dst, s32 a);

void sub_080259C4(void)
{
    s32 pos[2];
    pos[0] = gUnk_030000EC->x03;
    pos[1] = 0xD;
    sub_080064D4(pos, gUnk_030000E4->x140, gUnk_0886022C.x44, 5);
    pos[0] = 8;
    pos[1] = 4;
    sub_080064D4(pos, gUnk_030000E4->x124, gUnk_0886022C.x44, 5);
    if (gUnk_030000F4->x28 > 0x77) {
        gUnk_030000F4->x17 = 7;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
