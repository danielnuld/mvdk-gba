#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_0804F330(struct Player *p)
{
    struct Box box;
    s32 dx;
    s16 *hb = (s16 *)p->x64;

    box.left = p->x + hb[2];
    box.top = p->y + hb[0];
    box.right = p->x + hb[3];
    box.bottom = p->y + hb[1];
    dx = p->x30 < 0 ? -0x672 : (p->x30 > 0 ? 0x672 : 0);
    if (sub_080066FC(&box, dx, 0, 0))
        return 1;
    return 0;
}
