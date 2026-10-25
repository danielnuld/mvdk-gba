#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;
    u8 pad_06;
    u8 x07;  /* input bits tested against gUnk_03001990 */
    u8 pad_08[0x14];
    u32 x1C;
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_03001990;

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_080440B0(struct Player *p, struct Action *a)
{
    struct Box box;

    gUnk_030019A4 = 0;
    if (a->x1C & 4) {
        if (gUnk_03001990 & a->x07) {
            box.left = p->boxLeft;
            box.right = p->boxRight;
            box.top = p->boxTop;
            box.bottom = p->boxBottom;
            if (!(sub_080066FC(&box, a->x04 << 8, 0, 0) & 0x7F))
                return 1;
        }
    } else if (gUnk_03001990 == a->x07) {
        box.left = p->boxLeft;
        box.right = p->boxRight;
        box.top = p->boxTop;
        box.bottom = p->boxBottom;
        if (!(sub_080066FC(&box, a->x04 << 8, 0, 0) & 0x7F))
            return 1;
    }
    return 0;
}
