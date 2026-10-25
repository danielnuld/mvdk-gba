#include "player.h"

extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern u16 gUnk_030009E0;

u8 sub_0804A0BC(struct Player *p)
{
    if (gUnk_03000B90.x12 == 2 && (gUnk_03001A1C & 0x2000)
        && (p->y >> 8) + ((u8 *)p->x84)[2] > gUnk_030009E0)
        return 1;
    return 0;
}
