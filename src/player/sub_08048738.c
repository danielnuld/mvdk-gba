#include "player.h"
extern u8 gUnk_03001B68;
s8 sub_080449C0(struct Player *p);
s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
s32 sub_08048738(struct Player *p, void *a)
{
    s32 r0, r1, r2;
    s16 *h;
    u8 f = gUnk_03001B68;

    if (f)
        return sub_080449C0(p);
    h = (s16 *)p->x64;
    if (!sub_08002580(p->x + h[2] + 0xC00, p->y + h[1] - 0x800, h[3] - h[2], 0x100, &r0, &r1, &r2, f)) {
        p->y &= 0xFFFFFF00;
        p->x32 = 0;
        return 1;
    }
    return 0;
}
