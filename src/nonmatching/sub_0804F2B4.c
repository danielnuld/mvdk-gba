/* NONMATCHING: register allocation only: hb gets r4 and the right edge r6 (ROM: r6 / r4). The `off = d;
 * if (off > 0)` form is needed to stop jump.c turning the if/else into "off = -0x800; if (d > 0) off = 0x800" */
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
    s32 d, off, l, r, t;

    d = 0x500;
    if (!right)
        d = -0x500;
    hb = (s16 *)p->x64;
    box.left = l = p->x + hb[2];
    box.top = t = p->y + hb[0];
    box.right = r = l + (hb[3] - hb[2]);
    box.bottom = t + 0x100;
    off = d;
    if (off > 0)
        off = 0x800;
    else
        off = -0x800;
    box.left = l + off;
    box.right = r + off;
    box.bottom = p->y + hb[1];
    sub_080066FC(&box, 0, 0x100, 0);
    return 0;
}
