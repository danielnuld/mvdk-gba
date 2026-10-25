#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u32 gUnk_03001718;
extern u8 gUnk_0300196C;

s32 sub_08002A04(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);

static inline s32 Random(void)
{
    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    return (gUnk_03001718 >> 16) & 0x7FFF;
}

u8 sub_080447B8(struct Player *p)
{
    struct Box box;
    s32 dx, dy;
    s16 *h;

    if ((Random() & 0xFF) > 0xFE) {
        h = (s16 *)p->x64;
        box.left = p->x + h[2];
        box.top = p->y + h[1] + 0x800;
        box.right = p->x + h[3];
        box.bottom = p->y + h[1];
        if (sub_08002A04(box.left, box.top, box.right - box.left, 0x300, &dx, &dy, gUnk_0300196C)) {
            box.left += dx;
            box.bottom = box.top + ((s16 *)p->x64)[1] - ((s16 *)p->x64)[0];
            if (!sub_080066FC(&box, 0, -0x800, 0)) {
                p->x += dx;
                return 1;
            }
        }
    }
    return 0;
}
