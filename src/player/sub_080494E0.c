#include "player.h"

extern u8 gUnk_03001990;

u32 sub_080067F0(s32 x, s32 y, s32 x2);

u8 sub_080494E0(struct Player *p)
{
    s16 *hb = (s16 *)p->x64;
    s32 left = (p->x + hb[2]) >> 8;
    s32 top = (p->y + hb[0]) >> 8;
    s32 right = (p->x + hb[3]) >> 8;

    if (p->x54 > 0x14 && sub_080067F0(left, top, right) && (gUnk_03001990 & 1))
        return 1;
    return 0;
}
