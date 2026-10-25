#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

s32 sub_08002A04(s32, s32, s32, s32, s32 *, s32 *, s32);
s8 sub_08043C14(struct Player *);

u8 sub_08048144(struct Player *p)
{
    s16 *h;
    s32 dx, b;

    if (gUnk_03001990 & 1) {
        h = (s16 *)p->x64;
        if (sub_08002A04(p->x + h[2], p->y + h[1] - 0x100, h[3] - h[2], 0x100, &dx, &b, gUnk_0300196C) != 0
            && sub_08043C14(p) == -1) {
            p->x += dx;
            return 1;
        }
    }
    return 0;
}
