#include "player.h"

extern struct Player *gUnk_03001BB0[];
extern u8 gUnk_03001BC8;
extern u8 gUnk_03000386;
extern u8 gUnk_080B5F80[];

u8 sub_0804DE70(struct Player *p);
u8 sub_0804E018(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804D63C(struct Player *p)
{
    s16 i;

    if (sub_0804DE70(p))
        return;
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    for (i = 0; i < gUnk_03001BC8; i++) {
        struct Player *o;
        if (i == *(s8 *)&p->x0A)
            continue;
        o = gUnk_03001BB0[i];
        if (o->x04 == 0x1A)
            return;
        if ((u16)(o->x04 - 0x1B) <= 1) {
            s32 d = o->y - p->y;
            if (d >= 0) {
                if (d <= 0x1FFF)
                    return;
            } else if (p->y - o->y <= 0x1FFF)
                return;
        }
    }
    sub_0804A644(p, 0x1A, p->x40, gUnk_03000386, gUnk_080B5F80);
}
