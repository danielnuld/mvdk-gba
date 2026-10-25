#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

s32 sub_08002A04(s32, s32, s32, s32, s32 *, s32 *, u8);

u8 sub_080481C4(struct Player *p)
{
    s32 a, b;

    if (gUnk_03001990 & 2) {
        s16 *hb = (s16 *)p->x64;

        if (sub_08002A04(p->x + hb[2], p->y + hb[1], hb[3] - hb[2], 0x100, &a, &b, gUnk_0300196C) == 0) {
            p->y &= ~0xFF;
            p->x32 = 0;
            return 1;
        }
        if (p->x4C > 0 && (p->x5C & 0xF) == 4)
            return 1;
    }
    return 0;
}
