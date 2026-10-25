#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

s32 sub_08006B34(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 layer);

u8 sub_08048308(struct Player *p, struct Action *a)
{
    s32 dx, dy;
    s16 *h;

    if (a->x0C > gUnk_03001A3C)
        return 0;
    if (gUnk_03001990 & 1) {
        h = (s16 *)p->x64;
        if (sub_08006B34(p->x + h[2], p->y + h[1] - 0x100, h[3] - h[2], 0x100, &dx, &dy, gUnk_0300196C)) {
            p->x += dx;
            return 1;
        }
    }
    return 0;
}
