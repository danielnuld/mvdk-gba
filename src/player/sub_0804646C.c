#include "player.h"
struct Action { u8 pad_00[0x4]; s16 x04; u8 pad_06[0x6]; u8 x0C; };
struct Box { s32 left; s32 top; s32 right; s32 bottom; };
extern u8 gUnk_03001B68;
extern u8 gUnk_030019FC;
extern u8 gUnk_03001990;
s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);
u8 sub_0804646C(struct Player *p, struct Action *a)
{
    struct Box box;

    if (gUnk_03001B68)
        return 0;
    gUnk_030019FC = 0;
    if (a->x04 < 0) {
        s32 dx, r1, r2;

        if (!(gUnk_03001990 & 4))
            return 0;
        if (!sub_08002580(p->x + ((s16 *)p->x64)[2] + (a->x04 << 8), p->y + p->x32 + ((s16 *)p->x64)[1] - 0x800,
                          ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &dx, &r1, &r2, a->x0C))
            return 0;
        if (dx > 0)
            return 0;
        box.left = p->boxLeft;
        box.right = p->boxRight;
        box.top = p->boxTop;
        box.bottom = p->boxBottom;
        if (!(sub_080066FC(&box, a->x04 << 8, 0, 0) & 0x7F))
            return 1;
    } else {
        s32 dx, r1, r2;

        if (!(gUnk_03001990 & 8))
            return 0;
        if (!sub_08002580(p->x + ((s16 *)p->x64)[2] + (a->x04 << 8), p->y + p->x32 + ((s16 *)p->x64)[1] - 0x800,
                          ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &dx, &r1, &r2, a->x0C))
            return 0;
        if (dx < 0)
            return 0;
        box.left = p->boxLeft;
        box.right = p->boxRight;
        box.top = p->boxTop;
        box.bottom = p->boxBottom;
        if (!(sub_080066FC(&box, a->x04 << 8, 0, 0) & 0x7F))
            return 1;
    }
    return 0;
}
