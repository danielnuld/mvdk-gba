#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

u8 sub_0804F3D0(u16 anim, u16 t)
{
    s16 i;

    for (i = 0; i < gUnk_03001BC8; i++) {
        if (gUnk_03001BB0[i]->x04 == (s16)anim && gUnk_03001BB0[i]->x54 < (s16)t)
            return i + 1;
    }
    return 0;
}
