#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

struct ActionList {
    u8 pad00[0xC];
    u32 x0C;
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern struct Player *gUnk_030019AC;
extern s8 gUnk_03001924;

u8 sub_08052F48(struct Player *, u8);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

void sub_080524D8(struct Player *o)
{
    struct Player *q = &gPlayer[o->x4C];

    o->y = q->y - (((u8 *)o->x84)[2] << 8);
    if (sub_08052F48(o, 0)) {
        if (o->x04 == 14) {
            if (o->x < gUnk_030019AC->x)
                sub_0804A644(o, 14, 1, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(o, 14, 0, gUnk_030003AD, gUnk_080B77F4);
        }
        o->x3A = 0;
    } else if (!(((struct ActionList *)q->x84)->x0C & 0x800000)) {
        sub_0804A644(o, 16, o->x40, gUnk_030003AD, gUnk_080B77F4);
        gUnk_03001924 = -1;
        o->x4C = -1;
        o->x5C &= ~0xFF;
    }
}
