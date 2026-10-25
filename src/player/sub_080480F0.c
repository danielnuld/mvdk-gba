#include "player.h"

struct Action {
    u8 x00;
    u8 pad_01[0x6];
    u8 x07;
    u8 pad_08[0x4];
    s16 x0C;
    u8 pad_0E[0xE];
    u32 x1C;
    u8 pad_20[0x8];
};

extern u8 gUnk_030019A4;
extern u8 gUnk_030019F4;

u8 sub_080480F0(struct Player *p, struct Action *a)
{
    gUnk_030019A4 = 0;
    if (p->x54 >= a->x0C) {
        if (a->x1C & 2) {
            if (gUnk_030019F4 != a->x07)
                return 1;
        } else {
            if (gUnk_030019F4 & a->x07)
                return 1;
        }
    }
    return 0;
}
