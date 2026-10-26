#include "player.h"

struct AnimEntry {
    u8 pad_00[0x1C];
    s16 *x1C;
    s16 *x20;
    u8 pad_24[0xC];
    void (*x30)(struct Player *);
};

extern u32 gUnk_03001A1C;

void sub_0804A4E0(struct Player *p);

u32 sub_0806EF54(struct Player *o)
{
    s16 *hb;

    ((struct AnimEntry *)o->xA0)->x30(o);
    if (!(gUnk_03001A1C & 0x1000))
        o->x54 = (o->x54 + 1) & 0x7FFF;
    sub_0804A4E0(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        struct AnimEntry *a = (struct AnimEntry *)o->xA0;
        if (o->x40 == 0)
            o->x30 = -a->x1C[o->x08];
        else
            o->x30 = a->x1C[o->x08];
        if (*(s8 *)&o->x0A == 0)
            o->x32 = -a->x20[o->x08];
        else
            o->x32 = a->x20[o->x08];
    } else {
        o->x32 = 0;
        o->x30 = 0;
    }
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
}
