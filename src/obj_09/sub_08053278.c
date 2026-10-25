#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern u8 gUnk_030003B8;
extern struct Player *gUnk_030019AC;
extern struct Pos gUnk_03000398;

void sub_08053278(void)
{
    s32 x;

    gUnk_030003B8 = 0;
    if (gUnk_030019AC->x40 == 0)
        x = gUnk_030019AC->x + 0xC00;
    else
        x = gUnk_030019AC->x + 0x400;
    gUnk_03000398.x = x;
    gUnk_03000398.y = gUnk_030019AC->y;
}
