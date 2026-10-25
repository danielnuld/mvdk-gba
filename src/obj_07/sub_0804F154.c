#include "player.h"

extern s32 gUnk_03001BA4;
extern struct Player *gUnk_030019AC;

u8 sub_0804F154(void)
{
    if (gUnk_03001BA4 > gUnk_030019AC->x >> 8)
        return 1;
    return 0;
}
