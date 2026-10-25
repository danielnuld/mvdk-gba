#include "player.h"

struct AnimEntry;

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u8 sub_0804DE70(struct Player *p);
u8 sub_0804E018(struct Player *p);

extern u8 gUnk_03000386;
extern const struct AnimEntry gUnk_080B5F80[];
extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

void sub_0804DA4C(struct Player *p)
{
    s32 i;

    if (sub_0804DE70(p))
        return;
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    for (i = 0; i < gUnk_03001BC8; i++) {
        if (i != (s8)p->x0A) {
            struct Player *o = gUnk_03001BB0[i];
            if (o->x04 == 0x1A)
                return;
            if ((u16)(o->x04 - 0x1B) <= 1) {
                if ((o->y - p->y >= 0 ? o->y - p->y : p->y - o->y) <= 0x1FFF)
                    return;
            }
        }
    }
    sub_0804A644(p, 0x1F, p->x40, gUnk_03000386, gUnk_080B5F80);
}
