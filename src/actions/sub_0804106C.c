#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

void sub_08030E30(struct Box *);

/* the object's hitbox (x64: s16 top, bottom, left, right) in world coordinates, passed to sub_08030E30 */
void sub_0804106C(s32 slot)
{
    struct Box box;
    struct Player *o = &gPlayer[slot];
    s16 *h = (s16 *)o->x64;
    s32 x, y;
    s32 l, t;

    l = h[2];
    x = o->x;
    box.left = x + l;
    box.right = x + h[3];
    t = h[0];
    y = o->y;
    box.top = y + t;
    box.bottom = y + h[1];
    sub_08030E30(&box);
}
