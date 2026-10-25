#include "player.h"

struct Obj07Anim {
    u8 pad00[0x34];
    void (*x34)(struct Player *);
};

struct Unk03000B90 {
    u8 pad00[0x12];
    s16 x12;
};

extern u8 gUnk_03001B90;
extern s16 gUnk_03001720;
extern s16 gUnk_0300037A;
extern u32 gUnk_03001A1C;
extern struct Unk03000B90 gUnk_03000B90;
extern u16 gUnk_030009E0;
extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern s16 gUnk_03000378;

u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);
void sub_0800A258(void);
void sub_0804F240(struct Player *);

/* type 0x07's second routine (xA8) */
u32 sub_0804B1E0(struct Player *o)
{
    struct Player *p = o;

    if (gUnk_03001B90 != 0)
        return;
    if (o->x >= (gUnk_03001720 - 10) << 8)
        o->x = (gUnk_03001720 - 11) << 8;
    if (gUnk_0300037A != 0) {
        if (--gUnk_0300037A == 0)
            gUnk_03001A1C |= 0x2000;
        return;
    }
    if (gUnk_03000B90.x12 == 2 && o->x04 != 0x2F && o->x04 != 0x28 && (gUnk_03001A1C & 0x2000)
        && (o->y >> 8) + ((u8 *)o->x84)[2] > gUnk_030009E0) {
        sub_080410B4(o->x3D, 5, 0);
        sub_0804A644(o, 0x2F, o->x40, gUnk_03000386, gUnk_080B5F80);
        gUnk_03001A1C |= 0x2000000;
        sub_0800A258();
        return;
    }
    if (*(s8 *)&o->x0F != 0 && o->x04 <= 0x2D) {
        if (gUnk_03000378 == -1) {
            sub_0804F240(o);
            return;
        }
        o->x0F = 0;
        ((struct Obj07Anim *)p->xA0)->x34(o);
        return;
    }
    ((struct Obj07Anim *)p->xA0)->x34(o);
    if (o->x0B < 0)
        o->x43 = -1;
}
