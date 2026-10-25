#include "player.h"

struct ActionList {
    u8 pad_00[0x20];
    s16 *x20;
};

extern s16 gUnk_03001720;

u32 sub_080066FC(s32 *box, s32, s32, s32);

u8 sub_0803F9A8(struct Player *p, s32 dx, s32 dy)
{
    s32 box[4];
    s16 *h = ((struct ActionList *)p->x84)->x20;

    if (h == NULL)
        h = (s16 *)p->x64;
    box[0] = p->x + h[2];
    box[2] = p->x + h[3];
    box[1] = p->y + h[0];
    box[3] = p->y + h[1];
    if (dx < 0) {
        box[0] = (box[0] + 0x700) & ~0x7FF;
    } else if (dx > 0) {
        box[2] = (box[2] + 0x700) & ~0x7FF;
        if (box[2] >= gUnk_03001720 << 8)
            box[2] = gUnk_03001720 << 8;
    }
    if (dy < 0)
        dy = -0x100;
    else if (dy > 0)
        dy = 0x100;
    if (!sub_080066FC(box, dx, dy, 0))
        return 1;
    return 0;
}
