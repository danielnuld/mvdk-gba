#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

extern u8 gUnk_03000394;
extern struct Player *gUnk_030019AC;
extern s16 gUnk_03001720;  /* level width, px */
extern struct Unk03000368 gUnk_03000368;

void sub_0804EF38(void)
{
    s32 x;

    gUnk_03000394 = 0;
    if (gUnk_030019AC->x40 == 0)
        x = gUnk_030019AC->x + 0xC00;
    else
        x = gUnk_030019AC->x + 0x400;
    if (x >= gUnk_03001720 << 8)
        x = (gUnk_03001720 - 4) << 8;
    gUnk_03000368.x00 = x;
    gUnk_03000368.x04 = gUnk_030019AC->y;
}
