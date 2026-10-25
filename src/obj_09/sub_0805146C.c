#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_08052A64(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805146C(struct Player *p)
{
    s32 x, tx, dx, adx, dy;

    if (sub_08052A64(p))
        return;
    if (p->x == p->x28 && p->y == p->x2C) {
        sub_0804A644(p, 7, p->x40 ^ 1, gUnk_030003AD, gUnk_080B77F4);
        return;
    }
    if (p->x54 > 10) {
        tx = gUnk_03000398.x;
        x = p->x;
        dx = tx - x;
        adx = dx;
        if (adx < 0)
            adx = x - tx;
        dy = gUnk_03000398.y - p->y;
        if (dy < 0)
            dy = p->y - gUnk_03000398.y;
        if (adx > 0x1E00) {
            if (dx > 0)
                sub_0804A644(p, 10, 1, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 10, 0, gUnk_030003AD, gUnk_080B77F4);
        } else if (p->x40 == 0) {
            if (x < (s32)p->x10) {
                if (tx > x)
                    sub_0804A644(p, 7, 1, gUnk_030003AD, gUnk_080B77F4);
                else
                    sub_0804A644(p, 7, 0, gUnk_030003AD, gUnk_080B77F4);
            }
        } else {
            if ((s32)p->x10 < x) {
                if (tx > x)
                    sub_0804A644(p, 7, 1, gUnk_030003AD, gUnk_080B77F4);
                else
                    sub_0804A644(p, 7, 0, gUnk_030003AD, gUnk_080B77F4);
            }
        }
    }
}
