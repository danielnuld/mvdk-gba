#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
u8 sub_0804DE70(struct Player *p);

void sub_0804F80C(struct Player *p)
{
    if (sub_0804DE70(p))
        return;
    if (p->x0C & 1)
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
}
