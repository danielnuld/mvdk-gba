#include "player.h"

u32 sub_080066FC(s32 *box, s32 dx, s32 dy, s32 c);

u8 sub_08048D0C(struct Player *p)
{
    s32 box[4];
    s32 d;

    if (p->x30 >= 0) {
        d = 0;
        if (p->x30 > 0)
            d = 0xE00;
    } else
        d = -0xE00;
    box[0] = p->boxLeft + d;
    box[1] = p->boxTop;
    box[2] = p->boxRight + d;
    box[3] = p->boxBottom;
    if (!sub_080066FC(box, 0, 0x100, 0))
        return 1;
    return 0;
}
