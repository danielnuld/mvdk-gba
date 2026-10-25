#include "player.h"

extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;

s32 sub_08002580(s32, s32, s32, s32, s32 *, s32 *, s32 *, u8);

u8 sub_0804861C(struct Player *p)
{
    s32 a, b, c;

    if (gUnk_03001B68) {
        if (p->boxBottom > gPlayer[gUnk_03001B64].boxBottom + 0x1800) {
            gUnk_03001B68 = 0;
            return 1;
        }
    } else {
        s16 *hb = (s16 *)p->x64;

        if (sub_08002580(p->x + hb[2], p->y + hb[1] - 0x800, hb[3] - hb[2], 0x100, &a, &b, &c, 0) == 0) {
            p->y &= ~0xFF;
            p->x32 = 0;
            return 1;
        }
    }
    return 0;
}
