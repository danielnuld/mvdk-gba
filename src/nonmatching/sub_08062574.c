/* NONMATCHING: ROM order is ldr &688; ldr &690 (r5); ldr [&688]; ...: the &gUnk_03000690 address is set before
 * gUnk_03000688 is loaded. A dead `s16 i = gUnk_03000690;` (or `s16 *pi = &gUnk_03000690;`) after `e`'s declaration
 * gets it down to that one swapped pair (ours: ldr [&688] before ldr &690); `e = gUnk_03000688 + gUnk_03000690`
 * expands addr688, addr690, ld690, ld688 (the 690 load must follow the 68F store). */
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