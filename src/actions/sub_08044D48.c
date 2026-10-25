#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u32 gUnk_03001718;

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);

/* 1 in 256: the tile probe on the 3 px below the bottom of the x68 hitbox gives a push; p is pushed by it unless
 * that moves his box into collision type 1 2 px down */
u8 sub_08044D48(struct Player *p)
{
    struct Box box;
    s32 dx, b, c;
    s16 *h;
    u32 r;

    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    if ((s32)(((gUnk_03001718 << 1) >> 17) & 0xFF) <= 0xFE)
        return 0;
    h = (s16 *)p->hitbox;
    box.left = p->x + h[2];
    box.top = p->y + h[1] + 0x800;
    box.right = p->x + h[3];
    box.bottom = p->y + h[1];
    if (!sub_08002580(box.left, box.top, box.right - box.left, 0x300, &dx, &b, &c, 0))
        return 0;
    box.left += dx;
    box.right += dx;
    box.top = p->boxTop;
    box.bottom = p->boxBottom;
    r = sub_080066FC(&box, 0, 0x200, 0);
    if (r == 0 || (r & 0x7F) != 1) {
        p->x += dx;
        return 1;
    }
    return 0;
}
