#include "player.h"

extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern volatile u8 gUnk_03001B50;

s32 sub_08002580(s32, s32, s32, s32, s32 *, s32 *, s32 *, s32);

u8 sub_08048818(struct Player *p)
{
    s16 *h;
    s32 a, b, c;

    if (gUnk_03001B68) {
        gUnk_03001B50;
        if (p->boxTop < gPlayer[gUnk_03001B64].boxTop)
            return 1;
    } else {
        h = (s16 *)p->x64;
        if (sub_08002580(p->x + h[2], p->y + 0x600, h[3] - h[2], 0x100, &a, &b, &c, 0) == 0)
            return 1;
    }
    return 0;
}
