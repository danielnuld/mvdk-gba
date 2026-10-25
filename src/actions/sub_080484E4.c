#include "player.h"

extern u8 gUnk_0300196C;

s32 sub_08002A04(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 layer);

u8 sub_080484E4(struct Player *p)
{
    s32 dx, dy;
    s32 r;
    u8 ret;

    r = sub_08002A04(p->x + ((s16 *)p->x64)[2], p->y + ((s16 *)p->x64)[1],
                     ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &dx, &dy, gUnk_0300196C);
    if (r) {
        ret = 0;
    } else {
        p->y &= ~0xFF;
        p->x32 = r;
        ret = 1;
    }
    return ret;
}
