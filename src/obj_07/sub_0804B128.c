#include "player.h"

struct Obj07Anim {
    u8 pad00[0x30];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *);
void sub_0804A580(struct Player *, u32);
u8 sub_0804E27C(struct Player *);
u32 sub_08003274(s32 left, s32 top, s32 right, s32 bottom);

/* type 0x07's update (xA4): the animation's own routine, then motion and its collision box */
u32 sub_0804B128(struct Player *o)
{
    struct Player *p = o;
    s16 *hb;

    ((struct Obj07Anim *)o->xA0)->x30(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        o->x54 = (o->x54 + 1) & 0x7FFF;
        goto move;
    }
    if (o->x04 > 0x2C) {
    move:
        sub_0804A4E0(o);
        sub_0804A580(p, 0);
        if (o->x04 == 7 && sub_0804E27C(o)) {
            if (o->x40 == 0)
                o->x30 = -0x1B0;
            else
                o->x30 = 0x1B0;
        }
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
    return sub_08003274(o->boxLeft, o->boxTop, o->boxRight, o->boxBottom);
}
