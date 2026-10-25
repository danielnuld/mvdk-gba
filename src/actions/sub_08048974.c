#include "player.h"

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);

u8 sub_08048974(struct Player *p)
{
    s32 a, b, c;
    s16 *h = (s16 *)p->x64;

    if (!sub_08002580(p->x + h[2], p->y + h[1], h[3] - h[2], 0x100, &a, &b, &c, 0)) {
        p->y &= ~0xFF;
        p->x32 = 0;
        return 1;
    }
    return 0;
}
