#include "player.h"

struct Anim {
    u8 pad[0xE0];
};

extern u8 gUnk_03000680[];
extern struct Anim gUnk_08663488[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805FF68(struct Player *o)
{
    s32 id;

    if (o->x00 == 0xB1)
        id = 0;
    else if (o->x00 == 0xB3)
        id = 1;
    else if (o->x00 == 0xB5)
        id = 2;

    if (o->x04 == 1 && (o->x0C & 1)) {
        sub_0804A644(o, 0, o->x40 ^ 1, gUnk_03000680[id], &gUnk_08663488[id]);
    } else if (o->x04 == 3 && (o->x0C & 1)) {
        sub_0804A644(o, 2, o->x40 ^ 1, gUnk_03000680[id], &gUnk_08663488[id]);
    }
}
