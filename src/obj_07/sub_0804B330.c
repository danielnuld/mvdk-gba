#include "player.h"

struct Obj07Anim {
    u8 pad00[0x38];
};

struct Unk03001AA0 {
    u8 pad00[0x61];
    u8 x61[1];
};

extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern struct Unk03001AA0 gUnk_03001AA0;
extern s8 gUnk_03000395;
extern s32 gUnk_03000368;

u8 sub_0804DE70(struct Player *);
u8 sub_0804E018(struct Player *);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);

/* type 0x07: turns to face gUnk_03000368 (animation 4 near, 6/7 far) */
void sub_0804B330(struct Player *o)
{
    if (sub_0804DE70(o))
        return;
    if (sub_0804E018(o)) {
        sub_0804A644(o, 0xD, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (gUnk_03001AA0.x61[*(s8 *)&o->x0A] != 0)
        return;
    if (gUnk_03000395 == 0)
        return;
    if ((gUnk_03000368 - o->x >= 0 ? gUnk_03000368 - o->x : o->x - gUnk_03000368) > 0x1800) {
        if (gUnk_03000368 - o->x < 0) {
            if (o->x40 == 0)
                sub_0804A644(o, 7, 0, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(o, 6, 1, gUnk_03000386, gUnk_080B5F80);
        } else {
            if (o->x40 == 1)
                sub_0804A644(o, 7, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(o, 6, 0, gUnk_03000386, gUnk_080B5F80);
        }
    } else {
        if (gUnk_03000368 - o->x < 0)
            sub_0804A644(o, 4, 0, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(o, 4, 1, gUnk_03000386, gUnk_080B5F80);
    }
}
