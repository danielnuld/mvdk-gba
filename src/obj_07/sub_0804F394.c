#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u8 sub_0800678C(struct Box *, s32);

u8 sub_0804F394(struct Player *p, s32 w)
{
    struct Box box;
    u8 *list = (u8 *)p->x84;
    s32 cx = p->x + (list[1] << 7);
    s32 bottom = p->y + (list[2] << 8);

    box.left = cx - w;
    box.top = p->y;
    box.right = cx + w;
    box.bottom = bottom;
    return sub_0800678C(&box, 7);
}
