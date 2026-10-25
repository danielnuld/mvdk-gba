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

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

void sub_08051DE8(struct Player *o)
{
    struct Player *q;
    s32 a, b;

    if (o->x4C > -1 && o->x32 > 0xE1) {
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
    if (((o->x5C & 0xF0) >> 4) & 4) {
        o->x5C &= ~0xFF;
        o->x4C = -1;
        sub_0804A644(o, 37, o->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
