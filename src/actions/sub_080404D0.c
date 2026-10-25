#include "player.h"

struct ActionList {
    u8 pad_00[8];
    u32 x08;
    u32 x0C;
};

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

u8 sub_0803F9A8(struct Player *, u32, u32);
void sub_0804A264(struct Player *, s32);
s32 sub_0804A2B8(struct Player *, s32);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);

/* a platform carrying Mario: while he stands on it (his x43 = its slot) keep him on its top, 0x1F px above its y */
void sub_080404D0(struct Player *e)
{
    struct Player *m = gUnk_030019AC;
    s32 ny;

    if (m->x43 > 0) {
        if (e->x3D != m->x43)
            goto other;
        ny = e->y - 0x1F00;
        if (((struct ActionList *)m->x84)->x0C & 0x1000000) {
            s16 *h = (s16 *)m->x64;
            s32 left = m->x + h[2];
            s32 right = m->x + h[3];

            if (e->boxLeft > right || e->boxRight < left) {
                m->x43 = -1;
                e->x4C = -1;
                return;
            }
            m->x50 = 0;
            m->x32 = 0;
            m->y = ny;
            m->oam.y = ny >> 8;
            return;
        }
        if (!sub_0803F9A8(m, 0, ny - m->y)) {
            if (gUnk_030019A0 & 0x2000000) {
                gUnk_030019AC->x50 = 0;
                gUnk_030019AC->x32 = 0;
                gUnk_030019AC->y = ny;
                gUnk_030019AC->oam.y = ny >> 8;
                return;
            }
            if (e->x32 < 0)
                gUnk_030019AC->y += 0x500;
            gUnk_030019AC->x43 = -1;
            e->x4C = -1;
            return;
        }
        {
            struct Player *q = gUnk_030019AC;

            if ((q->x5C & 0xF) == 0xA) {
                if (q->x5C & 2)
                    q->x += 0x200;
                else
                    q->x -= 0x200;
                gUnk_030019AC->x43 = -1;
                e->x4C = -1;
                return;
            }
            {
                s16 *h = (s16 *)q->x64;
                s32 left = h[2] + q->x;
                s32 right = h[3] + q->x;

                q->x50 = 0;
                q->x32 = 0;
                q->y = ny;
                if ((u16)(e->x00 - 0x87) <= 1)
                    q->x += e->x30;
                gUnk_030019AC->oam.x = gUnk_030019AC->x >> 8;
                gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
                if (e->boxLeft > right || e->boxRight < left) {
                    gUnk_030019AC->x43 = -1;
                    e->x4C = -1;
                    if (e->x30 > 0 && gUnk_030019AC->x30 > 0)
                        sub_0804A264(gUnk_030019AC, 0x600);
                    else if (e->x30 < 0 && gUnk_030019AC->x30 < 0)
                        sub_0804A264(gUnk_030019AC, -0x600);
                    return;
                }
                if (gUnk_030019AC->x04 == 0x1C || gUnk_030019AC->x04 == 0x20) {
                    gUnk_030019AC->x43 = -1;
                    e->x4C = -1;
                }
                return;
            }
        }
    }
other:
    if (gUnk_030019AC->x4C != e->x3D)
        return;
    if ((e->x5C & 4) && e->y < gUnk_030019AC->y && e->x32 > 0) {
        if (((struct ActionList *)e->x84)->x08 & 0x80000) {
            if (sub_0804A2B8(gUnk_030019AC, e->boxBottom - gUnk_030019AC->boxTop)) {
                if (!sub_0803F9A8(gUnk_030019AC, 0, 0x100) && !(gUnk_030019A0 & 0x1000000)) {
                    gUnk_030019A0 |= 0x1000000;
                    sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else if (!(gUnk_030019A0 & 0x1000000)) {
                gUnk_030019A0 |= 0x1000000;
                sub_08071990(0x6A, 8, 0x10, 0x40, 0, 0x80, 0);
            }
        }
        e->x4C = -1;
        gUnk_030019AC->x0B = -1;
        return;
    }
    if (e->x5C & 1) {
        if (gUnk_030019AC->y + ((s16 *)gUnk_030019AC->x64)[1] <= e->boxTop) {
            gUnk_030019AC->x43 = e->x3D;
            gUnk_030019AC->x50 = 0;
            gUnk_030019AC->x32 = 0;
            gUnk_030019AC->y = e->y - 0x1F00;
            gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
        }
    }
}
