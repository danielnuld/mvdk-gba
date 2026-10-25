#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_08044E08(struct Player *p)
{
    s16 *h = (s16 *)p->hitbox;
    struct Box box;
    s32 dx, b, c;

    box.left = p->x + h[2];
    box.top = p->y + h[1] + 0x800;
    box.right = p->x + h[3];
    box.bottom = p->y + h[1];
    if (!sub_08002580(box.left, box.top, box.right - box.left, 0x300, &dx, &b, &c, 0)) {
        box.left += dx;
        box.right += dx;
        box.top = p->boxTop;
        box.bottom = p->boxBottom;
        if (!sub_080066FC(&box, 0, 0x200, 0))
            return 1;
    }
    return 0;
}
