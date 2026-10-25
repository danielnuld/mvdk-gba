#include "player.h"

void sub_08040E8C(u8 slot, u16 flags)
{
    if (slot < 20)
        gPlayer[slot].x9A |= flags;
}
