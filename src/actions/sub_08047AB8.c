#include "player.h"

struct Action {
    u8 pad_00[4];
    s16 x04;
};

u32 sub_080066FC(s32 *box, s32, s32, s32);

u8 sub_08047AB8(struct Player *p, struct Action *a)
{
    s32 box[4];
    s32 dx;
    s16 *h;

    dx = p->x30 < 0 ? -0x9F6 : p->x30 > 0 ? 0x9F6 : 0;
    h = (s16 *)p->x64;
    box[0] = p->x + h[2] + dx;
    box[1] = p->y + h[0];
    box[2] = box[0] + (h[3] - h[2]);
    box[3] = box[1] + (h[1] - h[0]);
    if (sub_080066FC(box, 0, 0x100, 0))
        return 0;
    box[1] = p->y + h[0];
    box[3] = p->y + h[1];
    if (p->x40 == 0) {
        box[0] = p->x + h[2] - (a->x04 << 8);
        box[2] = p->x + h[3] - (a->x04 << 8);
    } else {
        box[0] = p->x + h[2] + (a->x04 << 8);
        box[2] = p->x + h[3] + (a->x04 << 8);
    }
    if (sub_080066FC(box, 0, 0x100, 0))
        return 0;
    return 1;
}
