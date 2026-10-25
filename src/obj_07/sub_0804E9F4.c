#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

/* 1 if the object cannot keep walking that way: a wall 5 px ahead, or no floor 10 px ahead */
u8 sub_0804E9F4(struct Player *p, u8 right)
{
    s16 *h;
    struct Box box;
    s32 dx = 0x500;

    if (!right)
        dx = -0x500;
    h = (s16 *)p->x64;
    box.left = p->x + h[2];
    box.top = p->y + h[0];
    box.right = box.left + (h[3] - h[2]);
    box.bottom = box.top + 0x100;
    if (sub_080066FC(&box, dx, 0, 0))
        return 1;
    if (dx > 0) {
        box.left += 0xA00;
        box.right += 0xA00;
    } else {
        box.left -= 0xA00;
        box.right -= 0xA00;
    }
    box.bottom = p->y + h[1];
    if (!sub_080066FC(&box, 0, 0x100, 0))
        return 1;
    return 0;
}
