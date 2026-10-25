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
extern s32 gUnk_03000398;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

void sub_08051F68(struct Player *o)
{
    struct Player *q;
    s32 a, b;

    if (o->x32 >= 0) {
        if (o->x4C > -1 && (o->x5C & 0xF)) {
            q = &gPlayer[o->x4C];
            if (q->x00 == 0x96 || q->x00 == 0x7B) {
                a = o->x + (((u8 *)o->x84)[1] << 7);
                b = gUnk_03000398 + 0x800;
                o->x5C &= ~0xFF;
                o->x4C = -1;
                if (a > b) {
                    if ((a - b >= 0 ? a - b : b - a) > 0x7FF)
                        sub_0804A644(o, 35, 0, gUnk_030003AD, gUnk_080B77F4);
                    else
                        sub_0804A644(o, 36, 0, gUnk_030003AD, gUnk_080B77F4);
                } else {
                    if ((a - b >= 0 ? a - b : b - a) > 0x7FF)
                        sub_0804A644(o, 35, 1, gUnk_030003AD, gUnk_080B77F4);
                    else
                        sub_0804A644(o, 36, 1, gUnk_030003AD, gUnk_080B77F4);
                }
                return;
            }
            if (q->x00 == 0x7C) {
                if (((struct ActionList *)q->x84)->x0C & 0x800000)
                    sub_0804A644(o, 41, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return;
            }
        }
    } else if (o->x4C > -1 && (o->x5C & 0xF)) {
        struct Player *r = &gPlayer[o->x4C];
        if (r->x00 == 0x96 || r->x00 == 0x7B) {
            o->x5C &= ~0xFF;
            o->x4C = -1;
        } else if (r->x00 == 0x7C) {
            sub_0804A644(o, 41, o->x40, gUnk_030003AD, gUnk_080B77F4);
            return;
        }
    }
    if (((o->x5C & 0xF0) >> 4) & 4) {
        o->x5C &= ~0xFF;
        o->x4C = -1;
        if ((s32)o->x50 > 0x9100) {
            sub_0804A644(o, 56, o->x40, gUnk_030003AD, gUnk_080B77F4);
            gUnk_03001A1C |= 0x2010000;
            gUnk_030019A0 |= 0x20000000;
        } else if ((s32)o->x50 > 0x5100) {
            sub_0804A644(o, 54, o->x40, gUnk_030003AD, gUnk_080B77F4);
        } else {
            sub_0804A644(o, 53, o->x40, gUnk_030003AD, gUnk_080B77F4);
        }
    }
}
