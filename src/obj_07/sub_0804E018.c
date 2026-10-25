#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

extern s16 gUnk_03000378;

u8 sub_0804E018(struct Player *p)
{
    s16 *h = (s16 *)p->x64;
    struct Box box;
    u32 r;

    box.left = p->x + h[2];
    box.right = p->x + h[3];
    box.top = p->y + h[0];
    box.bottom = p->y + h[1];
    r = sub_080066FC(&box, 0, 0x100, 0) & 0x7F;
    if (r == 0)
        return 1;
    if (r == 1) {
        if (gUnk_03000378 < 0) {
            p->x0F = r;
            return 1;
        }
    } else if (r == 0xC) {
        p->x36 = 0xC0;
    } else if (r == 0xD) {
        p->x36 = -0xC0;
    }
    return 0;
}
