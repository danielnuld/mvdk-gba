#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03000480;
extern u8 gUnk_08661EB8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_0805A760(s16 a);

u8 sub_0805AD54(struct Player *o)
{
    s32 id = o->x4C;

    if (id == 0) {
        struct Player *m = gUnk_030019AC;

        if ((s8)m->x34 > 0) {
            if (m->x04 <= 0x18 || (u16)(m->x04 - 0x4F) <= 0x198 || m->x04 > 0x1E9) {
                sub_0804A644(o, 0xF, o->x40, gUnk_03000480, gUnk_08661EB8);
                o->x -= 0x800;
                o->y -= 0x800;
                if ((o->x >> 8) + 8 > (gUnk_030019AC->x >> 8) + 0x10)
                    sub_0805A760(0);
                else
                    sub_0805A760(1);
                return 1;
            }
        }
        o->x4C = -1;
        return 0;
    } else if (id > 0) {
        struct Player *p = &gPlayer[id];
        s32 h;
        struct Player *m = gUnk_030019AC;

        if (m->x4C > 0 && m->x4C == o->x3D) {
            if ((s8)m->x34 > 0) {
                if (m->x04 <= 0x18 || (u16)(m->x04 - 0x4F) <= 0x198 || m->x04 > 0x1E9) {
                    sub_0804A644(o, 0xF, o->x40, gUnk_03000480, gUnk_08661EB8);
                    o->x -= 0x800;
                    o->y -= 0x800;
                    if ((o->x >> 8) + 8 > (gUnk_030019AC->x >> 8) + 0x10)
                        sub_0805A760(0);
                    else
                        sub_0805A760(1);
                    o->x4C = -1;
                    return 1;
                }
            }
            gUnk_030019AC->x4C = -1;
        }
        if ((u16)(p->x00 - 0x9E) > 1)
            goto fail;
        h = (u16)p->x04;
        if ((u16)(h - 4) > 1) {
            if ((u16)h > 1 && (s16)h != 6 && (s16)h != 7)
                goto fail;
            if (p->x54 != 0)
                goto fail;
        }
        sub_0804A644(o, 0xF, o->x40, gUnk_03000480, gUnk_08661EB8);
        o->x -= 0x800;
        o->y -= 0x800;
        o->x4C = -1;
        return 1;
    }
    return 0;
fail:
    o->x4C = -1;
    return 0;
}
