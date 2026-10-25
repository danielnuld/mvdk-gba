#include "player.h"
struct A30Action { u8 pad_00[4]; s16 x04; u8 pad_06[6]; s16 x0C; };
struct A30List { u8 x00; u8 width; };
extern struct Player *gUnk_030019AC;
extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;
s32 sub_0804F0C4(s32 x, s32 y, s16 w, s16 h);

/* 0 when gUnk_030019AC is not below p (centre x, y in px) or is within a's box (x0C wide, x04 tall) of it; else
 * sub_0804F0C4's verdict when gUnk_03000B90.x20 & 1, or 1 */
s8 sub_08047A30(struct Player *p, struct A30Action *a)
{
    s32 x, y, w, h, mx, my, r;
    s32 px, half, py;

    px = p->x >> 8;
    half = ((struct A30List *)p->x84)->width >> 1;
    py = p->y;
    x = px + half;
    y = py >> 8;
    w = a->x0C;
    h = a->x04;
    mx = (gUnk_030019AC->x >> 8) + (((struct A30List *)gUnk_030019AC->x84)->width >> 1);
    my = gUnk_030019AC->y >> 8;
    if (my <= y)
        r = 0;
    else if (my - y < h && (mx - x >= 0 ? mx - x : x - mx) < (s16)w)
        r = 0;
    else if (gUnk_03000B90.x20 & 1)
        r = sub_0804F0C4(x, y, w, h);
    else
        r = 1;
    return r;
}
