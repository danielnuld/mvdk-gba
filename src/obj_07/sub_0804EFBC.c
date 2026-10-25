#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);

void sub_0804EFBC(struct Player *p)
{
    if (p->x04 == 0xE)
        sub_0804A644(p, 0xF, p->x40, gUnk_03000386, gUnk_080B5F80);
    else
        sub_0804A644(p, 0xE, p->x40, gUnk_03000386, gUnk_080B5F80);
}
