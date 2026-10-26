#include "player.h"

extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
extern u32 gUnk_03001A1C;
u8 sub_08061AD0();

void sub_08062510(struct Player *o)
{
    if (sub_08061AD0() && (gUnk_03001A1C & 0x20000000))
        return;
    if (o->x0C & 1) {
        sub_0804A644(o, 4, o->x40, gUnk_0300068D, gUnk_086637A0);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}