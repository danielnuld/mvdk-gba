#include "player.h"

s32 sub_08002704(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, s32 d);

/* nothing solid in the pixel row 12 px below the hitbox's top */
u8 sub_080489CC(struct Player *p)
{
    s16 *h = (s16 *)p->hitbox;
    s32 unused[4];  /* only reserves stack: 0x10 bytes between the outgoing args and a/b/c */
    s32 a, b, c;

    if (!sub_08002704(p->x + h[2], (p->y + h[1] + 0xC00) & ~0xFF, h[3] - h[2], 0x100, &a, &b, &c, 0))
        return 1;
    return 0;
}
