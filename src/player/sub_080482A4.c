#include "player.h"

extern u8 gUnk_0300196C;

s32 sub_08002A04(s32, s32, s32, s32, s32 *, s32 *, s32);

u8 sub_080482A4(struct Player *p)
{
    s16 *h;
    s32 a, b;

    if (p->x32 == 0)
        return 0;
    h = (s16 *)p->x64;
    if (sub_08002A04(p->x + h[2], p->y + p->x32 + h[1], h[3] - h[2], 0x100, &a, &b, gUnk_0300196C) == 0) {
        p->y -= p->x32;
        return 1;
    }
    return 0;
}
