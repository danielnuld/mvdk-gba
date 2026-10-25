#include "player.h"

extern u8 gUnk_030019F4;

u32 sub_080066FC(s32 *box, u32, u32, u32);

u8 sub_08049E30(struct Player *p)
{
    s32 box[4];

    if (!(gUnk_030019F4 & 2)) {
        s16 *hb = (s16 *)p->hitbox;

        box[0] = p->x + hb[2];
        box[2] = p->x + hb[3];
        box[1] = p->boxTop - 0x100;
        box[3] = p->y + hb[1];
        if (sub_080066FC(box, 0, -0x700, 2) == 0)
            return 1;
    }
    return 0;
}
