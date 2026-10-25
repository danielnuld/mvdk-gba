#include "player.h"

struct Obj07Anim {
    u8 pad00[0x38];
};

struct ActionList {
    u8 pad00[0xC];
    u32 x0C;
};

struct Vec32 {
    s32 x;
    s32 y;
};

extern u8 gUnk_03000386;
extern struct Obj07Anim gUnk_080B5F80[];
extern struct Vec32 gUnk_03000368;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;

void sub_0802BC64(u8, u32);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_0800A258(void);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj07Anim *table);

void sub_0804C188(struct Player *o)
{
    s32 d;

    if (o->x35 != 0) {
        sub_0802BC64(o->x35 - 1, 2);
        o->x35 = 0;
        o->x5C &= ~0xFF;
        if ((((struct ActionList *)gUnk_030019AC->x84)->x0C & 0x4000) && gUnk_03000368.y + 0x2000 <= o->y) {
            d = o->x + (((u8 *)o->x84)[1] << 7) - gUnk_03000368.x;
            if ((d - 0x800 >= 0 ? d - 0x800 : 0x800 - d) > 0x7FF)
                sub_0804A644(o, 27, o->x40, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(o, 28, o->x40, gUnk_03000386, gUnk_080B5F80);
            sub_080410B4(o->x3D, 0x45, 0);
        } else {
            sub_0804A644(o, 26, o->x40, gUnk_03000386, gUnk_080B5F80);
        }
    } else if (((o->x5C & 0xF0) >> 4) & 4) {
        o->x5C &= ~0xFF;
        if ((s32)o->x50 > 0x9100) {
            sub_0804A644(o, 45, o->x40, gUnk_03000386, gUnk_080B5F80);
            gUnk_03001A1C |= 0x2000000;
            sub_0800A258();
        } else if ((s32)o->x50 > 0x7100) {
            sub_0804A644(o, 44, o->x40, gUnk_03000386, gUnk_080B5F80);
        } else if ((s32)o->x50 > 0x5100) {
            sub_0804A644(o, 43, o->x40, gUnk_03000386, gUnk_080B5F80);
        } else {
            sub_0804A644(o, 42, o->x40, gUnk_03000386, gUnk_080B5F80);
        }
    }
}
