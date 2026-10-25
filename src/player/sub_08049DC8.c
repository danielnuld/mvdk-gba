#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u8 gUnk_030019F4;
extern u32 gUnk_030019A0;

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_08049DC8(struct Player *p, void *a)
{
    struct Box box;
    u8 r;

    if (!(gUnk_030019F4 & 2)) {
        box.left = p->boxLeft;
        box.right = p->boxRight;
        box.top = p->boxTop - 0x100;
        box.bottom = p->boxBottom;
        r = sub_080066FC(&box, 0, -0x700, 2);
        if (r) {
            if (r == 1)
                gUnk_030019A0 |= 0x2000000;
            return 1;
        }
    }
    return 0;
}
