#include "player.h"

struct Obj07Anim {
    u8 pad00[0x38];
};

extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern struct Player *gUnk_030019AC;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);

/* type 0x07 follows gUnk_030019AC: animations 0x10..0x15 from its x60/x5C flags, facing it, at its height */
void sub_0804AF84(struct Player *o)
{
    if (o->x60 & 0x40000) {
        if (o->x60 & 0x10000)
            sub_0804A644(o, 21, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(o, 20, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
    } else if (o->x5C & 0x800) {
        if (o->x60 & 0x10000)
            sub_0804A644(o, 17, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else if (o->x60 & 0x20000)
            sub_0804A644(o, 18, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else if (o->x60 & 0x80000)
            sub_0804A644(o, 19, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(o, 16, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
    } else if (o->x5C & 0x400) {
        if (o->x60 & 0x10000)
            sub_0804A644(o, 17, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else if (o->x60 & 0x20000)
            sub_0804A644(o, 18, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else if (o->x60 & 0x80000)
            sub_0804A644(o, 19, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(o, 16, gUnk_030019AC->x40, gUnk_03000386, gUnk_080B5F80);
    }
    o->y = gUnk_030019AC->y;
    o->x5C &= ~0xC00;
    o->x60 &= ~0xD0000;
}
