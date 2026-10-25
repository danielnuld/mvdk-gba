#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;  /* input bits tested against gUnk_03001990 */
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001990;
extern u8 gUnk_03001A10[10];

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_08047C18(struct Player *p, struct Action *a)
{
    struct Box box;
    s16 i;

    gUnk_030019A4 = 0;
    if (gUnk_03001990 & a->x07) {
        box.left = p->boxLeft;
        box.right = p->boxRight;
        box.top = p->boxTop;
        box.bottom = p->boxBottom;
        if (!sub_080066FC(&box, 0, -0x500, 2))
            return 1;
    }
    for (i = 0; i <= 9; i++) {
        if (gUnk_03001A10[i] & a->x07) {
            box.left = p->boxLeft;
            box.right = p->boxRight;
            box.top = p->boxTop;
            box.bottom = p->boxBottom;
            if (!sub_080066FC(&box, 0, -0x500, 2))
                return 1;
        }
    }
    return 0;
}
