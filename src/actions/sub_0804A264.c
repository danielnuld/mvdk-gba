#include "player.h"

u32 sub_080066FC(s32 *box, s32 dx, s32 dy, s32 c);

u8 sub_0804A264(struct Player *p, s32 dx)
{
    s32 box[4];
    s32 probe;

    box[0] = p->boxLeft;
    box[2] = p->boxRight;
    box[1] = p->boxTop;
    box[3] = p->boxBottom;
    probe = 0x700;
    if (dx < 0)
        probe = -0x700;
    if ((sub_080066FC(box, probe, 0, 0) & 0x7F) == 0) {
        p->x += dx;
        p->x5C &= ~0xF0;
    }
    return 0;
}
