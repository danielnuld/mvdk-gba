/* NONMATCHING: only register allocation differs: ROM computes x = o->x -/+ 0x600 into the register of the
 * o->x copy (r2) and reloads p->x into r0; ours puts x in r0 and p->x in r2 (both branches). */
#include "player.h"

struct Unk03000368 {
    s32 x;
    s32 y;
};

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

int abs(int);

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

static inline s32 absdiff(s32 a, s32 b)
{
    s32 d = a - b;
    if (d < 0)
        d = b - a;
    return d;
}

/* 1 if the next object of the list is on our row within 0x40 px but more than 1 px away from 6 px off it */
u8 sub_0804E27C(struct Player *p)
{
    struct Player *o;
    s32 x;

    if (gUnk_03000368.x - p->x > 0) {
        o = gUnk_03001BB0[(s8)p->x0A + 1];
        if ((s8)p->x0A >= gUnk_03001BC8 - 1 || o->x04 == 0x28 || o->y != p->y)
            return 0;
        if (ABSDIFF(o->x, p->x) > 0x4000)
            return 0;
        x = o->x - 0x600;
        if (abs(absdiff(p->x, x)) > 0x600)
            return 1;
        return 0;
    } else {
        o = gUnk_03001BB0[(s8)p->x0A + 1];
        if ((s8)p->x0A >= gUnk_03001BC8 - 1 || o->x04 == 0x28 || o->y != p->y)
            return 0;
        if (ABSDIFF(o->x, p->x) > 0x4000)
            return 0;
        x = o->x + 0x600;
        if (abs(absdiff(p->x, x)) > 0x600)
            return 1;
        return 0;
    }
}
