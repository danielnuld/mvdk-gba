#include "menu0802.h"

struct Row {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

extern struct Row gUnk_0811C010[];
extern struct Row gUnk_0811F5F4[];

void sub_08020F20(void)
{
    if (gUnk_030000D4->x14 != 0) {
        gUnk_030000D4->state = 0xc;
        gUnk_030000DC = gUnk_08079878[gUnk_030000D4->state];
        gUnk_030000E0 = gUnk_080798B0[gUnk_030000D4->state];
        if ((u8)(gUnk_030000D8[gUnk_030000D0->x1].kind - 1) <= 1 || gUnk_030000D8[gUnk_030000D0->x1].kind == 4 || gUnk_030000D8[gUnk_030000D0->x1].kind == 5)
            gUnk_030000D0->x9 = gUnk_0811C010[gUnk_030000D0->x3].x1;
        else if (gUnk_030000D8[gUnk_030000D0->x1].kind == 3)
            gUnk_030000D0->x9 = gUnk_0811F5F4[gUnk_030000D0->x3].x1;
        if (gUnk_030000D8[gUnk_030000D0->x1].kind == 1 || gUnk_030000D8[gUnk_030000D0->x1].kind == 3) {
            gUnk_030000D4->x10 = 0x50;
            gUnk_030000D4->x12 = 0x50;
        } else if (gUnk_030000D8[gUnk_030000D0->x1].kind == 2) {
            gUnk_030000D4->x10 = 0x5f;
            gUnk_030000D4->x12 = 0x32;
        } else if (gUnk_030000D8[gUnk_030000D0->x1].kind == 4) {
            gUnk_030000D4->x10 = 0x8c;
            gUnk_030000D4->x12 = 0x32;
        } else if (gUnk_030000D8[gUnk_030000D0->x1].kind == 5) {
            gUnk_030000D4->x10 = 0xdc;
            gUnk_030000D4->x12 = 0x32;
        }
        gUnk_030000D4->x14 = 0;
    }
}
