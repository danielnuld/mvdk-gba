#include "player.h"

extern s16 gUnk_030012E4;

void sub_08039B64(u8 slot);
void sub_080410B4(s32 slot, s32 sound, s32 c);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_0806C30C(struct Player *o)
{
    u8 *id;

    if (o->x54 > 199 || (o->y >> 8) >= gUnk_030012E4) {
        sub_08039B64(o->x3D);
        return;
    }
    if ((((o->x5C & 0xF0) >> 4) & 4) == 0)
        return;
    id = &o->x3D;
    sub_080410B4(*id, 0xB8, 0);
    sub_08038DF4(0xFF, 0xB0, 0, (o->x >> 8) + 8, (o->y >> 8) + 8, 0);
    sub_08039B64(*id);
}
