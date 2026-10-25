#include "player.h"

extern u32 gUnk_03001718;
extern u8 gUnk_0300196C;

s32 sub_08002A04(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 layer);

static inline s32 rand(void)
{
    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    return (gUnk_03001718 >> 16) & 0x7FFF;
}

u8 sub_0804845C(struct Player *p)
{
    s32 dx, dy;
    u8 ret;

    if ((rand() & 0xFF) <= 0xFE
        || !sub_08002A04(p->x + ((s16 *)p->x64)[2], p->y + ((s16 *)p->x64)[1] - 0x100,
                         ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &dx, &dy, gUnk_0300196C)) {
        ret = 0;
    } else {
        p->x += dx;
        ret = 1;
    }
    return ret;
}
