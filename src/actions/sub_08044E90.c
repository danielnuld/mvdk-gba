#include "player.h"

struct Box { s32 left; s32 top; s32 right; s32 bottom; };

extern u8 gUnk_03001990;
s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_08044E90(struct Player *p)
{
    struct Box box;
    s32 dx, r1, r2;

    box.left = p->x + ((s16 *)p->x64)[2];
    box.top = p->y + ((s16 *)p->x64)[1] + 0x800;
    box.right = p->x + ((s16 *)p->x64)[3];
    box.bottom = p->y + ((s16 *)p->x64)[1];
    if ((gUnk_03001990 & 2)
        && sub_08002580(box.left, box.top, box.right - box.left, 0x100, &dx, &r1, &r2, 0)) {
        box.left += dx;
        box.bottom = box.top + ((s16 *)p->x64)[1] - ((s16 *)p->x64)[0];
        if (!sub_080066FC(&box, 0, -0x800, 0)) {
            p->x += dx;
            p->y += 0x100;
            return 1;
        }
    }
    return 0;
}
