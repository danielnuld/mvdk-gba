#include "player.h"

struct Action {
    u8 pad_00[4];
    s16 x04;
    u8 x06;
    u8 x07;
    u8 pad_08[0x14];
    u32 x1C;
};

extern u8 gUnk_03001B68;
extern u8 gUnk_03001990;

u32 sub_080066FC(s32 *box, u32, u32, u32);

u8 sub_0804403C(struct Player *p, struct Action *a)
{
    s32 box[4];

    if (gUnk_03001B68) {
        if (a->x1C & 4) {
            if (gUnk_03001990 & a->x07) {
                box[0] = p->boxLeft;
                box[2] = p->boxRight;
                box[1] = p->boxTop;
                box[3] = p->boxBottom;
                if ((sub_080066FC(box, a->x04 << 8, 0, 0) & 0x7F) == 0)
                    return 1;
            }
        } else if (gUnk_03001990 == a->x07) {
            box[0] = p->boxLeft;
            box[2] = p->boxRight;
            box[1] = p->boxTop;
            box[3] = p->boxBottom;
            if ((sub_080066FC(box, a->x04 << 8, 0, 0) & 0x7F) == 0)
                return 1;
        }
    }
    return 0;
}
