#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern s32 gUnk_03000398;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

u8 sub_080527DC(struct Player *);
void sub_0802BC64(u8, u32);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

void sub_08051C5C(struct Player *o)
{
    s32 d;

    if (sub_080527DC(o))
        return;
    if (o->x32 >= 0 && o->x35 != 0) {
        sub_0802BC64(o->x35 - 1, 2);
        o->x35 = 0;
        o->x5C &= ~0xFF;
        d = o->x + (((u8 *)o->x84)[1] << 7) - gUnk_03000398;
        if ((d - 0x800 >= 0 ? d - 0x800 : 0x800 - d) > 0x7FF)
            sub_0804A644(o, 30, o->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(o, 31, o->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_080410B4(o->x3D, 0x45, 0);
    } else if (((o->x5C & 0xF0) >> 4) & 4) {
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
