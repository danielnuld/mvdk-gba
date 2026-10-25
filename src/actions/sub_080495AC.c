#include "player.h"

s32 sub_08002F14(s32, s32, s32, s32, s32 *);

u8 sub_080495AC(struct Player *p)
{
    s16 *h = (s16 *)p->x64;
    s32 left = (p->x + h[2] + p->x30 * 16) >> 8;
    s32 top = p->y >> 8;
    s32 right = (p->x + h[3] + p->x30 * 16) >> 8;
    s32 out[2];

    if (sub_08002F14(left, top, right, top + 0x18, out) == -5000)
        return 1;
    return 0;
}
