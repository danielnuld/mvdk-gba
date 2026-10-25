#include "player.h"

struct Obj07Anim {
    u8 pad00[0x38];
};

struct Unk03001AA0 {
    u8 pad00[0x61];
    u8 x61[1];
};

struct Vec32 {
    s32 x;
    s32 y;
    u8 x08;
};

extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern u8 gUnk_03000387;
extern struct Vec32 gUnk_03000368;
extern struct Unk03001AA0 gUnk_03001AA0;

u8 sub_0804DE70(struct Player *);
u8 sub_0804E018(struct Player *);
u8 sub_0804EC54(struct Player *);
u8 sub_0804EA94(struct Player *, u32);
u8 sub_0804F394(struct Player *, u32);
u8 sub_0804E870(struct Player *, u32, u32);
u8 sub_0804F330(struct Player *);
u8 sub_0804E178(struct Player *, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);

void sub_0804BF7C(struct Player *o)
{
    s32 dx, dy;

    if (sub_0804E018(o)) {
        sub_0804A644(o, 13, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804EA94(o, 1))
        return;
    if (sub_0804DE70(o))
        return;
    if (gUnk_03000387 == 1 && sub_0804EC54(o))
        return;
    if (gUnk_03001AA0.x61[*(s8 *)&o->x0A] != 0) {
        sub_0804A644(o, 0, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804F394(o, 0x100) && gUnk_03000368.y + 0x2000 <= o->y) {
        sub_0804A644(o, 25, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804F330(o)) {
        sub_0804A644(o, 10, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804E870(o, 0x96, 0x400) && gUnk_03000368.y + 0x2000 <= o->y) {
        sub_0804A644(o, 30, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    dx = gUnk_03000368.x - o->x;
    if (dx < 0)
        dx = o->x - gUnk_03000368.x;
    dy = gUnk_03000368.y - o->y;
    if (dy < 0)
        dy = o->y - gUnk_03000368.y;
    if (((o->x5C & 0xF0) >> 4) & 0xA) {
        o->x5C &= ~0xFF;
        sub_0804A644(o, 10, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (gUnk_03000368.x08 == 0 || dx < 0xC00) {
        sub_0804A644(o, 4, o->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804E178(o, 0x600))
        sub_0804A644(o, 41, o->x40, gUnk_03000386, gUnk_080B5F80);
}
