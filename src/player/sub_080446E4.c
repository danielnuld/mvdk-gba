#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

s32 sub_08002A04(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 layer);
u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_080446E4(struct Player *p, struct Action *a)
{
    struct Box box;
    s32 dx, dy;
    s16 *h = (s16 *)p->x64;

    box.left = p->x + h[2];
    box.top = p->y + h[1] + 0x800;
    box.right = p->x + h[3];
    box.bottom = p->y + h[1];
    if (gUnk_03001A3C >= a->x0C && (gUnk_03001990 & 2) && !(p->x5C & 0xF) && p->x0B == -1) {
        if (sub_08002A04(box.left, box.top, box.right - box.left, 0x100, &dx, &dy, gUnk_0300196C)) {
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
