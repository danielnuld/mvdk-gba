#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_0300196C;

u32 sub_0800686C(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 kind);

u8 sub_08048400(struct Player *p)
{
    s32 dx, dy;

    if (gUnk_03001990 & 0x10) {
        s16 *hb = (s16 *)p->x64;
        if (sub_0800686C(p->x + hb[2], p->y + hb[1], hb[3] - hb[2], 0x100, &dx, &dy, gUnk_0300196C))
            return 1;
    }
    return 0;
}
