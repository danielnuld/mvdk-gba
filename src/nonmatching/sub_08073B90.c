/* NONMATCHING: logic complete, registers differ only (ROM: zero in ip, tbl in r8, S+4 in sb, c in r4, S in r5; ours zero r7, tbl ip, S+4 r8, c r3). Writing the clear once (goto) stops the 0 being hoisted; dropping the c/hw locals is worse */
#include "../lib2/snd.h"

void sub_08073B90(void)
{
    struct SEnt *e;
    struct SEnt *end;
    struct SCh *c;
    struct HwEnt *hw;
    s32 i;

    if (gUnk_03000840.state == 2 && gUnk_03000840.busy == 0 && gUnk_03000840.idx < gUnk_03000840.song->count) {
        gUnk_03000840.busy = 1;
        for (i = 0; i < 3; i++) {
            c = &gUnk_03000840.ch[i];
            if (c->step == 0) {
                c->cur = c->tgt;
            } else if (c->step > 0) {
                c->cur += c->step;
                if (c->cur >= c->tgt) {
                    c->step = 0;
                    c->cur = c->tgt;
                }
            } else {
                c->cur += c->step;
                if (c->cur <= c->tgt) {
                    c->step = 0;
                    c->cur = c->tgt;
                }
            }
            hw = &gUnk_08B3A4AC[i];
            *hw->p1 = (*hw->p1 & hw->mask) | (c->cur >> 9);
        }
        if (gUnk_03000840.delay != 0) {
            gUnk_03000840.delay--;
        } else {
            e = &gUnk_03000840.song->e[gUnk_03000840.idx];
            end = &gUnk_03000840.song->e[gUnk_03000840.song->count];
            do {
                if (e->type == 0) {
                    hw = &gUnk_08B3A4AC[e->chan];
                    *hw->p1;
                    *hw->p0 = e->u.h.a;
                    *hw->p1 = ((u32)(gUnk_03000840.ch[e->chan].cur << 7) >> 16) | e->u.h.b;
                } else if (e->type == 1) {
                    gUnk_03000840.ch[e->chan].tgt = ((u32)e->u.h.a << 21) >> 12;
                    gUnk_03000840.ch[e->chan].step = e->u.w >> 11;
                }
                e++;
            } while (e < end && e->delay == 0);
            if (e >= end) {
                gUnk_03000840.state = 0;
                gUnk_03000840.busy = 0;
                return;
            }
            gUnk_03000840.idx = e - gUnk_03000840.song->e;
            gUnk_03000840.delay = e->delay;
        }
        gUnk_03000840.busy = 0;
    }
}
