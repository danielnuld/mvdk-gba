#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern u8 gUnk_080B5F80[];

u8 sub_0804E018(struct Player *p);
u8 sub_0804EC54(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804C498(struct Player *p)
{
    s32 dx, adx, dy;

    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (*(s16 *)&p->x36 != 0 || (p->x == p->x28 && p->y == p->x2C)) {
        sub_0804A644(p, 4, p->x40 ^ 1, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (gUnk_03000387 == 1 && sub_0804EC54(p))
        return;
    if (p->x54 <= 10)
        return;
    dx = gUnk_03000368.x00 - p->x;
    adx = dx >= 0 ? dx : p->x - gUnk_03000368.x00;
    dy = gUnk_03000368.x04 - p->y;
    if (dy < 0)
        dy = p->y - gUnk_03000368.x04;
    if (adx > 0x3C00) {
        if (dx > 0)
            sub_0804A644(p, 7, 1, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 7, 0, gUnk_03000386, gUnk_080B5F80);
    } else if (p->x40 == 0) {
        if (p->x < (s32)p->x10) {
            if (gUnk_03000368.x00 > p->x)
                sub_0804A644(p, 4, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 4, 0, gUnk_03000386, gUnk_080B5F80);
        }
    } else {
        if ((s32)p->x10 < p->x) {
            if (gUnk_03000368.x00 > p->x)
                sub_0804A644(p, 4, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 4, 0, gUnk_03000386, gUnk_080B5F80);
        }
    }
}
