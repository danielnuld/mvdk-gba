#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001990;

u8 sub_0803F9A8(struct Player *, u32, u32);

void sub_0803FE08(struct Player *p)
{
    struct Player *m = gUnk_030019AC;
    u32 id = (u8)m->x43;

    if (m->x43 > 0 && p->x3D == m->x43) {
        s32 ny = p->y - 0x1F00;

        if (LIST(m)->x0C & 0x1000000) {
            m->x50 = 0;
            m->x32 = 0;
            m->y = ny;
            m->oam.y = ny >> 8;
        } else if ((u16)(m->x04 - 0x19) <= 10) {
            if (m->x04 == 0x1C || m->x04 == 0x20) {
                m->x43 = id | 0xFF;
                p->x4C = -1;
            } else {
                m->x50 = 0;
                m->x32 = 0;
                m->y = ny;
                m->oam.y = ny >> 8;
            }
        } else if (!sub_0803F9A8(m, 0, p->x32 < 0 ? -0x100 : 0x100)) {
            if (gUnk_030019A0 & 0x2000000) {
                gUnk_030019AC->x50 = 0;
                gUnk_030019AC->x32 = 0;
                gUnk_030019AC->y = ny;
                gUnk_030019AC->oam.y = ny >> 8;
            } else {
                if (p->x32 < 0)
                    gUnk_030019AC->y += 0x500;
                else
                    gUnk_030019AC->y += -0x100;
                gUnk_030019AC->x43 = 0xFF;
                gUnk_030019AC->x0B = -1;
                p->x4C = -1;
            }
        } else {
            struct Player *o = gUnk_030019AC;
            s32 left = ((s16 *)o->hitbox)[2] + o->x;
            s32 right = o->x + ((s16 *)o->hitbox)[3];

            o->x50 = 0;
            o->x32 = 0;
            o->y = ny;
            o->oam.y = ny >> 8;
            if (!(gUnk_03001990 & 0x10) && (p->boxLeft > right || p->boxRight < left)) {
                gUnk_030019AC->x43 = 0xFF;
                p->x4C = -1;
            }
        }
    } else if (!(gUnk_030019A0 & 0x3000000)) {
        s32 link;
        s32 b;

        if ((p->x5C & 1) && (link = gUnk_030019AC->x4C) == p->x3D) {
            if (gUnk_030019AC->x32 >= 0) {
                gUnk_030019AC->x43 = link;
                gUnk_030019AC->x32 = 0;
                gUnk_030019AC->y = p->y - 0x1F00;
                gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
            }
        } else if ((b = gUnk_030019AC->x0B) == p->x3D && (LIST(gUnk_030019AC)->x0C & 0x4000)
                   && (u16)(gUnk_030019AC->x04 - 0x1A0) > 0x2D && gUnk_030019AC->x32 >= 0) {
            gUnk_030019AC->x43 = b;
            gUnk_030019AC->x50 = 0;
            gUnk_030019AC->x32 = 0;
            gUnk_030019AC->y = p->y - 0x1F00;
            gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
        }
    }
}
