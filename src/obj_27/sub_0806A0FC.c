#include "player.h"

struct Obj27Anim {
    u8 pad00[0x30];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *);
void sub_0804A580(struct Player *, u32);

/* type 0x27's update (xA4): the animation's own routine, then motion and its collision box */
u32 sub_0806A0FC(struct Player *o)
{
    struct Player *p = o;
    s16 *hb;

    ((struct Obj27Anim *)o->xA0)->x30(o);
    if (!(gUnk_03001A1C & 0x1000))
        o->x54 = (o->x54 + 1) & 0x7FFF;
    sub_0804A4E0(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        sub_0804A580(p, 0);
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
    return;
}
