/* NONMATCHING: ROM hoists the address of gUnk_03000690 into r5 before the gUnk_0300068F store; ours loads it after */
#include "player.h"

struct Ent {
    s8 x0;
    u8 x1;
    u16 x2;
};

extern struct Ent *gUnk_03000688;
extern s16 gUnk_03000690;
extern u8 gUnk_0300068F;
extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];
extern u16 gUnk_03000698;
extern u16 gUnk_03000692;
extern u16 gUnk_03000684;

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_08062574(struct Player *o)
{
    struct Ent *e = gUnk_03000688;
    gUnk_0300068F = 1;
    e += gUnk_03000690;
    sub_0804A644(o, e->x0, e->x1, gUnk_0300068D, gUnk_086637A0);
    gUnk_03000698 = e->x2;
    o->x0A = 0;
    gUnk_03000692 = gUnk_03000690;
    gUnk_03000690 = gUnk_03000690 < gUnk_03000684 - 1 ? gUnk_03000690 + 1 : 0;
}