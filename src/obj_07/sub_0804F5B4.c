#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
u8 sub_0804DE70(struct Player *p);
u8 sub_0804E018(struct Player *p);
u8 sub_0804FAB0(struct Player *p, s32 v);

void sub_0804F5B4(struct Player *p)
{
    if (sub_0804DE70(p))
        return;
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (p->x54 > 0xF)
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
    if (!sub_0804FAB0(p, 0x1000))
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
}
