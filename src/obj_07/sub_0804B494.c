#include "player.h"

struct Obj07Anim {
    u8 pad00[0x38];
};

struct Vec32 {
    s32 x;
    s32 y;
};

extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern u8 gUnk_03000387;
extern struct Vec32 gUnk_03000368;
extern s8 gUnk_03000395;
extern struct Player *gUnk_030019AC;

u8 sub_0804DE70(struct Player *);
u8 sub_0804E018(struct Player *);
u8 sub_0804EC54(struct Player *);
u8 sub_0804EA94(struct Player *, u32);
u8 sub_0804F394(struct Player *, u32);
u8 sub_0804E870(struct Player *, u32, u32);
u8 sub_0804E098(struct Player *, s32, u32);
u8 sub_0804E364(struct Player *);
u8 sub_0804F3D0(u32, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);

void sub_0804B494(struct Player *o)
{
    s32 dx, dy;
    s8 r;

    if (sub_0804DE70(o)) {
        o->x3A = 0;
        return;
    }
    if (sub_0804E018(o)) {
        sub_0804A644(o, 0xD, o->x40, gUnk_03000386, gUnk_080B5F80);
        o->x3A = 0;
        return;
    }
    if (gUnk_03000387 == 1 && sub_0804EC54(o))
        return;
    if (sub_0804EA94(o, 0)) {
        o->x3A = 0;
        return;
    }
    dx = gUnk_03000368.x - o->x;
    if (dx < 0)
        dx = o->x - gUnk_03000368.x;
    dy = gUnk_03000368.y - o->y;
    if (dy < 0)
        dy = o->y - gUnk_03000368.y;
    if (gUnk_03000395 == 0 && dx < 0xC00) {
        sub_0804A644(o, 0, o->x40, gUnk_03000386, gUnk_080B5F80);
        o->x3A = 0;
        return;
    }
    if (sub_0804F394(o, 0x100)) {
        if (gUnk_03000368.y + 0x2000 <= o->y) {
            sub_0804A644(o, 0x19, o->x40, gUnk_03000386, gUnk_080B5F80);
            o->x3A = 0;
            return;
        }
    } else if (sub_0804E870(o, 0x96, 0x400) && gUnk_03000368.y + 0x2000 <= o->y) {
        sub_0804A644(o, 0x1E, o->x40, gUnk_03000386, gUnk_080B5F80);
        o->x3A = 0;
        return;
    }
    if (dx > 0x1800) {
        if (sub_0804E098(o, gUnk_03000368.x, 0x1000) == 0) {
            if (gUnk_03000368.x - o->x < 0) {
                if (o->x40 == 0)
                    sub_0804A644(o, 7, 0, gUnk_03000386, gUnk_080B5F80);
                else
                    sub_0804A644(o, 6, 1, gUnk_03000386, gUnk_080B5F80);
            } else {
                if (o->x40 == 1)
                    sub_0804A644(o, 7, 1, gUnk_03000386, gUnk_080B5F80);
                else
                    sub_0804A644(o, 6, 0, gUnk_03000386, gUnk_080B5F80);
            }
            o->x3A = 0;
        } else if (sub_0804E364(o)) {
            return;
        }
    }
    r = sub_0804E364(o);
    if (r != 0)
        return;
    if (gUnk_03000368.x - o->x < 0) {
        if (o->x40 != 0) {
            sub_0804A644(o, 5, 1, gUnk_03000386, gUnk_080B5F80);
            o->x3A = 0;
        }
    } else {
        if (o->x40 != 1) {
            sub_0804A644(o, 5, 0, gUnk_03000386, gUnk_080B5F80);
            o->x3A = 0;
        }
    }
    if ((u16)(o->x04 - 2) <= 1) {
        if (o->x0C & 1)
            o->x3A = 0;
        if (o->x3A <= 4 && o->x54 > 0 && !sub_0804F3D0(8, 6)) {
            sub_0804A644(o, 8, o->x40, gUnk_03000386, gUnk_080B5F80);
            o->x3A++;
        }
    }
    if ((u16)(gUnk_030019AC->x04 - 0x169) <= 0x2A) {
        if (gUnk_030019AC->x04 != 0x17A)
            sub_0804A644(o, 1, o->x40, gUnk_03000386, gUnk_080B5F80);
    } else if (dy < 0x2000) {
        if (gUnk_03000368.y < o->y)
            sub_0804A644(o, 4, o->x40, gUnk_03000386, gUnk_080B5F80);
        else if (gUnk_03000368.y - 0xA00 < o->y)
            sub_0804A644(o, 4, o->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
