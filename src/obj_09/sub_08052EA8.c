#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

/* 1 = blocked ahead (a wall at dx = +-5 px) or no floor 10 px ahead */
u8 sub_08052EA8(struct Player *o, u8 right)
{
    struct Box box;
    s16 *hb;
    s32 dx;

    dx = 0x500;
    if (right == 0)
        dx = -0x500;
    hb = (s16 *)o->x64;
    box.left = o->x + hb[2];
    box.top = o->y + hb[0];
    box.right = box.left + (hb[3] - hb[2]);
    box.bottom = box.top + 0x100;
    if (!sub_080066FC(&box, dx, 0, 0)) {
        if (dx > 0) {
            box.left += 0xA00;
            box.right += 0xA00;
        } else {
            box.left -= 0xA00;
            box.right -= 0xA00;
        }
        box.bottom = o->y + hb[1];
        if (sub_080066FC(&box, 0, 0x100, 0))
            return 0;
    }
    return 1;
}
