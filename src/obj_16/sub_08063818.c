#include "player.h"

extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_08063818(struct Player *o)
{
    if (o->x0C & 1) {
        sub_0804A644(o, 4, o->x40, gUnk_030006B9, gUnk_08663C88);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}