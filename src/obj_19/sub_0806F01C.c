#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030019F0;

u8 sub_0804A264(struct Player *p, s32 dx);
s32 sub_0803F9A8(struct Player *p, s32 dx, s32 dy);

void sub_0806F01C(struct Player *o)
{
    if (o->x3D == gUnk_030019F0) {
        struct Player *m = gUnk_030019AC;
        s16 *hb = (s16 *)m->x64;
        s32 l = m->x + hb[2] + m->x30;
        s32 r = m->x + hb[3] + m->x30;
        if (o->boxLeft > r || o->boxRight < l) {
            struct { u16 v:8; } *b;
            gUnk_030019F0 = 0xFF;
            b = (void *)&m->x43;
            if (m->x43 == o->x3D)
                b->v = 0xFF;
            if (gUnk_030019AC->x40 == 0)
                sub_0804A264(gUnk_030019AC, -0x400);
            else
                sub_0804A264(gUnk_030019AC, 0x400);
            if (sub_0803F9A8(gUnk_030019AC, 0, 0x300))
                gUnk_030019AC->y += 0x300;
        }
    }
}
