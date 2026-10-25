#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern struct Player *gUnk_030019AC;

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_08053A1C(s32 x, s32 y)
{
    struct Box box;

    box.left = x + 0x400;
    box.right = x + 0x800;
    box.top = y;
    box.bottom = y + 0x2000;
    if (!(((u32 *)gUnk_030019AC->x84)[3] & 2) && !sub_080066FC(&box, 0, 0x100, 0))
        return 0;
    return 1;
}
