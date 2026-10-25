#include "player.h"

void sub_08040E68(u8 id, u32 v)
{
    if (id < 20)
        gPlayer[id].xA8 = v;
}
