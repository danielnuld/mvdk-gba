#include "player.h"

struct Action {
    u8 pad_00[6];
    u8 x06;  /* the side to test: 1, 2, 4 or 8 */
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

#define SIGN(v) ((v) < 0 ? -0x100 : ((v) > 0 ? 0x100 : 0))

/* moving (x30/x32 not both 0): probes a box beside him on side x06; if it is free, steps him onto the 8 px grid */
u8 sub_08046ECC(struct Player *p, struct Action *a)
{
    struct Box box;
    s32 dx, dy;

    if (*(u32 *)&p->x30 == 0)
        return 0;
    switch (a->x06) {
    case 4:
        dx = SIGN(p->x30);
        box.left = p->x + 0x400 + dx;
        box.right = p->x + 0xC00 + dx;
        box.top = p->y + 0x100;
        box.bottom = p->y + 0x1000;
        if (sub_080066FC(&box, 0, 0x100, 1))
            return 0;
        p->x &= 0x7FFFF800;
        p->y += 0x400;
        return 1;
    case 1:
        dx = SIGN(p->x30);
        box.left = p->x + 0x400 + dx;
        box.right = p->x + 0xC00 + dx;
        box.top = p->y;
        box.bottom = p->y + 0xF00;
        if (sub_080066FC(&box, 0, -0x100, 1))
            return 0;
        p->x = (p->x + 0x700) & 0x7FFFF800;
        p->y -= 0x400;
        return 1;
    case 2:
        dy = SIGN(p->x32);
        box.left = p->x;
        box.right = p->x + 0xF00;
        box.top = p->y + 0x400 + dy;
        box.bottom = p->y + 0xC00 + dy;
        if (sub_080066FC(&box, -0x100, 0, 1))
            return 0;
        p->x -= 0x400;
        p->y &= 0x7FFFF800;
        return 1;
    case 8:
        dy = SIGN(p->x32);
        box.left = p->x + 0x100;
        box.right = p->x + 0x1000;
        box.top = p->y + 0x400 + dy;
        box.bottom = p->y + 0xC00 + dy;
        if (sub_080066FC(&box, 0x100, 0, 1))
            return 0;
        p->x += 0x400;
        p->y = (p->y + 0x700) & 0x7FFFF800;
        return 1;
    }
    return 0;
}
