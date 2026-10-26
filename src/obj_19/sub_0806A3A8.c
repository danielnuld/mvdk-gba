#include "player.h"

struct Obj19Anim {
    u8 pad00[0x30];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;
extern u8 *gUnk_030006E4;
extern u16 gUnk_03001D60;
extern u16 gUnk_0866508C[];
extern u32 gUnk_03001938;

void sub_0804A4E0(struct Player *);
void sub_0804A580(struct Player *, u32);

/* type 0x19's update (xA4): the animation's own routine, motion, a 10-step table played into 03001D60, then its box */
u32 sub_0806A3A8(struct Player *o)
{
    s16 *hb;
    u16 *c;
    u16 n;

    ((struct Obj19Anim *)o->xA0)->x30(o);
    if (!(gUnk_03001A1C & 0x1000))
        o->x54 = (o->x54 + 1) & 0x7FFF;
    sub_0804A4E0(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        sub_0804A580(o, 0);
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    c = (u16 *)(gUnk_030006E4 + 0x11C);
    n = *c;
    if (n <= 9) {
        gUnk_03001D60 = gUnk_0866508C[*(volatile u16 *)c];
        *c = n + 1;
    } else {
        gUnk_03001D60 = 0;
    }
    if (*(u16 *)(gUnk_030006E4 + 0x11C) == 10)
        gUnk_03001938 &= ~0x200;
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
    return;
}
