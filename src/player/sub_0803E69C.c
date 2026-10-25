#include "player.h"

u8 sub_08038DF4(u8 a, u8 b, s32 c, u16 x, u16 y, u32 f);

void sub_0803E69C(struct Player *p)
{
    gPlayer[sub_08038DF4(0xFF, 0x9B, -1, (p->x >> 8) - 14, (p->y >> 8) + 40, 0)].pad_41[0] = 12;
    gPlayer[sub_08038DF4(0xFF, 0x9B, -1, (p->x >> 8) + 22, (p->y >> 8) + 40, 0)].pad_41[0] = 5;
    gPlayer[sub_08038DF4(0xFF, 0x9B, -1, (p->x >> 8) + 59, (p->y >> 8) + 40, 0)].pad_41[0] = 20;
}
