#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

struct ActionList {
    u8 pad00[0xC];
    u32 x0C;
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

u32 sub_08031740(s32 *);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

u8 sub_080527DC(struct Player *o)
{
    struct Player *q;

    if (gUnk_03001A1C & 0x800) {
        sub_0804A644(o, 38, o->x40, gUnk_030003AD, gUnk_080B77F4);
        return 1;
    }
    if (gUnk_030019A0 & 0x2000) {
        sub_0804A644(o, 44, o->x40, gUnk_030003AD, gUnk_080B77F4);
        return 1;
    }
    if (sub_08031740(&o->boxLeft)) {
        sub_0804A644(o, 61, o->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_080410B4(o->x3D, 0x2C, 0);
        gUnk_030019A0 |= 0x20000000;
        return 1;
    }
    if (o->x4C > 0 && (o->x5C & 0xF)) {
        q = &gPlayer[o->x4C];
        if (q->x5C & 0x4000000) {
            o->x5C &= ~0xF;
            o->x4C = -1;
            return 0;
        }
        if (q->x00 == 0x65 || q->x00 == 0x68) {
            sub_080410B4(o->x3D, 5, 0);
            sub_0804A644(o, 58, o->x40, gUnk_030003AD, gUnk_080B77F4);
            if (!(gUnk_03001A1C & 0x8000))
                gUnk_03001A1C |= 0x2010800;
            gUnk_030019A0 |= 0x20000000;
            return 1;
        }
        if (q->x00 == 0x96) {
            o->x5C &= ~0xF;
            o->x4C = -1;
            return 0;
        }
        if (q->x00 == 0xB9) {
            o->x5C &= ~0xF;
            o->x4C = -1;
            return 0;
        }
        if (q->x00 == 0xA5)
            return 0;
        if (q->x00 == 0xA6)
            return 0;
        if (q->x00 == 0x7B) {
            if (!(((struct ActionList *)q->x84)->x0C & 0x4000)) {
                sub_0804A644(o, 57, o->x40, gUnk_030003AD, gUnk_080B77F4);
                o->x += -0x800;
                o->y += -0x800;
                gUnk_03001A1C |= 0x2010000;
                gUnk_030019A0 |= 0x20000000;
                return 1;
            }
            return 0;
        }
        if (q->x00 == 0x7C)
            return 0;
        if (q->x00 == 0x7D) {
            if (((struct ActionList *)q->x84)->x0C & 0x400) {
                o->x5C &= ~0xF;
                o->x4C = -1;
                return 0;
            }
        } else if (q->x00 == 0x7E) {
            if (((struct ActionList *)q->x84)->x0C & 0x400) {
                o->x5C &= ~0xF;
                o->x4C = -1;
                return 0;
            }
        } else if (q->x00 == 0x7F) {
            if (((struct ActionList *)q->x84)->x0C & 0x400) {
                o->x5C &= ~0xF;
                o->x4C = -1;
                return 0;
            }
        } else if (q->x00 == 0x9B && q->x04 == 6) {
            o->x5C &= ~0xF;
            o->x4C = -1;
            return 0;
        }
        if (!(((struct ActionList *)q->x84)->x0C & 0x1000000)) {
            sub_0804A644(o, 57, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x += -0x800;
            o->y += -0x800;
            gUnk_03001A1C |= 0x2010000;
            gUnk_030019A0 |= 0x20000000;
            return 1;
        }
    }
    return 0;
}
