#include "player.h"

extern u8 gUnk_03001990;

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);

u8 sub_080485B0(struct Player *p)
{
    s32 dx, b, c;

    if (gUnk_03001990 & 1) {
        if (sub_08002580(p->x + ((s16 *)p->x64)[2], p->y + ((s16 *)p->x64)[1] - 0x100, ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &dx, &b, &c, 7)) {
            p->x += dx;
            return 1;
        }
    }
    return 0;
}
