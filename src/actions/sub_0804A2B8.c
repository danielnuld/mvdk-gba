#include "player.h"

u32 sub_080066FC(s32 *box, s32, s32, s32);

u8 sub_0804A2B8(struct Player *p, s32 dy)
{
    s32 box[4];
    u8 ret;

    box[0] = p->boxLeft;
    box[2] = p->boxRight;
    box[1] = p->boxTop;
    box[3] = p->boxBottom;
    if (sub_080066FC(box, 0, dy, 0) & 0x7F) {
        ret = 0;
    } else {
        p->y += dy;
        p->x5C &= ~0xF0;
        ret = 1;
    }
    return ret;
}
