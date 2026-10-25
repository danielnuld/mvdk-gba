#include "player.h"

void sub_08040E44(u8 slot, u32 v)
{
    if (slot <= 0x13)
        gPlayer[slot].xA4 = v;
}
