/* NONMATCHING: register allocation only in the X half: tx in r1 / v in r2 / d in r3 (ROM: r2 / r3 / r1), and the
 * Y half's constants land in other scratch registers; the code shape and every instruction kind match.
 * .greg: tx (11 refs / 28), v (9 / 26) are allocated before d (6 / 15); the ROM order needs d first. All 120
 * declaration orders compile identically; ternary/if forms of tx, the clamp and d do not help.
 * global.c priority floor_log2(refs)*refs/live: tx 3*11/28, v 3*9/26, d 2*6/15; d first needs >= 8 refs (or live < 10).
 * Abs as inline/macro/if, and reusing d for the 0x300/0x100 step, do not raise it (the step reuse gets its own pseudo). */
#include "player.h"

extern u32 gUnk_030019A0;
extern struct Player *gUnk_03001964;
extern s16 gUnk_03001720;  /* level width, px */

void sub_08050010(struct Player *p)
{
    s32 tx, ty, d, v;
    struct Player *o;

    if (gUnk_030019A0 & 0x800) {
        gUnk_03001964->x = p->x;
        gUnk_03001964->y = p->y;
        gUnk_03001964->x40 = p->x40;
        gUnk_03001964->oam.hFlip = p->oam.hFlip;
        return;
    }
    if (p->x40 == 0)
        tx = p->x + 0xC00;
    else
        tx = p->x - 0xC00;
    if (tx < 0)
        tx = 0;
    else if (tx > gUnk_03001720 << 8)
        tx = (gUnk_03001720 - 1) << 8;
    ty = p->y;

    o = gUnk_03001964;
    v = o->x;
    d = v - tx >= 0 ? v - tx : tx - v;
    if (d <= 0xFF) {
        o->x = tx;
    } else if (v < tx) {
        o->x = v + (d > 0x500 ? 0x300 : 0x100);
        gUnk_03001964->oam.hFlip = 1;
    } else if (v > tx) {
        o->x = v + (d > 0x500 ? -0x300 : -0x100);
        gUnk_03001964->oam.hFlip = 0;
    }

    {
    struct Player *o = gUnk_03001964;
    s32 v, d;

    v = o->y;
    d = v - ty >= 0 ? v - ty : ty - v;
    if (d <= 0xFF) {
        o->y = ty;
    } else if (v < ty) {
        if (d > 0x500)
            o->y = v + 0x300;
        else
            o->y = v + 0x100;
    } else if (v > ty) {
        if (d > 0x500)
            o->y = v - 0x300;
        else
            o->y = v - 0x100;
    }
    }
}
