#include "player.h"

extern u8 gUnk_03000480;
extern u8 gUnk_08661EB8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_0805AD54(struct Player *o);

void sub_0805B540(struct Player *o)
{
    if (!sub_0805AD54(o) && (((o->x5C & 0xF0) >> 4) & 4)) {
        sub_0804A644(o, 0x11, o->x40, gUnk_03000480, gUnk_08661EB8);
        o->x5C = 0x100000;
    }
}
