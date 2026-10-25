#include "player.h"

extern u32 gUnk_03001718;

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);

/* 1 in 256: if the row 1 px above the x68 hitbox's top hits a tile, push p by the first result */
u8 sub_08044CC8(struct Player *p)
{
    s32 dx, b, c;
    s16 *h;

    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    if ((s32)(((gUnk_03001718 << 1) >> 17) & 0xFF) <= 0xFE)
        return 0;
    h = (s16 *)p->hitbox;
    if (sub_08002580(p->x + h[2], p->y + h[1] - 0x100, h[3] - h[2], 0x100, &dx, &b, &c, 0)) {
        p->x += dx;
        return 1;
    }
    return 0;
}
