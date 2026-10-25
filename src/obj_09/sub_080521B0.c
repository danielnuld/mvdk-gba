#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

void sub_080521B0(struct Player *o)
{
    struct Player *q;

    if (o->x4C > -1 && o->x32 > 0 && (u16)((q = &gPlayer[o->x4C])->x00 - 0x7D) <= 2) {
        o->x5C &= ~0xFF;
        o->x4C = -1;
        sub_0804A644(o, 43, o->x40, gUnk_030003AD, gUnk_080B77F4);
    } else if (((o->x5C & 0xF0) >> 4) & 4) {
        o->x5C &= ~0xFF;
        o->x4C = -1;
        if ((s32)o->x50 > 0x9100) {
            sub_0804A644(o, 56, o->x40, gUnk_030003AD, gUnk_080B77F4);
            gUnk_03001A1C |= 0x2010800;
            gUnk_030019A0 |= 0x20000000;
        } else if ((s32)o->x50 > 0x5100) {
            sub_0804A644(o, 54, o->x40, gUnk_030003AD, gUnk_080B77F4);
        } else {
            sub_0804A644(o, 53, o->x40, gUnk_030003AD, gUnk_080B77F4);
        }
    }
}
