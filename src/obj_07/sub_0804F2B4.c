#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_0804F2B4(struct Player *p, u8 right)
{
    struct Box box;
    s16 *hb;
    s32 d;
    s32 l;
    s32 r;
    s32 t;

    d = 0x500;
    if (!right)
        d = -0x500;
    hb = (s16 *)p->x64;
    box.left = l = p->x + hb[2];
    box.top = t = p->y + hb[0];
    box.right = r = l + (hb[3] - hb[2]);
    box.bottom = t + 0x100;
    if (d > 0) {
        box.left = l + 0x800;
        box.right = r + 0x800;
    } else {
        box.left = l - 0x800;
        box.right = r - 0x800;
    }
    box.bottom = p->y + hb[1];
    sub_080066FC(&box, 0, 0x100, 0);
    return 0;
}
