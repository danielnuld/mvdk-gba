#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
u8 sub_0804E018(struct Player *p);
u8 sub_0804F3D0(u16 anim, u16 t);

void sub_0804F540(struct Player *p)
{
    if (sub_0804E018(p))
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
    else if (!sub_0804F3D0(0xB, 0x14)) {
        sub_0804A644(p, 0xB, p->x40, gUnk_03000386, gUnk_080B5F80);
        p->x5C &= ~0xF;
        p->x4C = -1;
    }
}
